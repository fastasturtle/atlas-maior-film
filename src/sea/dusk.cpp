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
Path shore = {{-45, 523},  {68, 524},   {118, 533},  {182, 531},  {248, 539},  {396, 526},
              {429, 531},  {487, 537},  {622, 534},  {765, 550},  {831, 548},  {979, 564},
              {1072, 561}, {1144, 572}, {1166, 582}, {1134, 593}, {1093, 596}, {1114, 608},
              {1196, 612}, {1236, 626}, {1207, 636}, {1156, 640}, {1127, 655}, {1090, 659},
              {1082, 676}, {1029, 688}, {980, 674},  {961, 694},  {866, 706},  {808, 739},
              {744, 738},  {732, 730},  {643, 747},  {604, 768},  {548, 777},  {524, 774},
              {547, 749},  {495, 755},  {442, 795},  {325, 826},  {282, 844},  {181, 849},
              {67, 906},   {-64, 949}};
int chart[2][H][W], foggy[H][W], night[H][W];
float tex[H][W], noise1[H][W];
// Two vanishing points on the same horizon as the boat. Project ink and type in the same plane.
V project(double x, double y) {
  double u = x - 650, v = y - 630, z = 1 / (1 + u / 4600. - v / 400.);
  return {650 + (u + .6 * v) * z, 478 + 152 * z};
}
void point(double x, double y) {
  auto p = project(x, y);
  l(p.x, p.y);
}
void legend(const char *txt, double x, double y, double size) {
  cairo_save(c);
  cairo_select_font_face(c, "Baskerville", CAIRO_FONT_SLANT_ITALIC, CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size(c, size);
  cairo_text_extents_t ext;
  cairo_text_extents(c, txt, &ext);
  cairo_new_path(c);
  m(x - ext.width * .5, y);
  cairo_text_path(c, txt);
  auto path = cairo_copy_path_flat(c);
  cairo_new_path(c);
  for (int j = 0; j < path->num_data;) {
    auto q = &path->data[j];
    if (q->header.type == CAIRO_PATH_CLOSE_PATH)
      cairo_close_path(c);
    else {
      auto z = project(q[1].point.x - .55 * (q[1].point.y - y) * (x - 415) / 365., q[1].point.y);
      if (q->header.type == CAIRO_PATH_MOVE_TO)
        m(z.x, z.y);
      else
        l(z.x, z.y);
    }
    j += q->header.length;
  }
  cairo_path_destroy(path);
  src(0xf6f3eb, .44);
  cairo_set_line_width(c, 1.3);
  cairo_stroke_preserve(c);
  fill(0x1d3946, .81);
  cairo_restore(c);
}
void zone(double a, double b, double e, double g, int dep, int mode, int tint = 0) {
  if (dep > 0) {
    if (e - a > 1.8 * (g - b)) {
      double q = mix(a, e, .28 + .44 * rng());
      zone(a, b, q, g, dep - 1, mode);
      zone(q, b, e, g, dep - 1, mode);
    } else {
      double q = mix(b, g, .3 + .44 * rng());
      zone(a, b, e, q, dep - 1, mode);
      zone(a, q, e, g, dep - 1, mode);
    }
    return;
  }
  double v = rng();
  int old = col(0x9eb7c9, 0xc38946, smooth(v * 1.24)), cold = col(0xbdd1dc, 0xd1dde0, v);
  point(a, b);
  point(e, b);
  point(e, g);
  point(a, g);
  cairo_close_path(c);
  src(mode ? (tint ? tint : old) : cold, .86);
  cairo_fill_preserve(c);
  s(tint ? 1.34 : .86, Ink, tint ? .72 : .51);
}
void words(const char *txt, double x, double y, double size) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, .044);
  cairo_matrix_t mat;
  cairo_matrix_init(&mat, 1, 0, -.28, .78, 0, 0);
  cairo_transform(c, &mat);
  cairo_select_font_face(c, "Baskerville", CAIRO_FONT_SLANT_ITALIC, CAIRO_FONT_WEIGHT_NORMAL);
  cairo_set_font_size(c, size);
  cairo_text_extents_t ext;
  cairo_text_extents(c, txt, &ext);
  m(-ext.width * .5, 0);
  if (!strcmp(txt, "Projects")) {
    cairo_text_path(c, "Proj");
    cairo_rel_move_to(c, -size * .155, 0);
    cairo_text_path(c, "ects");
  } else
    cairo_text_path(c, txt);
  src(0xf4eee5, .21);
  cairo_set_line_width(c, 2.4);
  cairo_stroke_preserve(c);
  fill(0x142e41, .69);
  cairo_restore(c);
}
void mapLayer(int mode) {
  srand(980);
  auto sf = begin(chart[mode]);
  cairo_save(c);
  coast(shore, 1);
  cairo_close_path(c);
  src(0xe9e9de, 1);
  cairo_fill_preserve(c);
  cairo_clip(c);
  zone(-2300, -1100, 2950, 490, 10, mode);
  zone(-1400, 490, 419, 685, 0, mode, 0xe3b878);
  zone(419, 490, 795, 685, 0, mode, 0xb0c3cd);
  zone(795, 490, 1002, 685, 0, mode, 0xd3b487);
  zone(1002, 490, 1712, 685, 5, mode);
  zone(-720, 685, 419, 883, 7, mode);
  zone(419, 685, 795, 884, 5, mode);
  zone(795, 685, 1126, 880, 5, mode);
  for (int j = 0; j < 12; j++) {
    double q = j * M_PI / 6;
    lin(1154, 625, 1154 + 1720 * cos(q), 625 + 324 * sin(q), .59, Ink, .14);
  }
  legend("Library", 226, 614, 54);
  legend("17.2 GB", 221, 661, 35);
  legend("Projects", 609, 614, 54);
  legend("14.7 GB", 600, 661, 35);
  legend("Archive", 889, 600, 42);
  legend("8.6 GB", 878, 645, 32);
  cairo_restore(c);
  for (int i = 0; i < 317; i++) {
    auto a = edge(shore, rng());
    double r = 2. + pow(rng(), 4) * 17;
    reef(a.x + ran(8), a.y + ran(12), r * (a.y < 600 ? .36 : .75));
  }
  for (int i = 0; i < 93; i++) {
    double x = rng() * 536 - 42;
    reef(x, 908 - .21 * x + ran(12), pow(rng(), 2) * 32 + 4);
  }
  for (int i = 0; i < 34; i++) {
    double x = rng() * 302 + 314;
    reef(x, 904 - .14 * x + ran(13), pow(rng(), 2) * 57 + 3);
  }
  for (int i = 0; i < 48; i++) {
    double x = rng() * 189 + 712;
    reef(x, 775 - .23 * (x - 712) + ran(7), pow(rng(), 2) * 15 + 2);
  }
  for (int i = 0; i < 143; i++) {
    double x = 990 + ran(198);
    double h = std::max(0., 1 - abs(x - 990) / 97.);
    reef(x, 776 + ran(8) - h * 11 + 6 * sin(x * .053), 2 + pow(rng(), 2) * (9 + 21 * h));
  }
  cairo_save(c);
  cairo_translate(c, 994, 630);
  cairo_scale(c, 1.125, 1.125);
  cairo_translate(c, -243, -369);
  beacon();
  cairo_restore(c);
  reef(1000, 778, 23);
  reef(985, 777, 18);
  for (int i = 0; i < 32; i++) {
    double x = 480 + rng() * 1080, y = 821 + ran(144);
    if (x < 850 && y < 844)
      continue;
    if (abs(x - 1000) < 131)
      continue;
    char txt[12];
    snprintf(txt, 12, "%d", int(rng() * 36 + 7));
    words(txt, x, y, 18);
  }
  end(sf);
}
void init() {
  setup();
  mapLayer(0);
  mapLayer(1);
  auto sf = begin(foggy);
  for (int y = 0; y < H; y++) {
    int v = y < 478 ? col(0xc3cfda, 0xe9ebea, smooth(y / 501.))
                    : col(0xdadfe2, 0xa6bbc7, smooth((y - 477) / 480.));
    rect(0, y, W, 1, v);
  }
  mount(2, 841, 485, 102, 0xc9d2d7, 0, .93);
  mount(4, 624, 490, 124, 0xb7c6ce, 0, .73);
  mount(7, 344, 497, 87, 0x93abb7, 0, .91);
  end(sf);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      auto v = foggy[y][x];
      double haze = 1 - smooth(abs(y - 476) / 96.);
      foggy[y][x] = col(v, 0xe5e8e8, .79 * haze);
      int k = y < 482 ? col(0x142843, 0x7d8eaa, pow(y / 485., 1.62))
                      : col(0x697f99, 0x223d58, smooth((y - 449) / 391.));
      night[y][x] = dim(k, int(((v & 255) - 227) * .58));
      tex[y][x] = f(x * .0036, y * .008) + .34 * f(x * .019, y * .031);
      noise1[y][x] = f(x * .014, y * .051);
    }
}
void animate() {
  double dusk = smooth((t - 5.50) / 4.86), glow = sin(M_PI * dusk),
         light = smooth((t - 8.91) / .44), lx = 994, ly = 630;
  double depth = 1. + .013 * t, boat = 1342 - 12 * t / depth,
         by = 484 + 33 / depth + .45 * cos(t * 1.9);
  for (int y = 0; y < H; y++) {
    double h = sat((y - 462) / 450.), fog = 1 - smooth(abs(y - 478) / 236.);
    for (int x = 0; x < W; x++) {
      double grain = tex[y][x], water = 0, vel = 0;
      int v = col(foggy[y][x], night[y][x], dusk);
      v = col(v, 0xf6c29d, fog * (.47 * glow + .21 * dusk) * (.95 - .36 * x / W));
      if (y > 485) {
        water =
            n(x * .027 + t * .17, y * .301 - .53 * t) + n(x * .009 - .24 * t, y * .086 + .15 * t);
        vel = smooth((y - 480) / 66.);
        v = dim(v, int(water * vel * 14));
        if (y > by && y < by + 64 && abs(x - boat + 8 * water) < 36) {
          double q = (y - by) / 64.;
          v = col(v, 0xffefcb,
                  (1 - q) * sat(.42 + .74 * water) * (.41 + .27 * dusk) *
                      smooth((36 - abs(x - boat + 9 * water)) / 24.));
        }
        // Water-space radiance: broad underglow and two bands of continuous ripples.
        if (y > 776 && abs(x - lx) < 172 && light > 0) {
          double h = (y - 776.) / 124., edge = smooth(h * 5);
          double r = n(.010 * x + .15 * t, y * .139 - .42 * t),
                 r2 = n(.020 * x - .11 * t, y * .291 - .59 * t);
          double axis = (x - lx) + (12 + 28 * h) * r + (5 + 16 * h) * r2, span = 14 + 43 * h;
          double d = axis / span;
          double glimmer = smooth((.31 + .64 * r + .42 * r2 + .28 * water));
          double shine = exp(-d * d * .83) * (.105 + .62 * glimmer) + .14 * exp(-d * d * .19);
          v = col(v, 0xffdb94, shine * light * edge * (1 - .45 * h));
        }
      }
      int src = chart[0][y][x];
      if (src >> 24) {
        double edge = (t - 1.42) * .265 - x * .00069 - (798 - y) * .00039 + .055 * grain +
                      .022 * noise1[y][x];
        double age = smooth(edge / .205);
        int v1 = col(src, chart[1][y][x], age), a = (unsigned)src >> 24;
        if (a < 255) {
          auto ch = [&](int bit) { return min(255, ((v1 >> bit) & 255) * 255 / a) << bit; };
          v1 = ch(16) | ch(8) | ch(0);
        }
        double dark = .4 * dusk + .13 * smooth(edge / .55);
        v1 = col(v1, 0x102c48, dark);
        v1 = col(v1, 0xffce85, (1. - sat(abs(edge - .122) / .108)) * .19);
        v = col(v, v1, (a / 255.) * (.61 + .39 * smooth((y - 510) / 158.)));
      }
      out[y][x] = dim(v, int(grain * (7 + 4 * dusk) + noise1[y][x] * 3));
    }
  }
  auto sf = begin(out);
  srand(857);
  for (int j = 0; j < 173; j++) {
    double x = rng() * W, y = rng() * 392, r = .32 + pow(rng(), 5) * 1.69,
           al = smooth((dusk - .43 - rng() * .33) * 5) * (.77 + .21 * cos(t * 3 + j));
    circle(x, y, r, 0xfff1cd, al);
    if (r > 1.3) {
      circle(x, y, r * 3, 0xffdd94, al * .098);
      lin(x, y - r * 3, x, y + r * 3, .78, 0xffe7be, al * .51);
      lin(x - 2 * r, y, x + 2 * r, y, .78, 0xffe7be, al * .55);
    }
  }
  cairo_save(c);
  cairo_translate(c, boat, by);
  cairo_scale(c, .193 - .0023 * t, .193 - .0023 * t);
  cairo_rotate(c, .057 * sin(2 * t));
  cairo_push_group(c);
  vessel(.51);
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .82);
  cairo_restore(c);
  for (int j = 0; j < 99; j++) {
    double age = fmod(rng() + t * .179, 1.), q = t - age * 5.58, z = 1 + .013 * q;
    double x = 1342 - 12 * q / z + 15 / z, y = 484 + 33 / z + age * (j % 2 ? 5 : -3) + ran(.62);
    lin(x, y, x + 1 + rng() * 3, y + ran(.61), .83, 0xfffaeb, .49 * (1 - age));
  }
  for (int j = 0; j < 1050; j++) {
    // Consume every sample before testing occlusion so other ripples never change identity.
    double a = rng(), x = 1310 + ran(1210) + 9 * sin(j + t * 1.37),
           y = 490 + a * 388 + 2 * cos(j + t * 1.9);
    double len = 6 + rng() * 38, dy = ran(2), weight = rng() * 2 + .32;
    if (x >= W || x < 0)
      continue;
    double k = .04 + .37 * sat(1 - abs(x - boat) / 68) * (1 - a);
    double cover = 1. - (unsigned(chart[0][int(y)][int(x)]) >> 24) / 255.;
    lin(x, y, x + len, y + dy, weight, 0xfff5dc, cover * k * (.5 + .47 * sin(2.4 * t + j)));
  }
  if (light > 0) {
    for (int r = 88; r >= 4; r -= 2)
      circle(lx, ly, r, 0xffbd59, .087 * light * exp(-r * .036));
    circle(lx, ly, 5, 0xfff8d8, light);
    lin(lx - 16, ly, lx + 16, ly, 1.3, 0xfff4bf, light * .87);
  }
  end(sf);
  if (light > 0) {
    double theta = -.37 + .39 * smooth((t - 8.85) / 3.15);
    for (int y = 363; y < 807; y++)
      for (int x = 994; x < W; x++) {
        double u = (x - lx) * cos(theta) + (y - ly) * sin(theta),
               v = -(x - lx) * sin(theta) + (y - ly) * cos(theta);
        if (u <= 0)
          continue;
        double w = smooth((.109 - abs(v) / u) / .083);
        out[y][x] = col(out[y][x], 0xffe6ab, .49 * light * w * sat(1 - u / 870));
      }
  }
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      out[y][x] = dim(out[y][x], paper[y][x] + rand() % 4 - 2);
  fwrite(out, 1, sizeof(out), stdout);
}
int main(int argc, char **argv) {
  init();
  if (argc > 1) {
    t = atof(argv[1]);
    animate();
  } else
    for (int i = 0; i < 318; i++) {
      t = i / 24.;
      animate();
    }
}
