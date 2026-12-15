#include "drawing.h"
#include <array>
constexpr int Ink = 0x28455d, Red = 0xad482b, White = 0xf5f2ea;
constexpr double Scale = 1600. / 1672;
struct V {
  double x, y;
};
using Path = vector<V>;
V choose(const Path &p, double q) {
  double u = clamp(q, 0., .999999) * (p.size() - 1);
  int i = int(u);
  return {mix(p[i].x, p[i + 1].x, u - i), mix(p[i].y, p[i + 1].y, u - i)};
}
Path top = {{-10, 286},  {120, 294},  {222, 284},  {334, 309},  {443, 306},  {502, 326},
            {541, 326},  {594, 349},  {664, 352},  {735, 338},  {788, 349},  {883, 345},
            {927, 369},  {982, 393},  {1026, 392}, {1088, 406}, {1154, 402}, {1187, 388},
            {1222, 372}, {1267, 359}, {1310, 358}, {1346, 338}, {1372, 325}, {1449, 318},
            {1540, 322}, {1695, 301}};
Path bot = {{1695, 570}, {1550, 531}, {1500, 523}, {1421, 506}, {1387, 512}, {1306, 502},
            {1261, 484}, {1250, 466}, {1276, 455}, {1285, 445}, {1348, 421}, {1430, 397},
            {1470, 393}, {1512, 371}, {1575, 367}, {1695, 347}};
