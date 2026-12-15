for (int k = 0; k < 8; k++) {
  double dash[] = {1.25, 4.4};
  cairo_set_dash(c, dash, 2, 0);
  bool started = false;
  for (int y = 0; y < H; y++) {
    float x = 210 + k * 128 + 108 * sin(y * .006 - 2.09) + 39 * sin(y * .011 + k * .8) +
              k * 11 * sin(y * .004 + .6);
    if (x < 0 || x >= W || alt[2 * y][int(x * 2)] > 0 || distmap[2 * y][int(x * 2)] < 31 ||
        (x < 270 && y < 273)) {
      started = false;
      continue;
    }
    if (started)
      cairo_line_to(c, x, y);
    else
      cairo_move_to(c, x, y);
    started = true;
  }
  cairo_set_line_width(c, .86);
  color(ink, .52);
  cairo_stroke(c);
}
cairo_set_dash(c, nullptr, 0, 0);
for (int j = 62; j < H; j += 131)
  for (int i = 78; i < W; i += 147) {
    int x = i + 42 * rnd(i, j), y = j + 33 * rnd(j, i);
    if (x < 1 || x >= W || y < 1 || y >= H || alt[y * 2][x * 2] > 0 || distmap[y * 2][x * 2] < 45 ||
        (x < 270 && y < 265) || (x > 360 && y > 294 && y < 526) || x > 1150)
      continue;
    char str[10];
    snprintf(str, 10, "%d", int(min(47.f, distmap[y * 2][x * 2] * .078f + 2)));
    label(x, y, str, 19, 1, -.06, .68);
  }
cairo_save(c);
cairo_translate(c, 158, 150);
cairo_rotate(c, .11);
for (int i = 0; i < 16; i++) {
  line(0, 0, 1880, 0, .53, ink, .126);
  float length = i % 2 ? 34 : i % 4 ? 53 : 83;
  cairo_move_to(c, 0, 0);
  cairo_line_to(c, 0, -6);
  cairo_line_to(c, length, 0);
  cairo_close_path(c);
  color(ink, .66);
  cairo_fill(c);
  line(length, 0, 0, 6, .79, ink, .7);
  cairo_rotate(c, pi / 8);
}
for (int r : {21, 49, 56, 60, 62}) {
  cairo_arc(c, 0, 0, r, 0, pi * 2);
  color(ink, .66);
  cairo_set_line_width(c, r == 60 ? 1 : .6);
  cairo_stroke(c);
}
for (int i = 0; i < 120; i++) {
  line(i % 5 ? 58 : 56, 0, 60, 0, .61);
  cairo_rotate(c, pi / 60);
}
label(0, -95, "N", 18, 0);
label(-98, 0, "W", 15, 0);
label(96, 0, "E", 15, 0);
label(0, 95, "S", 16, 0);
cairo_restore(c);
