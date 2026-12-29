# ant61-embedded-task
Communicating between two different STM32 boards via CAN

**Complete STM32CubeMX Projects for both board uploaded. CAN_calculator being a NUCLEO-H753ZI and CAN_sender being a NUCLEO-F446RE**

main.c functions for both are transferrable, with the addition of calc.c and calc.h for CAN_calculator

WiringEach board uses its own 3.3 V CAN transceiver module (TJA1051T/3) with built-in 120 ohm termination.

Boards
 
| | Project | Board | CAN peripheral | Role |
|---|---|---|---|---|
| Board A | `CAN_sender` | NUCLEO-F446RE | bxCAN (CAN1) | Reads the expression, sends it, shows the answer |
| Board B | `CAN_calculator` | NUCLEO-H753ZI | FDCAN1, classic mode | Solves the expression, replies |
 
Both folders are complete STM32CubeMX / STM32CubeIDE projects.

Wiring
 
Each board uses its own 3.3 V CAN transceiver module (TJA1051T/3) with built-in 120 ohm termination.
 
| Transceiver pin | NUCLEO-F446RE | NUCLEO-H753ZI |
|---|---|---|
| TX | PA12 | PD1 |
| RX | PA11 | PD0 |
| Vcc | 3V3 | 3V3 |
| GND | GND | GND |
| SLNT | GND | GND |

How to run it
 
1. In STM32CubeIDE, use **File > Import > Existing Projects into Workspace** for both projects.
2. Build and load `CAN_sender` onto the F446RE and `CAN_calculator` onto the H753ZI.
3. Open the F446RE's serial port at 115200 baud, for example `screen /dev/tty.usbmodemXXXX 115200`.
4. Type an expression and press Enter.

 
Use of LLMs
 
Since it was my first time using an STM32, I used Claude to explain CAN and STM32 concepts, and suggest configuration values for clock. I also used it to help write the application code including the calc helper functions, and help with debugging. I also used it to help generate the tables for this README file.
