// Timeline includes the five seconds spent on the registry close-up.
struct Way {
  double x, y;
};
Way point(double t) {
  // Two smooth turns in the sheltered basin; accelerate into a fair wind.
  const double marks[] = {-3, 0, 4, 8, 12, 16, 19, 21, 24, 27, 31, 34};
  const Way xy[] = {{1340, 552}, {1292, 536}, {1231, 516}, {1189, 473}, {1163, 415}, {1128, 372},
                    {1086, 365}, {1044, 378}, {896, 424},  {703, 445},  {431, 446},  {239, 435}};
  int i = 1;
  while (i < 9 && t > marks[i + 1])
    ++i;
  double dt = marks[i + 1] - marks[i], q = (t - marks[i]) / dt;
  auto f = [&](double Way::*axis) {
    double a = xy[i].*axis, b = xy[i + 1].*axis;
    double da = dt * (b - xy[i - 1].*axis) / (marks[i + 1] - marks[i - 1]);
    double db = dt * (xy[i + 2].*axis - a) / (marks[i + 2] - marks[i]);
    return a + q * (da + q * (3 * (b - a) - 2 * da - db + q * (2 * (a - b) + da + db)));
  };
  return {f(&Way::x), f(&Way::y)};
}
double direction(double t) {
  auto a = point(t - .09), b = point(t + .09);
  return atan2(b.y - a.y, b.x - a.x) + M_PI / 2;
}
void ship(double t) {
  if (t >= 6)
    t += 5;
  auto v = point(t);
  double x = v.x, y = v.y, s = .88;
  auto stern = [&](double u, double d) {
    auto p = point(u);
    double a = direction(u);
    return Way{p.x - 27 * sin(a) + d * cos(a), p.y + 27 * cos(a) + d * sin(a)};
  };
  for (int h = 0; h < 16; h++) {
    auto a = stern(t, 0);
    for (int j = 1; j <= 123; j++) {
      double l = j * .019, z = j / 123.;
      double d = (h % 2 ? 1 : -1) * sqrt(z) * (6 + (h / 2) * 1.15 + 1.6 * sin(8 * z + 2 * t + h)) +
                 .6 * rnd(j, h);
      auto b = stern(t - l, d);
      line(a.x, a.y, b.x, b.y, .95 + .36 * rnd(j, h), ivory,
           (.60 - z * .59) * (.74 + .24 * rnd(j, h)));
      a = b;
    }
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, direction(t) + .018 * sin(1.42 * t));
  cairo_scale(c, s, s);
