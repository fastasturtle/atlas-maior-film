#include "horizon.h"
constexpr int horizon = 459, white = 0xf6f5ee;
double clouds[H][W], shafts[H][W], mist[H][W];
cairo_surface_t *layers[4];
#include "littoral.inc"
void bank(int k) {
  layers[k] = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, 1600, 900);
  c = cairo_create(layers[k]);
  srand(1081 + k);

  using namespace littoral;
  if (k == 0) {
    ledge({{-20, 504},
           {102, 521},
           {166, 541},
           {239, 569},
           {277, 574},
           {300, 595},
           {377, 598},
           {421, 622},
           {463, 634},
           {501, 635},
           {538, 652}},
          {{-20, 690},
           {64, 686},
           {109, 692},
           {187, 677},
           {215, 672},
           {271, 673},
           {325, 667},
           {376, 655},
           {452, 654},
           {491, 662},
           {538, 652}},
          silver, 1.42, .47);
    reef(404, 683, 135, 18, silver);
    reef(555, 674, 71, 13, silver);
    reef(639, 682, 42, 6, silver);
    stones(552, 688, 175, 25, silver);
    stones(331, 690, 81, 18, silver);
  }
  if (k == 1) {
    ledge({{-11, 453},
           {32, 466},
           {76, 473},
           {110, 493},
           {186, 496},
           {228, 513},
           {239, 539},
           {257, 551},
           {294, 553},
           {329, 587},
           {418, 609},
           {474, 625}},
          {{-11, 670},
           {63, 661},
           {157, 638},
           {218, 642},
           {281, 627},
           {312, 632},
           {362, 626},
           {391, 632},
           {474, 625}},
          blue, 1.56, -.39);
    reef(267, 666, 117, 43, blue);
    reef(406, 657, 47, 10, blue);
    reef(433, 661, 91, 9, silver);
    stones(364, 664, 203, 21, blue);
  }
  if (k == 2) {
    ledge({{-21, 313},
           {38, 348},
           {75, 351},
           {117, 383},
           {146, 394},
           {152, 451},
           {182, 506},
           {195, 520},
           {204, 591},
           {227, 615},
           {245, 656},
           {317, 693},
           {332, 741},
           {397, 761}},
          {{-21, 846},
           {86, 828},
           {120, 837},
           {167, 811},
           {207, 809},
           {226, 791},
           {256, 798},
           {330, 773},
           {359, 775},
           {397, 761}},
          deep, 1.67, .235);
    ledge({{-21, 637},
           {13, 647},
           {58, 715},
           {134, 726},
           {143, 751},
           {195, 787},
           {253, 810},
           {288, 843}},
          {{-20, 900}, {42, 878}, {66, 888}, {130, 856}, {154, 860}, {233, 852}, {288, 843}}, blue,
          2.1, -.38);
    reef(207, 825, 139, 49, deep);
    reef(314, 810, 121, 22, blue);
    reef(395, 828, 51, 9, blue);
    reef(344, 859, 110, 15, deep);
    stones(416, 830, 147, 23, deep);
    stones(210, 864, 132, 34, deep);
  }
  if (k == 3) {
    ledge({{-10, 615},
           {44, 614},
           {117, 647},
           {150, 648},
           {182, 668},
           {222, 675},
           {273, 702},
           {296, 729},
           {383, 747},
           {422, 769},
           {488, 779},
           {537, 798}},
          {{-10, 833},
           {68, 834},
           {143, 812},
           {191, 814},
           {233, 819},
           {271, 812},
           {327, 822},
           {376, 808},
           {438, 803},
           {471, 811},
           {537, 798}},
          blue, 1.7, -.57);
    ledge({{-10, 741},
           {74, 739},
           {114, 758},
           {145, 792},
           {169, 790},
           {204, 821},
           {242, 834},
           {274, 863}},
          {{-10, 915}, {67, 903}, {101, 886}, {124, 893}, {172, 883}, {216, 891}, {274, 863}}, deep,
          2.1, .24);
    reef(274, 876, 197, 54, deep);
    reef(424, 869, 158, 29, blue);
    reef(559, 831, 79, 16, blue);
    reef(587, 849, 41, 9, deep);
    reef(189, 893, 134, 19, blue);
    stones(323, 896, 197, 27, deep);
    stones(472, 831, 152, 34, blue);
    stones(575, 869, 126, 21, blue);
  }
  cairo_destroy(c);
}
void init() {
  setup();
  srand(1251);
  auto sf = begin(pre);
  auto g = cairo_pattern_create_linear(0, 0, 0, H);
  auto step = [&](double z, int a) {
    cairo_pattern_add_color_stop_rgb(g, z, (a >> 16 & 255) / 255., (a >> 8 & 255) / 255.,
                                     (a & 255) / 255.);
  };
  step(0, 0x97adbf);
  step(.23, 0xb9c7d0);
  step(.42, 0xdbe0e2);
  step(.506, 0xdce2e6);
  step(.545, 0xc0cfd6);
  step(.69, 0xb3c6d1);
  step(.89, 0x88a5b4);
  step(1, 0x7796a7);
  cairo_set_source(c, g);
  cairo_paint(c);
  cairo_pattern_destroy(g);
  for (int j = 0; j < 4; j++) {
    m(-20, 454 + j * 4);
    for (int i = 0; i <= 1620; i++) {
      double a = i < 665 ? (665 - i) / 665. : (i - 665) / 935.;
      double h = 446 - (158 - 18 * j) * pow(a, 1.43) *
                           (1 + .35 * f(i * .005, j + .5) + .1 * f(i * .033, j + .1) +
                            .022 * n(i * .45, j));
      l(i, h + 6 * j);
    }
    l(1630, 456 + j * 5);
    fill(0x7d99ac, .22 + .046 * j);
  }
  for (int j = 0; j < 141; j++)
    rect(0, 330 + j, 1600, 1.5, 0xe6e9e9, .58 * smooth(j / 141.));
  cairo_save(c);
  cairo_translate(c, 299, 354);
  cairo_scale(c, .78, .78);
  cairo_translate(c, -241, -370);
  beacon();
  cairo_restore(c);

  using namespace littoral;
  ledge({{-5, 451},
         {61, 458},
         {134, 473},
         {163, 466},
         {187, 451},
         {216, 449},
         {272, 426},
         {318, 429},
         {361, 445},
         {392, 449},
         {438, 475},
         {476, 487},
         {513, 496}},
        {{-5, 508},
         {72, 506},
         {154, 501},
         {196, 504},
         {294, 502},
         {402, 495},
         {477, 500},
         {513, 496}},
        blue, 1.11, .45);
  ledge({{-16, 477},
         {62, 492},
         {119, 489},
         {148, 481},
         {166, 488},
         {202, 483},
         {236, 472},
         {265, 474},
         {367, 496}},
        {{-16, 520}, {73, 515}, {97, 519}, {157, 508}, {227, 508}, {290, 500}, {367, 496}}, blue,
        .84, -.29);
  reef(352, 508, 89, 13, blue);
  reef(474, 506, 46, 6, blue);
  stones(415, 510, 111, 12, silver);
  end(sf);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double p = f(i / 303., j / 85.), z = f(i / 64., j / 36.), u = f(i / 110., j / 49.);
      double X = (i - 603 + .31 * (j - 270.)) / 372., Y = (j - 307.) / 143.;
      double q = exp(-(X * X + Y * Y));
      double h = smooth((475. - j) / 105.);
      double a = atan2(i - 580., max(1., j - 70.));
      shafts[j][i] =
          sat(.51 + f(a * 5, 6.1) * .63) * sat(1 - abs(i - 612) / 659.) * smooth((j - 170.) / 160.);
      clouds[j][i] =
          sat(q * (1.4 + .43 * u) + .14 * p) * h * (.34 + .66 * smooth((i - 290) / 174.));
      mist[j][i] = sat(1 - abs(j - 453.) / 233.) * sat(1 - abs(i - 640.) / 611.);
      int v = pre[j][i];
      v = dim(v, int((17 * p + 4 * z + 6 * u) * h + 3 * z));
      v = col(v, 0xfefae9, .72 * clouds[j][i]);
      pre[j][i] = v;
    }
  for (int j = 0; j < 4; j++)
    bank(j);
}
void overlay(double v, int k) {
  bool right = k % 2, near = k > 1;
  double travel = near ? 660 : 522;
  double z = 1. + v * (near ? .44 : .26);
  double dx = -(travel + 160 * (int(right) - .44)) * v, dy = v * (near ? 58 : 19);
  cairo_save(c);
  if (right) {
    cairo_translate(c, W, 0);
    cairo_scale(c, -1, 1);
  }
  cairo_translate(c, dx, dy + (1 - z) * (near ? 785 : 651));
  cairo_scale(c, z, z);
  cairo_set_source_surface(c, layers[k], 0, 0);
  cairo_paint_with_alpha(c, near ? .98 : .78);
  cairo_restore(c);
}
void frameL() {
  double u = t / 12.25, v = (1.34 * u) / (1 + .34 * u);
  double distance = u / (1 + .405 * u), x = 873 - 258 * distance, y = 459 + 135 / (1 + .405 * u);
  double turn = .5 + .5 * cos(t * 1.72), fade = smooth((t - 6.2) / 5.7);
  y += 1.1 * sin(1.70 * t) + .44 * cos(2.88 * t);
  double size = .642 / (1 + .405 * u);
  memcpy(out, pre, sizeof(out));
  auto sf = begin(out);
  for (int j = 0; j < 16; j++)
    circle(299, 354, 2 + j * 1.52, 0xffcb74, (1 - j / 16.) * .13 * (.37 + .58 * turn));
  srand(753);
  for (int j = 0; j < 11; j++) {
    double q = sin(t * 3.63 + j * .72), r = (9 + rng() * 16) * (1 - .7 * u),
           X = 1324 - j * 39 + ran(48) - (498 - j * 21) * v - 141 * u,
           Z = 166 + ran(103) + 8 * sin(t + j) + 74 * u;
    m(X - r, Z - r * .55 * q);
    b(X - .74 * r, Z - r * .44, X - .3 * r, Z - r * .5 * q, X, Z);
    b(X + .3 * r, Z - .4 * r * q, X + .65 * r, Z - .55 * r, X + r, Z - .73 * r * q);
    s(.95 + (1 - u) * .74, D, .71 - .28 * u);
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_scale(c, -size * (.84 - .045 * u), size);
  cairo_rotate(c, .025 * sin(1.86 * t) + .012 * cos(1.17 * t));
  vessel(.33 + .5 * cos(t * 1.71));
  cairo_restore(c);
  end(sf);
  memcpy(rfl, out, sizeof(out));
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      int &pixel = out[j][i];
      double r = (j - horizon) / 441.;
      double gas = n(.004 * i + t * .13, .013 * j), nearSea = smooth((j - 456.) / 60.);
      if (j > horizon && rfl[j][i] == pre[j][i] && !(i < 528 && j < 513)) {
        double w = n(i * .016 + t * .24, j * .41 - t * .81),
               u = n(i * .007 + t * .2, j * .10 - t * .36), z = w + u;
        if (j > y + 1 && abs(i - x) < 189) {
          double d = (j - y) / 220.;
          int sy = clamp(int(y - (j - y) * .96 + z * d * 43), 0, H - 1),
              sx = int(i + z * (4 + d * 49));
          if (rfl[sy][sx] != pre[sy][sx])
            pixel = col(pixel, rfl[sy][sx], (.69 + .19 * w) * sat(1.23 - d));
        }
        if (i < 585 && j > 516) {
          int p = pre[clamp(int(1013 - j + z * r * 44), 0, H - 1)]
                     [clamp(int(i + r * z * 96), 0, W - 1)];
          pixel = col(pixel, p,
                      .27 * sat(1.3 - r) * smooth((584 - i) / 181.) * smooth((j - 516) / 31.));
        }
        pixel = dim(pixel, int((8.4 + 5 * r) * z * nearSea));
        double glint = sat(1 - abs(i - 619 - r * 114 + r * w * 89) / (131 + 408 * r));
        pixel =
            col(pixel, 0xfffcf1, glint * sat(.33 + (z - .03) * 1.25) * (.98 - .38 * r) * nearSea);
      }
      if (j < 475)
        pixel = col(pixel, 0xfffdf3, sat(clouds[j][i] * (.44 + gas * .34 + .39 * v)));
      pixel = col(pixel, 0xfefcf5, (.113 + .15 * v) * shafts[j][i]);
      if (j > 237 && j < 775) {
        double density = n(i * .0029 - t * .132, j * .023) * .52 + gas * .44;
        double fog = sat(1 - abs(j - 463.) / 224.) * (.25 + .17 * density);
        fog += mist[j][i] * (.116 + .54 * fade + .19 * density);
        pixel = col(pixel, 0xe9ecec, fog);
      }
    }
  sf = begin(out);
  srand(641);
  for (int j = 0; j < 3390; j++) {
    double h = rng(), a = ran(1840) + 800, b = 466 + h * 445, phase = ran(8.),
           q = .5 + .5 * sin(2.6 * t + phase);
    b += 4 * h * sin(t * 1.58 + phase);
    a += cos(t * 1.42 + phase) * 8;
    double le = (5 + 68 * rng()) * (h + .16), rY = ran(3.2), rW = rng();
    if ((a < 512 && b < 512) || (abs(a - x) < 88 * size && b < y + 2))
      continue;
    m(a, b);
    ::b(a + le * .2, b - h, a + le * .7, b + h, a + le, b + rY * h);
    s(.36 + 1.45 * rW * h, j % 4 == 0 ? D : 0xfffdf3,
      .62 * (j % 4 == 0 ? .46 : 1) * q * (1 - fade * .28));
  }
  for (int j = 0; j < 381; j++) {
    double k = fmod(rng() + t * .135, 1.), ut = (t - 7.4 * k) / 12.25, depth = 1 + .405 * ut,
           a = 873 - 258 * ut / depth + 34 / depth + ran(3),
           b = 459 + 135 / depth + ran(7) * (k + .25) + k * (j % 2 ? 14 : -10);
    lin(a, b, a + 12 * rng() + 2, b + ran(2), rng() * 1.25 + .32, 0xfffff8,
        (1 - k) * .48 * (1 - .82 * fade));
  }
  for (int k = 0; k < 4; k++)
    overlay(v, k);
  end(sf);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++)
      out[j][i] = dim(out[j][i], int(.89 * paper[j][i]) + rand() % 3 - 1);
  fwrite(out, 1, sizeof(out), stdout);
}
int main(int argc, char **argv) {
  init();
  if (argc > 1) {
    t = atof(argv[1]);
    frameL();
  } else
    for (int i = 0; i < 294; i++) {
      t = i / 24.;
      frameL();
    }
}
