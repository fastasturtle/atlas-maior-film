#include "../terrain.h"
bool closed = false;
void design() {

  for (auto [x, y, w, h, k] : vector<Stone>{{602, 198, 134, 116},
                                            {1014, 188, 153, 95},
                                            {651, 681, 105, 143},
                                            {993, 720, 135, 118},
                                            {438, 327, 68, 31},
                                            {1384, 708, 130, 90},
                                            {1206, 51, 98, 38},
                                            {1270, 656, 94, 27}}) {
    for (int i = 1; i <= 38; i++) {
      int j = i + int(x);
      float l = rnd(j, 71), p = 1.1 + pow((rnd(j, 101) + 1) * .5, 4) * 19;
      float X = x + l * w, Y = y + h * rnd(j, 9) - l * w * .31f;
      if ((Y > 510 && Y < 619 && X < 647) || (X > 935 && Y > 93 && Y < 238))
        continue;
      stones.push_back({X, Y, p, p * (.56f + .26f * rnd(j, 17)), .35f + .47f * rnd(j, 142)});
    }
  }
}
float alt[N][M], distmap[N][M], grain[N][M], tiny[N][M];
unsigned art[N][M], pic[N][M];
unsigned char buf[H][W][3];
struct E {
  float d;
  int id;
};

E surface(float X, float Y) {
  float g = fb(X / 73 + 14, Y / 61, 7, .54), v = fb(X / 44, Y / 53, 6, .58);
  float x = X + g * 2.35, y = Y + v * 2;
  E e = {-2000, 0};
  auto put = [&](float d, int id) {
    if (d > e.d)
      e = {d, id};
  };

#include "terrain.inc"
  return e;
}
int region[N][M];
float pigment[N][M];
unsigned pack(C p) {
  return (unsigned)clamp(p.r, 0.f, 255.f) * 65536 + (unsigned)clamp(p.g, 0.f, 255.f) * 256 +
         (unsigned)clamp(p.b, 0.f, 255.f);
}
C unpack(unsigned x) {
  return {float(x >> 16 & 255), float(x >> 8 & 255), float(x & 255)};
}
cairo_t *c;
FT_Library lib;
FT_Face font;
void color(C p, double a = 1) {
  cairo_set_source_rgba(c, p.r / 255., p.g / 255., p.b / 255., a);
}
void line(float x, float y, float X, float Y, float w, C p = ink, float a = .65) {
  color(p, a);
  cairo_move_to(c, x, y);
  cairo_line_to(c, X, Y);
  cairo_set_line_width(c, w);
  cairo_stroke(c);
}
void label(float x, float y, const char *s, float size, float spacing, float angle = 0,
           float alpha = .95) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, angle);
  cairo_set_font_size(c, size);
  color({33, 55, 73}, alpha);
  auto run = [&](float dx, bool draw) {
    for (auto t = s; *t; t++) {
      char a[2] = {*t, 0};
      cairo_text_extents_t e;
      cairo_text_extents(c, a, &e);
      if (draw) {
        cairo_move_to(c, dx, size * .295);
        cairo_show_text(c, a);
      }
      dx += spacing + e.x_advance;
    }
    return dx;
  };
  run(-.5 * run(0, false), true);
  cairo_restore(c);
}
void build() {
  auto q = dispatch_get_global_queue(0, 0);
  dispatch_apply(N, q, ^(size_t j) {
    for (int i = 0; i < M; i++) {
      float x = i * .5, y = j * .5;
      E e = surface(x, y);
      alt[j][i] = e.d;
      region[j][i] = e.id;
      grain[j][i] = 4.9 * rnd(i, j) + 3.6 * n(x * .6, y * .62) +
                    2.4 * n((x + y * .6) * .22, y * .63) + 2 * fb(x / 16, y / 14, 4);
      tiny[j][i] = fb(x / 24 + 7, y / 31, 5, .64);
      pigment[j][i] = fb(x / 94, y / 91, 6, .62);
    }
  });
  for (int j = 0; j < N; j++)
    for (int i = 0; i < M; i++) {
      bool a = alt[j][i] >= 0;
      float d = 999;
      if (i)
        d = min(d, (alt[j][i - 1] >= 0) != a ? 0.f : distmap[j][i - 1] + .5f);
      if (j)
        d = min(d, (alt[j - 1][i] >= 0) != a ? 0.f : distmap[j - 1][i] + .5f);
      if (j && i)
        d = min(d, distmap[j - 1][i - 1] + .707f);
      if (j && i < M - 1)
        d = min(d, distmap[j - 1][i + 1] + .707f);
      distmap[j][i] = d;
    }
  for (int j = N - 1; j >= 0; j--)
    for (int i = M - 1; i >= 0; i--) {
      auto &d = distmap[j][i];
      if (i < M - 1)
        d = min(d, distmap[j][i + 1] + .5f);
      if (j < N - 1)
        d = min(d, distmap[j + 1][i] + .5f);
      if (i < M - 1 && j < N - 1)
        d = min(d, distmap[j + 1][i + 1] + .707f);
      if (i && j < N - 1)
        d = min(d, distmap[j + 1][i - 1] + .707f);
    }
  dispatch_apply(N, q, ^(size_t j) {
    for (int i = 0; i < M; i++) {
      float x = i * .5, y = j * .5, d = distmap[j][i], m = pigment[j][i], v = tiny[j][i];
      int id = region[j][i];
      C p = mix(water, {228, 234, 236}, .25 + .17 * fb(x / 297, y / 251, 4));
      if (alt[j][i] >= 0) {
        C shades[] = {{219, 228, 228}, {221, 226, 233}, {235, 226, 206},
                      {205, 216, 223}, {222, 222, 230}, {237, 233, 220}};
        p = id == 1   ? C{215, 213, 229}
            : id == 2 ? C{213, 217, 206}
            : id == 4 ? C{234, 223, 204}
            : id == 5 ? C{222, 218, 227}
            : id == 3 ? ivory
                      : shades[id % 6];
        float edge = expf(-d * .13f);
        p = mix(p, ivory, .74 * edge);
        p = mix(p, ink, .122 * edge + .022 * m);
        if (d < 22 && rnd(i, j * 9) > .983)
          p = mix(p, ink, .32);
      } else {
        float coastal = expf(-d * .059f);
        p = mix(p, C{245, 244, 237}, .55 * expf(-d * .15f));
        p = mix(p, C{81, 123, 147}, .21 * coastal + .025 * m);
        if (abs(d - 4.3 + .44 * v) < .37 && rnd(i, j) > -.7)
          p = mix(p, ink, .26);
        if (d < 18 && rnd(i, j) > .994)
          p = mix(p, ink, .48);
      }
      if (d < .68)
        p = mix(p, ink, clamp(.65f - .41f * d + .075f * v, .16f, .87f));
      float z = grain[j][i] + 3.45 * m + 1.95 * v;
      art[j][i] = pack(p + C{z, z, z});
    }
  });
}
void details() {
  auto s =
      cairo_image_surface_create_for_data((unsigned char *)art, CAIRO_FORMAT_RGB24, M, N, M * 4);
  c = cairo_create(s);
  cairo_scale(c, 2, 2);
  FT_Init_FreeType(&lib);
  FT_New_Face(lib, "/System/Library/Fonts/Supplemental/Baskerville.ttc", 2, &font);
  cairo_set_font_face(c, cairo_ft_font_face_create_for_ft_face(font, 0));
  cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
  // Broken contour hachures follow the local relief.
  auto ht = [](int x, int y) { return alt[clamp(y, 0, N - 1)][clamp(x, 0, M - 1)]; };
  for (int j = 6; j < N - 4; j += 7)
    for (int i = 5; i < M - 5; i += 5) {
      float d = distmap[j][i];
      if (alt[j][i] <= 0 || d < 1 || d > 35)
        continue;

      float x = i * .5 + rnd(i, j), y = j * .5 + rnd(j, i);
      float u = ht(i + 16, j) - ht(i - 16, j), v = ht(i, j + 16) - ht(i, j - 16), a = atan2(v, u);
      float light = .48 + .42 * sin(a - .9f);
      if (rnd(i, j + 32) > .35 + light * .4 - d * .054 + pigment[j][i] * .51)
        continue;
      float len = min(d, 3 + light * 8 + 3 * rnd(i, j - 2));
      cairo_move_to(c, x, y);
      for (float b = 0; b < len; b += .88) {
        float angle = a + .34 * sin(b * .3 + i * .012) + .047 * rnd(b * 34, j);
        x -= .88 * cos(angle);
        y -= .88 * sin(angle);
        if (x <= 1 || y <= 1 || x >= W - 1 || y >= H - 1 || ht(x * 2, y * 2) < .66)
          break;
        cairo_line_to(c, x, y);
      }
      color(ink, .14 + .18 * light);
      cairo_set_line_width(c, .56 + .22 * light);
      cairo_stroke(c);
    }

#include "relief.inc"
#include "houses.inc"
#include "seamarks.inc"
  cairo_destroy(c);
  cairo_surface_destroy(s);
}
#include "course.inc"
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
double boatYaw = direction(t) + .018 * sin(1.42 * t);
#include "../rigging.inc"
cairo_restore(c);
}

#include "timing.inc"
