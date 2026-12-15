#include "../press.h"
int nameMask[N][M];
// Each of the 40 exposure frames deposits one complete pencil stroke.
constexpr int pencilFrames = 40;
float firstNormal = 1e6f, spacing;
void prepareHatching() {
  float last = -1e6f;
  for (int j = 299; j < 1339; j++)
    for (int i = 1080; i < 2200; i++)
      if (nameMask[j][i]) {
        float z = .5f * (i + 1.12f * j) + .65f * tiny[j][i];
        firstNormal = min(firstNormal, z);
        last = max(last, z);
      }
  spacing = (last - firstNormal) / (pencilFrames + 3.0f);
  firstNormal += 2.0f * spacing;
}
void render(float t) {
  Press key(true, 54 + t);
  float cut = smooth((t - 13.5) / 2.5);
  memcpy(pic, cut >= 1 ? art : before, sizeof pic);
  if (cut < 1)
    dispatch_apply(1040, dispatch_get_global_queue(0, 0), ^(size_t l) {
      int j = 299 + l;
      for (int i = 1080; i < 2880; i++) {
        float x = i * .5, y = j * .5, u = tiny[j][i], m = pigment[j][i], f = grain[j][i];
        bool cargo = x > 1100;
        float X = cargo ? 1296 : 802, Y = cargo ? 306 : 430;
        float r = (cargo ? 1400.f : 1000.f) - x + .24f * (y - Y) + 12 * u + 4 * m,
              angle = x - X + (Y - y) * 1.15;
        float erased =
            1 - smooth(cut * 11) *
                    smooth(((cargo ? 363 : 550) * cut - r - 43 + 5 * u + 3 * m + f * .42 + 8) / 32);

        C p = unpack(art[j][i]), b = unpack(before[j][i]);
        // Order by the offset perpendicular to the lines. No moving mask along the lines.
        float normal = x + 1.12f * y + .65f * u;
        int row = clamp(int(floorf((normal - firstNormal) / spacing + .5f)), 0, pencilFrames - 1);
        float stripe =
            cargo ? abs(remainderf(normal, 10.3f)) : abs(normal - (firstNormal + spacing * row));
        float pen = cargo ? float(t >= 6) : float(key.frame >= row);
        float blank = smooth((hypot((x - X) * .51f, y - Y) - 31) / 14);
        if (nameMask[j][i])
          b = mix(b, {169, 68, 42}, blank * pen * sat(1.38 - stripe) * (.63 + .038f * f));
        float halo = abs((cargo ? 363 : 550) * cut - r - 43 + 4 * u);
        if (nameMask[j][i] && cut > 0 && cut < 1)
          p = mix(p, ivory, .82 * smooth((42 - halo) / 30));
        pic[j][i] = pack(mix(p, b, erased));
      }
    });
  auto s =
      cairo_image_surface_create_for_data((unsigned char *)pic, CAIRO_FORMAT_RGB24, M, N, M * 4);
  c = cairo_create(s);
  cairo_scale(c, 2, 2);
  cairo_set_font_face(c, cairo_ft_font_face_create_for_ft_face(font, 0));
  cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
  float names = smooth((t - 2.2) / 1.2), old = smooth((2.35 - t) / 1.04);
  label(1480, 417, ".cargo", 31, 1.7, 0, old);
  label(837, 205, ".m2", 33, 2, 0, old);
  label(1480, 417, "Port Cargo", 30, 1.3, -.03, names);
  label(837, 205, "The Isle of Maven", 29, 1.45, -.08, names);
  float keep = (1 - smooth((t - 13.6) / .93)) * smooth((t - 3.1) / 1.47);
  label(1296, 293, "registry", 24, .9, 0, keep);
  label(1296, 318, "6.2 GB", 19, .8, 0, keep);
  label(802, 415, "repository", 28, 1.1, -.03, keep);
  label(802, 445, "18.4 GB", 22, .9, -.03, keep);
  if (cut > 0 && cut < 1)
    for (int j = 0; j < 2; j++)
      for (int i = 0; i < 377; i++) {
        float k = cut - .63 * (.5 + .5 * rnd(i, 300)), g = rnd(i, 141);
        if (k < 0)
          continue;
        double x = (j ? 1443 : 1043) + (j ? 41 : 64) * g - cut * (j ? 363 : 550) - k * 78,
               y = (j ? 307 : 431) + (j ? 55 : 113) * rnd(i, 3) + k * 88 * rnd(i, 4);
        line(x, y, x + 2 * rnd(i, 20), y + 1.6 * rnd(i, 22), 1 + .54 * rnd(i, 8),
             i % 4 ? ink : C{157, 77, 52},
             .64 * smooth(k * 15) * smooth((.84 - k) * 3) * smooth((1 - cut) * 4));
      }
  for (int i = 0; i < 1400; i++) {
    float x = 790 + 800 * rnd(i, 54), y = 451 + 450 * rnd(i, 89);
    if (alt[int(y * 2)][int(x * 2)] > 0 || nameMask[int(y * 2)][int(x * 2)])
      continue;
    float q = smooth((sin(t * 1.64 + i) + .70) / 1.7);
    line(x, y, x + 6 + 4 * rnd(i, 9), y - .7, .86, ivory, .41 * q);
  }
  float light = .48 + .47 * sin(2 * t);
  for (int i = 1; i < 20; i++) {
    cairo_arc(c, 479, 277, i, 0, 2 * pi);
    color({255, 225, 155}, .052 * light);
    cairo_fill(c);
  }
  ship(t);
  cairo_destroy(c);
  cairo_surface_destroy(s);
  dispatch_apply(H, dispatch_get_global_queue(0, 0), ^(size_t j) {
    for (int i = 0; i < W; i++) {
      C p = (unpack(pic[2 * j][2 * i]) + unpack(pic[2 * j][2 * i + 1]) +
             unpack(pic[2 * j + 1][2 * i]) + unpack(pic[2 * j + 1][2 * i + 1])) *
            .25;
      buf[j][i][0] = p.r;
      buf[j][i][1] = p.g;
      buf[j][i][2] = p.b;
    }
  });
  fwrite(buf, 1, sizeof buf, stdout);
}
int main(int argc, char **argv) {
  design();
  closed = true;
  build();
  details();
  memcpy(before, art, sizeof(art));
  for (int j = 0; j < N; j++)
    for (int i = 0; i < M; i++)
      nameMask[j][i] = (region[j][i] == 4 || region[j][i] == 5) && alt[j][i] >= 0;
  closed = false;
  build();
  details();
  prepareHatching();
  if (argc > 1)
    render(atof(argv[1]));
  else
    for (int i = 0; i < 624; i++)
      render(i / 24.);
  return 0;
}
