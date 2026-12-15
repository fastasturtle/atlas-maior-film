#pragma once
#include <cstring>
#include <cairo.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;
constexpr int W = 1600, H = 900, Y = 537, D = 0x203744, P = 0xf4f0e2, R = 0xac513d;
double t;
cairo_t *c;
double rng() {
  return (double)rand() / RAND_MAX;
}
double ran(double a) {
  return (rng() - .5) * a;
}
double sat(double x) {
  return clamp(x, 0., 1.);
}
double smooth(double x) {
  x = sat(x);
  return x * x * (3 - 2 * x);
}
double mix(double x, double y, double p) {
  return x + (y - x) * p;
}
double A[512][512];
double n(double x, double y) {
  int i = floor(x), j = floor(y);
  x = smooth(x - i);
  y = smooth(y - j);
  return mix(mix(A[j & 511][i & 511], A[j & 511][(i + 1) & 511], x),
             mix(A[(j + 1) & 511][i & 511], A[(j + 1) & 511][(i + 1) & 511], x), y);
}
double f(double x, double y) {
  return n(x, y) + .48 * n(2 * x, 2 * y) + .23 * n(4 * x, 4 * y) + .14 * n(8 * x, 8 * y) +
         .08 * n(16 * x, 16 * y);
}
int col(int a, int b, double t) {
  t = sat(t);
  return (int(mix(a >> 16 & 255, b >> 16 & 255, t)) << 16) |
         (int(mix(a >> 8 & 255, b >> 8 & 255, t)) << 8) | int(mix(a & 255, b & 255, t));
}
int dim(int v, int d) {
  return (clamp((v >> 16 & 255) + d, 0, 255) << 16) | (clamp((v >> 8 & 255) + d, 0, 255) << 8) |
         clamp((v & 255) + d, 0, 255);
}
void src(int v, double a) {
  cairo_set_source_rgba(c, (v >> 16 & 255) / 255., (v >> 8 & 255) / 255., (v & 255) / 255., sat(a));
}
void m(double x, double y) {
  cairo_move_to(c, x, y);
}
void l(double x, double y) {
  cairo_line_to(c, x, y);
}
void b(double a, double d, double e, double g, double h, double i) {
  cairo_curve_to(c, a, d, e, g, h, i);
}
void s(double w = 1, int v = D, double a = .9) {
  src(v, a);
  cairo_set_line_width(c, w);
  cairo_stroke(c);
}
void fill(int v, double a = 1) {
  src(v, a);
  cairo_fill(c);
}
void paint(int v, double w = 1, int ink = D, double a = .9) {
  src(v, 1);
  cairo_fill_preserve(c);
  s(w, ink, a);
}
void lin(double x, double y, double u, double v, double w = 1, int ink = D, double a = .9) {
  m(x, y);
  l(u, v);
  s(w, ink, a);
}
void circle(double x, double y, double r, int ink, double a) {
  cairo_arc(c, x, y, r, 0, 6.284);
  fill(ink, a);
}
void rect(double x, double y, double w, double h, int ink, double a = 1) {
  cairo_rectangle(c, x, y, w, h);
  fill(ink, a);
}
void mount(int layer, int edge, int base, double high, int ink, bool flip, double taper) {
  cairo_save(c);
  if (flip) {
    cairo_translate(c, W, 0);
    cairo_scale(c, -1, 1);
  }
  vector<double> y;
  for (int x = 0; x <= edge; x++) {
    double k = pow(sat((edge - x) / double(edge)), taper);
    y.push_back(base - high * k *
                           (1 + .58 * f(x / 190., layer + .74) + .106 * f(x / 24., layer + .1)) *
                           (.8 + .2 * sin(x / 68.)));
  }
  if (layer == 9)
    for (int i = 140; i < 351; i++)
      y[i] = min(y[i], 450 + abs(i - 241) * .95 + 9 * f(i / 21., 2.34));
  m(0, base);
  for (int x = 0; x <= edge; x++)
    l(x, y[x]);
  l(edge, base);
  cairo_close_path(c);
  src(ink, .98);
  cairo_fill_preserve(c);
  cairo_clip(c);
  for (double x = -60; x < edge; x += .5 + 3 * rng()) {
    double h = y[max(0, int(x))] + ran(16);
    bool d = n(x / 32, layer) > .1;
    double u = x + (rng() - .7) * 95;
    m(x, h);
    l((x + u) / 2 + ran(4), .5 * (base + h));
    l(u, base + ran(7));
    s(.4 + 1.6 * rng(), d ? P : D, rng() * .19);
  }
  for (int i = 0; i < edge / 2; i++) {
    int x = int(rng() * edge);
    double h = mix(y[x], base, rng());
    lin(x, h, x + 25 * rng(), h + ran(3), rng() + .2, P, rng() * .15);
  }
  cairo_reset_clip(c);
  for (int i = 0; i < edge / 5; i++) {
    int x = int(rng() * edge);
    lin(x, base + ran(3), x + 34 * rng(), base + ran(3), .6, ink, .5);
  }
  cairo_restore(c);
}
void beacon() {
  cairo_save(c);
  cairo_translate(c, 241, 439);
  m(-17, 58);
  l(-8, -60);
  l(8, -60);
  l(17, 58);
  paint(0xede5d3, 1.3);
  m(-17, 58);
  l(-8, -60);
  l(0, -60);
  l(-4, 58);
  fill(D, .55);
  for (int i = 0; i < 10; i++)
    lin(-9, i * 6 - 56, 3 + rng() * 5, i * 6 - 56, .55, D, .5);
  rect(-10, -50, 20, 11, 0x964f42);
  rect(-12, -63, 24, 4, D);
  rect(-7, -77, 14, 14, D);
  rect(-2, -75, 8, 11, 0xffd68c);
  m(-10, -77);
  l(0, -86);
  l(10, -77);
  fill(D);
  lin(0, -86, 0, -94, 1.2);
  lin(-13, -69, 13, -69);
  for (int i = -12; i <= 12; i += 4)
    lin(i, -69, i, -63, .7);
  rect(2, -26, 3, 7, D);
  rect(0, -6, 5, 11, D);
  circle(2, -69, 14, 0xffcc88, .16);
  circle(2, -69, 23, 0xffcc88, .09);
  cairo_restore(c);
}
int pre[H][W], paper[H][W], out[H][W], rfl[H][W];
cairo_surface_t *begin(int pixels[][W]) {
  auto surf =
      cairo_image_surface_create_for_data((unsigned char *)pixels, CAIRO_FORMAT_RGB24, W, H, W * 4);
  c = cairo_create(surf);
  cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
  cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND);
  return surf;
}
void end(cairo_surface_t *surf) {
  cairo_destroy(c);
  cairo_surface_destroy(surf);
}
void setup() {
  srand(167);
  for (auto &row : A)
    for (auto &z : row)
      z = ran(1.7);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      double cloud = f(x / 370., y / 148.) * .11;
      double h = sat(y / (double)Y);
      double d = hypot(x - 1084, y - 300);
      int v = col(0x94acb6, 0xf6f1e4, h * 1.25 + cloud);
      v = col(v, 0xffedd5, .54 * exp(-d * d / 104000));
      if (d < 48)
        v = col(v, 0xfff8df, .95);
      if (y >= Y)
        v = col(0xe4e8df, 0x7394a1, (y - Y) / 410. + f(x / 240., y / 30.) * .052);
      pre[y][x] = v;
      paper[y][x] =
          int(ran(14) + n(x * .47, y * .39) * 6 + n(x * .08, y * .1) * 3 + f(x / 90., y / 80.) * 3);
    }
  auto surf = begin(pre);
  mount(1, 1118, 538, 156, 0xc0caca, 0, .7);
  mount(2, 618, 538, 111, 0xc4cdcc, 1, .6);
  mount(3, 768, 548, 173, 0x93aab0, 0, .58);
  mount(5, 435, 546, 105, 0x869ea7, 1, .6);
  mount(7, 537, 562, 110, 0x597789, 0, .38);
  mount(8, 295, 575, 78, 0x587582, 1, .35);
  beacon();
  mount(9, 390, 578, 165, 0x344e5c, 0, .62);
  for (int i = 0; i < 42; i++) {
    double x = ran(100) + 391, w = 5 + rng() * 17;
    m(x, 579);
    l(x + w, 578 - 7 * rng());
    l(x + 2 * w, 579);
    fill(0x385968, .68);
  }
  end(surf);
}
void vessel(double g) {
  double p = 5 * sin(2 * t) + 2 * cos(3 * t) + 6 * g;
  lin(-100, -33, 122, -47, 2);
  lin(3, -226, -100, -31, .9);
  lin(3, -226, 119, -46, 1.1);
  lin(-3, -206, -65, -29, .7);
  lin(2, -224, 50, -31, .7);
  lin(2, -224, 89, -39, .8);
  lin(-1, -30, 3, -237, 3.8);
  lin(0, -30, 4, -234, 1, 0xa28465);
  m(4, -235);
  b(-16, -239, -21, -230 + p * .3, -48, -232 + p * .36);
  b(-25, -223 + p * .5, -12, -230, 4, -226);
  fill(R);
  // mainsail
  m(-3, -209);
  b(-12 - p, -170, -56 - p, -88, -100, -55);
  b(-72, -48 - g * 8, -29, -56, -4, -55);
  b(-9, -85, -9 - p * .5, -156, -3, -209);
  paint(0xf6edda, 1.4);
  m(-3, -209);
  b(-16 - p, -146, -47, -76, -99, -55);
  b(-61, -76, -22, -123, -3, -209);
  fill(0x899aa0, .4);
  for (double q = .1; q < 1; q += .115) {
    double z = pow(q, .81);
    m(-4 - 96 * q, -54);
    b(-8 - 81 * q - p * .32, -105, -6 - 58 * q - p * .46, -151, -3, -208);
    s(.65, D, .29);
  }
  m(-4, -54);
  l(-103, -54);
  s(3.2);
  for (int x = -94; x < -2; x += 13)
    lin(x, -53, x + 1, -57, .65);
  lin(-98, -54, -78, -33, .84);
  lin(-98, -54, -48, -29, .9);
  // jib
  m(7, -209);
  b(25 + p, -156, 88, -76, 108, -52);
  b(79, -46, 29, -48, 5, -58);
  b(15 + p, -108, 10, -166, 7, -209);
  paint(0xe6d6ba, 1.2);
  m(7, -209);
  b(25 + p, -156, 88, -76, 108, -52);
  b(73, -70, 27, -121, 7, -209);
  fill(0x9c694d, .32);
  for (double q = .1; q < 1; q += .14) {
    m(6 + 100 * q, -57 + 7 * q);
    b(14 + p + 67 * q, -98, 11 + 30 * q, -148, 7, -208);
    s(.66, D, .32);
  }
  lin(3, -149, -26, -29, .8);
  lin(2, -144, 17, -29, .85);
  for (int j = 0; j < 20; j++) {
    double q = j * .05;
    lin(2 - 28 * q, -146 + 117 * q, 2 - 14 * q, -146 + 117 * q, .66);
  }
  lin(2, -145, -12, -28, .7);
  rect(-55, -35, 39, 12, 0x9b7153);
  rect(-59, -37, 45, 3, D);
  for (int x = -50; x < -13; x += 9)
    rect(x, -33, 5, 4, D);
  for (int x = -89; x < 87; x += 13)
    lin(x, -29 - .001 * x * x, x, -20 - .001 * x * x, 1);
  m(-95, -31);
  b(-45, -21, 39, -23, 95, -34);
  l(67, -2);
  b(26, 3, -39, 3, -80, -4);
  l(-95, -31);
  paint(0x233d48, 1.8);
  m(-92, -27);
  b(-50, -18, 38, -18, 90, -29);
  s(2, 0xdfb07b);
  m(-85, -14);
  b(-37, -6, 33, -7, 77, -15);
  s(.8, 0xe6cf9e);
  for (int x = -66; x <= 66; x += 17)
    circle(x, -14 - .001 * x * x, 1.2, P, .78);
  lin(-37, -19, -44, -1, 2, D);
  lin(35, -20, 42, -1, 2, D);
}
