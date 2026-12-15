#include "horizon.h"
#include <librsvg/rsvg.h>
#include "littoral.inc"
void sky() {
  setup();
  auto sf = begin(pre);
  gradient();
  for (int j = 0; j < 3; j++) {
    m(-20, 491 + j * 10);
    for (int i = -10; i < 1630; i++) {
      double d = sat(1 - i / (1070. - j * 272.));
      double y =
          476 + j * 9 -
          (136 - 30 * j) * pow(d, .67) *
              (1 + .35 * f(i * .004, j + .42) + f(i * .032, j + .2) * .08 + .035 * n(i * .42, j));
      l(i, y);
    }
    l(1630, 497 + j * 6);
    fill(night ? 0x304866 : 0x9cafbe, .14 + .075 * j);
  }
  for (int j = 0; j < 152; j++) {
    double p = j / 152.;
    rect(0, 359 + j, 1600, 1.5, night ? 0xabacb8 : 0xe9eaeb, .63 * smooth(p));
  }
  if (night) {
    cairo_save(c);
    cairo_translate(c, lampX, lampY);
    cairo_scale(c, 1.04, 1.04);
    cairo_translate(c, -241, -370);
    beacon();
    cairo_restore(c);

    using namespace littoral;
    srand(273);
    ledge(
        {{1065, 597},
         {1128, 584},
         {1176, 582},
         {1214, 576},
         {1249, 556},
         {1294, 554},
         {1312, 546},
         {1351, 549},
         {1386, 562},
         {1403, 556},
         {1438, 552},
         {1493, 565},
         {1511, 567},
         {1529, 577},
         {1609, 578}},
        {{1065, 597}, {1145, 599}, {1201, 596}, {1300, 604}, {1400, 596}, {1488, 596}, {1609, 604}},
        glint, 1.12, -.32);
    ledge({{1130, 617},
           {1210, 604},
           {1224, 594},
           {1254, 591},
           {1285, 579},
           {1331, 583},
           {1367, 577},
           {1416, 588},
           {1453, 568},
           {1481, 562},
           {1534, 562},
           {1557, 556},
           {1610, 553}},
          {{1130, 617},
           {1193, 618},
           {1255, 612},
           {1370, 606},
           {1410, 611},
           {1431, 609},
           {1471, 619},
           {1610, 625}},
          midnight, 1.34, .52);
    reef(1008, 614, 122, 16, glint);
    reef(1209, 630, 93, 13, midnight);
    reef(1098, 622, 44, 7, midnight);
    reef(1379, 627, 146, 17, glint);
    reef(1518, 642, 103, 23, midnight);
    stones(963, 619, 155, 25, glint);
    stones(1109, 630, 140, 21, glint);
    stones(1414, 632, 196, 14, midnight);
  }
  if (!night) {
    using namespace littoral;
    srand(771);
    ledge({{-20, 484},
           {62, 504},
           {102, 513},
           {148, 512},
           {169, 524},
           {204, 526},
           {230, 535},
           {263, 536},
           {306, 553}},
          {{-20, 572}, {61, 565}, {114, 548}, {207, 555}, {252, 554}, {306, 553}}, frost, .92, .43);
    reef(232, 573, 112, 12, frost);
    reef(367, 566, 63, 7, frost);
    stones(328, 571, 185, 19, frost);
    ledge({{-10, 536},
           {50, 547},
           {78, 552},
           {115, 578},
           {127, 582},
           {190, 584},
           {216, 599},
           {245, 605},
           {301, 608},
           {358, 622}},
          {{-10, 693},
           {36, 675},
           {54, 654},
           {119, 649},
           {141, 638},
           {205, 626},
           {268, 626},
           {309, 630},
           {358, 622}},
          silver, 1.49, .54);
    ledge({{-10, 612},
           {47, 621},
           {73, 643},
           {94, 648},
           {109, 669},
           {122, 673},
           {161, 672},
           {187, 687},
           {232, 695}},
          {{-10, 762}, {65, 733}, {102, 709}, {166, 703}, {232, 695}}, frost, 1.71, -.25);
    reef(313, 643, 71, 13, silver);
    reef(395, 631, 49, 6, silver);
    reef(464, 638, 94, 15, frost);
    reef(211, 723, 112, 17, silver);
    reef(304, 714, 45, 9, silver);
    reef(72, 766, 94, 15, frost);
    stones(424, 642, 192, 28, silver);
    stones(290, 718, 132, 27, silver);
    stones(176, 747, 156, 19, frost);
  }
  end(sf);
  for (int i = 0; i < W; i++)
    lowWater[i] =
        night ? 503 + 88 * smooth((i - 1040.) / 94.) + 34 * smooth((i - 1128.) / 160.) : 501;
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++) {
      double cloud = f(i / 267., j / 128.), fiber = f(i / 67., j / 34.);
      int v = pre[j][i];
      if (night) {
        if (i > 975 && j > 407 && j < 620)
          v = col(v, 0x1e3657,
                  .46 * smooth((i - 975) / 165.) * smooth((j - 407) / 56.) *
                      smooth((620 - j) / 48.));
      } else {
        double q = hypot(i - 1136., j - 370.);
        v = col(v, 0xffedde, .55 * exp(-q * q / 55211.));
        v = col(v, 0xfff9ea, .59 * sat(39. - q));
      }
      pre[j][i] = dim(v, int(cloud * 9 + 4 * fiber));
    }
}
void stars() {
  srand(603);
  for (int j = 0; j < 252; j++) {
    double x = W * rng(), y = 431 * rng(), r = .36 + pow(rng(), 4) * 1.46;
    double a = (.6 + .26 * sin(t * 1.7 + x)) * sat(1 - y / 625.) *
               (1 - .79 * smooth((t - 7) / 4.) * sat(1 - hypot(x - 800, y - 295) / 399.));
    circle(x, y, r, 0xfff7dc, a);
    circle(x, y, r * 3.1, 0xffffee, a * .15);
    circle(x, y, r * 5.6, 0xfffbdb, a * .048);
    if (r > 1.46) {
      lin(x - r * 2, y, x + r * 2, y, .6, P, a * .87);
      lin(x, y - r * 3, x, y + r * 3, .74, P, a * .85);
    }
  }
}
void crossing() {
  // Perspective division: mast height and offset below horizon share Z.
  auto project = [](double time) { return 1. / (1. + (night ? .019 : .012) * time); };
  auto course = [&](double time) {
    return (night ? 1008. : 1274.) - (night ? 15. : 20.) * time * project(time);
  };
  double scale = (night ? .306 : .445) * project(t);
  double x = course(t),
         y = 501 + (night ? 183 : 160) * scale + scale * (1.9 * sin(2.12 * t) + .85 * cos(t * 3.1));
  double beam = .5 + .5 * cos(t * 1.28 + 1.6), flash = pow(beam, 6);
  memcpy(out, pre, sizeof(out));
  auto sf = begin(out);
  if (night) {
    stars();
    for (int i = 0; i < 31; i++)
      circle(lampX, lampY, 2 + i * 1.27, 0xffc167, (1 - i / 31.) * (.06 + .18 * flash));
    circle(lampX, lampY, 3, 0xffefb7, 1);
  } else {
    srand(27);
    for (int j = 0; j < 5; j++) {
      double q = sin(t * 3.28 + j * 1.43), r = 5 + rng() * 6, X = 414 + ran(243) + t * (15 + j),
             Z = 296 + ran(80) + 7 * sin(t + j);
      m(X - r, Z - r * .55 * q);
      b(X - .74 * r, Z - r * .44, X - .3 * r, Z - r * .5 * q, X, Z);
      b(X + .3 * r, Z - .4 * r * q, X + .65 * r, Z - .55 * r, X + r, Z - .73 * r * q);
      s(.87, D, .61);
    }
  }
  cairo_save(c);
  cairo_translate(c, x, y);
  cairo_scale(c, -scale, scale);
  cairo_rotate(c, .025 * sin(1.78 * t) + .014 * cos(1.19 * t));
  if (night)
    cairo_push_group(c);
  vessel(.23 + .65 * smooth((t - 3.1) / 3.2));
  if (night) {
    cairo_pop_group_to_source(c);
    cairo_paint_with_alpha(c, 1 - smooth((t - 5.3) / 3.35));
  }
  cairo_restore(c);
  end(sf);
  memcpy(rfl, out, sizeof(out));
  double gain = (night ? .47 : 1.) * smooth((t - 4) / 8.), sunDir = cos(1.28 * t + 1.6),
         sign = sin(1.28 * t + 1.6);
  for (int j = 195; j < H; j++)
    for (int i = 0; i < W; i++) {
      int &v = out[j][i];
      if (j > lowWater[i] && rfl[j][i] == pre[j][i]) {
        double q = (j - 500.) / 400., w = n(i * .016 + t * .24, j * .41 - t * .81),
               u = n(i * .007 + t * .2, j * .10 - t * .36), z = w + u;
        double fog = 1 - smooth((j - 507) / 320.);
        if (j > y + 1 && abs(i - x) < 151) {
          double d = (j - y) / 150.;
          int sy = clamp(int(y - (j - y) * .96 + z * d * 27), 0, H - 1),
              sx = int(i + z * (4 + d * 32));
          if (rfl[sy][sx] != pre[sy][sx])
            v = col(v, rfl[sy][sx],
                    (.57 + .23 * w) * sat(1.12 - d) * (night ? 1 - smooth((j - 571.) / 30.) : 1));
        }
        if (night && i > 945 && j > 620) {
          int p = pre[clamp(int(1245 - j + z * q * 49), 0, H - 1)]
                     [clamp(int(i + q * z * 113), 0, W - 1)];
          v = col(v, p, (.36 * sat(1.65 - q)) * smooth((i - 945) / 197.) * smooth((j - 620) / 39.));
        }
        v = dim(v, int((6.3 + 6 * q) * z));
        if (night) {
          double glint = sat(1 - abs(i - lampX + q * u * 89) / (26 + 64 * q));
          v = col(v, 0xffda8b,
                  glint * sat(.28 + z * .87) * (.42 + .51 * flash) * smooth((j - 617) / 40.));
        } else {
          double glint = sat(1 - abs(i - 1136 + q * w * 95) / (69 + 239 * q));
          v = col(v, 0xfff6e5, glint * sat((z - .13) * 1.75) * (.97 - .34 * q));
        }
      }
      if (night && i < lampX + 2 && j < 564 && j > 220) {
        double dx = lampX - i, d = abs(lampY - .062 * dx - j + sign * dx * .049),
               width = 4 + dx * .066;
        double k = sat(1 - d / width);
        v = col(v, 0xffe6ae, (.3 + .49 * flash) * k * k * sat(1 - dx / (195 + 841 * beam)));
      }
      if (j < 865) {
        double density =
            n(i * .0029 - t * .132, j * .023) * .52 + n(i * .006 + t * .077, j * .005) * .44;
        double m = sat(1 - abs(j - 512) / 231.);
        if (night) {
          double fog = m * (.137 + .082 * density);
          fog += gain * sat(1 - abs(j - 505) / 226.) * sat(1.46 - abs(i - 695) / 473.) *
                 (1.15 + .68 * density);
          v = col(v, 0x95a3b6, fog);
        } else {
          double l = smooth((t - .3) / 5.7);
          v = col(v, 0xe6e7ea, m * (.33 + .45 * (1 - l) + density * (.39 - .11 * l)));
        }
      }
    }
  sf = begin(out);
  srand(328);
  for (int j = 0; j < 3046; j++) {
    double h = rng(), a = ran(1870) + 800, b = 503 + h * 416, phase = ran(9.),
           q = .5 + .5 * sin(2.6 * t + phase);
    b += 4 * h * sin(t * 1.58 + phase);
    a += cos(t * 1.42 + phase) * 8;
    double le = (5 + 68 * rng()) * (h + .16), rY = ran(3.2), rW = rng();
    if ((night && a > 962 && b < 625) || (abs(a - x) < 68 && b < y + 1))
      continue;
    m(a, b);
    ::b(a + le * .2, b - h, a + le * .7, b + h, a + le, b + rY * h);
    s(.36 + 1.31 * rW * h, j % 4 == 0 ? D : 0xfffdf3,
      (night ? .25 : .6) * (j % 4 == 0 ? .46 : 1) * q * (1 - gain * .36));
  }
  for (int j = 0; j < 145; j++) {
    double k = fmod(rng() + t * .177, 1.), old = t - 5.65 * k,
           sz = (night ? .306 : .445) * project(old);
    double a = course(old) + 65 * sz + ran(2),
           b = 501 + (night ? 183 : 160) * sz + ran(4) * (k + .22) + k * (j % 2 ? 7 : -5);
    lin(a, b, a + (3 + 9 * rng()) * sz, b + ran(.7), .71 + rng() * .41, 0xfffff8,
        (1 - k) * .54 * (night ? .58 * (1 - gain) : .87));
  }
  end(sf);
  for (int j = 0; j < H; j++)
    for (int i = 0; i < W; i++)
      out[j][i] = dim(out[j][i], int((night ? .58 : .83) * paper[j][i]) + rand() % 3 - 1);
  if (night && t > 5.3) {
    sf = begin(out);
    const double a = smooth((t - 5.3) / 3.35), fade = smooth((t - 6.3) / 6.72),
                 b = smooth((t - 7.68) / 5.7);
    rect(0, 0, W, H, 0x172b3d, fade);
    if (a > 0) {
      double px = mix(x, 800, b), py = mix(y, 442, b), z = mix(scale / .73, 1.10, b);
      cairo_save(c);
      cairo_translate(c, px, py);
      cairo_scale(c, z, z);
      cairo_rotate(c, -(.025 * sin(1.78 * t) + .014 * cos(1.19 * t)) * (1 - b));
      cairo_translate(c, -112, -191);
      char filename[150];
      snprintf(filename, sizeof(filename), "frames/%d.svg", int(round(t * 24)));
      auto logo = rsvg_handle_new_from_file(filename, nullptr);
      if (!logo) {
        fprintf(stderr, "Cannot read %s\n", filename);
        exit(1);
      }
      RsvgRectangle viewport = {0, 0, 224, 224};
      cairo_push_group(c);
      rsvg_handle_render_document(logo, c, &viewport, nullptr);
      cairo_pop_group_to_source(c);
      cairo_paint_with_alpha(c, a);
      g_object_unref(logo);
      cairo_restore(c);
    }
    end(sf);
  }
  fwrite(out, 1, sizeof(out), stdout);
}

int main(int argc, char **argv) {
  if (argc < 2 || (strcmp(argv[1], "dawn") && strcmp(argv[1], "night")))
    return 2;
  night = !strcmp(argv[1], "night");
  sky();
  const int count = night ? 336 : 288;
  for (int i = 0; i < count; i++) {
    t = i / 24.;
    crossing();
  }
}
