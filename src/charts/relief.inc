cairo_push_group(c);
C tint[] = {{144, 177, 199}, {191, 175, 207}, {157, 183, 161},
            {221, 193, 142}, {172, 191, 187}, {212, 207, 193}};
for (auto u : cells) {
  double q = .29 + .18 * rnd(u.id, 19);
  color(tint[(u.id * 7 + u.id / 11) % 6], q);
  cairo_rectangle(c, u.x, u.y, u.w, u.h);
  cairo_fill_preserve(c);
  color(ink, .44);
  cairo_set_line_width(c, .73);
  cairo_stroke(c);
  if (u.w > 46 && u.h > 28 && u.id % 4 == 0) {
    for (int j = 0; j < 5; j++)
      line(u.x + 3, u.y + 4 + j * 2, u.x + 11 + j * 1.5, u.y + 4 + j * 2, .64, ink, .5);
  }
  if (u.w > 33 && u.h > 42 && u.id % 3 == 1) {
    for (int j = 1; j < 4; j++)
      line(u.x + j * u.w / 4, u.y, u.x + j * u.w / 4, u.y + u.h * .34, .54, ink, .42);
    line(u.x, u.y + u.h * .34, u.x + u.w, u.y + u.h * .34, .54, ink, .42);
  }
}
cairo_pop_group_to_source(c);
static unsigned char footprint[N][M];
for (int j = 0; j < N; j++)
  for (int i = 0; i < 720; i++)
    footprint[j][i] = alt[j][i] > 0 && j > 38 ? int(255 * smooth((distmap[j][i] - 1) / 5)) : 0;
auto stencil = cairo_image_surface_create_for_data(&footprint[0][0], CAIRO_FORMAT_A8, M, N, M);
auto pat = cairo_pattern_create_for_surface(stencil);
cairo_matrix_t mat;
cairo_matrix_init_scale(&mat, 2, 2);
cairo_pattern_set_matrix(pat, &mat);
cairo_mask(c, pat);
cairo_pattern_destroy(pat);
cairo_surface_destroy(stencil);
for (auto [ox, oy, span, peak, k] : vector<Stone>{{1495, 80, 170, 41, -.23},
                                                  {1544, 372, 124, 39, .32},
                                                  {731, 274, 98, 28, -.15},
                                                  {665, 168, 83, 42, -.49},
                                                  {1364, 822, 131, 28, -.23},
                                                  {563, 43, 122, 31, -.18}}) {
  for (int j = -span; j < span; j += 2) {
    float e = max(0.f, 1.f - abs(j / span)),
          h = peak * e * (.92 + .19 * cos(j * .071) + .15 * sin(j * .024) + .069 * rnd(j, 9));
    float x = ox + j, y = oy + k * j - h * .6;
    for (int side : {-1, 1}) {
      float l = side > 0 ? h : h * .51f;
      cairo_move_to(c, x, y);
      for (float b = 0; b < l; b += 1.3) {
        float X = x + side * (.43 * b + sin(.099 * b + j * .036) * b * .12) + rnd(j, b) * .43,
              Y = y + side * b;
        if (X < 0 || X >= W || Y < 0 || Y >= H || alt[int(Y * 2)][int(X * 2)] < 2)
          break;
        cairo_line_to(c, X, Y);
      }
      color(ink, side > 0 ? .48 : .23);
      cairo_set_line_width(c, .63 + .19 * rnd(j, 2));
      cairo_stroke(c);
    }
  }
}
