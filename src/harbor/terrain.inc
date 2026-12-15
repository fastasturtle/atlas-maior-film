// Tidal channels and a long ridge run NE–SW across this coast.
float k = 13 * g + 6 * v, ch = fb(X / 29 + 7, Y / 20, 6, .58) * 6;
float top = max({cap(x, y, 819, 179, 191, 133, .25), cap(x, y, 947, 121, 161, 66, .26),
                 cap(x, y, 738, 98, 87, 56, -.11), cap(x, y, 685, 238, 114, 49, .31),
                 cap(x, y, 869, 280, 113, 49, .39), cap(x, y, 986, 185, 69, 32, .5)}) +
            k + ch * .53f;
float bottom = max({cap(x, y, 822, 682, 159, 153, .37), cap(x, y, 925, 888, 338, 163, .22),
                    cap(x, y, 921, 618, 149, 51, .49), cap(x, y, 735, 598, 107, 48, .46),
                    cap(x, y, 629, 804, 91, 36, .51)}) +
               k + ch * .53f;
put(top, 2);
put(bottom, 3);

// Inlets, terminal spurs and a sheltered sandy reach behind the town.
auto bay = [](float y, float c, float width) {
  float t = (y - c) / width;
  return expf(-t * t);
};
float bluff = 1419 + 5.3f * sin(y * .096f) + 3.6f * sin(y * .163f) - 132 * bay(y, 52, 84) -
              52 * bay(y, 145, 30) - 44 * bay(y, 237, 53) + 23 * bay(y, 302, 24) -
              48 * bay(y, 379, 31) - 36 * bay(y, 414, 32) - 80 * bay(y, 488, 28) -
              42 * bay(y, 512, 27) - 25 * bay(y, 559, 19) - 30 * bay(y, 604, 40);
float reach = 1 - .5f * bay(y, 445, 150);
float port = max({x - bluff - 1.6f * max(0.f, y - 768.f), cap(x, y, 1453, 731, 279, 107, -.13),
                  cap(x, y, 1341, 615, 98, 33, -.18), cap(x, y, 1232, 688, 102, 38, .51),
                  cap(x, y, 1401, 228, 65, 41, .34), cap(x, y, 1347, 109, 69, 32, .48),
                  cap(x, y, 1502, 829, 115, 37, -.13), cap(x, y, 1292, 62, 38, 19, .58)}) +
             reach * (.96 * k + .77 * ch);
put(port, 3);
if (closed) {
  float w = (y - 427) * .0067f;
  float center = 803 + 44 * w + 12 * sin(w * 4.4f);
  float neck = 80 + 51 * w * w - abs(x - center) + .66 * k + .89 * ch +
               39 * bay(y, 458, 41) * smooth((807 - x) / 55);
  float spit = neck;
  float cause = min(spit, min(y - 248.f + 11 * g, 586.f - y + 13 * v));
  if (top < 0 && bottom < 0)
    put(cause, 4);
  float registry = max({cap(x, y, 1323, 300, 104, 62, -.09), cap(x, y, 1372, 282, 85, 54, .43),
                        cap(x, y, 1299, 331, 68, 31, .27), cap(x, y, 1256, 292, 51, 19, .14)}) +
                   .56 * k + .83 * ch;
  if (e.d < 0)
    put(registry, 5);
}

// The keeper's island has a sheltered inlet behind a rocky north point.
float light = max({cap(x, y, 472, 326, 48, 25, .32), cap(x, y, 446, 341, 26, 18, .61),
                   cap(x, y, 502, 330, 21, 15, .35), cap(x, y, 486, 309, 14, 24, .34),
                   cap(x, y, 442, 360, 34, 8, .35), cap(x, y, 459, 316, 34, 8, .24)});
put(light + .51f * k + .56f * ch, 3);
put(max({cap(x, y, 636, 133, 19, 14, -.38), cap(x, y, 624, 142, 8, 7, .21),
         cap(x, y, 653, 138, 26, 6, .05)}) +
        ch * .78f,
    3);
put(max({cap(x, y, 646, 542, 19, 8, .11), cap(x, y, 673, 519, 8, 3, .04),
         cap(x, y, 935, 531, 21, 6, .64), cap(x, y, 1075, 295, 18, 14, .36),
         cap(x, y, 1056, 304, 16, 6, .26), cap(x, y, 1204, 623, 18, 10, .39),
         cap(x, y, 985, 297, 9, 12, .54)}) +
        .83f * ch,
    3);
for (auto &o : stones) {
  float dx = X - o.x, dy = Y - o.y;
  if (abs(dx) > o.w * 2 + 9 || abs(dy) > o.h + o.w * 1.6f + 9)
    continue;
  if (o.x > 572 && o.x < 669 && o.y < 196 && o.w > 14)
    continue;
  float lith = fb(X / 12 + 7, Y / 9, 5, .59);
  float fracture = abs(n(X / 18 + 6, Y / 17 + 2));
  float height =
      cap(X, Y, o.x, o.y, o.w, o.h, o.k) + v * min(o.h * .38f, 4.f) + g * 1.35 + 2.2 * lith;
  if (o.w > 11)
    height -= smooth((.28f - fracture) * 4.f) * .67f * o.h;
  put(height, 3);
}