V edge(const Path &p, double q) {
  double u = clamp(q, 0., .999999) * (p.size() - 1);
  int i = int(u);
  double w = u - i;
  auto a = p[max(0, i - 1)], b = p[i], d = p[i + 1], e = p[min(int(p.size() - 1), i + 2)];
  auto herm = [&](double A, double B, double D, double E) {
    return B + .5 * w * ((D - A) + w * ((2 * A - 5 * B + 4 * D - E) + w * (3 * (B - D) + E - A)));
  };
  double X = herm(a.x, b.x, d.x, e.x), Y = herm(a.y, b.y, d.y, e.y);
  double k = 2 + 9 * pow(sin(q * 3.14), 2);
  return {X + k * f(X * .06, Y * .044), Y + k * f(Y * .078, X * .053)};
}
void coast(const Path &p, double dir) {
  for (int i = 0; i < 1000; i++) {
    auto a = edge(p, dir > 0 ? i * .001 : 1 - i * .001);
    l(a.x, a.y);
  }
}
void land() {
  coast(top, 1);
  coast(bot, -1);
  l(1690, 942);
  l(-20, 942);
  cairo_close_path(c);
}
void reef(double x, double y, double r) {
  double f = r * .8 + 2;
  for (int k = 0; k < 8; k++) {
    double a = x + ran(4 * r), z = y + ran(r * .48), w = rng() * 9;
    lin(a, z, a + w, z + ran(1), rng() + .13, Ink, .45);
  }
  if (r < 3) {
    circle(x, y, 1, Ink, .52);
    return;
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  double h = r * (.26 + .26 * rng());
  m(-r - 3, 0);
  vector<double> profile;
  for (int j = 0; j <= 2 * r; j++) {
    double q = j / r - 1, hh = -h * pow(max(0., 1 - q * q), .63) *
                               (1 + .25 * n(j * .24, r) + .23 * n(j * .12, r + 3));
    profile.push_back(hh);
    l(j - r, hh);
  }
  for (int j = 2 * r; j >= 0; j -= 2)
    l(j - r, ran(2) + r * .064);
  cairo_close_path(c);
  paint(0xdfded9, .63 + rng() * .6, Ink, .84);
  for (double j = 1; j < profile.size() - 1; j += 1 + rng() * 1.7) {
    double z = profile[int(j)] * .9;
    m(j - r, z + ran(2));
    l(j - r - .2 * z, ran(2));
    s(.66 + rng() * .4, Ink, .33 + .42 * rng());
  }
  cairo_restore(c);
}
void engraving(const char *txt, double x, double y, double w, double h) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, -.028);
  cairo_select_font_face(c, "Baskerville", CAIRO_FONT_SLANT_ITALIC, CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size(c, 140);
  auto fo = cairo_font_options_create();
  cairo_font_options_set_hint_metrics(fo, CAIRO_HINT_METRICS_OFF);
  cairo_font_options_set_hint_style(fo, CAIRO_HINT_STYLE_NONE);
  cairo_set_font_options(c, fo);
  cairo_font_options_destroy(fo);
  cairo_text_extents_t ext;
  cairo_text_extents(c, txt, &ext);
  cairo_matrix_t mat;
  cairo_matrix_init(&mat, w / ext.width, 0, -.66 * h / ext.height, h / ext.height, 0, 0);
  cairo_transform(c, &mat);
  m(-ext.x_bearing, 0);
  cairo_text_path(c, txt);
  cairo_identity_matrix(c);
  src(0x1b394f, .99);
  cairo_fill_preserve(c);
  cairo_clip_preserve(c);
  src(0xe4e9e9, .85);
  cairo_set_line_width(c, h > 60 ? 13 : 7);
  cairo_stroke_preserve(c);
  src(0x1b394f, .98);
  cairo_set_line_width(c, h > 60 ? 2.16 : 1.75);
  cairo_stroke(c);
  for (double i = 0; i < 840; i += 1.55)
    lin(i, 388, i - 148, 657, .61, Ink, .91);
  cairo_restore(c);
}
int tile[H][W], blurred[H][W];
double sx[H][W], sy[H][W];
void block(double a, double b, double e, double g, int dep) {
  auto point = [](double x, double y) {
    return V{x + (x - 333) * .00096 * (y - 627), y - .053 * x};
  };
  if (dep > 0) {
    if (rng() < .53) {
      double q = mix(a, e, .35 + .27 * rng());
      block(a, b, q, g, dep - 1);
      block(q, b, e, g, dep - 1);
    } else {
      double q = mix(b, g, .3 + .45 * rng());
      block(a, b, e, q, dep - 1);
      block(a, q, e, g, dep - 1);
    }
    return;
  }
  int palette[] = {0x8eabc2, 0xbbacc1, 0xc5c2a2, 0xf5ede4, 0xc1ccce};
  for (V k : {point(a + 3, b + 3), point(e - 3, b + 3), point(e - 3, g - 3), point(a + 3, g - 3)})
    l(k.x, k.y);
  cairo_close_path(c);
  src(palette[rand() % 5], .49);
  cairo_fill_preserve(c);
  s(1.48, Ink, .66);
}
void setup2() {
  setup();
  srand(672);
  auto sf = begin(tile);
  cairo_scale(c, Scale, Scale);
  rect(0, 0, 1672, 945, 0xdedee3);
  for (int j = 0; j < 2; j++) {
    m(0, 246);
    for (int i = 0; i <= 1200; i++) {
      double a = i / (j == 0 ? 1070. : 871.);
      double h = 235 - (133 - j * 22) * pow(sat(1 - a), .86) *
                           (1 + .21 * f(i * .004, j + .2) + .18 * sin(.013 * i));
      l(i, h);
    }
    l(1200, 279);
    l(0, 279);
    fill(j == 0 ? 0xc1c5d0 : 0xb4bdc9, .65);
  }
  auto gr = cairo_pattern_create_linear(0, 222, 0, 553);
  cairo_pattern_add_color_stop_rgba(gr, 0, .91, .9, .91, 0);
  cairo_pattern_add_color_stop_rgba(gr, .13, .89, .88, .89, .85);
  cairo_pattern_add_color_stop_rgb(gr, .45, .765, .793, .843);
  cairo_pattern_add_color_stop_rgb(gr, 1, .843, .836, .834);
  cairo_set_source(c, gr);
  cairo_rectangle(c, 0, 201, 1700, 800);
  cairo_fill(c);
  cairo_pattern_destroy(gr);
  land();
  src(0xe5e2e0, 1);
  cairo_fill_preserve(c);
  src(Ink, .39);
  cairo_set_line_width(c, 1.22);
  cairo_stroke_preserve(c);
  cairo_save(c);
  cairo_clip(c);
  block(-884, 677, 294, 790, 3);
  block(-887, 790, 867, 1140, 4);
  block(867, 790, 1770, 1130, 4);
  block(964, 677, 1201, 790, 3);
  block(1201, 677, 1884, 790, 2);
  for (int q = 0; q < 7; q++) {
    double y = 409 + q * 42;
    m(-25, y);
    l(97 - q * 18, y);
    l(79 - q * 18, y + 39);
    l(-25, y + 40);
    paint(q % 2 ? 0xd4d8da : 0xc9c6d6, 1, Ink, .77);
  }
  for (int i = 0; i < 120; i++) {
    double x = 20 + 17 * i, y = 728 - x * .047;
    lin(x, y, x - 1, y - (i % 5 == 0 ? 14 : 7), 1, Ink, .76);
  }
  lin(-20, 729, 1672, 649, 1.1, Ink, .73);
  lin(760, 644, 849, 788, .96, Ink, .47);
  lin(109, 409, 182, 285, 1.66, Ink, .72);
  lin(103, 409, 171, 285, 1.17, Ink, .72);
  lin(-19, 349, 1090, 362, .98, Ink, .49);
  m(106, 412);
  l(1679, 396);
  l(1682, 599);
  l(-15, 676);
  cairo_close_path(c);
  auto wash = cairo_pattern_create_linear(120, 450, 1435, 580);
  cairo_pattern_add_color_stop_rgb(wash, 0, .78, .825, .858);
  cairo_pattern_add_color_stop_rgb(wash, .53, .852, .86, .873);
  cairo_pattern_add_color_stop_rgb(wash, 1, .92, .886, .862);
  cairo_set_source(c, wash);
  cairo_fill_preserve(c);
  s(1.54, Ink, .83);
  cairo_pattern_destroy(wash);
  for (int j = 0; j < 2600; j++) {
    double x = 1720 * rng(), y = 290 + 580 * rng();
    if (rng() > .48 && x < 750 && y > 430 && y < 632)
      continue;
    circle(x, y, pow(rng(), 4) * 1.44 + .3, Ink, rng() * .64);
  }
  for (int j = 0; j < 240; j++) {
    double h = ran(155);
    circle(180 + h * 1.1 + ran(68), 661 - h * .23 + ran(48), rng() * 1.8, Ink, rng() * .78);
  }
  cairo_restore(c);
  engraving("registry", 147, 522, 585, 89);
  engraving("6.2 GB", 150, 614, 395, 46);
  cairo_push_group(c);
  for (const Path *p : {&top, &bot})
    for (int j = 0; j < 215; j++) {
      double u = rng();
      auto a = edge(*p, u);
      double r = 2 + pow(rng(), 5) * (p == &top ? 31 : 22);
      reef(a.x + ran(6), a.y + ran(9), r * (p == &top && a.x < 900 ? .56 : .91));
    }
  for (int j = 0; j < 35; j++) {
    double x = ran(475) + 151, y = 289 + ran(28);
    reef(x, y, 3 + 14 * rng());
  }
  for (int i = 0; i < 34; i++) {
    double x = 1330 + rng() * 204;
    reef(x, 480 - .19 * (x - 1330) + ran(9), 1 + pow(rng(), 3) * 13);
  }
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .74);
  end(sf);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double q = f(i * .0037, j * .009), z = f(i * .026, j * .029), u = f(i * .0034, j * .055),
             r = smooth((j - 228) / 180.);
      sx[j][i] = n(.38 * i, .34 * j) * .53 + n(i * .11, j * .16) * .42;
      sy[j][i] = n(.46 * i, .48 * j) * .58 + n(i * .13, j * .068) * .49;
      int v = tile[j][i];
      if (j < 246)
        v = col(v, 0xe3e2e7, smooth((j - 135) / 100.) * .81);
      tile[j][i] = dim(v, int(8 * q + 5 * z + 4 * u + paper[j][i] * (.56 + r * .87) +
                              r * 11 * (n(i * .12, j * .3) - n(i * .12 + .39, j * .3 + .64))));
    }
}
void hatch(V a, V z, double p, double alpha) {
  if (p <= 0)
    return;
  int n = 58;
  double dx = ran(8), dy = ran(5);
  for (int j = 0; j <= int(n * sat(p)); j++) {
    double u = j / double(n), e = u * (1 - u) * 4;
    double x = mix(a.x, z.x, u) + dx * e + ran(1.6), y = mix(a.y, z.y, u) + dy * e + ran(1.2);
    if (j == 0)
      m(x, y);
    else
      l(x, y);
  }
  s(1.1 + 1.6 * rng(), Red, alpha * .3);
  for (int j = 0; j <= int(n * sat(p)); j++) {
    double u = j / double(n), e = u * (1 - u) * 4;
    double x = mix(a.x, z.x, u) + dx * e + ran(.95), y = mix(a.y, z.y, u) + dy * e + ran(.94);
    if (j == 0)
      m(x, y);
    else
      l(x, y);
  }
  s(.59 + .96 * rng(), Red, alpha);
}
#include "../press.h"
void graphite() {
  Press held(false, 55 + t);
  if (held.frame < 0)
    return;
  cairo_save(c);
  m(106, 412);
  l(900, 400);
  l(1550, 277);
  l(1700, 338);
  l(1682, 599);
  l(-15, 676);
  cairo_close_path(c);
  cairo_clip(c);
  for (int j = 0; j < 141; j++) {
    srand(811 + j);
    double u = j / 140., k = sat((133 * inkProgress(held.frame, 42) + 18 - j) / 11.);
    if (k == 0)
      break;
    double x = -287 + j * 14.5 + ran(2.2);
    V a = {x, 688 - .046 * x}, b = {x + 435 - .065 * x, 262};
    double al = (.46 + .14 * rng()) * (.59 + .41 * smooth((x - 250) / 410));
    hatch(a, b, k, al);
    for (int i = 0; i < 36; i++) {
      double q = rng() * k;
      circle(mix(a.x, b.x, q) + ran(9), mix(a.y, b.y, q) + ran(3), rng() * 1.23, Red, rng() * .52);
    }
  }
  cairo_restore(c);
}
int pix(int a, int b, int z, double w) {
  return col(a, b, w);
}
double rad[H];
void blur(int src[][W], int dst[][W], bool horizontal) {
  int len = horizontal ? W : H, count = horizontal ? H : W;
  for (int k = 0; k < count; k++) {
    int sum[W + 1][3] = {};
    for (int j = 0; j < len; j++) {
      int v = horizontal ? src[k][j] : src[j][k];
      for (int a = 0; a < 3; a++)
        sum[j + 1][a] = sum[j][a] + ((v >> (a * 8)) & 255);
    }
    for (int j = 0; j < len; j++) {
      double r = rad[horizontal ? k : j];
      int d = int(r), lo = max(j - d, 0), hi = min(j + d + 1, len), L = max(0, lo - 1),
          U = min(len, hi + 1);
      double f = r - d, w = 1. / (hi - lo + f * (U - L - hi + lo));
      int v = 0;
      for (int a = 0; a < 3; a++)
        v |= int((mix(sum[hi][a] - sum[lo][a], sum[U][a] - sum[L][a], f)) * w + .5) << (8 * a);
      if (horizontal)
        dst[k][j] = v;
      else
        dst[j][k] = v;
    }
  }
}
int lerp2(int pixels[][W], double x, double y) {
  x = clamp(x, .0, W - 1.01);
  y = clamp(y, .0, H - 1.01);
  int a = int(x), b = int(y);
  return col(col(pixels[b][a], pixels[b][a + 1], x - a),
             col(pixels[b + 1][a], pixels[b + 1][a + 1], x - a), y - b);
}
double motion;
void animate() {
  double focus = smooth((t - 2.98) / 2.45), x = 1130 - 18 * motion,
         y = 239 + .78 * sin(2.4 * motion);
  memcpy(out, tile, sizeof(out));
  srand(238);
  auto surf = begin(out);
  cairo_scale(c, Scale, Scale);
  for (int i = 0; i < 1130; i++) {
    double X = 1102 + ran(1630), Y = 230 + rng() * 168;
    if (Y > 294 && X < 802)
      continue;
    double a = sat(1 - abs(X - x) / 193);
    X += 7 * cos(t + i);
    Y += 1.3 * sin(t + i);
    lin(X, Y, X + 25 * rng() + 3, Y + ran(2), rng() * 2.9 + .38, 0xfffcf6,
        (.09 + a * .79) * (.63 + .3 * sin(t * 3 + i)));
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_scale(c, -.37, .37);
  cairo_rotate(c, .044 * cos(2 * t));
  cairo_push_group(c);
  vessel(.45 + .44 * sin(2.1 * t));
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .63);
  cairo_restore(c);
  for (int j = 0; j < 89; j++) {
    double p = j / 89.;
    double x2 = x + 6 * sin(2 * j + t * 4) + ran(12);
    lin(x2 - 22 * (1 - p), y + j, x2 + 21 * (1 - p), y + j + ran(2), 1.75, j % 3 ? P : Ink,
        .32 * (1 - p));
  }
  for (int i = 0; i < 46; i++) {
    double q = rng();
    lin(x + q * 90, y + ran(7), x + q * 90 + 13, y + ran(7), 1.89, P, .62 * (1 - q));
  }
  cairo_save(c);
  land();
  cairo_clip(c);
  graphite();
  cairo_restore(c);
  end(surf);
  for (int j = 0; j < H; j++) {
    double dz = abs(j / Scale - (518 - 274 * focus));
    rad[j] = .028 + pow(sat((dz - 56) / 334.), 1.79) * 4.4 + 3 * smooth((j - 697) / 200.);
    for (int i = 0; i < W; i++)
      rfl[j][i] = lerp2(out, i + sx[j][i], j + sy[j][i]);
  }
  blur(rfl, blurred, true);
  blur(blurred, out, false);
  blur(out, blurred, true);
  blur(blurred, out, false);
  srand(319);
  double travel = smooth(t / 6.);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double x1 = i + (1141 - i) * (.048 * travel), y1 = j + (189 - j) * (.048 * travel);
      int v = lerp2(out, x1, y1);
      v = col(v, 0xd4cad2, .06);
      rfl[j][i] = dim(v, int(paper[j][i] * .77 + ran(3)));
    }
  fwrite(rfl, 1, sizeof(rfl), stdout);
}
int main(int argc, char **argv) {
  setup2();
  if (argc > 1) {
    t = atof(argv[1]);
    animate();
  } else
    for (int i = 0; i < 120; i++) {
      motion = i / 24.;
      t = motion;
      animate();
    }
}
