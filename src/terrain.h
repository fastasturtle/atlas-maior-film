#pragma once
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <vector>
#include <cairo.h>
#include <cairo-ft.h>
#include <dispatch/dispatch.h>
using namespace std;
constexpr int W = 1600, H = 900, S = 2, M = W * S, N = H * S;
constexpr float pi = M_PI, cx = 265, cy = 662;
struct C {
  float r, g, b;
  C operator+(C a) const { return {r + a.r, g + a.g, b + a.b}; }
  C operator*(float a) const { return {r * a, g * a, b * a}; }
};
float sat(float x) {
  return min(1.f, max(0.f, x));
}
float smooth(float v) {
  v = sat(v);
  return v * v * (3 - 2 * v);
}
C mix(C a, C b, float v) {
  return a * (1 - v) + b * v;
}
float rnd(unsigned x, unsigned y) {
  unsigned z = x * 51948377 + y * 747796405;
  z = ((z >> ((z >> 28) + 4)) ^ z) * 277803737;
  return ((z >> 22) ^ z) / 2147483648.f - 1;
}
float n(float x, float y) {
  int i = floor(x), j = floor(y);
  float u = smooth(x - i), v = smooth(y - j);
  return (1 - v) * (rnd(i, j) * (1 - u) + rnd(i + 1, j) * u) +
         v * (rnd(i, j + 1) * (1 - u) + rnd(i + 1, j + 1) * u);
}
float fb(float x, float y, int k = 7, float d = .57) {
  float r = 0, a = 1;
  while (k--) {
    r += a * n(x, y);
    float t = x;
    x = x * 1.637 + y * 1.23 + 19;
    y = y * 1.637 - t * 1.23 + 3;
    a *= d;
  }
  return r;
}

#include <random>
#include <cstring>
const C ink = {50, 76, 93}, ivory = {247, 243, 233}, water = {202, 215, 226};
struct Stone {
  float x, y, w, h, k;
};
vector<Stone> stones;
unsigned before[N][M];
float cap(float X, float Y, float x, float y, float a, float b, float k) {
  float u = (X - x) / a, v = (Y - y + (X - x) * k) / b;
  return (1 - powf(powf(abs(u + .18f * v), 2.65f) + powf(abs(v - .16f * u * u), 1.85f), .47f)) *
         min(a, b);
}
