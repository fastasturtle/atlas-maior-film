void house() {
  constexpr int ink = 0x203949;
  cairo_save(c);
  cairo_translate(c, 813, 332);
  // Opaque stone footings beneath both buildings.
  m(-36, 27);
  l(91, 27);
  l(100, 58);
  l(-42, 58);
  paint(0x899aa4, 1.3, ink);
  m(-31, 42);
  l(-16, -121);
  l(16, -121);
  l(31, 42);
  paint(0xf4efe4, 1.54, ink);
  m(-31, 42);
  l(-16, -121);
  l(3, -121);
  l(-4, 42);
  fill(0x8c989e, .75);
  cairo_save(c);
  cairo_translate(c, 0, -14);
  for (int i = 0; i < 45; i++) {
    double j = i * 3.2 - 105;
    lin(-16 - (j + 105) * .094, j, ran(16), j + ran(.85), .66, ink, .36);
  }
  m(-17, -98);
  l(17, -98);
  l(19, -78);
  l(-19, -78);
  fill(0x9f4e3e, .86);
  rect(-24, -110, 48, 5, ink);
  for (int i = -24; i <= 24; i += 4)
    lin(i, -121, i, -110, 1.04, ink, .93);
  lin(-25, -121, 25, -121, 1.26, ink, .93);
  rect(-14, -144, 28, 33, ink);
  rect(-10, -142, 21, 28, 0xffdb94);
  for (int a = -10; a < 13; a += 7)
    lin(a, -142, a, -114, 1.1, ink, .88);
  m(-19, -144);
  b(-15, -149, -1, -150, 0, -161);
  b(5, -151, 14, -151, 19, -144);
  fill(ink);
  lin(0, -159, 0, -181, 1.16, ink);
  circle(0, -161, 2.6, ink, .97);
  cairo_restore(c);
  for (int j : {-80, -46, -12}) {
    rect(-2, j, 9, 15, ink);
    lin(2.5, j, 2.5, j + 15, .56, P, .59);
    lin(-2, j + 7, 7, j + 7, .7, P, .59);
  }
  m(24, 41);
  l(24, 0);
  l(87, 0);
  l(87, 41);
  paint(0xdcd9cc);
  m(18, 0);
  l(34, -17);
  l(76, -17);
  l(93, 0);
  fill(0x935843);
  for (int i = 39; i < 85; i += 17)
    rect(i, 8, 7, 13, ink);
  cairo_restore(c);
}
