// A single, tapering proofreader's loop. Arc length drives the pencil.
double reveal = smooth((t - 2.05) / 1.46);
label(443, 231, "North Sea.tif   2.4 GB", 28, 1, -.027, (t >= 1.7249 ? 1. : 0.));
struct Pt {
  double x, y;
};
static const Pt knots[] = {{527, 187}, {479, 184}, {405, 187}, {342, 195}, {293, 211}, {275, 233},
                           {293, 259}, {358, 271}, {453, 270}, {550, 257}, {603, 236}, {611, 215},
                           {585, 195}, {516, 179}, {439, 173}, {401, 174}};
auto eval = [](double u) {
  int i = clamp(int(u), 0, 14);
  double w = u - i;
  auto a = knots[max(i - 1, 0)], b = knots[i], d = knots[i + 1], e = knots[min(15, i + 2)];
  auto herm = [&](double A, double B, double D, double E) {
    return B + .5 * w * ((D - A) + w * ((2 * A - 5 * B + 4 * D - E) + w * (3 * (B - D) + E - A)));
  };
  return Pt{herm(a.x, b.x, d.x, e.x), herm(a.y, b.y, d.y, e.y)};
};
static vector<Pt> path;
if (path.empty()) {
  auto p = knots[0];
  for (int i = 1; i <= 3600; i++) {
    auto next = eval(i / 240.);
    if (hypot(next.x - p.x, next.y - p.y) > .58) {
      path.push_back(next);
      p = next;
    }
  }
}
for (int i = 1; i < int(reveal * path.size()); i++) {
  double u = double(i) / path.size(),
         pressure = smooth(u / .075) * smooth((1 - u) / .2) * (.77 + .21 * sin(17 * u + .5));
  auto p = path[i - 1], q = path[i];
  double dx = q.x - p.x, dy = q.y - p.y, k = 1 / hypot(dx, dy);
  for (int j = -4; j <= 4; j++) {
    double d = pressure * (j * .246 + .1 * rnd(i, j)) + .29 * n(i * .08, 14);
    double alpha = pressure * (.43 + .22 * rnd(i, j + 13)) * (1 - abs(j) * .123);
    line(p.x - d * dy * k, p.y + d * dx * k, q.x - d * dy * k, q.y + d * dx * k,
         .48 + .18 * rnd(i, j + 4), red, alpha);
  }
  if (rnd(i, 5) > .68)
    line(p.x, p.y + rnd(i, 3) * 2.6, p.x + .43, p.y + rnd(i, 3) * 2.6, .47, red, .42 * pressure);
}
