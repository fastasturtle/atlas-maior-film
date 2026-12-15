// Windswept granite ridges. Two slopes, lit from upper left.
for (auto [ox, oy, span, peak, k] : vector<Stone>{{1455, 58, 252, 84, -.25},
                                                  {1456, 146, 168, 49, -.34},
                                                  {1278, 152, 146, 67, -.23},
                                                  {1437, 345, 200, 53, .13},
                                                  {1536, 423, 162, 94, .20},
                                                  {1440, 832, 220, 68, -.14},
                                                  {1370, 891, 132, 51, -.16},
                                                  {712, 567, 156, 53, .04},
                                                  {574, 595, 100, 27, -.23},
                                                  {583, 717, 159, 38, -.2},
                                                  {262, 754, 90, 27, -.20},
                                                  {550, 285, 70, 37, -.31},
                                                  {666, 203, 104, 35, -.65},
                                                  {601, 165, 68, 34, -.53},
                                                  {86, 66, 59, 25, -.11}}) {
  auto crest = [=](float j) {
    return oy + k * j -
           peak * max(0.f, 1.f - abs(j / span)) * (.25f + .46f * fb(j / 24 + 23, oy / 67, 6, .54));
  };
  for (float j = -span; j < span; j += 1.95) {
    float X = ox + j, Y = crest(j),
          Ht = peak * max(0.f, 1.f - abs(j / span)) * (.54f + .44f * fb(j / 16, ox / 117, 6, .56));
    auto outside = [](float x, float y) {
      if (x < 2 || y < 2 || x >= W - 2 || y >= H - 2)
        return true;
      int i = int(x * 2), l = int(y * 2);
      return alt[l][i] < 1 || region[l][i] > 3;
    };
    if (outside(X, Y) || (X < 638 && Y > 646 && Y < 697) || (X < 520 && Y > 177 && Y < 226))
      continue;
    float slope = crest(j + 2) - Y, shade = .5 + .5 * tanh(slope * .74f);
    if (rnd(j + span, oy) < .76)
      line(X, Y, X + 2, Y + slope, .61, ink, .43);
    for (int side : {-1, 1}) {
      float l = side > 0 ? Ht : (.46f * Ht);
      float start = side > 0 ? 0 : 3;
      float shear = .58 + .33 * sin(j * .052f) + .17 * fb(j / 47, oy / 100, 4);
      float d = .11f + rnd(X * 2, Y) * .07f;
      for (float b = start; b < l; b += 1.75f) {
        float x = X + side * b * (shear + .095f * sin(b * .108f + j * .059f)) + .42 * rnd(X, b * 2);
        float y = Y + side * b + .37 * rnd(b, X);
        if (outside(x, y))
          break;
        float fac = 1.f - b / l;
        if (b > start) {
          color(ink, fac * (d + (side > 0 ? .30f : .045f) + shade * .19f));
          cairo_set_line_width(c, .37 + .51 * fac);
          cairo_line_to(c, x, y);
          cairo_stroke(c);
        }
        cairo_move_to(c, x, y);
      }
      cairo_new_path(c);
    }
  }
}
