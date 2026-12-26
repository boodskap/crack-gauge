// What the crack gauge works out: the rod's position from two voltages, the correction for heat, the
// zero and the warning. It uses no Arduino code, so it can also be tested on a computer.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace crack {

// The mean of the middle half of some readings, so that single bad ones don't count. Sorts them.
inline float middleMean(uint16_t* readings, size_t count) {
  for (size_t i = 1; i < count; i++) {
    const uint16_t r = readings[i];
    size_t j = i;
    for (; j > 0 && readings[j - 1] > r; j--) readings[j] = readings[j - 1];
    readings[j] = r;
  }
  const size_t skip = count / 4;
  uint32_t sum = 0;
  for (size_t i = skip; i < count - skip; i++) sum += readings[i];
  return static_cast<float>(sum) / (count - 2 * skip);
}

// How far the rod is out, in micrometres. Both voltages come from the same converter with the same
// range, one right after the other, so its own error and the supply's voltage cancel out.
inline float positionUm(float wiper, float supply, float gaugeOhms, float seriesOhms, float travelUm) {
  if (supply <= 0) return 0;
  return wiper / supply * (gaugeOhms + seriesOhms) / gaugeOhms * travelUm;
}

// The outermost 1.5% at both ends can't be told from a broken wire.
inline bool plausible(float um, float travelUm) { return um >= 0.015f * travelUm && um <= 0.985f * travelUm; }

// A pull-down of about 13 k moves an intact sensor's voltage by a tenth at most. With the wire of the
// middle contact broken, nothing holds the voltage up and it falls to almost nothing.
inline bool wireBroken(float wiper, float pulledDown) { return pulledDown < 0.5f * wiper; }

// One look at the crack.
struct Look {
  float um;       // rod position, not corrected
  int16_t tenths;  // temperature of the gauge
};

// In the heat the metal between the two anchors grows and pushes the rod in, which looks as if the
// gap had closed. This is how much has to be added for each look. expansion is in um per metre and degree.
inline float grownUm(int16_t tenths, float spanMm, int32_t expansion) { return expansion * spanMm / 1000 * tenths / 10; }

// The gap as it would read with the gauge at 20 degrees.
inline float gapUm(const Look& look, float spanMm, int32_t expansion) {
  return look.um + grownUm(look.tenths, spanMm, expansion) - grownUm(200, spanMm, expansion);
}

// Above 0: it has opened since zero was set.
inline float changeUm(const Look& look, const Look& zero, float spanMm, int32_t expansion) {
  return gapUm(look, spanMm, expansion) - gapUm(zero, spanMm, expansion);
}

// Hundredths of a millimetre, as they are sent
inline int32_t hundredths(float um) { return lroundf(um / 10); }

// Warns when the gap has changed by more than the limit, either way, in two looks in a row. It ends
// when two looks in a row are a tenth inside the limit.
class Watch {
 public:
  void update(float change, int32_t limitUm) {
    const float size = fabsf(change);
    const bool other = alarm_ ? size < 0.9f * limitUm : size > limitUm;
    count_ = other ? count_ + 1 : 0;
    if (count_ < 2) return;
    alarm_ = !alarm_;
    count_ = 0;
  }
  // The first look of a two: the next one should come soon
  bool unsure() const { return count_ > 0; }
  bool alarm() const { return alarm_; }
  void reset() { alarm_ = false; count_ = 0; }

 private:
  bool alarm_ = false;
  uint8_t count_ = 0;
};

// Tenths of a degree from a DS18B20's raw value, which counts sixteenths.
inline int16_t tenths(int16_t raw) { return static_cast<int16_t>((raw * 10 + (raw < 0 ? -8 : 8)) / 16); }

}  // namespace crack
