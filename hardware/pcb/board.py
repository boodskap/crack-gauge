"""Crack gauge board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The whole tray, but for the corner where the cables come up
b = Board("crack_gauge", "Crack gauge board", version="0.1", date="2026-12-26",
          outline=[(-33, -20, 4.5), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 9.8, 0), (-33, 9.8)],
          notes=["Pins as in crack_gauge.ino: D0 the position sensor's middle contact, D6 the temperature probe's data,",
                 "D7 LOW = both sensors on. The supply of the sensors is measured by the program, so no reference is needed."])
# The radio boards' pins keep clear of the tray's steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(19.4, 9.6), wio=(19.4, -9.0), rot=-90, d0="POSITION", d6="TEMP", d7="SENSORS_ON")
b.battery(plug=(-15.3, 14.0), fet=(13.0, 10.4), res=(13.2, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(15.8, -6.4), schottky=(19.4, -6.4), zener_rot=90, schottky_rot=90)
b.radio_caps(c10u=(27.6, -5.0), c100n=(23.7, -9.2), rot10=90)

S = "Supply of the two sensors"
b.pnp_switch(2, "SENSORS_ON", "SENSOR_PWR", q=(2.2, 4.6), rb=(6.6, 5.8), rp=(6.6, 2.8), q_rot=180, block=S, base="4.7k")
b.cap("C3", "1uF", {1: "SENSOR_PWR", 2: "GND"}, (2.2, 1.0), 0, "0805", "X7R 16 V", S)
# Keeps a short on the cable from pulling down the radio's supply. The program allows for it
b.res("R6", "47", {1: "SENSOR_PWR", 2: "OUT_PWR"}, (-3.8, 1.6), 0, "1206", S)

G = "Position sensor and temperature probe"
# One plug with six pins for both cables, so that nothing can be swapped
b.jst("J4", "XH", 6, "GAUGE", {1: "OUT_PWR", 2: "SLIDER_OUT", 3: "GND", 4: "OUT_PWR", 5: "TEMP_OUT", 6: "GND"}, (-23.0, 3.6), 0,
      {1: "+", 2: "S", 3: "-", 4: "V", 5: "D", 6: "G"}, G)
# Right at the plug, before any resistor: takes static and the spikes that lightning nearby puts on the cables
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "SLIDER_OUT", 2: "GND", 3: "TEMP_OUT", 4: "TEMP_OUT", 5: "OUT_PWR", 6: "SLIDER_OUT"}, (-23.0, -5.0), 270, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", G)
b.cap("C4", "100nF", {1: "OUT_PWR", 2: "GND"}, (-17.0, -4.6), 90, "0805", "X7R 16 V", G)
b.res("R7", "1k", {1: "SLIDER_OUT", 2: "POSITION"}, (-11.5, -5.0), 0, block=G)
b.cap("C5", "100nF", {1: "POSITION", 2: "GND"}, (-3.4, -5.0), 0, "0805", "X7R 16 V", G)
b.res("R8", "100", {1: "TEMP_OUT", 2: "TEMP"}, (-11.5, -8.6), 0, block=G)
b.res("R9", "4.7k", {1: "SENSOR_PWR", 2: "TEMP"}, (-3.4, -8.6), 0, block=G)
run(b)
