# CAN Lighting and Parking ECUs

> Two automotive control units (lighting and parking assistance) on Arduino Mega boards that talk over a CAN bus, driven from a MATLAB GUI. The original firmware also runs on a PC in a small simulator with automated tests.

![Language](https://img.shields.io/badge/firmware-Arduino%20C%2B%2B-00979D)
![Simulation](https://img.shields.io/badge/simulation-C%2B%2B17%20%7C%20Python-blue)
![License](https://img.shields.io/badge/license-MIT-green)
![Status](https://img.shields.io/badge/status-academic%20project%202024%2F2025-lightgrey)

**Project status.** Academic project at ENSAM Rabat, 2024/2025: second-year project (PFA) in the Electrical Energy and Digital Industries program, done as a team of two (Raja Elhassan and Safae El Barge) and presented on 26 May 2025. The Arduino firmware, the MATLAB App Designer GUI and the lab photos are the **original project files, unchanged**. The PC simulator (`sim/`), the tests, the figures and this README were added later, for this repository.

---

## 2. Overview

### Short Explanation

A modern car has many small computers called ECUs. They share one wire pair, the CAN bus, instead of one wire per function. This project builds two of these ECUs on Arduino boards: one drives the car lights, the other reads two ultrasonic parking sensors. A MATLAB GUI on a PC sends a 4-digit command to a sender board, which puts it on the CAN bus. The right receiver reacts.

![Lab bench: Arduino Mega, MCP2515 CAN modules, ultrasonic sensors and LEDs](docs/images/lab_bench.jpg)

| | |
|---|---|
| **Problem** | Show how separate automotive functions can be controlled through one shared CAN bus, with a supervision interface on a PC. |
| **Solution** | Arduino Mega boards with MCP2515 CAN modules, in three roles: a sender (gateway from the PC serial port to CAN), a lighting receiver (9 LED outputs) and a parking receiver (2 ultrasonic sensors, 2 alert LEDs). A MATLAB App Designer GUI sends the commands. |
| **Validation** | Lab tests on the real hardware (from the report) and 12 automated tests that run the original firmware on a PC. |

### Key results

| Result | Value | Source |
|---|---|---|
| Lab tests passed on hardware | 4 lighting commands, 4 parking commands, serial link at 9600 baud | Project report, section III ([translation](docs/lab_tests.md)) |
| Automated firmware tests | 12 tests, 43 checks, all pass | `python run.py test` ([output](results/test_output.txt)) |
| CAN frame | ID 0x100, 8 data bytes, command sent as 4 ASCII characters | Firmware + [simulation log](results/lighting_serial.txt) |
| Blinker timing | 5 cycles of 500 ms on / 500 ms off, so 5 s per command | Firmware + [simulation trace](results/lighting_trace.csv) |
| Parking alert, default 20 cm threshold | LED turns off from 21.5 cm (true distance, 0.5 cm steps), because the firmware rounds the distance down to whole cm | [Simulation sweep](results/parking_sweep.csv) |
| Issue found by the tests | Pin D2 is used both as CAN interrupt input and as an LED output in `Receiver-Lighting.ino` | Test `known issue, D2 conflict after 3001`, see [REVIEW.md](REVIEW.md) |

---

## 3. Table of contents

1. [Title and status](#can-lighting-and-parking-ecus)
2. [Overview](#2-overview)
3. [Table of contents](#3-table-of-contents)
4. [Key concepts](#4-key-concepts)
5. [Architecture](#5-architecture)
6. [How it works](#6-how-it-works)
7. [Project structure](#7-project-structure)
8. [How to run](#8-how-to-run)
9. [Results](#9-results)
10. [Configuration reference](#10-configuration-reference)
11. [Design decisions and limitations](#11-design-decisions-and-limitations)
12. [Possible extensions and FAQ](#12-possible-extensions-and-faq)
13. [Author and license](#13-author-and-license)

---

## 4. Key concepts

### Short Explanation

A few terms from automotive electronics are used in this README. The table gives a one-line meaning for each.

| Term | Meaning |
|---|---|
| **ECU** | Electronic Control Unit: a small computer in a car that controls one function (lights, doors, engine). |
| **CAN bus** | Controller Area Network: a two-wire bus (CAN_H, CAN_L) where every node hears every frame. Each frame has an ID that says what it is about. |
| **Frame ID** | The number at the start of a CAN frame. Receivers use it to decide if the frame is for them. |
| **DLC** | Data Length Code: the number of data bytes in a frame (0 to 8). |
| **MCP2515** | A CAN controller chip. It builds and checks CAN frames and talks to the Arduino over SPI. |
| **TJA1050** | A CAN transceiver chip. It turns logic levels into the differential CAN_H/CAN_L signals. It sits on the same module as the MCP2515. |
| **SPI** | Serial Peripheral Interface: the 4-wire link between the Arduino and the MCP2515. |
| **INT pin** | MCP2515 output that goes LOW when a frame is waiting in its receive buffer. |
| **Mock** | A fake version of a library or a piece of hardware, used to run code on a PC. |

---

## 5. Architecture

### Short Explanation

The PC sends text commands over USB to a sender board. The sender turns each command into a CAN frame. All receivers see every frame; each one decides what to do with it. On the PC side of this repository, the same firmware files are compiled against a mock layer so they can run without hardware.

### Visual Diagram: hardware

```mermaid
flowchart LR
    GUI["PC: MATLAB App Designer GUI"] -->|"USB serial, 9600 baud, text like 3006"| TX["Sender node<br/>Arduino Mega + MCP2515"]
    TX -->|"CAN frame, ID 0x100, 500 kbit/s"| BUS(("CAN bus<br/>CAN_H / CAN_L"))
    BUS --> RL["Lighting receiver<br/>Arduino Mega + MCP2515<br/>9 LED outputs"]
    BUS --> RP["Parking receiver<br/>Arduino Mega + MCP2515<br/>2 ultrasonic sensors, 2 LEDs"]
```

### Visual Diagram: PC simulation

```mermaid
flowchart LR
    INO["firmware/*.ino<br/>original, unchanged"] --> NODES["sim/nodes.cpp<br/>one namespace per sketch"]
    MOCK["sim/arduino_mock<br/>Arduino.h, mcp_can.h"] --> NODES
    NODES --> TESTS["tests/test_firmware.cpp<br/>12 tests"]
    NODES --> SIMU["sim/simulate.cpp<br/>2 scenarios"]
    SIMU --> CSV["results/*.csv"]
    CSV --> PLOT["scripts/plot_results.py"]
    PLOT --> PNG["docs/images/*.png"]
```

### Node roles

| Node | Sketch | Inputs | Outputs |
|---|---|---|---|
| Sender (lighting) | `firmware/Send-Lighting/Send-Lighting.ino` | Serial text from the PC | CAN frames, ID 0x100 |
| Sender (parking) | `firmware/Send-Stationnement/Send-Stationnement.ino` | Serial text from the PC | CAN frames, ID 0x100 |
| Lighting receiver | `firmware/Receiver-Lighting/Receiver-Lighting.ino` | CAN frames (any ID) | 9 LED pins (D2 to D10) |
| Parking receiver | `firmware/Receiver-Stationnement/Receiver-Stationnement.ino` | CAN frames with ID 0x100, 2 ultrasonic sensors | 2 alert LEDs |

The two sender sketches have the same logic. Only the name of the ID constant differs.

---

## 6. How it works

### Short Explanation

A command is a 4-digit text, for example `3006`. The sender checks it, copies the 4 characters into the first 4 bytes of an 8-byte CAN frame and sends it. A receiver rebuilds the text from the frame and runs the matching action. The parking receiver also measures distances in every loop and lights an LED when an obstacle is closer than the threshold.

### Visual Diagram: one command

```mermaid
sequenceDiagram
    participant GUI as MATLAB GUI
    participant TX as Sender (Arduino + MCP2515)
    participant BUS as CAN bus
    participant RX as Lighting receiver
    GUI->>TX: writeline "3006" (serial, 9600 baud)
    TX->>TX: check: 4 characters, non-zero number
    TX->>BUS: frame ID 0x100, data 33 30 30 36 00 00 00 00
    BUS->>RX: frame in MCP2515 buffer, INT goes LOW
    RX->>RX: readMsgBuf, rebuild "3006"
    RX->>RX: blink D2 and D4, 5 times
    TX-->>GUI: "Commande envoyée : 3006"
```

### Steps

1. **GUI.** The user types a command in the "Command" field and clicks "Valider". The GUI sends it with `writeline`, which adds a newline. The radio buttons only animate the lamps drawn in the GUI; they do not send anything.
2. **Sender.** `Serial.readStringUntil('\n')` reads the line. The sender rejects text that is not 4 characters long or whose number value is 0. Otherwise it sends one frame.
3. **CAN frame.** The frame has ID 0x100 and 8 data bytes:

   | Byte | 0 | 1 | 2 | 3 | 4 to 7 |
   |---|---|---|---|---|---|
   | Content | 1st digit (ASCII) | 2nd digit | 3rd digit | 4th digit | 0x00 |
   | Example `3006` | 0x33 | 0x30 | 0x30 | 0x36 | 0x00 |

4. **Lighting receiver.** It checks `digitalRead(2)` (the MCP2515 INT line), reads the frame, rebuilds the 4-character text and compares it with the command table.
5. **Parking receiver.** In every loop it reads a pending frame if there is one, then measures the active sensors, prints the distances and sets the alert LEDs. It waits 400 ms between loops.

### Visual Diagram: parking receiver loop

```mermaid
flowchart TD
    A["loop()"] --> B{"INT pin LOW?"}
    B -- "yes" --> C["read frame"]
    C --> D{"ID == 0x100?"}
    D -- "yes" --> E["update active sensors<br/>or threshold"]
    D -- "no" --> F["ignore frame"]
    B -- "no" --> G["measure distances"]
    E --> G
    F --> G
    G --> H{"distance <= threshold?"}
    H -- "yes" --> I["LED on"]
    H -- "no" --> J["LED off"]
    I --> K["wait 400 ms"]
    J --> K
```

### Command table (from the firmware)

| Command | Receiver | Action |
|---|---|---|
| 3000 | Lighting | All LEDs off |
| 3001 | Lighting | Front right LED on (D2) |
| 3002 | Lighting | Front left LED on (D3) |
| 3003 | Lighting | Rear right LED on (D4) |
| 3004 | Lighting | Rear left LED on (D5) |
| 3005 | Lighting | Blink the 4 corner LEDs, 5 times |
| 3006 | Lighting | Right blinker: D2 and D4, 5 times |
| 3007 | Lighting | Left blinker: D3 and D5, 5 times |
| 3008 | Lighting | Hazard lights: D6 and D7, 5 times |
| 3010 | Parking | Both sensors off |
| 3011 | Parking | Front sensor only |
| 3012 | Parking | Rear sensor only |
| 3013 | Parking | Both sensors on |
| 0010 to 0100 | Parking | Set the alert threshold in cm (typed with 4 characters, for example `0030`) |

The serial messages are in French. The main ones: "Commande envoyée" (command sent), "Commande reçue" (command received), "Commande non reconnue" (unknown command), "Commande non valide" (invalid command), "Capteur AVANT / ARRIÈRE" (front / rear sensor), "Seuil" (threshold).

---

## 7. Project structure

### Short Explanation

`firmware/` and `matlab/` hold the original project files. Everything else is the PC simulation, its tests and its outputs.

```text
can-lighting-parking-ecu/
├── firmware/                      original Arduino sketches (unchanged)
│   ├── Send-Lighting/
│   ├── Receiver-Lighting/
│   ├── Send-Stationnement/
│   └── Receiver-Stationnement/
├── matlab/                        original App Designer GUI
├── sim/
│   ├── arduino_mock/              fake Arduino, Serial and MCP2515 APIs
│   ├── nodes.cpp / nodes.h        compiles the 4 sketches into one program
│   └── simulate.cpp               demo scenarios, writes results/
├── tests/test_firmware.cpp        12 tests on the original firmware
├── scripts/plot_results.py        draws the figures from results/
├── results/                       simulation outputs and test output
├── docs/                          lab test tables and images
├── run.py                         build, test and results commands
├── requirements.txt
├── REVIEW.md                      what was changed or found, and open questions
└── LICENSE
```

| File | Purpose |
|---|---|
| `firmware/Send-*/Send-*.ino` | Read a 4-digit command on serial, send it as a CAN frame. |
| `firmware/Receiver-Lighting/Receiver-Lighting.ino` | Run lighting commands on 9 LED pins. |
| `firmware/Receiver-Stationnement/Receiver-Stationnement.ino` | Select sensors, set threshold, measure distances, drive alert LEDs. |
| `matlab/PFA_AUTOMOTIVE.mlapp` | App Designer GUI: serial port settings, command field, lamp display. |
| `matlab/PFA_AUTOMOTIVE_source.m` | The GUI code as plain text, copied out of the `.mlapp` file so it can be read on GitHub. |
| `sim/arduino_mock/Arduino.h`, `mock.cpp` | Pins, Serial, `delay`, `pulseIn` and a virtual clock for each simulated board. |
| `sim/arduino_mock/mcp_can.h` | Same API as the `mcp_can` library; a frame sent by one node goes to all other nodes. |
| `sim/nodes.cpp` | Includes each `.ino` file inside its own C++ namespace. |
| `sim/simulate.cpp` | Lighting scenario (3006, 3007, 3008) and parking distance sweep. |
| `tests/test_firmware.cpp` | Checks frames, LED pins and serial messages for each command. |
| `scripts/plot_results.py` | Makes `lighting_timeline.png` and `parking_sweep.png`. |
| `docs/lab_tests.md` | English translation of the lab test tables from the report. |

---

## 8. How to run

### Short Explanation

The tests need only a C++17 compiler. The figures also need Python with matplotlib. The commands below were run on Windows 10 with g++ 13.2 and Python 3.14.

### Requirements

- g++ 12 or newer (for the `-ftrivial-auto-var-init=zero` flag). On Windows: MinGW-w64 (for example from [winlibs.com](https://winlibs.com)). On Linux: `sudo apt install g++`.
- Python 3.9 or newer.

### Run the tests

```bash
git clone https://github.com/c01des/can-lighting-parking-ecu.git
cd can-lighting-parking-ecu
python run.py test
```

Expected end of the output:

```text
[PASS] parking: frames with another ID are ignored

43 checks, 0 failed
```

### Run the scenarios and draw the figures

```bash
python -m venv .venv
# Windows: .venv\Scripts\activate    Linux/macOS: source .venv/bin/activate
pip install -r requirements.txt
python run.py results
```

This writes `results/lighting_serial.txt`, `results/lighting_trace.csv`, `results/parking_sweep.csv` and the two figures in `docs/images/`.

### Run on the real hardware

1. Install the Arduino IDE and the `mcp_can` library by Cory Fowler (Library Manager, search "mcp_can").
2. Wire each Arduino Mega to an MCP2515 module: INT to D2, SCK to D52, MOSI (SI) to D51, MISO (SO) to D50, CS to D53, VCC to 5V, GND to GND. Connect CAN_H to CAN_H and CAN_L to CAN_L between modules, with a 120 ohm termination at each end of the bus.
3. Upload one sketch per board from `firmware/`.
4. Open the serial monitor of the sender at 9600 baud and type a command, for example `3006`. Or open `matlab/PFA_AUTOMOTIVE.mlapp` in MATLAB (R2019b or newer, because the GUI uses `serialport`; it was saved with R2023a), enter the COM port number, click Connect, type the command and click Valider.

The wiring is from the project report (section 1.3). The hardware steps were not run again for this repository.

---

## 9. Results

### Short Explanation

The lab tests in the report show that the commands worked on the real boards. The PC simulation runs the same firmware and records every pin change, so the timing and the threshold logic can be seen in plots. Both figures below are made by `scripts/plot_results.py` from the CSV files in `results/`.

### Lighting commands

![Pin states of the lighting receiver for commands 3006, 3007 and 3008](docs/images/lighting_timeline.png)

Each blinker command toggles its two LEDs 5 times with 500 ms on and 500 ms off. The receiver is busy for 5 s during a blink command, because the firmware uses blocking `delay()` calls. A new frame is read only after the blinking ends.

### Parking sensor

![Printed distance and LED state against the true obstacle distance](docs/images/parking_sweep.png)

The firmware computes `distance = duration * 0.034 / 2` and stores it in an integer, so the printed value is rounded down. With the default threshold of 20 cm, the front LED is still on at a true distance of 21 cm (printed as 20 cm) and turns off at 21.5 cm. After sending `0030`, the LED turns off at 31 cm. The simulator uses the same speed of sound as the firmware, so this plot checks the logic, not the accuracy of a real sensor.

### Lab tests on hardware

| Test | Result in the report |
|---|---|
| Serial connection and 9600 baud | Validated |
| Lighting commands 3000, 3006, 3007, 3008 | Validated |
| Parking commands 3010, 3011, 3012, 3013 | Validated |

Full translated tables: [docs/lab_tests.md](docs/lab_tests.md).

| Lab photo | GUI |
|---|---|
| ![LEDs on the breadboard during a test](docs/images/lab_leds_a.jpg) | ![App Designer GUI](docs/images/gui_screenshot.png) |

---

## 10. Configuration reference

### Short Explanation

There is no separate configuration file. All settings are constants in the sketches. The table lists them with their file.

| Setting | Value | Where |
|---|---|---|
| Serial speed | 9600 baud | all sketches, `Serial.begin` |
| CAN bit rate | 500 kbit/s | all sketches, `CAN0.begin(..., CAN_500KBPS, ...)` |
| MCP2515 crystal | 16 MHz | all sketches, `MCP_16MHZ`. Change to `MCP_8MHZ` if the module has an 8 MHz crystal. |
| MCP2515 CS / INT pins | D53 / D2 | all sketches |
| Frame ID sent | 0x100 | `ID_LIGHT`, `ID_PARKING` in the senders |
| Frame ID accepted | any (lighting), 0x100 (parking) | receivers |
| Lighting LED pins | D2 front right, D3 front left, D4 rear right, D5 rear left, D6 right indicator, D7 left indicator, D8 interior, D9 reverse, D10 brake | `Receiver-Lighting.ino` |
| Parking sensor pins | front: trig D7, echo D3, LED D8; rear: trig D4, echo D5, LED D6 | `Receiver-Stationnement.ino` |
| Default alert threshold | 20 cm (10 to 100 cm by command) | `distanceMinimale` |
| Echo timeout | 30 ms (then distance = 999) | `pulseIn(..., 30000)` |
| Parking loop period | 400 ms plus measurement time | `delay(400)` |
| Blink pattern | 5 cycles, 500 ms on, 500 ms off | `clignoterLeds` and the loops for commands 3005 and 3008 |
| Simulator speed of sound | 0.034 cm/µs | `SIM_SOUND_CM_PER_US` in `sim/arduino_mock/Arduino.h` |
| Simulator scenarios | lighting: 3006, 3007, 3008; parking: 5 to 40 cm in 0.5 cm steps | `sim/simulate.cpp` |

D8, D9 and D10 are set as outputs in the lighting receiver, but no command uses them yet.

---

## 11. Design decisions and limitations

### Short Explanation

The main choice was to test the original firmware itself, not a rewrite of it. The sketches are compiled unchanged against a small fake Arduino and MCP2515 layer. Problems found this way are documented, not silently fixed.

### Design decisions

| Decision | Reason |
|---|---|
| Keep the `.ino` files byte-for-byte unchanged | The repository shows the code as it was written and tested in 2025. |
| Mock layer instead of a board simulator | A board simulator would also need an MCP2515 model. A small mock is simpler, runs anywhere with g++, and each line of it can be read and explained. |
| One namespace per sketch | All four sketches define `setup()` and `loop()`. Including each file inside its own namespace lets one program hold all of them without editing them. |
| Virtual time | `delay()` moves a per-board clock forward instead of sleeping, so a 5 s blink runs instantly and the timing can still be checked. |
| Nodes run one after another | Simple and repeatable. It is enough for these sketches, which only exchange a frame and then act on it. |
| Zero-initialised local variables (`-ftrivial-auto-var-init=zero`) | `Receiver-Lighting.ino` can read its frame buffer when no frame arrived (see REVIEW.md). On the board the content is undefined. In the simulator it is all zeros, so results do not change between runs. |
| Python `run.py` instead of a Makefile | It works the same in PowerShell, cmd and bash. |

### Limitations

- The simulator does not model electrical timing, bus arbitration, error frames or the SPI link.
- The MATLAB GUI was not run again for this repository (MATLAB is paid software). Its code is in `matlab/PFA_AUTOMOTIVE_source.m`. The car picture it loads (`car (1).png`) is not included, because its source is unknown.
- Blinker commands block the receiver for 5 s. This is how the firmware works; the report lists non-blocking blinking as a future improvement.
- Known issue in `Receiver-Lighting.ino`: D2 is both the MCP2515 INT input and the front right LED. After command 3001 the receiver stops reading frames. Details and a proposed fix are in [REVIEW.md](REVIEW.md).

---

## 12. Possible extensions and FAQ

### Short Explanation

The extensions below come from the report's perspectives section or from issues found while testing. None of them is implemented here.

```mermaid
flowchart LR
    NOW["Current firmware"] --> FIX["Move front right LED off D2"]
    NOW --> NB["Non-blocking blink with millis()"]
    NOW --> IDS["One CAN ID per node<br/>plus MCP2515 filters"]
    NOW --> FB["Parking node sends distances<br/>back on the bus"]
```

- Move the front right LED to a free pin so D2 is only the CAN interrupt input.
- Blink with `millis()` instead of `delay()`, so the receiver keeps reading frames while blinking (report, section IV).
- Give each node its own ID (the report planned the 0x300 range) and use the MCP2515 hardware filters.
- Let the parking node send its distances on the bus, so the GUI can show them.

### FAQ

| Question | Answer |
|---|---|
| Why is the command sent as text and not as a number? | The sender copies the 4 typed characters directly into the frame. It is easy to read on a bus monitor, but it uses 4 bytes where 2 would be enough. |
| Why does the lighting receiver also react to parking commands? | It does not check the frame ID. Both senders use ID 0x100. Parking commands (3010 to 3013) are unknown to it, so it prints "Commande non reconnue." |
| Is the simulator the same as the real hardware? | No. It runs the same C++ code with fake hardware. It checks the logic and timing of the code, not the electronics. |
| Why was the D2 conflict not seen in the lab? | The report's test table does not include command 3001, which is the command that writes to D2. |
| Can I run the tests without Arduino software? | Yes. Only g++ and Python are needed. |

---

## 13. Author and license

**Raja Elhassan** ([c01des](https://github.com/c01des))

Original 2025 project: Raja Elhassan and Safae El Barge. The simulator, tests and documentation in this repository: Raja Elhassan.

Released under the [MIT License](LICENSE).
