// Coordinates in hull lengths along the deck. Foreshortening pulls the
// masthead towards the top of the chart, whatever the current heading.
struct Pt {
  double x, y;
};
auto at = [](Pt a, Pt b, double u) { return Pt{a.x + (b.x - a.x) * u, a.y + (b.y - a.y) * u}; };
auto cord = [](Pt a, Pt b, double width, double alpha) {
  line(a.x, a.y, b.x, b.y, width, ink, alpha);
};
const double heading = boatYaw;
double gust = sin(.96 * t) + .35 * sin(2.12 * t),
       trim = .32 + .053 * gust + .22 * (1 + sin(heading));
Pt mast{0, -6}, peak{-24 * sin(heading) + 2.5, -6 - 24 * cos(heading)};
Pt tack{0, -37}, fore = at(mast, peak, .88), sheet{-5.5, -9.6};
Pt gooseneck = at(mast, peak, .064),
   boom{gooseneck.x - 32 * sin(trim), gooseneck.y + 32 * cos(trim)};
cord(tack, peak, .78, .85);
cord(peak, {0, 31}, .65, .85);
cord(sheet, {-7, 14}, .59, .78);
cord(boom, {0, 26}, .77, .91);
auto cloth = [&](Pt A, Pt B, Pt H, C fill, double camber) {
  auto project = [&](double u, double v) {
    Pt p = at(at(A, B, u), H, v);
    double belly = (1 - v) * u * (1 - u) * 4;
    p.x -= camber * belly * (.8 + .2 * sin(pi * v));
    p.y += .31 * camber * belly;
    return p;
  };
  cairo_move_to(c, H.x, H.y);
  for (int j = 0; j <= 24; j++) {
    Pt p = project(j / 24., 0);
    cairo_line_to(c, p.x, p.y);
  }
  cairo_close_path(c);
  color(fill);
  cairo_fill_preserve(c);
  color(ink, .98);
  cairo_set_line_width(c, 1.05);
  cairo_stroke(c);
  for (int j = 1; j <= 6; j++) {
    double v = j / 7.;
    for (int l = 0; l <= 12; l++) {
      Pt p = project(l / 12., v);
      if (l)
        cairo_line_to(c, p.x, p.y);
      else
        cairo_move_to(c, p.x, p.y);
    }
    color(ink, .32);
    cairo_set_line_width(c, .45);
    cairo_stroke(c);
  }
  cord(H, at(A, H, .02), .67, .42);
};
cloth(tack, sheet, fore, {240, 228, 201}, 3.1 + .31 * gust);
cloth(gooseneck, boom, peak, {255, 250, 231}, 3.6 + .42 * gust);
cord(gooseneck, boom, 1.08, .94);
cord(mast, peak, 1.3, 1);
Pt tip = at(mast, peak, 1.1);
cord(peak, tip, 1.05, .94);
// The pennant starts at the truck, never at the clew or a spreader.
double wind = -.46 - heading + .08 * sin(t * 1.3);
cairo_save(c);
cairo_translate(c, tip.x, tip.y);
cairo_rotate(c, wind);
for (int j = 0; j < 2; j++)
  for (int k = 0; k <= 32; k++) {
    double u = (j ? 32 - k : k) / 32.;
    double y = (j ? 1 : -1) * 2.1 * (1 - u) +
               u * (1.9 * sin(u * 8.6 - t * 3.4) + .74 * sin(u * 13 - t * 5));
    if (!j && !k)
      cairo_move_to(c, 0, y);
    else
      cairo_line_to(c, u * 23, y);
  }
cairo_close_path(c);
color({175, 65, 47});
cairo_fill(c);
cairo_restore(c);
