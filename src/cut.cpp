#include <cstdio>
#include <cmath>
#include <algorithm>
#include <string>
#include <cairo.h>
#include <cairo-ft.h>
using namespace std;
constexpr int W = 1600, H = 900;
unsigned pixels[W * H];
cairo_t *c;
cairo_font_face_t *face[3];
const int black = 0x203a46, paper = 0xfbf8ef, red = 0x993e29, ash = 0x63767b;
double ease(double t) {
  t = clamp(t, 0., 1.);
  return t * t * t * (10 + t * (-15 + 6 * t));
}
void col(int v, double a = 1) {
  cairo_set_source_rgba(c, (v >> 16) / 255., ((v >> 8) & 255) / 255., (v & 255) / 255., a);
}
void line(double x, double y, double X, double Y, double w, int color = black, double a = 1) {
  cairo_move_to(c, x, y);
  cairo_line_to(c, X, Y);
  col(color, a);
  cairo_set_line_width(c, w);
  cairo_stroke(c);
}
void box(double x, double y, double w, double h, double r, int fill, double opacity,
         int stroke = -1, double width = 1) {
  cairo_new_path(c);
  for (int i = 0; i < 4; i++)
    cairo_arc(c, x + (i == 1 || i == 2 ? r : w - r), y + (i < 2 ? h - r : r), r,
              (i - 1) * M_PI / 2 + M_PI / 2, i * M_PI / 2 + M_PI / 2);
  cairo_close_path(c);
  col(fill, opacity);
  cairo_fill_preserve(c);
  if (stroke >= 0) {
    col(stroke);
    cairo_set_line_width(c, width);
    cairo_stroke(c);
  } else
    cairo_new_path(c);
}
double txt(double x, double y, string msg, int f, int size, int color = black, bool mid = false,
           double alpha = 1) {
  cairo_set_font_face(c, face[f]);
  cairo_set_font_size(c, size);
  cairo_text_extents_t ext;
  cairo_text_extents(c, msg.c_str(), &ext);
  if (mid)
    x -= ext.x_advance * .5;
  cairo_move_to(c, x, y);
  col(color, alpha);
  cairo_show_text(c, msg.c_str());
  return x + ext.x_advance;
}
void key(double x, double w, bool active, string s) {
  box(x, -19, w, 38, 5, active ? black : 0xf2eee4, 1, active ? black : 0x9ca5a0, 1.1);
  int k = active ? paper : black;
  if (s == "K") {
    double a = x + 23;
    for (int u : {-1, 1})
      for (int v : {-1, 1}) {
        line(a + u * 5, -v * 5, a + u * 8.6, -v * 5, 1.65, k);
        line(a + u * 5, -v * 5, a + u * 5, -v * 8.6, 1.65, k);
        cairo_save(c);
        cairo_translate(c, a, 0);
        cairo_scale(c, u, -v);
        cairo_arc(c, 8.6, 8.6, 3.6, -M_PI / 2, M_PI);
        col(k);
        cairo_set_line_width(c, 1.6);
        cairo_stroke(c);
        cairo_restore(c);
      }
    box(a - 5, -5, 10, 10, .1, k, 0, k, 1.5);
    txt(x + 48, 8, "K", 0, 23, k, true);
  } else if (s == "enter") {
    line(x + 31, -8, x + 31, 3, 1.75, k);
    line(x + 31, 3, x + 12, 3, 1.75, k);
    line(x + 12, 3, x + 18, -3, 1.75, k);
    line(x + 12, 3, x + 18, 9, 1.75, k);
  } else
    txt(x + w / 2, 8, s, 0, 22, k, true);
}
void plate(int w, int h, double push = 0) {
  for (int j = 13; j > 0; j--)
    box(-w / 2 - j, -h / 2 + 7 - j * .8, w + 2 * j, h + 1.6 * j, 7 + j, 0x102233, .014);
  box(-w / 2, -h / 2, w, h, 7, paper, .935, 0x596668, 1.1);
  line(-w / 2 + 9, h / 2 - 4, w / 2 - 9, h / 2 - 4, .7, black, .28);
  for (int i = 0; i < 5; i++) {
    int x = -w / 2 + 18 + i * 6;
    line(x, h / 2 - 4, x, h / 2 - (i == 0 ? 11 : 7), .8, black, .68);
  }
}
void field(double t, bool ssh) {
  double submit = ssh ? 2.16 : 2.43;
  double in = ease((t + .04) / .49), out = ease((t - submit - .32) / .51);
  if (out == 1)
    return;
  int w = ssh ? 574 : 606;
  double y = 805;
  cairo_save(c);
  cairo_translate(c, 800, y + 145 * (1 - in + out));
  cairo_push_group(c);
  plate(w, 82);
  int x = -w / 2;
  if (!ssh) {
    cairo_arc(c, x + 42, -3, 12.5, 0, 2 * M_PI);
    col(black);
    cairo_set_line_width(c, 2.4);
    cairo_stroke(c);
    line(x + 51, 6, x + 61, 16, 2.6);
    if (t < .78)
      key(w / 2 - 87, 66, t < .46, "K");
    else
      key(w / 2 - 65, 44, t >= submit - .09 && t < submit + .16, "enter");
  } else {
    txt(x + 51, 9, "SSH", 0, 26, black, true);
    line(x + 97, -20, x + 97, 20, 1, ash, .60);
    key(w / 2 - 65, 44, t >= submit - .09 && t < submit + .13, "enter");
  }
  string word = ssh ? "192.168.1.8" : "North Sea";
  double ta[] = {.57, .71, .83, .94, 1.06, 1.26, 1.41, 1.57, 1.74, 1.82, 1.94};
  double tb[] = {.65, .78, .9, 1.04, 1.16, 1.36, 1.51, 1.66, 1.76};
  int count = 0;
  while (count < int(word.size()) && t >= (ssh ? ta : tb)[count])
    count++;
  int start = x + (ssh ? 120 : 87);
  double end = txt(start, 11, word.substr(0, count), 1, 34);
  if (count == 0)
    txt(start + 6, 10, ssh ? "Host" : "Find a file", 2, 30, ash);
  if (t < submit && (count || t < .58))
    line(end + 2, -17, end + 2, 15, 1.7, red);
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .91 * in * (1 - out));
  cairo_restore(c);
}
#include <cstring>
#include <vector>
double show(double t, double a, double b, double r = .48) {
  return ease((t - a) / r) * (1 - ease((t - b) / r));
}
void panel(int w, double x, double y, double a, bool top = false, int h = 72) {
  cairo_save(c);
  cairo_translate(c, 800, 805 + (1 - a) * 130);
  cairo_push_group(c);
  plate(w, h);
}
void done(double a) {
  cairo_pop_group_to_source(c);
  cairo_paint_with_alpha(c, .91 * a);
  cairo_restore(c);
}
#include "press.h"
void markers(double t, bool second) {
  double start = second ? 65.06 : 58.12, at = second ? 65.48 : 58.85;
  double a = show(t, start, second ? 67.61 : 61.53, .38);
  if (!a)
    return;
  Press press(second, t - 3);
  double down = press.down();
  bool on = press.finished();
  int count = (second ? 1 : 0) + on;
  panel(658, 800, 807, a);
  cairo_save(c);
  cairo_translate(c, -145, down * 3);
  cairo_scale(c, 1 - .022 * down, 1 - .022 * down);
  box(-154, -13, 26, 26, 1, paper, 1, red, 1.55);
  cairo_save(c);
  cairo_rectangle(c, -154, -13, 26 * press.fill(), 26);
  cairo_clip(c);
  for (int j = -24; j < 30; j += 6)
    line(-154 + j, 13, -128 + j, -13, 1.7, red);
  cairo_restore(c);
  txt(-108, 10, on ? "Marked to delete" : "Mark to delete", 1, 29, on ? red : black);
  key(112, 43, down > .35, "M");
  cairo_restore(c);
  line(36, -20, 36, 19, .9, ash, .62);
  txt(178, 9,
      count == 2 ? "2 items  ·  24.6 GB"
      : count    ? "1 item  ·  6.2 GB"
                 : "No items marked",
      0, 24, count ? black : ash, true);
  done(a);
}
void signs(double t) {
  double a = show(t, 96, 99.13, .53), v = ease((t - 96.93) / .45);
  if (!a)
    return;
  cairo_save(c);
  cairo_translate(c, 800, 805 + (1 - a) * 130);
  cairo_push_group(c);
  box(-86, -38, 172, 76, 6, paper, .96, black, 1.4);
  cairo_save(c);
  cairo_translate(c, -36, 0);
  cairo_scale(c, 3.8, 3.8);
  col(black, 1 - .7 * v);
  cairo_arc(c, 0, 0, 2.75, 0, 2 * M_PI);
  cairo_set_line_width(c, 1);
  cairo_stroke(c);
  for (int i = 0; i < 8; i++) {
    line(4.6, 0, 6.4, 0, 1, black, 1 - .7 * v);
    cairo_rotate(c, M_PI / 4);
  }
  cairo_restore(c);
  line(0, -18, 0, 18, 1, ash, .39);
  cairo_save(c);
  cairo_translate(c, 36, 0);
  cairo_scale(c, 3.8, 3.8);
  col(black, .25 + .65 * v);
  cairo_arc_negative(c, 0, 0, 5.25, -1.62, -5.925);
  cairo_arc(c, 2.96, -2.24, 4.4, 1.12, 3.89);
  cairo_close_path(c);
  cairo_fill(c);
  cairo_restore(c);
  done(a);
}
#include "notes.inc"
void ui(double t) {
  if (t >= 24 && t < 30)
    field((t - 24) * .83, false);
  if (t >= 42 && t < 48)
    field((t - 42) * .74, true);
  pathNote(t, false);
  pathNote(t, true);
  markers(t, false);
  markers(t, true);
  signs(t);
  double a = show(t, 7.23, 13.21);
  if (a) {
    double p = ease((t - 7.55) / 5.44);
    panel(488, 800, 805, a);
    txt(-212, 8, p == 1 ? "Scanned" : "Scanning…", 1, 27);
    int n = round(p * 1542718);
    string count = to_string(n);
    for (int i = int(count.size()) - 3; i > 0; i -= 3)
      count.insert(i, ",");
    txt(112, 7, count + " files", 0, 23, black, true);
    line(-210, 21, 210, 21, 1, ash, .29);
    line(-210, 21, -210 + 420 * p, 21, 2.2, black);
    done(a);
  }
  a = show(t, 14.38, 23.13);
  if (a) {
    double b = ease((t - 15.67) / .66), e = ease((t - 20.64) / .63);
    int w = 218 + int(126 * b) + int(162 * e);
    panel(w, 800, 805, a);
    double end = txt(-w * .5 + 30, 9, "/ Users / demo", 1, 27);
    end = txt(end + 13, 9, "/ Projects", 2, 28, e > .52 ? black : red, false, b);
    txt(end + 13, 9, "/ Expedition", 2, 28, red, false, e);
    done(a);
  }
  a = show(t, 52.11, 54.32);
  if (a) {
    panel(268, 800, 805, a);
    double b = ease((t - 53) / .23);
    box(-122 + 115 * b, -24, 128, 47, 3, black, 1);
    txt(-58, 9, "Type", 1, 27, b < .5 ? paper : black, true);
    txt(58, 9, "Rules", 1, 27, b < .5 ? black : paper, true);
    done(a);
  }
  a = show(t, 68.12, 70.49, .34);
  if (a) {
    panel(554, 800, 805, a);
    txt(-235, 9, "II    To delete", 1, 28);
    txt(5, 8, "24.6 GB", 0, 23, ash, true);
    double down = show(t, 70.15, 70.44, .115);
    cairo_save(c);
    cairo_translate(c, 175, down * 2);
    cairo_scale(c, 1 - .054 * down, 1 - .054 * down);
    box(-88, -24, 176, 48, 4, down > .45 ? 0x622b21 : red, .96);
    txt(0, 9, "Delete 2 items", 0, 23, paper, true);
    cairo_restore(c);
    done(a);
  }
  a = show(t, 73.36, 76.22, .55);
  if (a) {
    panel(311, 800, 805, a);
    line(-121, -1, -114, 7, 2.3, black);
    line(-114, 7, -99, -10, 2.3, black);
    txt(21, 9, "24.6 GB freed", 1, 30, black, true);
    done(a);
  }
  a = show(t, 91.12, 95.54, .43);
  if (a) {
    double b = ease((t - 92.16) / .27), f = ease((t - 92.4) / .59);
    panel(250 + int(362 * f), 800, 805, a);
    cairo_save(c);
    cairo_translate(c, -181 * f, 0);
    box(-114 + 111 * b, -24, 116, 47, 3, black, 1);
    txt(-56, 9, "Type", 1, 27, b < .5 ? paper : black, true);
    txt(56, 9, "Age", 1, 27, b < .5 ? black : paper, true);
    cairo_restore(c);
    if (f > .45) {
      double a1 = ease((f - .45) / .55);
      txt(-35, 8, "Recent", 0, 23, black, false, a1);
      int palette[] = {0xacc7d7, 0xbcc9c8, 0xd4c9ac, 0xe0bb7f, 0xcb8d45};
      for (int i = 0; i < 5; i++)
        box(55 + i * 29, -10, 26, 20, 1, palette[i], a1);
      txt(212, 8, "Older", 0, 23, black, false, a1);
    }
    done(a);
  }
  if (t > 114.34)
    txt(800, 554, "Atlas Maior", 1, 99, paper, true, ease((t - 114.34) / 1.44));
}
#include "grade.inc"
struct Shot {
  const char *path;
  int len, blend;
  int start = 0;
};
static unsigned prevpic[W * H];
int main() {
  FT_Library lib;
  FT_Init_FreeType(&lib);
  for (int i = 0; i < 3; i++) {
    FT_Face f;
    if (FT_New_Face(lib,
                    i == 0 ? "/System/Library/Fonts/Supplemental/GillSans.ttc"
                           : "/System/Library/Fonts/Supplemental/Baskerville.ttc",
                    i == 2 ? 2 : 0, &f))
      return 2;
    face[i] = cairo_ft_font_face_create_for_ft_face(f, 0);
  }
  // Times are seconds, except the incoming blend (frames). Each outgoing
  // shot must have enough extra footage to cover the next transition.
  vector<Shot> shots = {{"dawn", 7, 0, 2}, {"scan", 7, 22},      {"zoom", 17, 0},
                        {"rig", 8, 9, 1},  {"optics", 10, 10},   {"harbor", 6, 0},
                        {"macro", 5, 0},   {"harbor", 20, 0, 6}, {"swell", 11, 0},
                        {"dusk", 12, 22},  {"night", 14, 29},    {"", 3, 0}};
  int frame = 0;
  FILE *tail = nullptr;
  for (size_t n = 0; n < shots.size(); n++) {
    Shot shot = shots[n];
    int extra = n + 1 < shots.size() ? shots[n + 1].blend : 0;
    fprintf(stderr, "%d %s\n", frame / 24, shot.path);
    char cmd[1024];
    snprintf(cmd, sizeof cmd,
             "ffmpeg -v error -ss %d -i %s.mp4 -frames:v %d -pix_fmt bgr0 -f rawvideo -",
             shot.start, shot.path, shot.len * 24 + extra);
    FILE *in = shot.path[0] ? popen(cmd, "r") : nullptr;
    for (int k = 0; k < shot.len * 24; k++, frame++) {
      if (in && fread(pixels, 4, W * H, in) != W * H) {
        fprintf(stderr, "short input %s %d\n", shot.path, k);
        return 1;
      }
      if (in)
        finishPrint(pixels, n, frame);
      // Hold the final unlettered background under the title.
      if (in && k == shot.len * 24 - 1 && n + 1 < shots.size() && !shots[n + 1].path[0])
        memcpy(prevpic, pixels, sizeof(pixels));
      if (!in)
        memcpy(pixels, prevpic, sizeof(pixels));
      if (k < shot.blend) {
        if (!tail || fread(prevpic, 4, W * H, tail) != W * H)
          return 7;
        finishPrint(prevpic, n - 1, frame);
        unsigned u = 256 * ease((k + 1.) / shot.blend), v = 256 - u, m = 0xff00ff;
        for (int j = 0; j < W * H; j++) {
          unsigned a = pixels[j], b = prevpic[j];
          pixels[j] = ((((a & m) * u + (b & m) * v) >> 8) & m) |
                      ((((a & 65280) * u + (b & 65280) * v) >> 8) & 65280);
        }
      }
      if (tail && k + 1 == shot.blend) {
        if (pclose(tail) != 0)
          return 5;
        tail = nullptr;
      }
      auto s = cairo_image_surface_create_for_data((unsigned char *)pixels, CAIRO_FORMAT_RGB24, W,
                                                   H, W * 4);
      c = cairo_create(s);
      cairo_set_line_cap(c, CAIRO_LINE_CAP_ROUND);
      cairo_set_line_join(c, CAIRO_LINE_JOIN_ROUND);
      // UI cues from Wind through the harbour use a clock three seconds ahead.
      ui((frame >= 31 * 24 && frame < 80 * 24 ? frame + 72 : frame) / 24.);
      cairo_surface_flush(s);
      cairo_destroy(c);
      cairo_surface_destroy(s);
      fwrite(pixels, 4, W * H, stdout);
    }
    if (extra)
      tail = in;
    else if (in && pclose(in) != 0)
      return 2;
  }
  return frame == 2880 ? 0 : 3;
}
