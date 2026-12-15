#include "map.h"
#include "sail.inc"
constexpr int F = 4096, R = 1024;
float fogMap[R][F];
struct Pixel {
  C start, finish;
  float gust, flow, ridge, fibre;
};
Pixel plane[H][W];
void atmosphere() {
  auto q = dispatch_get_global_queue(0, 0);
  dispatch_apply(R, q, ^(size_t j) {
    for (int i = 0; i < F; i++) {
      float u = i * .004, v = j * .009f;
      float g = fb(u + 9, v, 5, .52);
      fogMap[j][i] = fb(u + g * .27f, v + .36 * g + 1, 7, .55);
    }
  });
  dispatch_apply(H, q, ^(size_t j) {
    for (int i = 0; i < W; i++) {
      int x = i * 2, y = j * 2;
      C a = {0, 0, 0}, b = a;
      for (int k = 0; k < 4; k++) {
        a = a + unpack(before[y + k / 2][x + k % 2]) * .25f;
        b = b + unpack(art[y + k / 2][x + k % 2]) * .25f;
      }
      float m = pigment[y][x], v = tiny[y][x], f = grain[y][x];
      float gust = .43 + i * .00214f + j * .00048f + .28f * fb(i * .0023f, j * .0052f, 4, .56f) +
                   .074 * m + .036 * v;
      float flow = gust + .32f + .064f * v + .08f * m + .002f * f;
      C raw = mix({246, 241, 231}, mix(a, {168, 133, 100}, .12f), .79f);
      float strength = sat((203 - b.g) / 105.f);
      plane[j][i] = {raw, b, gust, flow, strength, f};
    }
  });
}
void render(float t) {
  auto q = dispatch_get_global_queue(0, 0);
  dispatch_apply(H, q, ^(size_t j) {
    for (int i = 0; i < W; i++) {
      const Pixel &p = plane[j][i];
      float x = 2100 + i - 298 * t, y = 96 + j - 11 * t;
      int X = x, Y = y;
      float rx = x - X, ry = y - Y;
      float f = ((1 - rx) * fogMap[Y][X] + rx * fogMap[Y][X + 1]) * (1 - ry) +
                ((1 - rx) * fogMap[Y + 1][X] + rx * fogMap[Y + 1][X + 1]) * ry;
      float w = t - p.flow;
      float line = smooth((w + .012f) * 10.2f);
      float pigment = smooth((w - .03f) * 2.87f);
      C fresh = mix(p.start, p.finish, pigment + (line - pigment) * p.ridge);
      float wet = smooth((w + .13f) * 4.7f) * smooth((.48f - w) * 2.48f);
      fresh = mix(fresh, {41, 96, 124}, wet * (.21f + .15f * p.ridge));
      float density = sat(.37f + .44f * f) * smooth((p.gust - t + .17f + .47f * f) * 1.24f);
      C out = mix(fresh, C{250, 248, 241}, density);
      float z = .48f * p.fibre * density;
      buf[j][i][0] = clamp(out.r + z, 0.f, 255.f);
      buf[j][i][1] = clamp(out.g + z, 0.f, 255.f);
      buf[j][i][2] = clamp(out.b + z, 0.f, 255.f);
    }
  });
  double clock = t * 28. / 24.;
  auto surface =
      cairo_image_surface_create_for_data((unsigned char *)pic, CAIRO_FORMAT_RGB24, M, N, M * 4);
  c = cairo_create(surface);
  cairo_scale(c, 2, 2);
  for (int j = 0; j < N; j++)
    for (int i = 0; i < M; i++) {
      auto p = buf[j / 2][i / 2];
      pic[j][i] = p[0] * 65536 + p[1] * 256 + p[2];
    }
  cairo_surface_mark_dirty(surface);
  cairo_push_group(c);
  sail(clock);
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .71 + .29 * smooth(clock / 2.3));
  cairo_surface_flush(surface);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      C p = (unpack(pic[2 * j][2 * i]) + unpack(pic[2 * j][2 * i + 1]) +
             unpack(pic[2 * j + 1][2 * i]) + unpack(pic[2 * j + 1][2 * i + 1])) *
            .25;
      buf[j][i][0] = p.r;
      buf[j][i][1] = p.g;
      buf[j][i][2] = p.b;
    }
  cairo_destroy(c);
  cairo_surface_destroy(surface);
  fwrite(buf, 1, sizeof buf, stdout);
}
int main(int argc, char **argv) {
  design();
  old = true;
  build();
  details(true);
  memcpy(before, art, sizeof(art));
  old = false;
  build();
  details(true);
  atmosphere();
  if (argc > 1)
    render(atof(argv[1]));
  else
    for (int i = 0; i < 168; i++)
      render(i / 28.);
}
