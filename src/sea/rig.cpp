#include "horizon.h"
#include "point.inc"
#include "tower.inc"
void finish() {
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++)
      out[j][i] = dim(out[j][i], paper[j][i] + (rand() % 5 - 2));
  fwrite(out, 1, sizeof(out), stdout);
}
double g, flap;
void cloth(double u, double v, bool start = false) {
  double h = smooth((t - .76 - .48 * v) / 1.49),
         wave = sin(14 * v + 3 * u - t * 6.93) * (.8 - .48 * g);
  double x =
      -31 - 790 * u * v - 124 * sin(v * M_PI) * u * h - 117 * v * (1 - u) * h - 20 * v * wave * u;
  double y = 223 + 815 * v - 102 * u * v + 57 * h * sin(M_PI * u) * v + 9 * wave * v;
  if (start)
    m(x, y);
  else
    l(x, y);
}
void wind() {
  srand(349);
  g = smooth((t - .54) / 1.4);
  flap = sin(4 * t);
  auto sf = begin(out);

  double pan = smooth((t - 1.6) / 8.4), tilt = smooth((t - 3.1) / 6.7);
  gradient(1);
  circle(1223 - 154 * pan, 367 - 85 * pan, 82, 0xfff8de, .68);
  for (int j = 0; j < 3; j++) {
    m(0, 738);
    for (int i = 0; i < 1630; i++) {
      double d = sat((i + 200 * pan - 685.) / 1000.);
      double y = 682 + j * 12 -
                 (156 - 29 * j) * pow(d, .67) *
                     (1 + .39 * f((i + 200 * pan) * .004, j + .42) +
                      f((i + 200 * pan) * .028, j + .2) * .08 + .035 * n((i + 200 * pan) * .42, j));
      l(i, y);
    }
    l(1630, 730);
    fill(0x9cafbe, .14 + .075 * j);
  }
  for (int j = 0; j < 125; j++) {
    double p = j / 125.;
    rect(0, 613 + j, 1600, 1.5, 0xe9eaeb, .63 * smooth(p));
  }
  for (int j = 0; j < 986; j++) {
    double x = rng() * W, y = 730 + 182 * rng(), a = sin(t * 3.1 + x);
    lin(x + 7 * a, y, x + 7 * a + 4 + rng() * 55, y + ran(2), rng() * 1.82 + .37, P, .58);
  }
  srand(349);
  cairo_save(c);
  double lp = 1523 - 322 * pan;
  cairo_translate(c, lp, 589 + 2 * sin(1.38 * t));
  cairo_scale(c, .78, .78);
  cairo_translate(c, -241, -370);
  cairo_save(c);
  cairo_translate(c, 241, 435);
  cairo_scale(c, .48, .51);
  cairo_translate(c, -813, -357);
  house();
  cairo_restore(c);
  auto pos = [](double i) { return (i - 241) / .48 + 813; };
  auto high = [&](double i) { return 366 + .51 * (ridge(pos(i)) - 347) + 69; };
  auto low = [&](double i) { return 366 + .51 * (foot(pos(i)) - 347) + 69; };
  m(-124, 559);
  for (int i = -123; i <= 605; i++)
    l(i, min(high(i), low(i)));
  for (int i = 605; i >= -124; i--)
    l(i, low(i));
  fill(0x597282, 1);
  for (int j = 0; j < 288; j++) {
    double x = 2.2 * j - 68, base = low(x), summit = high(x);
    if (base < summit + 10)
      continue;
    m(x, summit);
    l(x + ran(16), summit + (base - summit) * (.12 + .86 * rng()));
    s(.42 + rng() * .52, P, .17);
  }
  for (int j = 0; j < 166; j++) {
    double x = 241 + ran(630);
    if (high(x) > low(x) - 10)
      continue;
    crag(x, high(x) + rng() * 17, 3 + 19 * pow(rng(), 2), 0x6a8292, 0xd7d8ce, .74);
  }
  for (int j = 0; j < 100; j++) {
    double X = 237 + ran(694), Y = low(X) + ran(10);
    crag(X, Y, rng() * 14, 0x6d8896, 0xc3cbcb, .8);
    lin(X - 14, Y + 3, X + 12 + rng() * 28, Y + ran(1.5), .96, 0x607a86, .48);
  }
  for (int j = 0; j < 26; j++)
    circle(241, 350, j * 1.13, 0xffdd97, (1 - j / 26.) * .17 * pow(.5 + .5 * cos(t * 2.35), 5));
  cairo_restore(c);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = n(i * .003 + t * .16, j * .016);
      out[j][i] = col(out[j][i], 0xe9e9e7, (.24 + .15 * q) * sat(1 - abs(j - 687) / 185.));
    }
  srand(352);
  for (int j = 0; j < 10; j++) {
    double x = 1510 + ran(560) - t * 75, y = 355 + ran(289), a = sin(t * 3 + j * .9),
           r = 9 + rng() * 13;
    m(x - r, y - r * a * .42);
    b(x - r * .5, y - r * .4, x - 2, y - a, x, y);
    b(x + 3, y - a, x + r * .5, y - r * .4, x + r, y - r * a * .45);
    s(1.05, D, .69);
  }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++)
      out[j][i] =
          dim(out[j][i], int(15 * n((i + t * 41) * .003, j * .015) + 6 * n(i * .006, j * .033)));
  cairo_translate(c, 841 + 21 * sin(1.73 * t) - 537 * pan, -19 + 9 * cos(1.89 * t) - 67 * tilt);
  cairo_rotate(c, .075 + .049 * sin(t * 1.61) + .035 * pan);
  lin(-5, 145, -990, 955, 2, D, .8);
  lin(0, 168, 541, 987, 1.85, D, .77);
  lin(0, 170, 579, 993, 1.6);
  lin(-2, 172, -541, 1100, 2);
  lin(-14, 215, 282, 1100, 2.4);
  m(-10, 110);
  l(10, 110);
  l(19, 1110);
  l(-19, 1110);
  paint(0xaa9374, 2.1, D, .77);
  for (int j = 0; j < 56; j++) {
    double x = ran(17);
    lin(x, 112, x * 1.8, 1050, rng() * 1.7, x > 1 ? P : D, .28);
  }
  circle(0, 106, 13, D, .97);
  circle(2, 104, 8, 0xbd9867, .99);
  for (int j = 0; j < 7; j++)
    rect(-13, 174 + j * 4, 26, 2, D);
  for (int j = 0; j < 7; j++)
    rect(-18, 505 + j * 4, 37, 2, D);
  for (int i = 0; i < 92; i++)
    cloth(0, i / 91., !i);
  for (int i = 0; i < 92; i++)
    cloth(i / 91., 1);
  for (int i = 91; i >= 0; i--)
    cloth(1, i / 91.);
  cairo_close_path(c);
  src(0xf4eee0, 1);
  cairo_fill_preserve(c);
  src(D, .76);
  cairo_set_line_width(c, 1.92);
  cairo_stroke_preserve(c);
  cairo_save(c);
  cairo_clip(c);
  for (int i = 0; i < 362; i++) {
    double u = i / 361., q = sin(10 * M_PI * u), z = .5 + .5 * sin(u * 25 + 6 * g + flap);
    for (int j = 0; j <= 81; j++)
      cloth(u, j / 81., !j);
    s(3 + 2 * rng(), q > 0 ? 0xccaf83 : 0x6a8292, .019 + .09 * z * z + .14 * pow(u, 7));
  }
  // Individual indigo pen strokes follow the billowing seams.
  srand(475);
  for (int j = 0; j < 840; j++) {
    double u = rng(), a = .028 + rng() * .925, b = min(.998, a + .014 + rng() * .17);
    for (int z = 0; z <= 9; z++)
      cloth(u + ran(.00077), mix(a, b, z / 9.), z == 0);
    s(.36 + rng() * .52, j % 3 ? 0x536e7b : 0xaf815a, .09 + .22 * pow(u, 3));
  }
  for (int i = 0; i < 34; i++) {
    double v = .25 + .021 * i;
    for (int z = 0; z < 80; z++)
      cloth(z / 79., v + .004 * sin(z * .049 + 5 * v), z == 0);
    s(.64, 0x354752, .11);
  }
  for (int i = 0; i <= 9; i++) {
    double u = (i + .23) / 9.45;
    for (int j = 0; j <= 81; j++)
      cloth(u, j / 81., !j);
    s(1.07, D, .48);
    for (int j = 0; j <= 81; j++)
      cloth(u + .011, j / 81., !j);
    s(.88, D, .47);
    for (int j = 0; j < 130; j++) {
      cloth(u + .004, j / 130., true);
      cloth(u + .004, (j + .44) / 130.);
      s(.91, D, .63);
    }
  }
  cairo_restore(c);
  for (int j = 1; j < 10; j++) {
    double v = j * .094;
    cloth(0, v, true);
    l(11, 223 + 815 * v);
    s(2.4, D);
  }
  // long silk pennant
  auto flag = [](double u, double h, bool start) {
    double k = smooth((t - .36 - u * .38) / 1.23), w = sin(10 * u - t * (4 + 1.6 * g));
    double x = -11 - u * (139 + 370 * k) + u * 19 * w,
           y = 126 + 63 * h * (1 - u) + u * ((1 - k) * 241 + 28 * w + 11 * sin(21 * u - 10 * t));
    if (start)
      m(x, y);
    else
      l(x, y);
  };
  for (int j = 0; j <= 100; j++)
    flag(j / 100., 0, !j);
  for (int j = 100; j >= 0; j--)
    flag(j / 100., 1, false);
  cairo_close_path(c);
  paint(0xa55d49, 1.5, D, .78);
  for (int j = 0; j < 100; j++) {
    double v = j / 100.;
    flag(v, 0, true);
    flag(v, 1, false);
    s(3.1, D, .10 + .09 * sin(v * 10 - t * (4 + 1.6 * g)));
  }
  end(sf);
  finish();
}

int main(int argc, char **argv) {
  setup();
  if (argc > 1) {
    t = atof(argv[1]);
    wind();
  } else
    for (int i = 0; i < 240; i++) {
      t = i / 24.;
      wind();
    }
}
