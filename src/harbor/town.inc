// A crooked road from the warehouses to the residential terrace.
auto road = [&](double X, double Y, double a, double b, double d, double e, double f, double g) {
  for (int i = 0; i < 2; i++) {
    cairo_move_to(c, X, Y);
    cairo_curve_to(c, a, b, d, e, f, g);
    color(i ? ivory : ink, i ? .88 : .26);
    cairo_set_line_width(c, i ? 2.75 : 4.15);
    cairo_stroke(c);
  }
};
road(1430, 390, 1410, 359, 1471, 339, 1460, 315);
road(1460, 315, 1446, 267, 1517, 248, 1522, 188);
road(1460, 315, 1510, 305, 1560, 346, 1600, 320);
road(1352, 487, 1435, 473, 1514, 515, 1541, 489);
road(1541, 489, 1567, 465, 1585, 433, 1615, 434);
road(1521, 497, 1501, 551, 1447, 538, 1436, 576);
road(1436, 576, 1428, 608, 1473, 645, 1537, 674);
road(1436, 576, 1401, 594, 1381, 625, 1289, 617);
auto jetty = [&](double x, double y, double length, double w, double angle, bool end) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, angle);
  for (int k = 0; k < 6; k++)
    line(0, 4 + k, -length, 4 + k, w, ink, .049);
  line(0, 0, -length, 0, w + 1.6, ink, .87);
  line(0, 0, -length, 0, w, stone, 1);
  for (int q = 0; q < length; q += 4) {
    line(-q, -w * .44, -q, w * .44, .52);
    if (q % 20 == 0) {
      line(-q, -w * .5 - 4, -q, -w * .44, 2);
      line(-q, w * .5 - 4, -q, w * .65, 2);
    }
  }
  if (end) {
    line(-length, -w * 2, -length, w * 2, w + 1.6);
    line(-length, -w * 2, -length, w * 2, w, stone, 1);
  }
  cairo_restore(c);
};
jetty(1376, 401, 65, 6, -.38, false);
jetty(1352, 487, 85, 9, .087, true);
jetty(1406, 589, 68, 6, .36, false);
jetty(1289, 617, 56, 5, .52, false);
auto house = [&](double x, double y, double w, double h, float rot, int k) {
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, rot);
  cairo_scale(c, w, h);
  hut(0, 0, 1, 0, k);
  if (k % 3 == 0) {
    line(-3, -12, -3, -18, 2.2, ink, .9);
    line(-3, -17, -3, -16, 1, ivory, .82);
  }
  cairo_restore(c);
};
house(1442, 375, .74, .72, -.37, 4);
house(1464, 362, .82, .98, -.25, 1);
house(1488, 357, .77, .57, -.19, 7);
house(1524, 353, 1.21, .86, .27, 6);
house(1506, 303, 1.27, .77, .12, 4);
house(1477, 303, .59, .63, .23, 5);
house(1467, 282, .62, .56, .4, 17);
house(1553, 318, .72, .95, .05, 12);
house(1519, 280, .73, .68, -.53, 7);
house(1484, 246, .54, .73, .4, 4);
house(1410, 477, 1.26, .94, .18, 2);
house(1441, 481, .78, .85, .08, 4);
house(1470, 482, .91, .66, .16, 7);
house(1436, 514, 1.17, .73, -.03, 4);
house(1499, 527, .87, .94, .36, 9);
house(1518, 568, .71, .67, .24, 10);
house(1466, 572, .68, .67, -.29, 1);
house(1370, 643, .76, .63, -.69, 1);
house(1407, 630, .87, .87, -.35, 4);
house(1430, 642, .55, .72, .28, 8);
house(1473, 620, .68, .57, .45, 1);
house(1484, 639, .53, .74, .69, 3);
house(1538, 650, 1.0, .62, .19, 1);
house(1559, 610, .67, .62, -.43, 4);
house(1550, 525, .78, .93, -.33, 1);
house(1568, 513, .62, .81, -.48, 1);
// Bell tower beside the market.
poly(ivory, {{1491, 380}, {1491, 355}, {1502, 355}, {1502, 380}});
poly(stone, {{1502, 380}, {1502, 355}, {1506, 351}, {1506, 377}});
poly(blue, {{1489, 356}, {1498, 332}, {1507, 353}, {1503, 356}});
line(1498, 334, 1498, 328, 1);
line(1496, 331, 1500, 331, .86);
line(1497, 360, 1497, 364, 2);
line(1496, 373, 1496, 380, 3);
for (int k = 0; k < 2; k++) {
  float x = k ? 1327 : 1290, y = k ? 502 : 445;
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_rotate(c, -.36 + .19 * k);
  cairo_scale(c, .71 + .12 * k, .76 + .14 * k);
  poly(ivory, {{-18, 0}, {-12, -4}, {8, -5}, {16, -2}, {16, 2}, {8, 4}, {-10, 4}});
  line(-11, 0, 10, 0, .9);
  line(-3, -8, -3, 4, .8);
  cairo_restore(c);
}
