# REVIEW: can-lighting-parking-ecu

Notes for Raja: what was taken from the original files, what was added, what
was found, and what you should check before this repository goes public.

## 1. Source files used

Source folder: `Projects/PFA-UNIT LIGHTING RAJA-EL BARGE - Copy/` (read-only, not modified).

| Original file | In this repo | Change |
|---|---|---|
| `Fichier des programme Arduino/1-Sender-Lighting/Send-Lighting.ino` | `firmware/Send-Lighting/Send-Lighting.ino` | None (moved only) |
| `Fichier des programme Arduino/2-Receiver-Lighting/Receiver-Lighting/Receiver-Lighting.ino` | `firmware/Receiver-Lighting/Receiver-Lighting.ino` | None (moved only) |
| `Fichier des programme Arduino/3-Sender-Stationnement/Send-Stationnement.ino` | `firmware/Send-Stationnement/Send-Stationnement.ino` | None (moved only) |
| `Fichier des programme Arduino/4-Receiver-Stationnement/Receiver-Stationnement.ino` | `firmware/Receiver-Stationnement/Receiver-Stationnement.ino` | None (moved only) |
| `Interface AppDesigner/PFA_AUTOMOTIVE.mlapp` | `matlab/PFA_AUTOMOTIVE.mlapp` | None |
| (code inside the `.mlapp` file) | `matlab/PFA_AUTOMOTIVE_source.m` | Text copied out of the `.mlapp` zip, not edited |
| Report photos (images 15, 16, 17 in the technical report .docx) | `docs/images/lab_bench.jpg`, `lab_leds_a.jpg`, `lab_leds_b.jpg` | Resized to 1000 px, metadata removed. The bench photo was cropped on the right to remove a person's arm. |
| App screenshot stored in the `.mlapp` file | `docs/images/gui_screenshot.png` | Resized |
| Report GUI image (image 12) | `docs/images/gui_report.jpg` | Resized (kept, not used in README yet) |
| Report section III test tables | `docs/lab_tests.md` | Translated from French |

Why the sketches moved: the Arduino IDE needs each `.ino` file inside a folder
with the same name. The original folders (`1-Sender-Lighting/`) did not match.

SHA-256 of the firmware and GUI files, identical to the originals:

```text
ae06188627cae5cc7d47c7bd6aed9e05bab8a2514cfabd960de5648e7122d2bb  Send-Lighting.ino
e924e6ecc390cf63e8b6735fb9ad94cf2f8d902664737b62a2b6835f81a2abb7  Receiver-Lighting.ino
9cf6c3bde3ece6e43db52b573091c9e2cc219e4054cc81a42bbf15388362dbdd  Send-Stationnement.ino
107a1322ea8fe331085637ff1702b2523ad2d31c51c94b0b7bb5606037ef9729  Receiver-Stationnement.ino
dfea9c4a02cd4549c56156de5fc7b0ecf93994263b36160a25d0c09c515c212c  PFA_AUTOMOTIVE.mlapp
```

## 2. Not included, and why

| File | Reason |
|---|---|
| `Interface AppDesigner/simulation.mlapp` | Same code as `PFA_AUTOMOTIVE.mlapp`; only the class name differs. |
| `Interface AppDesigner/car (1).png` | Source of the picture unknown. The GUI loads it, so the GUI shows no car picture without it. |
| Both reports (.docx) and the slides (.pptx) | Contain your supervisor's name and jury details; the analysis report is 10 MB. Facts used in the README are cited by section. |
| Videos (85 MB, 99 MB) and the 4 MB photos | Over the 10 MB limit or not needed. |
| Report images of the Arduino pinout, MCP2515 module, logos | Probably not your own images. |
| Photos with people in them | Privacy. |

## 3. Added for this repository (new code, not from 2025)

- `sim/arduino_mock/`: fake Arduino API (pins, Serial, `delay`, `pulseIn`) and fake `mcp_can` library.
- `sim/nodes.cpp`: compiles the 4 original sketches into one program.
- `sim/simulate.cpp`: two scenarios that write `results/`.
- `tests/test_firmware.cpp`: 12 tests.
- `scripts/plot_results.py`: the two figures.
- `run.py`, `README.md`, this file, `docs/lab_tests.md`.

