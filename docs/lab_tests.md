# Lab tests from the original report

These tables are translated from the project report (in French), section III
"Test et validation". They describe tests done on the real hardware in the lab
in 2025, before the presentation on 26 May 2025. They are not produced by the simulation in this repository.

## Goal of the tests (report section 3.1)

- Check the serial link between the App Designer GUI and the first Arduino board.
- Check that CAN frames are sent through the MCP2515 module.
- Check that the LEDs and parking sensors react to the commands.

## Connection (report section 3.2)

| Item tested | Expected result | Result |
|---|---|---|
| Connection through the COM port | Link with the sender Arduino | Connected: validated |
| Baud rate setting | Same speed as the Arduino | 9600 bps: validated |

## Lighting unit (report section 3.3)

| Command | Expected action | Result |
|---|---|---|
| 3000 | Turn off all lamps | Validated |
| 3007 | Left blinker | Validated |
| 3008 | Hazard lights | Validated |
| 3006 | Right blinker | Validated |

## Parking unit (report section 3.4)

| Command | Expected action | Result |
|---|---|---|
| 3010 | Disable all sensors | Validated |
| 3011 | Enable the front sensor only | Validated |
| 3012 | Enable the rear sensor only | Validated |
| 3013 | Enable front and rear sensors | Validated |

## Summary (report section 3.6)

| Unit | Observed behaviour | Result |
|---|---|---|
| Lighting | LEDs turn on right after a command from the serial monitor or the GUI | Valid |
| Parking | Both sensors respond together near an obstacle and the visual alerts turn on | Valid |

## Notes added for this repository

- The report's command list (section 1.6) gives 3009 for hazard lights. The
  firmware uses 3008, and the test table above also uses 3008.
- The report gives node ID 0x300. Both sender sketches send with ID 0x100.
- Command 3001 is not in the report's test table. The simulation shows a pin
  conflict for this command (see REVIEW.md).
