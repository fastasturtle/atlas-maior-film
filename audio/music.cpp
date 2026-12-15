// "An open passage" | 120 s, 48 kHz stereo. No samples or external dependencies.
#include <cmath>
#include <cstdio>
#include <vector>
#include <array>
#include <algorithm>
#include <random>
#include <cstdint>
using namespace std;
constexpr double tau = 6.28318530718, sr = 48000;
constexpr int N = sr * 120;
struct S {
  double l = 0, r = 0;
  void add(double x, double pan) {
    l += x * (1 - pan);
    r += x * (1 + pan);
  }
};
S music[N];
mt19937 gen(1902);
double rand1() {
  return gen() / 2147483648. - 1;
}
double hz(double k) {
  return 440 * exp2((k - 69) / 12);
}
double smooth(double t) {
  t = clamp(t, 0., 1.);
  return t * t * (3 - 2 * t);
}
struct LP {
  double y = 0;
  double run(double x, double k) { return y += k * (x - y); }
};
void piano(double at, double key, double v, double pedal = 2.2) {
  int start = (at + .010 * rand1()) * sr;
  double f = hz(key), pan = .009 * (key - 60) + .035 * rand1(),
         stretch = .000125 + .00000047 * pow(key - 53, 2);
  int len = min(N - start, int(sr * (pedal + 1.6)));
  vector<double> m(len);
  double soft = clamp(.05 + .9 * v, .18, 1.);
  for (int wire = -1; wire <= 1; wire++) {
    double offset = wire * (.089 + .00031 * f + .03 * rand1());
    const double a[] = {0,    1,    .62,  .34,  .213, .13,  .048, .024,
                        .016, .026, .024, .013, .012, .008, .003, .001};
    for (int h = 1; h <= 15; h++) {
      double fr = h * (f + offset) * sqrt(1 + stretch * (h * h - 1));
      if (fr > 14000)
        break;
      double decay = (.55 + .45 * pow(f / 300., .65)) * (.45 + .224 * (h - 1)) * (wire ? 1. : 1.38);
      double g = a[h] * (1 + rand1() * .15) * exp(-h * (.35 - .17 * soft)) * (wire ? .235 : .62);
      if (key < 48 && h == 1)
        g *= .62;
      double phase = .33 * rand1() + .436 * h + .25 * cos(h * 1.7 + key);
      double damp = exp(-decay / sr), omega = tau * fr / sr;
      double x = g * sin(phase), y = g * cos(phase), c = cos(omega) * damp, b = sin(omega) * damp;
      for (int i = 0; i < len; i++) {
        m[i] += x;
        double nx = x * c + y * b;
        y = y * c - x * b;
        x = nx;
      }
    }
  }
  LP bass, mid, top, thud;
  const double rand1_static = rand1();
  for (int i = 0; i < len; i++) {
    double t = i / sr;
    double n = rand1(), lo = bass.run(n, .028), hi = top.run(n, .29);
    double noise =
        (hi - mid.run(n, .09)) * exp(-112 * t) * .46 + thud.run(lo, .012) * exp(-48 * t) * 1.25;
    double x =
        (m[i] * smooth(t / .0083) * (.65 + .35 * exp(-8 * t)) + noise * .54 * smooth(t / .003)) *
        exp(-5.4 * max(0., t - pedal));
    music[start + i].add(.25 * v * x * (1 + .042 * rand1_static), pan);
  }
}
void bow(double at, double d, double key, double amp, double pan) {
  for (int player = 0; player < 3; player++) {
    int s = sr * (at + .04 * rand1()), len = min(N - s, int(d * sr));
    double f = hz(key + .035 * rand1()), p = rand1() * tau, vib = 5 + .52 * rand1(),
           delta = rand1(), pos = pan + rand1() * .2;
    double harm[15] = {};
    for (int h = 1; h < 15; h++) {
      double x = f * h;
      double form = .26 + exp(-pow((x - 470) / 235., 2)) + .4 * exp(-pow((x - 1040) / 320., 2)) +
                    .21 * exp(-pow((x - 2160) / 420., 2));
      harm[h] = form * pow(h, -1.23) * (1 + .27 * rand1());
    }
    LP b1, b2, motion;
    for (int i = 0; i < len; i++) {
      double t = i / sr, n = rand1(), drift = motion.run(n, .00092);
      p += tau * f / sr *
           (1 + .00187 * sin(vib * tau * t + delta + sin(t * 3) * .51) * smooth(t / .5) +
            .0015 * sin(t * 4 + delta) + .039 * drift);
      double a = sin(p), b = cos(p), y = 0, u = 0;
      for (int h = 1; h < 15; h++) {
        y += a * harm[h];
        double z = a;
        a = 2 * b * a - u;
        u = z;
      }
      y += .021 * (b1.run(n, .36) - b2.run(n, .09));
      double env = smooth(t / min(d * .46, .69)) * smooth((d - t) / min(.82, d * .45)) *
                   (1 + .07 * sin(8 * t + delta) + .1 * sin(4 * t + vib));
      music[s + i].add(amp * .047 * env * y, pos);
    }
  }
}
// D minor. 6/8. Each bar lists a bass figure and an independent soprano.
// A dash in a printed score corresponds to a zero here.
using Hand = array<int, 6>;
struct Bar {
  Hand left, right;
  int cello = 0, viola = 0, violin = 0;
  double dyn = 1.;
};
void phrase(double start, double stop, const vector<Bar> &bars, double dyn) {
  int count = bars.size();
  auto barline = [&](int i) {
    return start + (stop - start) * i / count + sin(i * tau / count) * .16 +
           sin(i * tau * 2 / count) * .065;
  };
  for (int i = 0; i < count; i++) {
    const auto &g = bars[i];
    double a = barline(i), d = barline(i + 1) - a, v = dyn * g.dyn;
    double beat[6] = {0, .166, .337, .498, .664, .829};
    for (int j = 0; j < 6; j++) {
      double pulse = a + d * beat[j] + .009 * sin(i * 3 + j * .9);
      double pd = d * (1. - beat[j]) + .19;
      const double shape[] = {.5, .284, .319, .399, .310, .266};
      const double upper[] = {.589, .39, .472, .524, .445, .40};
      if (g.left[j] && g.left[j] != g.right[j])
        piano(pulse, g.left[j], shape[j] * v * (1. + .065 * sin(tau * (i * 6 + j) / 19.)), pd);
      if (g.right[j])
        piano(pulse + .023, g.right[j],
              v * upper[j] * (g.right[j] >= 76 ? .82 : .94) * (1. + .060 * cos((i + j) * 2.1)),
              min(pd + .36, 1.81));
    }
    if (g.cello)
      bow(a - .435, d + .844, g.cello, .73 * v, -.265);
    if (g.viola)
      bow(a - .24, d + .67, g.viola, .44 * v, .31);
    if (g.violin)
      bow(a - .28, d + .53, g.violin, .41 * v, .13);
  }
}
void sing(const vector<array<double, 4>> &line) {
  for (auto e : line)
    piano(e[0], e[1], e[2], e[3]);
}
void score() {
  // First breath. A-E-F-E-D becomes the outline of each subsequent refrain.
  sing({{.82, 69, .405, 3.8},
        {1.97, 76, .307, 2.4},
        {2.54, 77, .44, 3.38},
        {4.11, 64, .286, 2.31},
        {4.135, 76, .29, 1.94},
        {4.82, 74, .38, 3.7},
        {5.96, 57, .203, 2.1},
        {6.43, 69, .285, 1.8}});
  bow(3.21, 4.14, 50, .321, -.26);
  bow(5.34, 2.19, 57, .267, .3);
  // The first gust. Piano and viola bring out the gently rolling compound metre.
  phrase(7, 22,
         {{{50, 0, 57, 65, 64, 0}, {74}, 50, 0, 0, .81},
          {{46, 0, 53, 62, 0, 65}, {0, 0, 69, 72, 0, 74}, 46, 57, 0, .82},
          {{45, 53, 0, 60, 65, 60}, {72, 0, 0, 69}, 45, 60, 0, .84},
          {{48, 55, 60, 64, 0, 55}, {67, 0, 0, 0, 0, 69}, 48, 55, 0, .82},
          {{50, 57, 62, 65, 64, 57}, {0, 0, 76, 77, 0, 76}, 50, 57, 0, .92},
          {{46, 53, 57, 62, 65, 60}, {74, 0, 0, 0, 69, 72}, 46, 58, 65, .93},
          {{43, 50, 58, 62, 65, 58}, {74, 0, 0, 77, 0, 74}, 43, 62, 65, .96},
          {{48, 55, 60, 64, 67, 60}, {72, 0, 0, 67, 0, 69}, 48, 60, 67, .9}},
         .99);
  // Space for typing and the dry sound of the pencil.
  phrase(22, 34,
         {{{41, 48, 57, 60, 65, 60}, {69, 0, 76, 77, 0, 0}, 41, 57, 65, .88},
          {{40, 0, 55, 0, 64, 0}, {76, 0, 0, 72}, 48, 55, 0, .72},
          {{38, 50, 57, 62, 0, 69}, {77, 0, 0, 0, 0, 77}, 50, 57, 0, .77},
          {{46, 53, 57, 62, 65, 69}, {74, 0, 72, 77, 0, 76}, 46, 62, 65, .94},
          {{43, 50, 0, 62, 0, 0}, {74, 0, 0, 70, 0, 69}, 43, 58, 65, .8},
          {{48, 0, 55, 64}, {67, 0, 0, 72}, 48, 55, 64, .75}},
         .97);
  // Distant sail. Violin takes the top of the original theme.
  sing({{34.08, 41, .408, 4.17},
        {34.54, 53, .258, 3.65},
        {34.99, 60, .213, 2.72},
        {35.9, 69, .271, 3.34},
        {36.95, 76, .221, 1.98},
        {37.39, 77, .319, 2.36},
        {38.42, 46, .325, 2.17},
        {38.87, 57, .246, 2.15},
        {39.22, 62, .231, 1.82},
        {39.92, 74, .254, 2.0},
        {40.35, 45, .282, 1.86},
        {40.94, 64, .241, 1.07},
        {41.57, 69, .312, 1.15}});
  bow(33.64, 5.17, 53, .423, -.26);
  bow(33.61, 3.49, 69, .405, .21);
  bow(36.42, 1.08, 76, .266, .21);
  bow(37.09, 1.78, 77, .29, .21);
  bow(38.08, 2.86, 46, .4, -.26);
  bow(38.31, 1.92, 74, .255, .21);
  bow(40.07, 2.48, 45, .447, -.26);
  bow(39.8, 2.83, 64, .324, .21);
  // Remote crossing. First two bars kept sparse for the console.
  phrase(42, 58,
         {{{50, 0, 57, 65, 0, 62}, {74, 0, 0, 0, 0, 72}, 50, 57, 0, .71},
          {{45, 0, 60, 65, 0, 53}, {69, 0, 0, 72, 0, 69}, 45, 60, 0, .76},
          {{46, 53, 58, 62, 60, 53}, {70, 0, 0, 0, 69, 67}, 46, 57, 65, .91},
          {{41, 48, 57, 60, 65, 60}, {69, 0, 0, 65, 0, 0}, 41, 57, 65, .9},
          {{43, 50, 58, 62, 65, 58}, {0, 0, 69, 70, 0, 69}, 43, 62, 65, .95},
          {{46, 53, 57, 62, 65, 69}, {74, 0, 0, 77, 0, 74}, 46, 58, 65, 1.0},
          {{48, 55, 60, 65, 67, 60}, {72, 0, 0, 0, 74, 0}, 48, 55, 65, .94},
          {{48, 55, 60, 64, 60, 55}, {76, 0, 0, 67, 0, 69}, 48, 55, 64, .82}},
         .97);
  // Mark, ease back to let the eraser through, release the pedal and lift.
  phrase(58, 68.7,
         {
             {{41, 0, 57, 60, 0, 60}, {0, 0, 76, 77, 0, 76}, 41, 57, 0, .74},
             {{40, 0, 55, 60, 0, 55}, {72, 0, 0, 0, 0, 76}, 40, 55, 0, .72},
             {{38, 50, 57, 62, 65, 69}, {77, 0, 0, 81, 0, 77}, 50, 57, 69, .95},
             {{36, 48, 53, 60, 65, 57}, {76, 0, 74, 72, 0, 0}, 48, 60, 69, .85},
             {{46, 53, 0, 62, 0, 69}, {74, 0, 0, 77, 0, 0}, 46, 62, 0, .78},
         },
         .93);
  // Return on a C suspension.
  phrase(73.4, 78,
         {{{48, 55, 60, 65, 67, 72}, {79, 0, 0, 77, 0, 74}, 48, 60, 65, .66},
          {{48, 55, 60, 64, 67, 72}, {76, 0, 0, 0, 0, 79}, 48, 60, 67, .94}},
         1.0);
  // At sea, bars 1–4 at full dynamics, then a soft suspension.
  phrase(78, 91,
         {{{41, 48, 57, 60, 65, 69}, {81, 0, 79, 77, 0, 76}, 41, 57, 72, 1.1},
          {{45, 53, 60, 65, 69, 72}, {77, 0, 0, 81, 0, 79}, 45, 60, 69, 1.04},
          {{46, 53, 57, 62, 65, 69}, {82, 0, 81, 77, 0, 74}, 46, 62, 65, 1.15},
          {{43, 50, 58, 62, 65, 69}, {79, 0, 77, 74, 0, 70}, 43, 58, 67, 1.04},
          {{48, 55, 60, 65, 67, 60}, {72, 0, 0, 77, 0, 0}, 48, 60, 67, .88},
          {{48, 55, 0, 64, 0, 60}, {76, 0, 0, 72}, 48, 55, 64, .75}},
         1.05);
  // Dusk. The piano's pulse slows to match the first five notes.
  sing({{91.02, 41, .413, 4.06},  {91.08, 69, .412, 3.82},  {91.41, 53, .26, 3.42},
        {91.77, 60, .262, 2.85},  {92.14, 65, .26, 2.55},   {92.61, 76, .25, 2.46},
        {93.18, 77, .338, 2.45},  {94.47, 76, .292, 1.76},  {95.22, 74, .307, 2.94},
        {95.68, 46, .31, 3.11},   {96.35, 53, .258, 2.39},  {96.91, 62, .255, 2.3},
        {97.62, 69, .288, 2.16},  {98.83, 72, .264, 2.41},  {99.36, 74, .301, 2.9},
        {100.11, 43, .37, 3.67},  {100.71, 58, .218, 3.33}, {101.58, 65, .246, 3.04},
        {102.47, 69, .317, 2.45}, {103.68, 67, .27, 2.65},  {104.01, 48, .28, 3.51},
        {104.75, 55, .224, 2.53}, {105.76, 64, .248, 2.2},  {106.31, 72, .226, 2.04},
        {108.14, 50, .309, 4.0},  {108.83, 57, .247, 3.45}, {109.64, 65, .235, 3.03},
        {110.67, 69, .289, 3.16}, {112.04, 76, .217, 2.84}, {112.72, 77, .239, 2.98},
        {114.03, 76, .193, 2.22}, {115.34, 74, .275, 4.2}});
  bow(90.56, 5.52, 53, .55, -.26);
  bow(90.58, 5.85, 57, .327, .26);
  bow(95.02, 5.71, 46, .439, -.26);
  bow(95.21, 5.24, 62, .32, .28);
  bow(99.49, 5., 43, .41, -.26);
  bow(99.62, 4.75, 58, .28, .26);
  bow(103.64, 5.03, 48, .34, -.24);
  bow(103.57, 5.53, 55, .24, .21);
  bow(107.78, 8.52, 50, .355, -.22);
  bow(108.94, 7.27, 57, .23, .26);
  // Let the final B-flat chord ring beneath the water, retaining F as a common tone.
  sing({{68.70, 41, .277, 5.9},
        {68.76, 65, .234, 4.93},
        {69.29, 60, .159, 4.6},
        {69.98, 69, .149, 4.4},
        {71.18, 67, .126, 3.8},
        {72.58, 60, .128, 3.6}});
  bow(67.90, 6.83, 53, .257, -.20);
  bow(68.38, 4.92, 60, .169, .24);
  bow(71.89, 3.50, 55, .181, .18);
}
int main() {
  score();
  const int dl[8] = {1637, 2027, 2441, 2903, 3191, 3469, 3803, 4253};
  double ring[8][4254] = {}, lp[8] = {};
  double peak = 0;
  for (int i = 0; i < N; i++) {
    double sum = 0, L = 0, R = 0;
    for (int j = 0; j < 8; j++) {
      double x = ring[j][i % dl[j]];
      lp[j] += .38 * (x - lp[j]);
      sum += lp[j];
      if (j & 1)
        L += x;
      else
        R += x;
    }
    for (int j = 0; j < 8; j++) {
      ring[j][i % dl[j]] = (j & 1 ? music[i].r : music[i].l) * (j < 4 ? .27 : -.27) +
                           (.903 - .021 * j) * (lp[j] - .25 * sum);
    }
    double f = smooth((120 - i / sr) / 1.49) * smooth(i / sr / .78);

    music[i].l = (music[i].l + L * .54) * f;
    music[i].r = (music[i].r + R * .54) * f;
    peak = max({peak, abs(music[i].l), abs(music[i].r)});
  }
  FILE *f = fopen("score.wav", "wb");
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
  w(sr);
  w(sr * 4);
  w(4, 2);
  w(16, 2);
  fprintf(f, "data");
  w(N * 4);
  for (auto s : music)
    for (double y : {s.l, s.r})
      w((int16_t)round(28700 * tanh(1.3 * y / peak) / tanh(1.3)), 2);
  bool failed = ferror(f);
  return fclose(f) != 0 || failed;
}
