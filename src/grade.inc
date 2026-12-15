// Fixed paper white and common ink colour. Warm pigments stay visible in the evening.
static void finishPrint(unsigned *panel, int shot, int frame) {
  static int tooth[1600 * 900];
  static int lut[14][3][256];
  static bool ready = false;
  if (!ready) {
    unsigned state = 441;
    for (int j = 0; j < 1600 * 900; j++) {
      state = state * 1664525u + 1013904223u;
      tooth[j] = int((state >> 29) + (state >> 24 & 7)) - 7;
    }
    for (int n = 0; n < 14; n++) {
      bool map = n == 1 || n == 2 || n == 5 || n == 7;
      double veil = n == 3   ? .115
                    : n == 4 ? .052
                    : n == 8 ? .065
                    : n == 9 ? .022
                    : n == 0 ? .021
                             : .0;
      for (int channel = 0; channel < 3; channel++)
        for (int k = 0; k < 256; k++) {
          double q = k / 255.;
          double lift = veil * (channel == 0 ? 213 : channel == 1 ? 220 : 225);
          double bias = (map      ? (channel == 0   ? -4.1
                                     : channel == 1 ? -.7
                                                    : 2.6)
                         : n == 6 ? (channel == 0   ? -3
                                     : channel == 1 ? 2
                                                    : 0)
                                  : 0.);
          lut[n][channel][k] = round(k * (1 - veil) + lift + bias * q * q);
        }
    }
    ready = true;
  }
  auto table = lut[shot];
  float weight = shot == 9 ? .45 : shot >= 10 ? .14 : shot == 6 ? .12 : .49;
  for (int k = 0; k < 1600 * 900; k++) {
    int v = panel[k], d = round(tooth[k] * weight);
    int r = clamp(table[0][(v >> 16) & 255] + d, 0, 255),
        g = clamp(table[1][(v >> 8) & 255] + d, 0, 255), b = clamp(table[2][v & 255] + d, 0, 255);
    panel[k] = r * 65536 + g * 256 + b;
  }
}
