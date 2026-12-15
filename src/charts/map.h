#pragma once
#include "../terrain.h"
struct Cell {
  float x, y, w, h;
  int id;
};
vector<Cell> cells;
void divide(float x, float y, float w, float h, int seed, int depth) {
  if (!depth || min(w, h) < 14) {
    cells.push_back({x, y, w, h, seed});
    return;
  }
  float p = .49 + .18 * rnd(seed, 89);
  if (w > h) {
    divide(x, y, w * p, h, seed * 2, depth - 1);
    divide(x + w * p, y, w * (1 - p), h, seed * 2 + 1, depth - 1);
  } else {
    divide(x, y, w, h * p, seed * 2, depth - 1);
    divide(x, y + h * p, w, h * (1 - p), seed * 2 + 1, depth - 1);
  }
}
bool old = false;
void design() {
  divide(-20, 0, 185, 158, 17, 5);
  divide(-20, 158, 185, 131, 43, 3);
  divide(-20, 289, 185, 137, 19, 6);
  divide(-20, 426, 185, 241, 51, 4);
  divide(-20, 667, 185, 235, 35, 6);
  divide(165, 0, 139, 100, 31, 4);
  divide(165, 803, 85, 110, 12, 3);
  for (auto [x, y, w, h, k] : vector<Stone>{{934, 245, 101, 93},
                                            {1171, 108, 377, 159},
                                            {1390, 413, 200, 62},
                                            {940, 799, 215, 74},
                                            {1156, 739, 76, 45},
                                            {1104, 299, 87, 46}}) {
    for (int i = 1; i <= 56; i++) {
      int j = i + int(x);
      float l = rnd(j, 71), p = 1.2 + pow((rnd(j, 101) + 1) * .5, 4) * 28;
      stones.push_back(
          {x + l * w, y + h * rnd(j, 9) - l * w * .31f, p, p * (.4f + .17f * rnd(j, 17)), .34f});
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
  if (old) {
    float w = X;
    X += 33 * sin(.012f * Y + w * .004) + 20;
    Y += 24 * cos(.012f * w + Y * .006f);
  }
  float g = fb(X / 73 + 14, Y / 61, old ? 2 : 7, .54), v = fb(X / 44, Y / 53, old ? 2 : 6, .58);
  float x = X + g * 2.35, y = Y + v * 2;
  E e = {-2000, 0};
  auto put = [&](float d, int id) {
    if (d > e.d)
      e = {d, id};
  };
#include "mainland.inc"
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
  color({44, 65, 81}, alpha * .77);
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
      C p = mix(water, {231, 232, 236}, .25);
      if (alt[j][i] >= 0) {
        C shades[] = {{219, 228, 228}, {221, 226, 233}, {235, 226, 206},
                      {205, 216, 223}, {222, 222, 230}, {237, 233, 220}};
        p = id == 1   ? C{215, 213, 229}
            : id == 2 ? C{213, 217, 206}
            : id == 4 ? C{234, 223, 204}
            : id == 3 ? ivory
                      : shades[id % 6];
        float edge = expf(-d * .13f);
        if (id < 4) {
          float coast = smooth((x - 375) / 168);
          float foreshore = coast * (1 - smooth((d - 3 + v * 2.7) / 17));
          p = mix(p, ivory, max(.74f * edge, .88f * foreshore));
        }
        p = mix(p, ink, .122 * edge + .022 * m);
        if (d < 22 && rnd(i, j * 9) > .983 && id < 4)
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
      if (d < .72)
        p = mix(p, ink, clamp(.71f - .48f * d + .092f * v, .16f, .88f));
      if (!old && id < 4 && alt[j][i] >= 0 && d < 118) {
        float q = sat(1.f - d / 101.f + .16 * m);
        if (id == 3 || (x > 382 && y > 65)) {
          float R = fb((x + .7 * y) / 116.f, (y - .2 * x) / 38.f, 6, .58);
          float shadow = smooth((R + .41f) * 1.13f);
          p = mix(p, ivory, q * .45);
          p = mix(p, {57, 99, 127}, .157 * q * shadow);
        }
      }
      if (!old && alt[j][i] > 0 && (id == 1 || id == 2 || id == 4) && i > 1 && j > 1 &&
          (region[j][i - 2] != id || region[j - 2][i] != id))
        p = mix(p, ink, .31);
      float z = grain[j][i] + 3.45 * m + 1.95 * v;
      art[j][i] = pack(p + C{z, z, z});
    }
  });
}
void details(bool showProjects) {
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
      if (alt[j][i] <= 0 || d < 1 || d > 35 || region[j][i] > 3)
        continue;
      if (i < 720 && region[j][i] < 3 && d > 7)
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
  if (!old) {
#include "relief.inc"
#include "peaks.inc"
  }
  for (int k = 0; k < 4; k++) {
    double dash[] = {1.75, 4.1};
    cairo_set_dash(c, dash, 2, 0);
    bool started = false;
    for (int y = -2; y < H + 3; y++) {
      float x = 719 + k * 121 + 234 * sin(y * .006 - 2.09) + 39 * sin(y * .011 + k * .8) +
                k * 27 * sin(y * .004 + .6);
      if (x < 0 || x >= W || y < 0 || y >= H || alt[2 * y][int(x * 2)] > 0 ||
          distmap[2 * y][int(x * 2)] < 23) {
        started = false;
        continue;
      }
      if (started)
        cairo_line_to(c, x, y);
      else
        cairo_move_to(c, x, y);
      started = true;
    }
    cairo_set_line_width(c, .8);
    color(ink, .56);
    cairo_stroke(c);
  }
  cairo_set_dash(c, nullptr, 0, 0);
  for (int j = 40; j < H; j += 122)
    for (int i = 120; i < W; i += 141) {
      int x = i + 42 * rnd(i, j), y = j + 33 * rnd(j, i);
      if (x < 1 || x >= W || y < 1 || y >= H || alt[y * 2][x * 2] > 0 ||
          distmap[y * 2][x * 2] < 32 || ((x < 1210 && y > 326 && y < 655)))
        continue;
      char str[10];
      snprintf(str, 10, "%d", int(min(21.f, distmap[y * 2][x * 2] * .078f + 2)));
      label(x, y, str, 21, 1, -.06, .76);
    }
  if (!old) {
    int end = 350;
    while (end < W - 2 && alt[852][end * 2] > 0)
      end++;
    line(165, 426, end - 5, 426, .98, ink, .73);
    for (int i = 0; i < 60; i++)
      line(168 + 9 * i, 426, 168 + 9 * i, 426 - (i % 5 == 0 ? 6 : 2), .59, ink, .46);
    if (showProjects)
      label(445, 255, "Projects   14.7 GB", 34, 2.1, -.01);
    label(392, 562, "Library   17.2 GB", 36, 2.7, .01);
  } else {
    label(316, 213, "XIV", 23, 3, -.05, .68);
    label(454, 646, "XVI", 27, 3, .07, .63);
  }
  cairo_destroy(c);
  cairo_surface_destroy(s);
}
