// Hand-placed contours, separately sampled skyline and wave-cut edge.
// Stroke strata on every exposed face, then a short reflected wash and foam.
namespace littoral {
struct Point {
  double x, y;
};
using Chain = vector<Point>;
struct Wash {
  int shadow, face, ridge, scratch;
  double alpha;
};
const Wash deep = {0x2d4d62, 0x537487, 0xa2b6bf, 0x233d51, .94};
const Wash blue = {0x577487, 0x839ca8, 0xc3cdd0, 0x38596b, .90};
const Wash silver = {0x8cabb7, 0xb7c7cb, 0xe3e6e3, 0x3e6172, .87};
const Wash frost = {0x8fa6b6, 0xcdd5d7, 0xe2e4df, 0x526c7a, .76};
const Wash midnight = {0x112740, 0x1b354f, 0x607a93, 0x0c2438, .93};
const Wash glint = {0x1f384f, 0x2d4863, 0x8499a8, 0x172b44, .90};
double at(const Chain &path, double x) {
  if (x <= path.front().x)
    return path.front().y;
  for (size_t j = 1; j < path.size(); j++)
    if (x <= path[j].x) {
      auto a = path[j - 1], z = path[j];
      double u = (x - a.x) / (z.x - a.x);
      return mix(a.y, z.y, .65 * u + .35 * smooth(u));
    }
  return path.back().y;
}
void ledge(Chain top, Chain foot, Wash w, double rough = 1, double skew = .31) {
  int start = top.front().x, len = top.back().x - start;
  vector<double> high, low;
  double seed = rng() * 251;
  for (int k = 0; k <= len; k++) {
    double X = start + k, y = at(top, X), v = at(foot, X);
    double amount = min({rough, .08 * max(0., v - y), k * .52, (len - k) * .52});
    high.push_back(y + amount * (2.85 * f(X * .054, seed) + .72 * n(X * .45, seed + 7)));
    low.push_back(v + amount * (1.9 * f(X * .068, seed + 4) + .79 * n(X * .51, seed)));
  }
  // little broken washes parallel to the advancing tide
  for (int k = 2; k < len - 2; k++) {
    double scale = min(28., max(2., (low[k] - high[k]) * .28));
    double x = start + k, base = low[k];
    lin(x, base, x + ran(4), base + scale * (.29 + rng()), 1.9, w.shadow, .13 * w.alpha);
  }
  cairo_save(c);
  m(start, high[0]);
  for (int k = 1; k <= len; k++)
    l(start + k, high[k]);
  for (int k = len; k >= 0; k--)
    l(start + k, low[k]);
  cairo_close_path(c);
  src(w.face, w.alpha);
  cairo_fill_preserve(c);
  src(w.scratch, .82 * w.alpha);
  cairo_set_line_width(c, .94);
  cairo_stroke_preserve(c);
  cairo_clip(c);
  // long inclined planes, low contrast washes
  for (int k = -110; k < len + 210; k += 3) {
    double x = start + k, h = high[clamp(k, 0, len)], base = low[clamp(k, 0, len)];
    double z = n(k * .014, seed * .67) + .38 * n(k * .043, seed);
    m(x + skew * 43, h - 43);
    l(x - skew * (base - h + 45), base + 45);
    s(8.7, z > 0 ? w.shadow : w.ridge, .22 * abs(z) * w.alpha);
  }
  // variably spaced hatch bundles, broken by bedding planes
  for (double x = -21; x < len + 34; x += 1.2 + 1.97 * rng()) {
    int i = clamp(int(x), 0, len);
    double y = high[i], z = low[i], h = z - y;
    double e = skew + .22 * n(x * .019, seed + 31),
           light = n(x * .027, seed) + .54 * n(x * .119, seed);
    int count = 1 + int(h / 44.);
    double offset = ran(1.45);
    for (int j = 0; j < count; j++) {
      double a = j / double(count), b = (j + 1.) / count;
      double p = h * (a + .19 * rng() / count), v = h * (b - .24 * rng() / count);
      double xx = start + x - e * p, r = ran(1.35);
      m(xx, y + p);
      l(xx - e * (v - p) * .53 + offset, y + p + .47 * (v - p));
      l(xx - e * (v - p) + r, y + v);
      if (w.face == midnight.face || w.face == glint.face)
        s(.46 + .49 * rng(), light > 0 ? w.ridge : w.scratch, (.31 + .55 * rng()) * w.alpha);
      else
        s(.44 + .68 * rng(), light > 0 ? w.ridge : w.scratch, (.21 + .53 * rng()) * w.alpha);
    }
  }
  for (int j = 0; j < len / 3; j++) {
    int k = rng() * len;
    double x = start + k, y = mix(high[k], low[k], rng()), q = 3 + 29 * rng();
    m(x, y);
    l(x + q * .5, y - q * .07);
    l(x + q, y - q * .25 + ran(2));
    s(.57 + rng() * .49, j % 4 ? w.ridge : w.scratch, .31 * w.alpha);
  }
  cairo_restore(c);
  // thin surf lines merge the irregular bases with the sea
  for (int j = 0; j < len * .94; j++) {
    int k = int(rng() * len);
    double x = start + k, y = low[k] + .72 + rng() * (1.8 + min(15., (low[k] - high[k]) * .33));
    double d = 2 + pow(rng(), 1.42) * 23;
    lin(x - d * .48, y, x + d * .52, y + ran(1.4), .52 + rng() * .78, j % 5 ? 0xf9f8ef : w.scratch,
        (.16 + .63 * rng()) * w.alpha);
  }
}
void reef(int x, int y, int length, int h, Wash w) {
  int a = x + length * .19, b = x + length * .40, d = x + length * .48, e = x + length * .81,
      g = x + length;
  ledge({{double(x), double(y)},
         {double(a), y - .35 * h},
         {double(b), y - .5 * h},
         {double(d), y - .88 * h},
         {double(e), y - h * .79},
         {double(g), y + 1.}},
        {{double(x), double(y)},
         {double(b), y + h * .1},
         {double(e), y + h * .21},
         {double(g), y + 1.}},
        w, min(1.23, h * .09), .53);
}
void stones(int x, int y, int area, int band, Wash w) {
  for (int i = 0; i < 24; i++) {
    double q = rng(), h = pow(rng(), 2) * 3.1 + .63, l = h * (2.2 + 3 * rng()), a = x + q * area,
           b = y + ran(band) * (1 - q * .69);
    m(a, b);
    ::l(a + l * .43, b - h);
    ::l(a + l * .77, b - .69 * h);
    ::l(a + l, b);
    paint(w.face, .7, w.scratch, .63 * w.alpha);
    lin(a - 6, b + 1.7, a + l + 3, b + 1.7, .76, 0xfffffb, .64 * w.alpha);
  }
}
} // namespace littoral
