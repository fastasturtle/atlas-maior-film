float a = smooth((x - 254) / 342), k = g * (2 + 16 * a) + v * (1 + 7 * a);
float edge = 826 + 54 * sin(y * .0102f) + 18 * sin(y * .036f) + k;
// The cadastral grid is inland. The same coast clips the scan and all zoom levels.
float blend = smooth((x - 302) / 115);
float grain = fb(X / 28.f + 24, Y / 21.f, old ? 2 : 6, .56);
float north = 100 + 25 * sin(.0157 * x - .28) + 17 * sin(.029 * x + 1.6) + 21 * g + 9 * grain;
float south = 787 - 38 * sin(.013 * x + .87) + 11 * sin(.035 * x) + 16 * v - 13 * g + 7 * grain;
float upland = min(y - (100 + (north - 100) * blend), 803 + (south - 803) * blend - y);
// Rounded tips of the headlands, with a chain of narrow, off-axis skerries.
float head = 752 + 48 * sin(y * .028) + 19 * v + 9 * grain;
float foot = 786 + 33 * sin(y * .041) + 28 * g + 7 * grain;
float taper = smooth((230 - y) / 85), heel = smooth((y - 645) / 110);
float limit = edge + taper * (head - edge) + heel * (foot - edge);
float west = smooth((x - 166) / 201);
float northEdge = 62 + 14 * sin(.022f * x) + 16 * g + 7 * v;
float southEdge = 813 + 19 * cos(.019f * x) + 14 * g + 8 * v;
float surface = min(y - northEdge, southEdge - y);
float d = min(surface * (1 - west) + upland * west, limit - x);
d = max(d, max(cap(x, y, 662, 114, 106, 47, .31) + k * .77f,
               cap(x, y, 703, 753, 116, 43, .32) + k * .73f));
d = max(d, max(cap(x, y, 782, 266, 135, 58, .26) + k, cap(x, y, 790, 632, 116, 69, .37) + k));
put(d, (x < 165 || y < 100 && x < 304 || y > 803 && x < 250) ? 3 : (y < 426 ? 1 : 2));
if (x > 312 && x < 960) {
  float r = max({cap(x, y, 818, 53, 43, 12, .46), cap(x, y, 631, 36, 25, 9, .31),
                 cap(x, y, 830, 738, 56, 13, .44), cap(x, y, 762, 858, 53, 11, .4),
                 cap(x, y, 873, 807, 35, 13, .5)});
  put(r + v * 3 + grain * 3.1, 3);
}
put(max(cap(x, y, 440, -90, 299, 105, .08), cap(x, y, 86, -108, 255, 86, -.14)) + 21 * g + 8 * v,
    3);
put(max(cap(x, y, 1565, -98, 493, 235, .35),
        max(cap(x, y, 1484, 102, 254, 96, .43), cap(x, y, 1274, 208, 122, 32, .32))) +
        16 * g + 9 * v,
    3);
put(max(cap(x, y, 1565, 381, 215, 95, -.35), cap(x, y, 1441, 332, 205, 36, -.21)) + 16 * g + 8 * v,
    3);
put(max(cap(x, y, 1559, 936, 351, 165, .35), cap(x, y, 1305, 825, 178, 41, .25)) + 19 * g + 8 * v,
    3);
put(cap(x, y, 540, 963, 344, 74, .12) + 21 * g + 8 * v, 3);
if (!old && X > 692)
  for (auto &o : stones) {
    float dx = X - o.x, dy = Y - o.y;
    if (abs(dx) < o.w + 7 && abs(dy) < o.h + 25)
      put(cap(X, Y, o.x, o.y, o.w, o.h, o.k) + v * min(o.h * .38f, 4.f) + g * 1.35 +
              1.68 * fb(X / 9, Y / 8, 4),
          3);
  }