## 4. Findings in the original code (documented, NOT fixed)

1. **D2 conflict in `Receiver-Lighting.ino`.** `CAN0_INT` is 2 and `ledAvantDroit` is also 2. `setup()` sets D2 as an output, so `digitalRead(CAN0_INT)` reads the LED state, not the MCP2515 INT line. After command 3001 turns D2 HIGH, the receiver never reads a frame again (test `known issue, D2 conflict after 3001`). On the real board, D2 is also driven by the MCP2515 INT output at the same time, so the real behaviour depends on the electronics.
   Proposed fix (two lines, not applied): move the front right LED to a free pin, for example `const int ledAvantDroit = 11;`, and add `pinMode(CAN0_INT, INPUT);` in `setup()`.
2. **Buffer read without a frame.** While D2 reads LOW, `Receiver-Lighting` calls `readMsgBuf` in every loop. When no frame is waiting, the library leaves the local `buf` unwritten, and the code still builds a command from it. On the board the content is undefined. The simulator compiles with zero-initialised locals, so it prints "Commande non reconnue." in that case.
3. **Report and code differ.** The report gives node ID 0x300; both senders use 0x100. The report's command list gives 3009 for hazard lights; the code and the report's own test table use 3008. The README follows the code.
4. **No ID filter in the lighting receiver.** It reacts to every frame. Parking commands reach it and are reported as unknown.
5. **Sender check is loose.** It accepts any 4 characters whose leading digits are not 0, for example `30a1` (sent as is; the parking receiver would read it as 30 cm).
6. **Unused outputs.** D8 (interior), D9 (reverse) and D10 (brake) are set up in the lighting receiver but no command uses them. The GUI radio buttons "Feux de croisement", "Feux de route" and "Eclairage interieur" only show binary codes in the GUI; nothing is sent for them.
7. **Distance rounding.** `long distance = duree * 0.034 / 2;` drops the decimal part, so distances are rounded down.

## 5. Assumptions and choices to check

| # | Choice | Why | Please check |
|---|---|---|---|
| A1 | Teammate named in the README (status note and author section) | Your answer to Q3 | Done |
| A2 | MIT license, copyright "Raja Elhassan" only | Standard for a personal portfolio | The firmware was written with Safae El Barge. Is she OK with an MIT release? Should she be in the copyright line? |
| A3 | MCP2515 INT on D2, wiring as in the README | Report section 1.3 wiring table | Matches your build? |
| A4 | Simulator speed of sound = 0.034 cm/µs, same as the firmware | Keeps the simulator about logic, not sensor physics | OK |
| A5 | Ultrasonic sensors described as "trigger/echo ultrasonic sensors", no model name | The report does not name the model | If you know it (HC-SR04?), I can add it |
| A6 | MATLAB R2019b or newer | The GUI uses `serialport`, added in R2019b; file saved with R2023a | OK |
| A7 | Status badge "academic project 2024/2025" | Report title page | OK |

## 6. What was tested

| Check | Result |
|---|---|
| Original sketches compile with `-Wall -Wextra` against the mock layer | No warnings (g++ 13.2, Windows 10) |
| `python run.py test` in a fresh clone | 12 tests, 43 checks, 0 failed ([output](results/test_output.txt)) |
| `python run.py results` in a fresh virtual environment with `requirements.txt` | Writes the 3 result files and 2 figures |
| Mermaid diagrams (5) | Rendered without errors with mermaid-cli 11.15 |
| Links to local files in README | All targets exist |
| Searched for phone, address, e-mail, personal paths | None found |

Not tested: Linux and macOS (should work, uses only g++ and Python), the MATLAB
GUI, the hardware steps. The `git clone` URL in the README works only after
the repository is published.

## 7. Open questions

- A2: license and copyright line, given that the firmware is shared work.
- Should I add the two-line D2 fix as a separate, clearly marked file (for example `firmware-fixed/`), or keep only the proposal above?
