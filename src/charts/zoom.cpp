#include "map.h"
const C rust = {154, 58, 35};
double ease(double t) {
  t = clamp(t, 0., 1.);
  return t * t * t * (10 + t * (-15 + t * 6));
}
struct Rect {
  double x, y, w, h;
};
void plot(Rect r, C tint, double wash, double edge, double width) {
  cairo_rectangle(c, r.x, r.y, r.w, r.h);
  color(tint, wash);
  cairo_fill_preserve(c);
  color(ink, edge);
  cairo_set_line_width(c, width);
  cairo_stroke(c);
}
void lot(Rect r, int seed, int depth, double amount) {
  if (depth == 0 || r.h < 5 || r.w < 5) {
    C sw[] = {{145, 165, 171}, {242, 230, 197}, {195, 203, 213}, {194, 176, 154}, {172, 190, 154}};
    plot(r, sw[seed % 5], amount * (.17 + .12 * rnd(412, seed)), amount * .34, .24);
    return;
  }
  double w = .54 + .205 * rnd(435, seed);
  if (r.w > r.h) {
    lot({r.x, r.y, r.w * w, r.h}, seed * 2, depth - 1, amount);
    lot({r.x + r.w * w, r.y, r.w * (1 - w), r.h}, seed * 2 + 1, depth - 1, amount);
  } else {
    lot({r.x, r.y, r.w, r.h * w}, seed * 2, depth - 1, amount);
    lot({r.x, r.y + r.h * w, r.w, r.h * (1 - w)}, seed * 2 + 1, depth - 1, amount);
  }
}
unsigned char clip[N][M];
void nesting(double t) {
  double layers = ease((t - 1.05) / 1.57), labels = ease((t - 1.55) / .86),
         focus = ease((t - 4.08) / 1.02);
  cairo_push_group(c);
  double L = .08 + .92 * layers;
  plot({160, -12, 388, 444}, {201, 186, 219}, .16 * L, .58 * L, .69);
  plot({548, -12, 440, 293}, {232, 206, 152}, .38 * L, .51 * L, .69);
  plot({548, 281, 440, 153}, {134, 180, 167}, .34 * L, .51 * L, .69);
  for (int i = 0; i < 5; i++) {
    double q = (.05 + .95 * ease((t - 1.21 - .09 * i) / 1.30));
    switch (i) {
    case 0:
      lot({165, 100, 383, 44}, 37, 5, q);
      break;
    case 1:
      lot({548, 100, 74, 181}, 21, 5, q);
      break;
    case 2:
      lot({548, 373, 338, 53}, 9, 6, q);
      break;
    case 3:
      lot({165, 144, 63, 282}, 14, 6, q);
      break;
    case 4:
      lot({228, 367, 320, 59}, 49, 6, q);
      break;
    }
  }
  double detail = .14 * layers + .86 * focus;
  plot({228, 144, 320, 52}, ivory, .18 * detail, .55 * detail, .46);
  plot({228, 196, 254, 99}, {241, 207, 147}, (.035 + .265 * ease((t - 7.70) / .23)) * detail,
       .67 * detail, .50);
  lot({482, 196, 66, 99}, 38, 4, detail);
  plot({228, 295, 151, 72}, ivory, .23 * detail, .54 * detail, .45);
  plot({379, 295, 169, 72}, {142, 180, 173}, .27 * detail, .54 * detail, .45);
  for (int i = 0; i < 32; i++)
    line(228 + 10 * i, 196, 228 + 10 * i, 196 - (i % 5 == 0 ? 4 : 1.75), .36, ink, .76 * detail);
  cairo_pop_group_to_source(c);
  auto st = cairo_image_surface_create_for_data(&clip[0][0], CAIRO_FORMAT_A8, M, N, M);
  auto pat = cairo_pattern_create_for_surface(st);
  cairo_matrix_t mat;
  cairo_matrix_init_scale(&mat, 2, 2);
  cairo_pattern_set_matrix(pat, &mat);
  cairo_mask(c, pat);
  cairo_pattern_destroy(pat);
  cairo_surface_destroy(st);
  label(445, 255, "Projects   14.7 GB", 34, 2.1, -.01, 1 - ease((t - 1.04) / .76));
  label(355, 246, "Expedition   8.6 GB", 18.1, 1.08, -.013, labels * (1 - focus));
  label(691, 207, "Sketches   4.2 GB", 15.6, .68, -.013, labels * (1 - ease((t - 4.1) / .62)));
  label(685, 327, "Logs   1.9 GB", 15, .66, -.013, labels * (1 - ease((t - 4.1) / .62)));
  label(337, 124, "Projects   14.7 GB", 11.4, .48, 0, labels * .91);
  label(387, 170, "Expedition   8.6 GB", 13.6, .64, 0, focus);
  label(303, 331, "Journal", 11, .5, 0, focus);
  label(461, 331, "Routes", 11, .5, 0, focus);
  label(355, 246, "2.4 GB", 12, .57, 0, .68 * focus * (1 - ease((t - 7.46) / .25)));
}
void searchFor(double t) {
  double a = ease((t - .06) / 1.64), b = ease((t - 1.6) / .38);
  C red = rust;
  double x = 560 - 205 * a, y = 338 - 93 * ease((t - .35) / 1.35);
  double opacity = ease(t / .48) * (1 - b);
  for (int h = 0; h < 2; h++) {
    double r = (h ? 47 : 44) + 46 * (1 - b);
    double ang = t * .32 * (h ? 1 : -1);
    color(ink, .55 * opacity);
    cairo_set_line_width(c, h ? .34 : .53);
    cairo_arc(c, x, y, r, ang, ang + pi * 2);
    cairo_stroke(c);
    for (int i = 0; i < 60; i++) {
      double q = i * pi / 30 + ang, rx = cos(q), ry = sin(q);
      line(x + r * rx, y + r * ry, x + (r + (i % 5 ? 2 : 6)) * rx, y + (r + (i % 5 ? 2 : 6)) * ry,
           .42, ink, .77 * opacity);
    }
  }
  for (int i = 0; i < 4; i++) {
    double u = cos(i * pi / 2), v = sin(i * pi / 2);
    line(x + u * 3, y + v * 3, x + u * 1700, y + v * 1700, .37, ink, .52 * opacity);
  }
  cairo_save(c);
  cairo_translate(c, 355, 245);
  cairo_scale(c, .61, .61);
  cairo_translate(c, -443, -230);
#include "nib.inc"
  cairo_restore(c);
}
#include "sail.inc"
void frame(double real) {
  double t = real * .6;
  auto s =
      cairo_image_surface_create_for_data((unsigned char *)pic, CAIRO_FORMAT_RGB24, M, N, M * 4);
  c = cairo_create(s);
  double p = ease((real - 1.708) / 3.17), q = ease((real - 6.667) / 2.84);
  double z = 1 + .925 * p + 1.28 * q;
  double cx = 800 + (552 - 800) * p + (361 - 552) * q, cy = 450 + (271 - 450) * p + (244 - 271) * q;
  cairo_scale(c, 2, 2);
  cairo_translate(c, 800, 450);
  cairo_scale(c, z, z);
  cairo_translate(c, -cx, -cy);
  auto st =
      cairo_image_surface_create_for_data((unsigned char *)art, CAIRO_FORMAT_RGB24, M, N, M * 4);
  cairo_save(c);
  cairo_scale(c, .5, .5);
  cairo_set_source_surface(c, st, 0, 0);
  cairo_pattern_set_filter(cairo_get_source(c), CAIRO_FILTER_BILINEAR);
  cairo_pattern_set_extend(cairo_get_source(c), CAIRO_EXTEND_PAD);
  cairo_paint(c);
  cairo_restore(c);
  cairo_surface_destroy(st);
  static auto face = cairo_ft_font_face_create_for_ft_face(font, 0);
  cairo_set_font_face(c, face);
  cairo_font_options_t *fo = cairo_font_options_create();
  cairo_font_options_set_hint_style(fo, CAIRO_HINT_STYLE_NONE);
  cairo_font_options_set_hint_metrics(fo, CAIRO_HINT_METRICS_OFF);
  cairo_set_font_options(c, fo);
  cairo_font_options_destroy(fo);
  nesting(t);
  sail(real + 7.);
  if (t >= 6)
    searchFor(t - 6);
  cairo_surface_flush(s);
  cairo_destroy(c);
  cairo_surface_destroy(s);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      C p = (unpack(pic[2 * j][2 * i]) + unpack(pic[2 * j][2 * i + 1]) +
             unpack(pic[2 * j + 1][2 * i]) + unpack(pic[2 * j + 1][2 * i + 1])) *
            .25;
      buf[j][i][0] = p.r;
      buf[j][i][1] = p.g;
      buf[j][i][2] = p.b;
    }
  fwrite(buf, 1, sizeof buf, stdout);
}
int main(int argc, char **argv) {
  design();
  build();
  details(false);
  for (int j = 0; j < N; j++)
    for (int i = 0; i < M; i++)
      clip[j][i] =
          region[j][i] == 1 && alt[j][i] > 0
              ? int(255 * (1 - smooth((i * .5 - 370) / 140) * smooth((16 - distmap[j][i]) / 14)))
              : 0;
  if (argc > 1)
    for (int i = 1; i < argc; i++)
      frame(atof(argv[i]));
  else
    for (int i = 0; i < 480; i++)
      frame(i / 24.);
}
