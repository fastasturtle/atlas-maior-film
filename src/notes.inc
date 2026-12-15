void pathNote(double t, bool maven) {
  const double begin = maven ? 63.04 : 54.08;
  const double opacity = show(t, begin, maven ? 67.84 : 57.47, .45);
  if (opacity <= 0)
    return;
  double reveal = ease((t - begin - .14) / .58);
  const double ax = maven ? 733 : 1306, ay = maven ? 465 : 267;
  const double bx = maven ? 612 : 1280, by = maven ? 568 : 161;
  const double x = maven ? 454 : 1129;
  cairo_save(c);
  cairo_push_group(c);
  auto wash = cairo_pattern_create_radial(x, by, 0, x, by, 245);
  cairo_pattern_add_color_stop_rgba(wash, 0, .96, .96, .92, .89 * reveal);
  cairo_pattern_add_color_stop_rgba(wash, .55, .96, .96, .92, .72 * reveal);
  cairo_pattern_add_color_stop_rgba(wash, 1, .96, .96, .92, 0);
  cairo_save(c);
  cairo_translate(c, 0, by * .54);
  cairo_scale(c, 1, .46);
  cairo_set_source(c, wash);
  cairo_paint(c);
  cairo_restore(c);
  cairo_pattern_destroy(wash);
  cairo_arc(c, ax, ay, 5, 0, 2 * M_PI);
  col(paper, .94);
  cairo_fill_preserve(c);
  col(black, .91);
  cairo_set_line_width(c, 1);
  cairo_stroke(c);
  cairo_arc(c, ax, ay, 2.4, 0, 2 * M_PI);
  col(red);
  cairo_fill(c);
  const double r = ease((t - begin) / .46);
  line(ax, ay, ax + (bx - ax) * r, ay + (by - ay) * r, 1.3, black, .82);
  line(bx, by, bx + (x - 151 - bx) * reveal, by, 1.2, black, .79);
  line(bx, by, bx + (x + 151 - bx) * reveal, by, 1.2, black, .79);
  txt(x, by - 13, maven ? "Maven repository" : "Cargo registry", 2, 35, black, true, .94 * reveal);
  txt(x, by + 33, maven ? "Downloaded Maven libraries" : "Downloaded Rust crates", 1, 25, black,
      true, .92 * reveal);
  txt(x, by + 64, maven ? "~/.m2/repository" : "~/.cargo/registry", 0, 20, black, true,
      .79 * reveal);
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, opacity);
  cairo_restore(c);
}
