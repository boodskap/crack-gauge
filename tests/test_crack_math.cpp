// Checks of crack_math.h on a computer.
#include "../firmware/crack_gauge/crack_math.h"

#include <stdio.h>

#include <initializer_list>

using namespace crack;
static int failed = 0, done = 0;
#define CHECK(x) do { done++; if (!(x)) { failed++; printf("line %d failed: %s\n", __LINE__, #x); } } while (0)
static bool near(float a, float b, float by) { return fabsf(a - b) <= by; }

// What the converter reads (14 bits over 3.6 V, with a gain error) for a rod that is so far out
static float counts(float volts, float gainError) { return volts / 3.6f * 16384 * (1 + gainError); }
static float wiperVolts(float um, float vdd, float ohms, float series) { return vdd * ohms / (ohms + series) * um / 10000; }

int main() {
  uint16_t r[8] = {100, 101, 99, 100, 5000, 100, 0, 100};
  CHECK(near(middleMean(r, 8), 100, 0.3f));

  // The supply's voltage and the converter's gain cancel out, for a 5 k and a 2 k sensor
  for (float um : {200.0f, 5000.0f, 9800.0f})
    for (float vdd : {3.0f, 3.3f})
      for (float gain : {-0.03f, 0.0f, 0.03f})
        for (float ohms : {2000.0f, 5000.0f})
          CHECK(near(positionUm(counts(wiperVolts(um, vdd, ohms, 47), gain), counts(vdd, gain), ohms, 47, 10000), um, 0.1f));
  CHECK(positionUm(5, 0, 5000, 47, 10000) == 0);
  // If nobody measured the resistance, 20% off costs less than 0.3% of the change
  CHECK(near(positionUm(counts(wiperVolts(5000, 3.3f, 4000, 47), 0), counts(3.3f, 0), 5000, 47, 10000), 5000, 15));

  // Broken wires: supply or middle contact gives 0, ground gives the whole supply
  CHECK(!plausible(0, 10000));
  CHECK(!plausible(positionUm(15000, 15000, 5000, 47, 10000), 10000));
  CHECK(plausible(200, 10000) && plausible(5000, 10000) && plausible(9800, 10000));
  // Pull-down of 13 k (11 to 16 k) against the sensor's own resistance, at worst in the middle
  for (float ohms : {2000.0f, 6000.0f}) CHECK(!wireBroken(7500, 7500 * 11000 / (11000 + ohms / 4)));
  CHECK(wireBroken(7500, 12));

  // A crack that does not move: 30 degrees warmer, 59 mm of metal at 21 um/m push the rod in by 37 um
  const Look zero = {5000, 200};
  Look hot = {5000 - 21 * 0.059f * 30, 500};
  CHECK(near(changeUm(hot, zero, 59, 21), 0, 0.1f));
  CHECK(near(changeUm(hot, zero, 59, 0), -37.2f, 0.1f));
  hot.um += 250;
  CHECK(near(changeUm(hot, zero, 59, 21), 250, 0.1f));
  CHECK(near(gapUm(zero, 59, 21), 5000, 0.01f));
  const Look cold = {4000, -50};
  CHECK(changeUm(cold, zero, 59, 21) < -1000);
  CHECK(near(changeUm(cold, cold, 59, 21), 0, 0.001f));

  CHECK(hundredths(254) == 25 && hundredths(-256) == -26 && hundredths(4) == 0);

  Watch w;
  w.update(1100, 1000);
  CHECK(!w.alarm() && w.unsure());
  w.update(900, 1000);  // a single bad look
  CHECK(!w.alarm() && !w.unsure());
  w.update(-1100, 1000);
  w.update(-1100, 1000);  // closing counts too
  CHECK(w.alarm() && !w.unsure());
  w.update(-950, 1000);
  w.update(-950, 1000);
  CHECK(w.alarm());
  w.update(-890, 1000);
  CHECK(w.alarm());
  w.update(-890, 1000);
  CHECK(!w.alarm());
  w.update(2000, 1000);
  w.update(2000, 1000);
  w.reset();
  CHECK(!w.alarm() && !w.unsure());

  CHECK(tenths(0x0191) == 251 && tenths(0) == 0 && tenths(static_cast<int16_t>(0xFF5E)) == -101);

  printf("%d checks, %d failed\n", done, failed);
  return failed != 0;
}
