auto poly = [](C f, initializer_list<pair<double, double>> pts, double a = 1, double w = .7) {
  cairo_new_path(c);
  for (auto pt : pts)
    cairo_line_to(c, pt.first, pt.second);
  cairo_close_path(c);
  color(f, a);
  cairo_fill_preserve(c);
  if (w > 0) {
    color(ink, .89 * a);
    cairo_set_line_width(c, w);
    cairo_stroke(c);
  } else
    cairo_new_path(c);
};
C stone = {200, 197, 178}, rust = {171, 99, 77}, blue = {101, 122, 134};
auto hut = [&](double X, double Y, double s, float rot, int k) {
  cairo_save(c);
  cairo_translate(c, X, Y);
  cairo_rotate(c, rot);
  cairo_scale(c, s, s);
  poly(ink, {{-6, 0}, {9, -4}, {20, 3}, {9, 7}}, .21, 0);
  poly(ivory, {{-11, -9}, {3, -9}, {3, 0}, {-11, 0}});
  poly(stone, {{3, 0}, {3, -8}, {7, -16}, {12, -13}, {12, -6}});
  poly(k % 4 ? blue : rust, {{-11, -8}, {-6, -16}, {7, -16}, {3, -8}});
  for (int l = -9; l < 3; l += 3)
    line(l, -8, l + 4, -16, .53, ivory, .61);
  for (int l = -8; l < 2; l += 4)
    line(l, -5, l, -3, 1.66, ink, .88);
  line(7, -7, 7, -3, 2);
  line(9, -9, 9, -7, 1);
  cairo_restore(c);
};
#include "town.inc"
cairo_save(c);
cairo_translate(c, 479, 326);
poly(ink, {{-11, 2}, {4, -8}, {72, 8}, {60, 15}}, .18, 0);
poly(ivory, {{-12, 3}, {-6, -43}, {6, -43}, {11, 3}});
poly(stone, {{3, 3}, {2, -43}, {6, -43}, {11, 3}}, .8, .56);
poly(rust, {{-9, -14}, {-8, -22}, {8, -22}, {9, -14}});
poly(blue, {{-11, -43}, {11, -43}, {8, -39}, {-8, -39}});
poly({247, 215, 132}, {{-6, -43}, {-6, -54}, {6, -54}, {6, -43}});
for (int k = -5; k <= 5; k += 5)
  line(k, -43, k, -54, .88);
for (int k = -10; k <= 10; k += 4)
  line(k, -43, k, -48, .64);
line(-10, -48, 10, -48, .66);
poly(rust, {{-9, -54}, {0, -63}, {9, -54}});
line(0, -62, 0, -68, .88);
line(-2, -30, -2, -27, 2);
line(-3, -4, -3, 2, 3.8);
cairo_restore(c);
hut(500, 334, .84, .14, 4);
hut(455, 343, .6, -.12, 3);
