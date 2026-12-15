#pragma once
struct Press {
  int frame;
  static constexpr int hold = 14;
  Press(bool second, double time) : frame(int(std::lround(time * 24)) - (second ? 1503 : 1341)) {}
  bool down() const { return frame >= 0 && frame < hold; }
  bool finished() const { return frame >= hold; }
  double fill() const { return frame < 0 ? 0 : finished() ? 1 : (frame + 1.) / (hold + 1); }
};

// A mark lands immediately; pigment on the chart has its own travel time.
inline double inkProgress(int frame, int length) {
  return frame < 0 ? 0 : frame >= length ? 1 : (frame + 1.) / (length + 1.);
}
