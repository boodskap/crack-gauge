# Solar Crack Gauge

A small solar instrument that you can print and build yourself. It measures **how far a crack or a joint in a wall opens or closes**, in hundredths of a millimetre, day and night. A spring-loaded rod reaches across the crack, from one anchor to the other. It takes its own growth with heat out of the reading, and warns when the gap has changed by more than you allow. It sends by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).

**Who it is for:** construction and civil engineering, building maintenance, heritage and old buildings, bridges, tunnels, retaining walls, dams and canals, mines and quarries, and houses next to a building site. It suits any slow crack or joint that an engineer wants to follow.

> [!WARNING]
> **What it must not be used for**
> - **Deciding whether a building is safe.** It shows how one gap changes, at one point and in one direction. It cannot tell why, or how strong the wall still is. **A structural engineer decides,** and also chooses the limit for the warning.
> - **Warning people to get out.** It looks every ten minutes, and a message can get lost. A wall can also fail without this crack moving. If a crack suddenly grows, a wall bulges, doors begin to jam, plaster falls or you hear cracking, **leave, keep others out and call the fire service or an engineer.** Do not wait for this gauge, and do not go near to read or fit it.
> - **Protecting machines, or in place of a certified alarm.**
> - **Explosive areas,** such as coal mines or places with fuel, gas, solvent or explosive dust.

## What it does

