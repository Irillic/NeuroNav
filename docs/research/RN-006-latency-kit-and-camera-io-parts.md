# RN-006: Latency kit and camera I/O parts, available in India

| Field | Value |
|---|---|
| State | Draft |
| Date | 2026-12-04 |
| Question | Does the Arduino Nano 33 IoT listed by robu.in suit the D-39 latency kit and the later M4 camera trigger, what mates with the camera's 6-pin I/O connector, what are its ratings, and which other parts are needed and in stock in India? |
| Decision it supports | The D-39 orders: the latency kit now, and the I/O cable "after a check" (roadmap M2, Hardware) |
| Related | D-30, D-32, D-34, D-39; RN-004 (F7, F10) |

## Answer in brief

The robu.in board (ABX00027) is the right board electrically, but it is the version **without headers**; D-39 asked for headers. The version with headers (ABX00032) is in stock at DigiKey India for less. The camera's I/O connector is a 6-pin, 1.27 mm pitch, dual-row socket. Basler sells no cable for it, so a short cable has to be made from a 1.27 mm 2×3 male header. The camera inputs accept 0–3.4 V and read 1.8 V or more as high, so a 3.3 V board's output is within the ratings. Use 330 Ω for the LED: 220 Ω comes close to the board's 7 mA pin limit.

## Findings

| # | Finding | Label | Source |
|---|---|---|---|
| F1 | robu.in listing: "Official Arduino Nano 33 IOT ABX00027", SKU 957158, ₹2,709.00, `InStock` | Verified | S7 |
| F2 | robu.in "Official Arduino Nano 33 IOT with Header ABX00032", SKU 1292363, ₹2,819.00, `OutOfStock` | Verified | S8 |
| F3 | Arduino lists both SKUs for the board: "sku: [ABX00027, ABX00032]". Its certification files are named "ABX00027-CERT_RoHS_without headers" and "ABX00032-CERT_RoHS_with headers" | Verified | S5, S6 |
| F4 | "The board exposes two 15 pin connectors which can either be assembled with pin headers or soldered through castellated vias" | Verified | S3 |
| F5 | "Nano 33 IoT and Nano 33 IoT with headers only supports 3.3V I/Os and is **NOT** 5V tolerant". Also: "the 5V pin does NOT supply voltage but is rather connected, through a jumper, to the USB power input" | Verified | S3 |
| F6 | "I/O Voltage: 3.3V", "DC Current per I/O Pin: 7 mA", "USB connector: Micro USB" | Verified | S4 |
| F7 | Camera I/O connector: "6-pin socket connector with a 1.27-mm pitch dual-row receptacle". Cable: "The camera-side connector must be terminated with a 1.27 mm pitch dual-row plug". No connector maker or part number is given | Verified | S1, S2 |
| F8 | Pinout: pin 1 "3.3 VDC; max. 20 mA", "Power output. Do not apply any external voltage"; pin 2 "Ground"; pins 3–6 "Line 1" to "Line 4", GPIO, "Preset: Input line" | Verified | S1 |
| F9 | Pin positions (drawing viewed from the back, USB socket to the right): top row 6, 4, 2; bottom row 5, 3, 1. Pin 1 is next to the USB socket. The photo shows a female socket | Verified (figure viewed) | S1, S2 |
| F10 | GPIO lines are "directly connected to the FPGA (unbuffered …). Therefore, they are not protected against overcurrent or overvoltage", "compatible with low-voltage TTL (LVTTL) signals", and "on the same electrical potential as the circuit board" | Verified | S1 |
| F11 | As input: "4.2 VDC" absolute maximum; "0–3.4 VDC" safe range; "0–0.7 VDC" logical 0; "1.8–3.4 VDC" logical 1; leakage "10 μA"; "Internal pull-up resistor: 25 kΩ typical, 7 to 41 kΩ" | Verified | S1 |
| F12 | As output: "3.4 VDC" absolute maximum; "2.4–3.3 VDC" logical 1; "Maximum current allowed through the output circuit: 2 mA". A pull-down "should be 1.8 kΩ or greater so that the current limit is not exceeded" | Verified | S1 |
| F13 | Before wiring: "use the Line Mode feature to configure the line as an input or output line", and "Before you apply signals to the GPIO lines, connect the camera module to a USB port" | Verified | S1 |
| F14 | DigiKey India, Sullins GRPB032VWVN-RC: header, male, "Square" contacts, gold, pitch "0.050" (1.27mm)", 6 positions, 2 rows, unshrouded, through hole, mating length 3.00 mm; ₹40.90, `InStock` | Verified | S10 |
| F15 | DigiKey India ABX00032 ₹2,368.24 `InStock`; Yageo CFR-25JB-52-220R ₹9.51, -330R ₹10.46, -1K8 ₹9.51, all `InStock` (1/4 W, through hole) | Verified | S11 |
| F16 | robu.in, in stock: USB-A to Micro USB cable 1 m (SKU 1815540, ₹147); 830-point breadboard (SKU 618319, ₹159); 5 mm red diffused LED (SKU 616130, ₹0.75, title "Pack of 50"); male–male jumpers 40 × 30 cm (SKU 31294, ₹79) and 40 × 40 cm (SKU 815847, ₹129); 60-piece 1/4 W resistor assortment (SKU 312321, ₹149, values not listed). Out of stock: jumpers 10 cm and 20 cm, and the 40-pin combo | Verified | S9 |
| F17 | element14 India lists ABX00032 at about ₹2,320 with stock; Robocraze lists it at ₹2,979, out of stock | Assumption (search summary; pages refused the script) | S13, S14 |

