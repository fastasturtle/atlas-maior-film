// One chart-space course, starting under the last frame of the sea shot.
void sail(double t) {
  auto course = [](double u) { return 1122. - 17.5 * u + .22 * u * u; };
  auto depth = [](double u) { return 567. - 6.7 * u - 0.42 * u * u; };
  auto yaw = [](double u) { return atan2(-17.5 + .44 * u, 6.7 + .84 * u); };
  const double x = course(t), y = depth(t), boatYaw = yaw(t) + .018 * sin(t * 1.65);
  const double scale = .56 + .12 * (1. - smooth(t / 2.5));
  for (int h = 0; h < 10; h++) {
    double X = x - 27 * scale * sin(boatYaw), Y = y + 27 * scale * cos(boatYaw);
    for (int j = 1; j <= 84; j++) {
      double l = j * .029, u = t - l, r = j / 84., a = yaw(u),
             b = (h % 2 ? 1 : -1) * sqrt(r) * (3 + h * .55) + rnd(j, h) * .6;
      double U = course(u) - 27 * scale * sin(a) + cos(a) * b,
             V = depth(u) + 27 * scale * cos(a) + sin(a) * b;
      line(X, Y, U, V, .84 + .19 * rnd(j, h), ivory, (1 - r) * .54);
      X = U;
      Y = V;
    }
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_scale(c, scale, scale);
  cairo_rotate(c, boatYaw);
  for (int j = 10; j >= 0; j--) {
    cairo_save(c);
    cairo_translate(c, 5, 6);
    cairo_scale(c, 1 + j * .14, 1 + j * .035);
    cairo_arc(c, 0, 0, 1, 0, 2 * pi);
    cairo_restore(c);
    cairo_save(c);
    cairo_translate(c, 6, 6);
    cairo_scale(c, 10 + j, 36 + j);
    cairo_arc(c, 0, 0, 1, 0, 2 * pi);
    cairo_restore(c);
    color(ink, .034);
    cairo_fill(c);
  }
  cairo_move_to(c, 0, -38);
  cairo_curve_to(c, -13, -18, -12, 9, -6, 32);
  cairo_line_to(c, 6, 32);
  cairo_curve_to(c, 12, 9, 13, -18, 0, -38);
  color({167, 143, 114});
  cairo_fill_preserve(c);
  color(ink, .9);
  cairo_set_line_width(c, 1.1);
  cairo_stroke(c);
  for (int i = -5; i < 6; i += 3)
    line(i, -19, i, 29, .7, ink, .5);

#include "../rigging.inc"
  cairo_restore(c);
}
