// Solar crack gauge: Seeed XIAO nRF52840 + Wio-SX1262 + a spring-loaded position sensor across a
// crack + a DS18B20 that feels how warm the sensor is. It tells how far the crack has opened since
// zero was set, corrected for the gauge's own growth with heat. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include <OneWire.h>

#include "crack_math.h"
#include "sensor_node.h"

constexpr uint8_t PIN_POSITION = D0;     // the position sensor's middle contact
                                         // Cut the XIAO's D0 pin: the radio board pulls it to 3V3
constexpr uint8_t PIN_TEMPERATURE = D6;  // the DS18B20's data wire, with 4.7 k to the switched supply
constexpr uint8_t PIN_POWER = D7;        // LOW gives both sensors their supply
constexpr uint32_t CONVERSION_MS = 400;  // the DS18B20 needs 375 ms for steps of 0.125 °C
constexpr uint32_t LOOK_SOON_MS = 60000;
constexpr int TRIES = 3;
constexpr const char* ZERO_FILE = "/zero";

struct Zero {
  int32_t number;  // the setting zero_again that it was set with. 0: there is none
  crack::Look look;
};

OneWire bus(PIN_TEMPERATURE);
crack::Watch watch;
crack::Look last = {0, 200};  // the temperature stays the last good one if the probe fails
Zero zero = {0, {0, 200}};
bool zeroLoaded = false;
bool positionGood = false, temperatureGood = false;
uint32_t lookedAt = 0;

bool alarmTold = false, faultTold = false;  // as the receiver knows them
bool alarmSent = false, faultSent = false;  // as in the report on its way

bool fault() { return !positionGood || !temperatureGood; }
float change() { return crack::changeUm(last, zero.look, SPAN_MM, setting(sensorlink::kExpansion)); }

// ---------- The two sensors ----------

void startTemperature() {
  // 11 bits: write the scratchpad (two spare bytes and the resolution). There is one probe on the wire.
  if (!bus.reset()) return;
  bus.skip();
  bus.write(0x4E);
  bus.write(0);
  bus.write(0);
  bus.write(0x5F);
  bus.reset();
  bus.skip();
  bus.write(0x44);
}

// Returns false if it did not answer properly.
bool readTemperature(int16_t& tenths) {
  uint8_t data[9];
  if (!bus.reset()) return false;
  bus.skip();
  bus.write(0xBE);
  for (uint8_t& b : data) b = bus.read();
  if (OneWire::crc8(data, 8) != data[8] || data[4] == 0) return false;  // all zeros: a short circuit
  const int16_t raw = static_cast<int16_t>(data[1] << 8 | data[0]);
  if (raw == 0x0550) return false;  // 85 °C: it lost power and has not measured
  tenths = crack::tenths(raw);
  return true;
}

// Returns false if the rod is at its end or a wire is broken.
bool readPosition(float& um) {
  constexpr size_t COUNT = 64;
  uint16_t wiper[COUNT], supply[COUNT];
  // 0 to 3.6 V, because the supply itself is measured too. The battery's reading needs the other
  // range, which is put back below.
  analogReference(AR_INTERNAL);
  analogReadResolution(14);
  analogSampleTime(10);
  analogCalibrateOffset();
  pinMode(PIN_POSITION, INPUT);
  delay(2);
  for (size_t i = 0; i < COUNT; i++) {
    wiper[i] = analogRead(PIN_POSITION);
    supply[i] = analogReadVDD();
    delayMicroseconds(300);
  }
  pinMode(PIN_POSITION, INPUT_PULLDOWN);
  delay(10);  // the capacitor on the wire has to empty if nothing holds it up
  const float pulledDown = analogRead(PIN_POSITION);
  analogReference(AR_INTERNAL_3_0);
  analogReadResolution(12);
  analogSampleTime(3);

  const float w = crack::middleMean(wiper, COUNT);
  um = crack::positionUm(w, crack::middleMean(supply, COUNT), GAUGE_OHMS, SERIES_OHMS, TRAVEL_UM);
  return crack::plausible(um, TRAVEL_UM) && !crack::wireBroken(w, pulledDown);
}

// ---------- Zero ----------

// Zero is set once for each new number in the setting zero_again, and only with both sensors well.
// A repeated radio message or a restart therefore changes nothing.
void lookAfterZero() {
  if (!zeroLoaded) {
    if (!readFile(ZERO_FILE, &zero, sizeof(zero))) zero.number = 0;
    zeroLoaded = true;
  }
  const int32_t wanted = setting(sensorlink::kZeroAgain);
  if (wanted == zero.number || (wanted != 0 && fault())) return;
  const Zero next = {wanted, last};
  if (!writeFile(ZERO_FILE, &next, sizeof(next))) return;  // tries again at the next look
  zero = next;
  watch.reset();
}

// ---------- One look ----------

void look() {
  digitalWrite(PIN_POWER, LOW);
  delay(20);
  positionGood = temperatureGood = false;
  for (int i = 0; i < TRIES && fault(); i++) {
    if (!temperatureGood) {
      startTemperature();
      delay(CONVERSION_MS);
      temperatureGood = readTemperature(last.tenths);
    }
    float um;
    if (!positionGood && readPosition(um)) {
      last.um = um;
      positionGood = true;
    }
  }
  digitalWrite(PIN_POWER, HIGH);
  pinMode(PIN_POSITION, INPUT_PULLDOWN);
  lookedAt = millis();
  lookAfterZero();
  // While the gauge can't be read, a warning stays as it was.
  if (positionGood && zero.number != 0) watch.update(change(), setting(sensorlink::kHighGapUm));
}

// ---------- What every sensor product has to give ----------

void prepareSensor() {
  digitalWrite(PIN_POWER, HIGH);  // before it becomes an output, so that nothing is switched on
  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, HIGH);
  pinMode(PIN_POSITION, INPUT_PULLDOWN);
  pinMode(PIN_TEMPERATURE, INPUT);
}

void measure(sensorlink::Report& report, float) {
  look();
  alarmSent = watch.alarm();
  faultSent = fault();
  const bool hasZero = zero.number != 0;
  if (positionGood && hasZero) report.values.add(sensorlink::kGapChange, crack::hundredths(change()));
  if (positionGood) report.values.add(sensorlink::kGap, crack::hundredths(crack::gapUm(last, SPAN_MM, setting(sensorlink::kExpansion))));
  if (temperatureGood) report.values.add(sensorlink::kTemperature, last.tenths);
  if (hasZero) report.values.add(sensorlink::kAlarm, alarmSent);
  report.values.add(sensorlink::kSensorFault, faultSent);
}

// Asked every two seconds during sleep.
bool reportNow() {
  static bool tooEmpty = false;
  if (millis() - lookedAt >= (watch.unsure() ? LOOK_SOON_MS : LOOK_MS)) {
    // Leave the sensors alone when the battery is nearly empty.
    tooEmpty = readBatteryMv() < BATTERY_STOP_MV;
    if (tooEmpty) lookedAt = millis();
    else look();
  }
  if (tooEmpty) return false;
  return watch.alarm() != alarmTold || fault() != faultTold;
}

void reported(bool delivered) {
  if (!delivered) return;
  alarmTold = alarmSent;
  faultTold = faultSent;
}

void setup() { beginNode(); }
void loop() { runNode(); }