**Calculated (Assumption: red LED forward voltage 1.8–2.2 V, which robu.in does not state):** the LED current is (3.3 V − V<sub>F</sub>) ÷ R. With 220 Ω that is 5.0–6.8 mA, close to the 7 mA limit (F6). With 330 Ω it is 3.3–4.5 mA.

**Calculated for M4 (Assumption: the camera's pull-up goes to 3.3 V, which Basler does not state):** a series resistor R between the Arduino and a camera input:
- To keep the current within 2 mA if the camera line were ever set as an output (F12), R must be at least 3.3 V ÷ 2 mA = 1.65 kΩ.
- With the weakest-case 7 kΩ pull-up (F11), an Arduino low still reads as 0 V (at most 0.7 V) only if R is no more than about 1.88 kΩ.
- 1.8 kΩ meets both, but the margin on the low level is only about 25 mV at worst case (0.68 V against 0.7 V).

## Conflicts between sources

- **How many camera I/O lines:** RN-004 noted that a 2021 Basler page lists "Digital Input 1, Digital Output 2, GPIO 2", and a search summary of an older dart I/O-board document says lines 3 and 4 were "not implemented". The current documentation (S1, version 139, 19 November 2026) lists four GPIO lines. S1 is newer. Only Lines 1 and 2 are needed here.
- **Pin current:** a retail listing gives 15 mA per pin (search summary only). Arduino's own specification says 7 mA (F6). This note uses Arduino's figure.

## Unknowns and limits

- **Will the header fit the socket?** Basler does not name the socket part, so whether the Sullins header seats properly is an Assumption. Test the fit before soldering.
- **Prices:**
  - I did not check whether DigiKey India's prices include GST, customs duty or shipping.
  - robu.in's prices and stock come from each page's product data at 2026-12-04 and change often.
  - It is unclear whether the LED price is per piece.
- **Unconfirmed product details:**
  - Whether ABX00027 ships with loose headers was not checked.
  - Whether the robu.in USB cable carries data is not stated (Assumption: "Compatible with Raspberry Pi, Arduino" suggests it does).
  - Whether the laptop has a free USB-A port was not checked.
- **Sources I could not read:**
  - Arduino's PDF datasheet and pinout could not be read here. The same datasheet text was read from Arduino's documentation source (S3).
  - element14 India returned HTTP 403 and Robocraze HTTP 429.
- **Not tested:** nothing was wired or measured.

## Recommendation

**Recommendation:**

1. **Board:** order ABX00032 (with headers) from DigiKey India (F2, F15). Keep robu.in's ABX00027 only as a fallback if someone can solder 2 × 15 pins (F3, F4).
2. **Rest of the latency kit:**
   - Use **330 Ω** for the LED. 220 Ω runs too close to the 7 mA pin limit (calculation, F6).
   - From robu.in: the cable, breadboard, LEDs and the 30 cm male–male jumper wires (F16).
   - From DigiKey India: single-value resistors (F15), because the robu.in assortment does not list its values.
3. **I/O cable, made in-house, one per camera plus spares:**
   - Parts: four GRPB032VWVN-RC headers (F14).
   - Connections: solder wires only to pin 2 (ground), pin 3 (Line 1) and pin 4 (Line 2). Leave pin 1, the camera's 3.3 V output, unconnected (F8).
   - Breadboard ends: male–male jumper wires cut in half, with heat-shrink over the joints.
   - Before first use, check the pin positions against F9. With the camera on USB, measure about 3.3 V between pins 1 and 2.
4. **Before wiring a camera at M4:**
   - Set the line to Input in pylon with the camera connected (F13).
   - Never use a 5 V board on these inputs (F11).
   - Whether to add a series resistor (about 1.8 kΩ, from the calculation) is an M4 design choice, best decided after measuring the voltage at the camera input.
5. **Mechanical team brief:** both sockets are on the back of the camera board, side by side (F9). The camera carrier must leave room to plug in the I/O plug next to the USB cable (D-32).

## Proposed next step

1. The user decides the board variant and supplier, then places the D-39 order.
2. When the parts arrive: test-fit one header in a camera socket, then build and check the cable as in Recommendation 3.

## Sources

| # | Title | Location | Version or date | Accessed | How read |
|---|---|---|---|---|---|
| S1 | Basler docs, daA3840-45uc (incl. pinout and connector drawings) | https://docs.baslerweb.com/daa3840-45uc ; images `drawing-dart-classic-usb-pinout.svg`, `drawing-dart-r-usb-connectors.svg` | Version 139, 19 November 2026, AW001406 | 2026-12-04 | Full HTML downloaded, text extracted by script, quotes verbatim; drawings rendered and viewed |
| S2 | Basler knowledge article, dart USB I/O connector position | https://docs.baslerweb.com/knowledge/dart-usb-io-connector-position | No date found | 2026-12-04 | Full, including the photo |
| S3 | Arduino Nano 33 IoT datasheet (documentation source) | https://raw.githubusercontent.com/arduino/docs-content/main/content/hardware/nano/boards/nano-33-iot/datasheet/datasheet.md | Revision 5, 20/10/2026 | 2026-12-04 | Full |
| S4 | Arduino Nano 33 IoT tech specs | same folder, `tech-specs.yml` | main branch | 2026-12-04 | Full |
| S5 | Arduino Nano 33 IoT product page source | same folder, `product.md` | main branch | 2026-12-04 | Full |
| S6 | Arduino docs repository file list | https://api.github.com/repos/arduino/docs-content/git/trees/main?recursive=1 | main branch | 2026-12-04 | File names only |
| S7 | robu.in, Arduino Nano 33 IoT ABX00027 | https://robu.in/product/arduino-nano-33-iot/ | — | 2026-12-04 | Product data (JSON-LD) from the page |
| S8 | robu.in, Arduino Nano 33 IoT with Header ABX00032 | https://robu.in/product/arduino-nano-33-iot-with-header/ | — | 2026-12-04 | Product data (JSON-LD) |
| S9 | robu.in listings: `usb-a-male-to-micro-usb-male-cable`, `transparent-830-points-solderless-breadboard`, `5mm-red-dip-led-pack-of-50`, `male-to-male-jumper-wires-40-pin-30cm`, `…-40-pin-40cm`, `…-40pcs-20cm`, `…-40-pcs-10cm`, `20-cm-40-pin-dupont-male-male-male-female-female-female-cable-combo`, `100pcs-1-4w-metal-film-resistors-assortment-…` | https://robu.in/product/… | — | 2026-12-04 | Product data (JSON-LD) |
| S10 | DigiKey India, Sullins GRPB032VWVN-RC | https://www.digikey.in/en/products/detail/sullins-connector-solutions/GRPB032VWVN-RC/1786453 | — | 2026-12-04 | Product data and attribute table |
| S11 | DigiKey India results: ABX00032, CFR-25JB-52-220R, -330R, -1K8 | https://www.digikey.in/en/products/result?keywords=… | — | 2026-12-04 | Product data (JSON-LD) |
| S12 | Arduino ABX00027 datasheet PDF; ABX00032 full pinout PDF | https://docs.arduino.cc/resources/datasheets/ABX00027-datasheet.pdf ; https://docs.arduino.cc/resources/pinouts/ABX00032-full-pinout.pdf | — | 2026-12-04 | Not read: PDF text not extractable with the tools available |
| S13 | element14 India, ABX00032 | https://in.element14.com/arduino/abx00032/nano-33-iot-w-header-development/dp/3404693 | — | 2026-12-04 | Not read: HTTP 403; search summary only |
| S14 | Robocraze, Nano 33 IoT with headers | https://robocraze.com/products/arduino-nano-33-iot-headers | — | 2026-12-04 | Not read: HTTP 429; search summary only |
