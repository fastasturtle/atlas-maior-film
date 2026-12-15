// Shoreline, paper, graphite. All sources are filtered noise bursts.
#include <cmath>
#include <cstdio>
#include <random>
#include <algorithm>
#include <cstdint>
using namespace std;
constexpr int R = 48000, N = 120 * R;
double track[N][2];
mt19937 g(1970);
double U() {
  return g() / 4294967296.;
}
double noise() {
  return 2 * U() - 1;
}
double S(double x) {
  x = clamp(x, 0., 1.);
  return x * x * (3 - 2 * x);
}
double gate(double t, double a, double b, double r) {
  return S((t - a) / r) * S((b - t) / r);
}
void add(int i, double x, double pan) {
  if (i < 0 || i > N - 55)
    return;
  track[i + int(21 + pan * 15)][0] += x * (1 - pan * .71);
  track[i + int(21 - pan * 15)][1] += x * (1 + pan * .71);
}
struct BP {
  double x = 0, y = 0, z = 0, c1, c2, k;
  BP(double f, double q) {
    double w = 6.2831853 * f / R, a = sin(w) / 2 / q;
    c1 = 2 * cos(w) / (1 + a);
    c2 = (a - 1) / (1 + a);
    k = a / (1 + a);
  }
  double run(double in) {
    double u = (in - z) * k + c1 * x + c2 * y;
    z = in;
    y = x;
    x = u;
    return u;
  }
};
void rush(double a, double d, double f, double q, double level, double pan, double attack = .38,
          double rough = .12) {
  BP b(f, q), b2(f * .74, q * .8), m(21, .5), m2(97, .7);
  double phase = U() * 6;
  for (int k = 0; k < d * R; k++) {
    double t = double(k) / R, u = t / d;
    double env = S(u / attack) * S((1 - u) / (1 - attack));
    double x = b.run(noise()) + .57 * b2.run(noise());
    double trem =
        clamp(1 + rough * (8 * m.run(noise()) + 5 * m2.run(noise()) + .46 * sin(phase + t * 41)),
              .03, 2.);
    add(int(a * R) + k, x * level * env * trem, pan);
  }
}
void room() {
  for (int j = -1; j < 2; j++) {
    BP low(99, .86), mid(312, .73), top(1850, .73), foam(5400, .87), surf(620, .62), flut(12, .6),
        gust(1.7, .7);
    for (int i = 0; i < N; i++) {
      double t = double(i) / R;
      double coast = gate(t, -3, 10.9, 3.8) + .4 * gate(t, 10, 22, 4) +
                     .81 * gate(t, 29, 40.2, 2.1) + .57 * gate(t, 42.4, 55.4, 2.8) +
                     gate(t, 69, 95, 3.7) + .63 * gate(t, 89, 119, 5.5);
      double windy = .77 * gate(t, 6.1, 14.4, 2.43) + .82 * gate(t, 30, 39.4, 2.5) +
                     .41 * gate(t, 70, 86.6, 4.1) + .14 * gate(t, 95, 114, 4.);
      double pulse =
          .5 + .3 * sin(t * .94 + .8 * sin(.32 * t) + j * .34) + .18 * sin(t * 1.67 + j * .49);
      double tide = pulse * pulse;
      double m = clamp(1 + 27 * gust.run(noise()) + 6 * flut.run(noise()), .3, 1.9);
      double h = .51 + .39 * sin(t * 2.39 + j * .82) + .1 * sin(t * 5.2);
      double v = (.032 + coast * (.16 + .63 * tide) + windy * (.58 + .3 * h)) * low.run(noise());
      v += mid.run(noise()) * (.015 + .108 * coast * (.32 + pulse) + windy * (.22 + .25 * h)) * m;
      v += coast * (surf.run(noise()) * .075 + top.run(noise()) * .027 + foam.run(noise()) * .011) *
           tide * m;
      add(i, .61 * v, j * .94);
    }
  }
}
void water(double a, double d, double amp) {
  amp *= 2.0;
  rush(a, d, 725, .94, .13 * amp, -.13, .14);
  rush(a, d * 1.2, 275, .89, .23 * amp, .15, .23);
  for (double t = a; t < a + d; t += .011 + U() * .13)
    rush(t, .018 + .08 * U(), 520 + U() * 2100, 3.7, .12 * U() * amp, .43 * noise(), .12);
}
// Keep the seeded sequence aligned at each key release. Clicks have their own track.
void advanceNoise() {
  for (int i = 0; i < .097 * R; ++i)
    noise();
}
// Fine, continuous dry pencil over paper; erosion is a lower, longer sweep.
void pencil(double a, double b, bool erase = false) {
  BP nib(erase ? 410 : 2170, 1.15), fibres(erase ? 1120 : 3550, 1.6);
  double grain = 0, pressure = 0;
  for (int i = 0; i < (b - a) * R; i++) {
    double t = i / double(R), u = t / (b - a);
    grain += .04 * (noise() - grain);
    pressure += .0014 * (noise() - pressure);
    double v = gate(u, 0, 1, .135) * clamp(.65 + 2 * grain + 6 * pressure, .06, 1.14);
    double friction = (nib.run(noise()) + .31 * fibres.run(noise()));
    add(int(a * R) + i, friction * v * (erase ? .044 : .011), .26 * (u - .5));
  }
}
void cloth(double a, double d, double amp) {
  rush(a, d, 437, .57, .181 * amp, .26, .41, .78);
  rush(a, d, 2517, .94, .051 * amp, -.18, .34, .65);
  for (double t = a + .01; t < a + d; t += .016 + U() * .17) {
    double p = noise() * .47, u = U() * amp;
    rush(t, .053 + U() * .135, 830 + 670 * U(), .83, u * .116, p, .16, .85);
    rush(t, .051 + U() * .34, 153 + U() * 150, 1.23, u * .27, p, .24, .68);
  }
}
// Two damped wooden resonances with a soft return. Isolated RNG for the keybed.
void touch(double t, int number, double amplitude) {
  mt19937 rng(number * 871 + 121);
  auto bipolar = [&]() { return rng() / 2147483648. - 1.; };
  double pitch = 1 + .088 * bipolar(), pan = .09 * bipolar(), v = .9 + .21 * bipolar();
  double k1 = 0, k2 = 0;
  for (int i = 0; i < .116 * R; i++) {
    double u = i / double(R);
    k1 += .17 * (bipolar() - k1);
    k2 += .12 * (k1 - k2);
    double a = 6.28318530718 * u * pitch;
    double h = .013 * sin(a * (244 - 290 * u)) * exp(-78 * u) +
               .009 * sin(a * 442) * exp(-125 * u) + .0033 * sin(a * 887) * exp(-170 * u);
    double x = S(u / .0024) * (h + .073 * k2 * exp(-112 * u));
    double r = u - .057;
    if (r > 0)
      x += .014 * k1 * S(r / .003) * exp(-204 * r);
    add(round(t * R) + i, 3.3 * v * amplitude * x, pan);
  }
}
void typing() {
  int i = 0;
  for (double dt : {.65, .78, .9, 1.04, 1.16, 1.36, 1.51, 1.66, 1.76})
    touch(24 + ceil(dt * 24 / .83) / 24, i++, .92);
  for (double dt : {.57, .71, .83, .94, 1.06, 1.26, 1.41, 1.57, 1.74, 1.82, 1.94})
    touch(39 + ceil(dt * 24 / .74) / 24, i++, .80);
}
int main() {
  room();
  typing();
  // Bow wash, distant sail and the first gust. No mechanical accents.
  cloth(2.07, 1.56, .4);
  cloth(5.37, 1.05, .34);
  cloth(8.13, 1.71, .42);
  cloth(10.43, 2.18, .37);
  rush(14.03, 4.32, 548, .55, .036, .43, .39, .2);
  rush(18.21, 3.65, 720, .74, .032, -.47, .34, .19);
  advanceNoise();
  pencil(27.42, 29.85);
  cloth(31.84, 2.66, .58);
  cloth(35.17, 1.04, .66);
  cloth(37.31, 1.36, .44);
  advanceNoise();
  water(44.24, 1.76, .29);
  cloth(49.4, 1.85, .28);
  pencil(55.875, 57.625);
  pencil(62.625, 64.25);
  advanceNoise();
  pencil(67.5, 70., true);
  // Sea opens up. Pull the wind out on the silver water.
  water(70.24, 2.45, .29);
  cloth(73.78, 1.77, .57);
  cloth(77.21, 2.36, .43);
  water(81.32, 2.63, .32);
  water(88.15, 1.93, .29);
  cloth(95.73, 2.47, .24);
  water(101.54, 2.2, .19);
  cloth(107.38, 1.92, .23);
  FILE *f = fopen("effects.wav", "wb");
  if (!f) {
    perror("audio output");
    return 1;
  }
  auto w = [&](uint32_t x, int k = 4) { fwrite(&x, k, 1, f); };
  fprintf(f, "RIFF");
  w(36 + N * 4);
  fprintf(f, "WAVEfmt ");
  w(16);
  w(1, 2);
  w(2, 2);
  w(R);
  w(R * 4);
  w(4, 2);
  w(16, 2);
  fprintf(f, "data");
  w(N * 4);
  for (int i = 0; i < N; i++)
    for (int j = 0; j < 2; j++) {
      double u = track[i][j];
      if (i > 2582)
        u += .16 * track[i - 1687][1 - j] + .095 * track[i - 2582][j];
      w((int16_t)round(11000 * tanh(4.5 * u) * gate(double(i) / R, 0, 119, 1.35)), 2);
    }
  bool failed = ferror(f);
  return fclose(f) != 0 || failed;
}