- **Follows one gap over 10 mm of travel** and reports it in steps of 0.01 mm.
- **Corrects for its own heat growth.** A temperature probe lies against the metal of the position sensor.
- **Warns when the gap has opened or closed by more than your limit,** at first 1 mm, seen in two looks in a row.
- **Notices a rod at its end, a cut wire or a dead probe,** and says so instead of showing a wrong value.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  P[Rod across the crack] -- 1 m cable --> A[Solar case on the same wall]
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Fitting it](#fitting-it) · [Setting it up](#setting-it-up) · [Check it](#check-it) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## How it fits together

![Cutaway on a cracked wall: the solar case on the left of the crack, and below it the gauge base, the position sensor with its rod across the crack, and the target block on the other side](docs/images/cutaway.png)

![The gauge taken apart, with every part named](docs/images/exploded_gauge.png)

![Exploded view of the solar case with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The first one leaves out the gauge's cover and both cables, to show what is behind them. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked and loose parts instead. Small details on the bought parts are simplified. We could not open the maker's drawing of the position sensor, so its length, its tip and the place of its cable are our guess, and yours may look different.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## How it works

The position sensor is a sliding resistor with a spring that pushes its rod out. Its body is fixed to the wall on one side of the crack, and the rod's tip rests on a steel plate on the other side. When the crack opens, the rod follows it. Nothing is stretched, and a crack that closes simply pushes the rod back in.

Every ten minutes the program gives both parts their supply for about half a second. It compares the voltage at the sliding contact with the supply itself, so a weaker battery does not change the reading. Then it switches everything off again.

### Why it corrects for heat, and what it does not correct

In the heat, the metal between the two anchors grows and pushes the rod in. That looks as if the crack had closed. Here it is about 39 mm of aluminium and 20 mm of steel, and by our calculation it grows by about **0.0013 mm for each degree**, or 0.04 mm between a cold night and a hot afternoon 30 °C warmer. The program adds that back and reports every gap as it would read at 20 °C.

The printed parts grow several times more than metal. So the sensor is glued in line with the wall screws of its base, and the steel plate sits in line with the screws of its block. The plastic then grows away from both lines and should not move the reading.

**The wall's own movement stays in the reading, on purpose.** Most cracks open and close a little every day and every season as the building warms and cools. Watch the gap for some weeks, better a whole year, before you call a change a trend. Always compare it with `temperature_c`.

## Parts and cost

It costs about **₹6,000**, and more than half of that is the position sensor. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Position sensor KTR-10**, spring return, 10 mm travel, 5 kΩ, 18 × 18 mm body, 1 m cable, IP65. Read the note below | 1 | 3,250 (est.) |
| **Electronics** | | **2,120** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| DS18B20 waterproof probe, 6 × 50 mm steel tip, 1 m cable ([Robocraze](https://robocraze.com/products/ds18b20-waterproof-digital-thermometer-sensor-probe)) | 1 | 64 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| SS8550 transistor ([Quartz Components](https://quartzcomponents.com/collections/newest-products/products/ss8550-pnp-transistor-1-5a)) | 1 | 3 |
| USBLC6-2SC6 surge protection, on a small SOT-23-6 adapter board for hand wiring | 1 | 40 (est.) |
| JST XH plug and socket with wires, 6-pin | 1 | 20 (est.) |
| Resistors 47 Ω (half a watt), 100 Ω, 1 kΩ, 4.7 kΩ (2), 100 kΩ; capacitors 100 nF (2), 1 µF | | 18 (est.) |
| **Fixing** | | **180 (est.)** |
| Stainless steel plate, 20 × 20 × 3 mm, one side smooth | 1 | 30 |
| 4 × 40 mm **pan head** stainless screws with wall plugs | 8 | 60 |
| Two-part epoxy glue; soft closed-cell foam strip, 8 mm wide and 3 mm thick; three outdoor cable ties | | 90 |
| **Printing and assembly** | | **500 (est.)** |
| ASA filament, about 250 g; small screws as below; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink | | 500 |

**About the position sensor.** Several makers sell it under the name KTR, among them Welltek in Vadodara. We read its data in search results only, because the makers' and shops' own pages did not open for us. We saw no Indian price for the 10 mm version: ₹3,250 is what the 5 mm version cost on IndiaMART. Alibaba sellers asked about 15 to 17 US dollars each, before delivery and customs. **Before you print the gauge parts, ask the seller for a drawing,** and check these points:

- The body is 18 mm wide and high. The parts take 17 to 22 mm if you change `body_w` in the source and print again.
- The rod springs **out** by itself. The kind with a rod end that has to be bolted on does not fit.
- The resistance. Sellers name 1, 2 and 5 kΩ. Ask for 5 kΩ, [measure yours](#loading-the-firmware) and write it into the program.

**Screws for the prints**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 8 | Hood, and gauge cover |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| M2.5 × 14 mm pan head | 4 | Shelf to base, from below. Longer ones can come through beside the battery |
| M3 × 16 mm pan head | 2 | Strap over the position sensor |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up. By our check the parts are meant to print without supports. [The 3MF file](hardware/printed_parts_plates.3mf) holds everything, with the settings below. [The STEP file](hardware/crack_gauge.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `gauge_base` | 1 | **6, 50%** | Holds the sensor and the temperature probe on one side of the crack |
| `strap` | 1 | **6, 50%** | Presses the sensor onto the base |
| `target_block` | 1 | **6, 50%** | Holds the steel plate on the other side |
| `gauge_cover` | 1 | 4, 30% | Goes over all of it. Prints with its top down |
| `shelf_mount` | 1 | **6, 50%** | Carries the case on the wall. Prints upside down. The pressure sensor's shelf looks the same but has a smaller cable hole |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors. This base has a 10 mm cable hole, so do not take one from another sensor |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle, 0.2 mm layers and ASA, which stands the sun. PLA would slowly give way under the rod's spring. Do not use fewer walls or less infill for the parts marked 6, 50%, and do not use a part whose layers come apart.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would spoil the reading.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

If the pin is not cut, the gauge reads wrong **without** a warning, because the 10 kΩ pull the reading up. So do not skip the meter check.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery + and −, through the plug | XIAO BAT+ and BAT− pads |
| 3V3 | SS8550 emitter (E) |
| 100 kΩ | Between SS8550 base (B) and emitter |
| D7 | 4.7 kΩ, then SS8550 base |
| SS8550 collector (C) | "Switched 3.3 V" point |
| 1 µF | Between switched 3.3 V and GND |
| 4.7 kΩ | Between switched 3.3 V and D6 |
| Switched 3.3 V | 47 Ω, then plug **+** and plug **V** |
| Second 100 nF | Between plug + and GND, at the plug |
| Plug **S** | 1 kΩ, then the wire on D0 |
| First 100 nF | Between D0 and GND |
| Plug **D** | 100 Ω, then D6 |
| Plug **−** and plug **G** | GND |
| USBLC6-2SC6 pins 1 and 6 | Plug S |
| USBLC6-2SC6 pins 3 and 4 | Plug D |
| USBLC6-2SC6 pin 5 / pin 2 | Plug + / GND |

**On the plug's cable side**

| Contact | Wire |
|---|---|
| **+** and **−** | The two outer wires of the position sensor. Which is which comes out in [Check it](#check-it) |
| **S** | The position sensor's sliding contact. It is the wire whose resistance to **both** others changes when you push the rod. Between the two outer wires it stays the same |
| **V**, **D**, **G** | The probe's supply (often red), data (often yellow) and ground (often black) |

> [!CAUTION]
> **Take the switched supply from 3V3, never from the battery or 5V.** More than 3.3 V on D0 or D6 can destroy the XIAO. Do not leave out the 47 Ω resistor: it is meant to keep the radio's supply up if a cable outside gets a short. Cover every joint with heat-shrink. Transistor legs and wire colours differ between makers, so go by your parts' own sheets.

The radio board uses D1 to D5 and D8 to D10, so leave those free.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/crack_gauge_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (AO3401A) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- The battery, panel, heat switch and gauge have plugs of their own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `crack_gauge.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/crack_gauge_gerbers.zip`](hardware/pcb/fabrication/crack_gauge_gerbers.zip) | The board maker |
| [`crack_gauge_parts_list.csv`](hardware/pcb/fabrication/crack_gauge_parts_list.csv), [`crack_gauge_placement.csv`](hardware/pcb/fabrication/crack_gauge_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`crack_gauge_schematic.pdf`](hardware/pcb/fabrication/crack_gauge_schematic.pdf), [`crack_gauge_assembly_drawing.pdf`](hardware/pcb/fabrication/crack_gauge_assembly_drawing.pdf) | Reviewing and building |
| `crack_gauge.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs and the two radio boards are soldered by hand.

**Plugs:**

| Plug | Type | For |
|---|---|---|
| J1 BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it |
| J2 SOLAR | JST XH, 2 pins | The panel |
| J3 HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| J4 GAUGE | JST XH, 6 pins | Both cables of the gauge. From left to right as printed: **+, S, −, V, D, G** |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the four sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
5. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. The tray's cable tie slots cannot hold it either: use tape and a foam pad.

1. **Cut every pin under the board to 2 mm or less.** Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The wires come up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board. It goes between the two rows of pin tips, at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap.
4. Close the hood. It should touch the pad lightly and so keep the board down. If you have to press the hood to close it, the pad is too thick.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm), the thickness of both radio boards (1.2 mm), and the order of the SS8550's legs (1 B, 2 E, 3 C). Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire**.
3. **Measure the resistance between the two outer wires of your position sensor** and write it into `GAUGE_OHMS` in [`config.h`](firmware/crack_gauge/config.h).
4. Open `firmware/crack_gauge`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

**The case**

1. Screw the shelf to the base from below with four **M2.5 × 14 mm** screws, snug and no further.
2. Lead both 1 m cables up through the shelf and the base, and up through the tray's corner opening. If a plug or the probe does not pass, put the 6-pin plug on afterwards. Hold the cables to the shelf with a cable tie through its two slots, so that a tug does not reach the plug.
3. Tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws. No wire may be pinched, or lie across the battery.
4. Lay the circuit board on the tray [as described above](#circuit-board). For a hand-wired unit, lay the radio stack on 2.5 mm foam tape that does not conduct, and stick a pad of soft foam on it, 1 to 1.5 mm thicker than the gap to the hood's roof and clear of the sunshade's nuts. Do not put cable ties round the tray.
5. Stick the LoRa antenna flat inside the hood's long wall.
6. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cables' hole in the base with neutral-cure silicone. Let it dry for a day.
7. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.

**The gauge**

8. Lay the temperature probe in the long groove of the gauge base. It must touch the sensor's metal body once that is in.
9. Clean and roughen the underside of the sensor's body. Put **a narrow line of epoxy in the shallow groove across the base, and nowhere else.** That line decides where the sensor is held. Lay the sensor in with its rod pointing away from the cable slots, and its body in the place shown in the picture.
10. Put the strap over it with two M3 × 16 mm screws, just tight enough that the body cannot move. Too tight, and the slide sticks. Push the rod in and let go: it must come back out fully, every time. Leave the epoxy to set for as long as its maker says.
11. Glue the steel plate into the pocket of the target block with epoxy, its smooth side out. Press it flat against the back.
12. Hold both cables with a cable tie through the two slots of the base.
13. [Set it up](#setting-it-up) and do steps 1 to 3 of [Check it](#check-it) now, on the table.

## Fitting it

**First ask the owner, and in an old or listed building the authority too.** Let the engineer choose the crack and the place on it. If the wall looks as if it could fall, nobody should go near it.

1. **Look for hidden cables and pipes** with a detector before you drill. Old plaster, board and paint can hold asbestos or lead: do not drill into it before someone has checked. Wear eye protection and a dust mask. On a ladder, work with two people, and not in a thunderstorm.
2. Choose a flat place where the wall is sound for about 80 mm on **both** sides. Loose plaster moves by itself, so fix the screws in brick, stone or concrete behind it. Do not drill into the crack's crumbling edge.
3. **Keep the solar case and the gauge base on the same side of the crack.** Nothing but the rod may join the two sides. The case can go up to about 60 cm away, in the sun. Fix its shelf with four 4 mm pan head screws and plugs. Countersunk heads can split the print. Do not hang it over a door or a path.
4. Draw a line **at right angles to the crack**. The rod lies along it. Screw the gauge base down with two screws, 50.4 mm apart, so that the middle of the crack is about 30 mm from the line through these screws. If the base rocks, level it with a thin layer of epoxy and not with the screws.
5. Hold the target block on the other side, with the rod's tip on the middle of the steel plate and pushed in about halfway. The line through its two screws, which are 45 mm apart, is then about **59 mm** from the line through the base's screws. Before you drill, let a helper hold it there and press the reset button for a report. Then mark, drill and screw it down.
6. Press reset for another report. `gap_mm` should be **between 3 and 5**. That leaves about 5 mm for the crack to open and 3 mm to close.
7. Stick the foam strip on the cover's rim, but leave out about 20 mm at the lowest edge so that water can drain. Screw the cover to the **gauge base only**, with four M2.5 × 10 mm screws. It must not touch the target block. **Do not seal the rim with silicone:** it would tie the two sides of the crack together and pull on the gauge.
8. Let the cables hang in a loop below the case, so that rain drips off.
9. **[Set zero](#setting-it-up)** after a day, when the glue and the plugs have settled.

If the anchors are not 59 mm apart, write the real distance between the two lines into `SPAN_MM` in `config.h`.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The gauge gets its own card on the receiver's web page.
2. Open the card's settings, give it a name, and set these:

| Setting | At first | What it does |
|---|---|---|
| `zero_again` | 0 | **Change this number, for example to 1, and the present gap becomes zero.** Each new number sets zero once. While it is 0 there is no zero, no `gap_change_mm` and **no warning** |
| `high_gap_um` | 1000 | Warn when the gap has opened or closed by more than this since zero, in thousandths of a millimetre. 1000 is 1 mm. Ask the engineer |
| `period_s` | 1800 | Seconds between reports. Warnings come sooner |
| `expansion` | 21 | Heat growth of the gauge's metal, in millionths for each degree. Leave it unless you [measured it](#check-it) |

Zero is kept when the battery runs empty. If the gauge cannot be read at that moment, zero is set as soon as it can.

It reports:

| Name | Meaning |
|---|---|
| `gap_change_mm` | How far the gap has changed since zero. Above 0: it has opened |
| `gap_mm` | How far the rod is out, as it would be at 20 °C. This is not the width of the crack |
| `temperature_c` | Of the position sensor |
| `alarm` | The change is above your limit, in two looks in a row. It ends when the change is a tenth inside the limit |
| `sensor_fault` | The rod is at its end, a wire is broken or the temperature probe does not answer. A value that could not be read is left out, and a warning stays as it was |
| `battery_mv`, `charging`, `battery_low` | Its battery |

The gauge looks every ten minutes, and again after one minute if the change is above the limit. So a warning should be sent within about eleven minutes.

### Settings over USB

Connect the gauge by USB, with the hood off in a dry place, and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set high_gap_um 500`. Close the Serial Monitor and the gauge starts again with them. After 15 minutes it starts again by itself. Settings that were answered with OK are kept.

## Check it

1. **Try the direction.** Push the rod in a little and keep it there until the next report, or press the reset button to get one at once. `gap_mm` must get **smaller**. If it gets bigger, swap the wires on **+** and **−**.
2. **Try the size.** Lay a feeler gauge or a metal strip of known thickness between the rod's tip and the steel plate, with both parts screwed to a board. The reading must fall by that thickness. If it is off by the same share every time, check `GAUGE_OHMS`.
3. **Try the faults.** Let the rod come out all the way: `sensor_fault` should be yes. Pull the 6-pin plug: the same.
4. **Try the warning.** Set zero, move the rod by more than the limit, and wait. Set zero again afterwards.
5. **Measure the heat growth, if you need the last hundredths.** Screw both parts to a thick piece of steel or glass whose growth you know, and log it for a day in the sun. If `gap_change_mm` still follows the temperature after you take off the growth of that piece, change `expansion`.
6. **On the wall,** note the crack's width with a crack ruler and take a photo on the day you set zero. Compare every few months.
7. **After every knock,** and once a year: look at the screws, the glue and the prints, clean the steel plate, move the rod in and out once, and set zero again. Write down the old value first. Replace a part that has cracked, bent or turned chalky.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 60}` | `00 01 A0 38` | Minutes between reports, 1 to 720 |
| `{"high_gap_um": 500}` | `00 50 E8 07` | Warn at a change of more than 0.5 mm |
| `{"zero_again": 1}` | `00 4B 02` | Set zero now. Use another number the next time |
| `{"expansion": 20}` | `00 70 28` | Heat growth of the gauge |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

The gauge keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked.

## Battery life

**This is an estimate. Nothing has been measured.** With the home receiver and a report every half hour, the gauge should use about 3 mAh a day, nearly all of it for the radio board. The 144 looks a day need about 0.3 mAh of that. A 500 mAh cell would then last **three to four months without sun**. In direct sun the panel should refill a day's use within an hour. A wall that faces away from the sun gets much less, so look at `battery_mv` in the first weeks. LoRaWAN over a long distance uses more.

Below 3.55 V it reports only once an hour, but still sends warnings. Below 3.3 V it no longer measures, **sends nothing and gives no warnings** until the sun has charged it. So look into it when the receiver has not heard from it for a while. To charge by USB, take the hood off in a dry place. The heat switch stops charging by the sun above 40 °C, but not charging by USB.

If the program hangs, a watchdog in the chip restarts it within 15 minutes.

## Limits and cautions

- **Not a judgement on whether a building is safe,** and no alarm to get people out: see [the top of this page](#solar-crack-gauge).
- **One direction only.** It sees the two sides move apart or together, along the rod. If one side slides up, down or out of the wall, it sees little or nothing. That needs two or three gauges at right angles, or an engineer's tell-tale.
- **10 mm of travel.** A crack that opens further ends in `sensor_fault`. Do not let a warning stand until then.
- **Accuracy.** The steps are 0.01 mm. We expect a change to be right to about 0.05 mm over a season, with an error of 1 to 2% on large changes. We have not measured it. Cheap position sensors differ.
- **Slow drift of the plastic.** The rod pushes on the target block all the time, with a spring that we took as 6 N. Our estimate for the ASA block at a steady 60 °C is a movement of up to 0.03 mm in ten years, as if the crack had opened. The strength of your sensor's spring is not confirmed.
- **Plaster, plugs and glue** can creep more than that in the first days. Set zero after they have settled.
- **Sun on one side only** warms the parts unevenly, and the probe feels one spot. Trust the readings from before sunrise most.
- **A stuck rod looks like a crack that does not move.** Dust, ice or paint can do it, and the gauge cannot tell. A steady value that does not even breathe with the weather is a reason to look.
- **Lightning.** The surge protection is meant for static and distant lightning only.
- **Rain.** The case and the cover shed rain but are not sealed. The sensor is sold as IP65, and the cover's rim lets water drain. No test was made. Do not use it under water or where a jet hits it.
- **Strength is only simulated,** for parts printed in ASA at 60 °C with the settings above. Our goal was an estimated margin of 2. The shelf gave 3.3 to 5.5 for a push or pull of 100 N (about 10 kg) at the top of the case, and 3.7 for a tug of 100 N on a cable. The gauge base gave 5.3 to 6.9 for a knock of 100 N on the cover and 3.2 for a pull on it. The target block gave 6.5 for a bump of 50 N and 4.8 for ten years of the rod's push, and the strap 5.7 for ten years. No print was tested, and in our estimate a badly bonded shelf can break just below 100 N when it is pulled. Screws, plugs, glue and the wall itself were left out. Do not lean on it or use it as a handle.
- **Battery.** Do not use a swollen, dented or unprotected cell.
- **Privacy.** Readings to the receiver are signed, so they cannot be forged without your key, but anybody in range can read them. If a building's figures are secret, use LoRaWAN, which encrypts them.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the crack gauge and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 325 x 230 x 125 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The real size, resistance, spring force and slide of the KTR-10, over 100,000 small strokes.
- The reading against a micrometer over the full travel, and the heat correction from −10 to 60 °C on a glass or Invar bar.
- Six months beside a reference gauge on a real crack, through a rainy season.
- Creep of the printed parts under the spring, in a hot box, and of the glue line.
- A wet and dusty rod, ice, a cut cable, a short on every pair of wires, and battery life on a shaded wall.
- The shelf and the anchors, printed, loaded until they break.

**Improve**

- Use an LVDT, a vibrating wire or a digital scale sensor from a maker with a data sheet and a certificate, and metal anchors that are cast or bolted in.
- Measure in two or three directions, and add tilt.
- Join the two anchors with an Invar or carbon rod, so that hardly any correction is needed.
- Keep readings in the unit when the radio link is down, and stamp them with the time.
- Tell a rod that is stuck from a crack that rests, by its daily movement.
- Put an M12 connector on the case, and mould the case and cover with seals (IP67).
- Make one board with its own certified radio module, in place of the carrier board and the two bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Measuring displacement on structures and in the ground | ISO 18674-2 (extensometers), ISO 18674-1 for monitoring in general |
| Assessing existing structures | ISO 13822, and the local building authority |
| Calibration | An NABL laboratory in India, ISO/IEC 17025 |
| Safety of measuring equipment, EMC and surges | IEC 61010-1, IEC 61326-1, IEC 61000-4-5, EN 301 489 |
| Water and dust | IEC 60529 (IP rating) |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, IEC 62443, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/crack_gauge`](firmware/crack_gauge) | The program. `crack_gauge.ino` and `crack_math.h` are about the gauge. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
