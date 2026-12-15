#include "drawing.h"
int land[H][W], chart[H][W], img[H][W], dest[H][W];
double reveal[H][W];
constexpr int ink = 0x284c60;
void text(double x, double y, const char *name, double size, double alpha = 1, double skew = 0) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, -.025);
  cairo_matrix_t tr;
  cairo_matrix_init(&tr, 1, 0, skew, .91, 0, 0);
  cairo_transform(c, &tr);
  cairo_select_font_face(c, "Baskerville", CAIRO_FONT_SLANT_ITALIC, CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size(c, size);
  auto fo = cairo_font_options_create();
  cairo_font_options_set_hint_metrics(fo, CAIRO_HINT_METRICS_OFF);
  cairo_font_options_set_hint_style(fo, CAIRO_HINT_STYLE_NONE);
  cairo_set_font_options(c, fo);
  cairo_font_options_destroy(fo);
  cairo_text_extents_t ext;
  cairo_text_extents(c, name, &ext);
  m(-ext.width * .5 - ext.x_bearing, 0);
  src(0x173e55, alpha * .76);
  cairo_show_text(c, name);
  cairo_restore(c);
}
#include "point.inc"
double top(double x) {
  return ridge(x);
}
double toe(double x) {
  return foot(x);
}
void shore() {
  m(68, 602);
  for (int i = 69; i <= 1499; i++)
    l(i, min(top(i), toe(i)));
  for (int i = 1499; i >= 68; i--)
    l(i, toe(i));
  cairo_close_path(c);
}
void cliff(double x, double y, double r, double alpha) {
  cairo_save(c);
  cairo_translate(c, x, y);
  double h = (.24 + .4 * rng()) * r;
  vector<double> z;
  m(-r, 0);
  for (int i = 0; i < 2 * r; i++) {
    double q = i / r - 1;
    double a =
        h * pow(max(0., 1 - q * q), .43) * (1 + .23 * f(i * .053, r) + .066 * n(i * .57, r * .2));
    z.push_back(-a);
    l(i - r, -a);
  }
  for (int i = 2 * r; i >= 0; i -= 2)
    l(i - r, ran(r * .094) + 2 * n(i * .24, x));
  cairo_close_path(c);
  src(0xe4e5e0, alpha);
  cairo_fill_preserve(c);
  src(ink, .8 * alpha);
  cairo_set_line_width(c, .88);
  cairo_stroke_preserve(c);
  cairo_clip(c);
  for (double i = 0; i < 2 * r; i += rng() * 2.2 + .67) {
    double v = z[int(i)] * rng() * .23, X = i - r, Y = z[int(i)] - v, xt = X + .28 * Y + ran(2);
    m(X, Y);
    b(X - .4 * v, .9 * Y, xt - Y * .1, Y * .6, xt, Y * .14);
    l(xt - rng() * 3, 1);
    s(rng() * .87 + .28, ink, (.29 + .48 * rng()) * alpha);
    if (i > r) {
      m(X, Y * .9);
      l(X - Y * .52, 0);
      s(.63, ink, .5 * alpha);
    }
  }
  cairo_restore(c);
}
#include "tower.inc"
void parcel(double x, double y, double w, double h, int depth, const char *caption = "",
            int color = -1) {
  if (depth > 0) {
    double r = .28 + .38 * rng();
    if (w > h * 1.7) {
      parcel(x, y, w * r, h, depth - 1);
      parcel(x + r * w, y, w - w * r, h, depth - 1);
    } else {
      parcel(x, y, w, h * r, depth - 1);
      parcel(x, y + r * h, w, h - h * r, depth - 1);
    }
  } else {
    int pal[] = {0xa6c2ce, 0xc0b9cb, 0xdedbc9, 0xc3cbc0, 0xc8d4d7, 0xd5b98f};
    rect(x, y, w, h, pal[color < 0 ? rand() % 6 : color], .42 + .37 * rng());
    if (*caption)
      text(x + (color == 1 ? .448 : .5) * w,
           y + h * (color == 1   ? .78
                    : color == 3 ? .287
                                 : .58),
           caption,
           color == 0   ? 49
           : color == 1 ? 31
                        : 35,
           .96, -.13);
    else if (rng() < .1) {
      cairo_save(c);
      cairo_rectangle(c, x, y, w, h);
      cairo_clip(c);
      for (double u = x - h; u < x + w; u += 4.5)
        lin(u, y, u + h * .71, y + h, .65, ink, .41);
      cairo_restore(c);
    }
  }
  cairo_rectangle(c, x, y, w, h);
  s(.61 + .12 * depth, ink, .64);
}
void init() {
  setup();
  srand(164);
  auto sf = begin(land);
  auto g = cairo_pattern_create_linear(0, 0, 0, H);
  auto step = [&](double z, int a) {
    cairo_pattern_add_color_stop_rgb(g, z, (a >> 16 & 255) / 255., (a >> 8 & 255) / 255.,
                                     (a & 255) / 255.);
  };
  step(0, 0xc4d1da);
  step(.53, 0xe9ebea);
  step(.65, 0xc2cfd7);
  step(.81, 0xd7e0e1);
  step(1, 0xe4e5e0);
  cairo_set_source(c, g);
  cairo_paint(c);
  cairo_pattern_destroy(g);
  for (int j = 0; j < 4; j++) {
    m(-20, 514);
    for (int i = -10; i < 1630; i++) {
      double d = abs(i - 880) * .00072;
      l(i, 488 - (212 - 32 * j) * d -
               (112 - 25 * j) * (.5 + f(i * .004, j + .42) * .62 + f(i * .022, j + .2) * .08));
    }
    l(1630, 515);
    fill(0x8ba3b5, .13 + .06 * j);
  }
  for (int j = 0; j < 160; j++) {
    double p = j / 160.;
    rect(0, 366 + j, 1600, 1.5, 0xe9eaeb, .8 * smooth(p));
  }
  rect(0, 510, 1600, 12, 0xd3dbdf, .39);
  for (int j = 0; j < 1440; j++) {
    double x = rng() * W, y = 530 + rng() * 350;
    lin(x, y, x + 37 * rng(), y + ran(2), rng() * 1.23, P, .42);
  }
  cairo_save(c);
  cairo_translate(c, 0, -10);
  house();
  cairo_restore(c);
  shore();
  paint(0xd3dbda, .86, ink, 1);
  for (int i = 90; i < 1520; i += 2) {
    double h = top(i);
    if (h > toe(i) - 5)
      continue;
    m(i, h);
    l(i + ran(8), h + rng() * 23);
    s(rng() + .48, ink, .3 + rng() * .3);
  }
  for (int j = 0; j < 123; j++) {
    double x = ran(1300) + 800;
    if (top(x) > toe(x) - 9)
      continue;
    cliff(x, top(x) + rng() * 23, 2 + 24 * pow(rng(), 2.3), .88);
  }
  for (int j = 0; j < 70; j++) {
    double x = ran(390) + 812;
    cliff(x, top(x) + 14 + rng() * 32, 3 + 18 * pow(rng(), 2.1), .65);
  }
  end(sf);
  memcpy(chart, land, sizeof(land));
  sf = begin(chart);
  cairo_save(c);
  shore();
  cairo_clip(c);
  cairo_translate(c, 800, 510);
  cairo_rotate(c, -.054);
  parcel(-827, -202, 1654, 113, 8);
  parcel(-828, -89, 563, 245, 7);
  parcel(-265, -89, 323, 121, 0, "/var", 0);
  parcel(-265, 32, 156, 138, 3);
  parcel(-109, 32, 167, 138, 0, "/srv", 3);
  parcel(58, -89, 177, 69, 0, "", 2);
  parcel(235, -89, 269, 69, 4);
  parcel(58, -20, 329, 103, 0, "", 1);
  text(164, 39, "/home", 35, .97, -.12);
  text(104, -35, "/usr", 29, .96, -.13);
  parcel(58, 83, 329, 101, 5);
  parcel(387, -20, 465, 202, 7);
  parcel(504, -89, 326, 69, 5);
  cairo_restore(c);
  for (double x = -13; x <= W; x += 1.67) {
    double y = toe(x);
    if (x < 97 || x > 1513)
      continue;
    lin(x, y + 3, x + ran(3), y + 7 + 5 * rng(), .7, ink, .48);
  }
  end(sf);
  sf = begin(land);
  for (int k = 0; k < 133; k++) {
    double x = 100 + 1420 * rng();
    cliff(x, toe(x) + ran(15), 2 + pow(rng(), 2) * 37, .88);
  }
  for (int k = 0; k < 40; k++) {
    double x = 220 + 1160 * rng();
    cliff(x, toe(x) + 17 + rng() * 51, rng() * 14, .92);
  }
  for (int i = 0; i < 78; i++) {
    double x = 201 + 1186 * rng(), y = toe(x) + 14 + ran(24);
    lin(x, y, x + 12 + 32 * rng(), y + ran(1.7), .7, ink, .5);
  }
  end(sf);
  double hi[W], lo[W];
  for (int i = 0; i < W; i++) {
    hi[i] = top(i);
    lo[i] = toe(i);
  }
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = f(i * .003, j * .009), z = f(i * .023, j * .022), u = f(i * .003, j * .058);
      int g = int(7 * q + 4 * z + 4 * u);
      if (j > 493 && j < 547 && (i < 309 || i > 1350)) {
        double d = 1 - abs(j - 520) / 27.;
        d *= sat((abs(i - 800) - 550) / 128.);
        land[j][i] = col(land[j][i], 0xd4dde2, d);
        chart[j][i] = col(chart[j][i], 0xd4dde2, d);
      }
      if (j >= 710 || j <= 310 || j > lo[i] - 9 || j < hi[i] + 29 || i < 107 || i > 1519)
        chart[j][i] = land[j][i];
      else
        chart[j][i] = col(land[j][i], chart[j][i],
                          smooth((j - hi[i] - 29) / 19.) * smooth((lo[i] - j - 9) / 15.));
      land[j][i] = dim(land[j][i], g);
      chart[j][i] = dim(chart[j][i], g);
      reveal[j][i] = .00136 * i + .028 * u + .04 * z + .0002 * j;
    }
  sf = begin(chart);
  for (double r : {365., 1310.}) {
    cairo_save(c);
    cairo_translate(c, r, r > 1000 ? 781 : 725);
    cairo_scale(c, 1, .56);
    for (int a = 0; a < 32; a++) {
      double q = a * M_PI / 16 + .175;
      lin(0, 0, 1800 * cos(q), 1800 * sin(q), a % 4 ? .53 : 1.04, ink, .25);
      if (a % 4 == 0)
        for (int j = 0; j < 52; j++) {
          double rr = j * 23, d = j % 5 ? 4 : 9;
          lin(rr * cos(q) - sin(q) * d, rr * sin(q) + cos(q) * d, rr * cos(q) + sin(q) * d,
              rr * sin(q) - cos(q) * d, 1.02, ink, .53);
        }
    }
    cairo_restore(c);
  }
  for (int j = 0; j < 7; j++)
    for (int k = 0; k < 15; k++) {
      double x = k * 117 + ran(69), y = 654 + j * 62 + ran(52);
      if (y <= toe(x) + 30)
        continue;
      char cap[12];
      snprintf(cap, 12, "%d", int(rng() * 6 + j * 3 + 4));
      text(x, y, cap, 17 + rng() * 7, .78, -.31);
    }
  end(sf);
}
int sums[H + 1][W + 1][3];
void frame2() {
  srand(387);
  double zoom = .76 + .34 * smooth(t / 5.46),
         cx = 800 - 199 * (1 - smooth(t / 1.94)) + 14 * sin(t * 2.7), cy = 435 + 17 * sin(t * 2.41),
         radius = 268 + 94 * smooth(t / 1.74) + 690 * smooth((t - 2.67) / 3.08);
  double focus = 12.8 * (1 - smooth(t / 1.19)) + 3.3 * exp(-pow((t - 1.42) / .24, 2));
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = smooth((t - 1.56 - reveal[j][i] * 1.17) / .84);
      int v = col(land[j][i], chart[j][i], q * (j < 357 ? .23 : j < 403 ? .37 : .97));
      if (j >= 509) {
        double y = toe(i), d = j - y;
        if (d > 10) {
          double z = n(i * .021 + t * .33, j * .47 - t * .83),
                 w = n(i * .009 + t * .2, j * .10 - t * .36);
          int p = land[clamp(int(2 * y - j + z * 28), 0, H - 1)]
                      [clamp(int(i + (z + w) * 57), 0, W - 1)];
          v = col(v, p, .21 * smooth((d - 10) / 45) * sat(1 - d / 316));
          v = dim(v, int((z + w) * 7));
          v = col(v, 0xfffcf4, sat((w + z - .27) * 1.3) * .33);
        }
      }
      if (j < 493) {
        double v1 = n(i * .003 - t * .18, j * .019);
        v = col(v, 0xe9ebea, (.19 + v1 * .16) * sat(1 - abs(j - 392) / 134.) * (1 - .64 * q));
      }
      out[j][i] = v;
    }
  auto sf = begin(out);
  double bright = pow(.5 + .5 * cos(t * 3.1), 5);
  for (int j = 0; j < 21; j++)
    circle(813, 203, 4 + j * 1.52, 0xffcd6e, .14 * (1 - j / 21.) * bright);
  for (int j = 0; j < 6; j++) {
    double a = sin(4.2 * t + j * 1.64), x = 1290 + ran(244) - t * (60 + j * 3),
           y = 254 + ran(142) + 9 * cos(j + t), r = 7 + rng() * 8;
    m(x - r, y - r * a * .51);
    b(x - r * .5, y - r * .36, x - 2, y - a, x, y);
    b(x + 3, y - a, x + r * .55, y - r * .38, x + r, y - r * a * .48);
    s(1.37, ink, .88);
  }
  end(sf);
  for (int j = 1; j <= H; j++)
    for (int i = 1; i <= W; i++)
      for (int p = 0; p < 3; p++)
        sums[j][i][p] = sums[j - 1][i][p] + sums[j][i - 1][p] - sums[j - 1][i - 1][p] +
                        (out[j - 1][i - 1] >> (8 * p) & 255);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = hypot(i - 800, j - 450) / radius;
      int v = 0x20323d;
      if (true) {
        double r = focus + 6 * pow(min(1., q), 9);
        int b = r, u = max(i - b, 0), z = min(i + b + 1, W), d = max(j - b, 0),
            e = min(j + b + 1, H);
        int U = max(u - 1, 0), Z = min(z + 1, W), dd = max(d - 1, 0), E = min(e + 1, H);
        v = 0;
        for (int p = 0; p < 3; p++) {
          auto box = [&](int a, int h, int k, int w) {
            return (sums[w][h][p] + sums[k][a][p] - sums[w][a][p] - sums[k][h][p]) /
                   double((h - a) * (w - k));
          };
          v |= (int(mix(box(u, z, d, e), box(U, Z, dd, E), r - b) + .5)) << (p * 8);
        }
      }
      img[j][i] = v;
    }
  double k = smooth((t - 3.1) / 2.34);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = hypot(i - 800, j - 450) / radius;
      int v = 0x203340;
      if (q < 1) {
        double l = (1 - .047 * q * q * (1 - k)) / zoom;
        double x = cx + (i - 800) * l, y = cy + (j - 450) * l;
        if (x < 0)
          x = -x;
        if (y < 0)
          y = -y;
        if (x > W - 1.01)
          x = 2 * (W - 1.01) - x;
        if (y > H - 1.01)
          y = 2 * (H - 1.01) - y;
        int a = x, b = y;
        v = col(col(img[b][a], img[b][a + 1], x - a), col(img[b + 1][a], img[b + 1][a + 1], x - a),
                y - b);
        v = col(v, 0x243b4c, .26 * pow(q, 5) * (1 - k));
      } else
        v = dim(v, int(-13 * (q - 1) + f(i * .011, j * .011) * 3));
      dest[j][i] = v;
    }
  sf = begin(dest);
  cairo_translate(c, 800, 450);
  for (int r : {-6, -3, 1, 6, 9, 21, 24}) {
    cairo_arc(c, 0, 0, radius + r, 0, 6.284);
    s(r == 1 ? 3.9 : r == 6 ? 1.95 : .81, 0xd3b278, r == 1 ? .8 : .52);
  }
  for (int i = 0; i < 360; i++) {
    double f = i * M_PI / 180.;
    double e = radius - 7, d = e - (i % 10 == 0 ? 17 : i % 5 == 0 ? 11 : 5);
    lin(cos(f) * d, sin(f) * d, cos(f) * e, sin(f) * e, .91, P, .97);
  }
  for (int i : {-1, 1}) {
    double a = .71 * (1 - smooth((t - 1.5) / 1.9));
    lin(97 * i, 0, radius * i, 0, .81, ink, a);
    lin(0, 93 * i, 0, radius * i, .81, ink, a);
    for (int z = 5; z <= 19; z++) {
      double d = z % 5 ? 4 : 9;
      lin(20 * z * i, -d, 20 * z * i, d, .91, ink, a);
      lin(-d, 20 * z * i, d, 20 * z * i, .91, ink, a);
    }
  }
  end(sf);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++)
      dest[j][i] = dim(dest[j][i], int(.98 * paper[j][i] + ran(3)));
  fwrite(dest, 1, sizeof(dest), stdout);
}
int main(int argc, char **argv) {
  init();
  if (argc > 1) {
    t = atof(argv[1]);
    frame2();
  } else
    for (int i = 0; i < 240; i++) {
      t = i / 40.;
      frame2();
    }
}
