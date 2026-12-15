#pragma once
#include "drawing.h"
bool night;
int lowWater[W];

const int lampX = 1334, lampY = 475;
void crag(double x, double y, double r, int bg, int ink, double a) {
  cairo_save(c);
  cairo_translate(c, x, y);
  double h = (.19 + .44 * rng()) * r;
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
  src(bg, a);
  cairo_fill_preserve(c);
  src(ink, .8 * a);
  cairo_set_line_width(c, .88);
  cairo_stroke_preserve(c);
  cairo_clip(c);
  for (double i = 0; i < 2 * r; i += rng() * 2.2 + .67) {
    double v = z[int(i)] * rng() * .23, X = i - r, Y = z[int(i)] - v, xt = X + .28 * Y + ran(2);
    m(X, Y);
    b(X - .4 * v, .9 * Y, xt - Y * .1, Y * .6, xt, Y * .14);
    l(xt - rng() * 3, 1);
    s(rng() * .87 + .28, ink, (.29 + .48 * rng()) * a);
    if (i > r) {
      m(X, Y * .9);
      l(X - Y * .52, 0);
      s(.63, ink, .5 * a);
    }
  }
  cairo_restore(c);
}
void gradient(int d = 0) {
  auto g = cairo_pattern_create_linear(0, 0, 0, H);
  auto step = [&](double z, int a) {
    cairo_pattern_add_color_stop_rgb(g, z, (a >> 16 & 255) / 255., (a >> 8 & 255) / 255.,
                                     (a & 255) / 255.);
  };
  if (night) {
    step(0, 0x13263e);
    step(.23, 0x253d5b);
    step(.435, 0x687a92);
    step(.535, 0xadabba);
    step(.551, 0x959dac);
    step(.69, 0x465f7e);
    step(.86, 0x233d59);
    step(1, 0x102943);
  } else if (d) {
    step(0, 0xa0b5c2);
    step(.57, 0xe5e4de);
    step(.78, 0xf6ebdc);
    step(.83, 0xc3ced3);
    step(1, 0x95acb9);
  } else {
    step(0, 0xd3d9e1);
    step(.38, 0xe0e2e4);
    step(.54, 0xe7e6e5);
    step(.595, 0xc9d2db);
    step(.658, 0xd3dadd);
    step(.89, 0xb3c2ce);
    step(1, 0xa2b4c3);
  }
  cairo_set_source(c, g);
  cairo_paint(c);
  cairo_pattern_destroy(g);
}
