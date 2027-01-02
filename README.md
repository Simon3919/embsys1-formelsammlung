# EmbSys1 Formula Sheet

A formula sheet for the course **Embedded Systems 1** (EmbSys1) at OST, written in LaTeX. The content is in German with the English technical terms and follows the lecture by Prof. Dr. Andreas Breitenmoser.

**[Download the PDF](EmbSys1_Formelsammlung.pdf)** (A4 landscape, four columns, 4 pages)

The exam allows a summary of at most 4 pages (two sheets), so the sheet is exactly that long and set in small type. Print it at 100 %, double-sided. It is meant for solving problems: it collects formulas, comparison tables, frame formats, short C templates and step-by-step procedures, but no solutions to old exams. The last column has about 7 free lines for your own notes.

Every code box in the PDF is read directly from a file in [`code/`](code), so you can copy the examples into a project. The hardware-independent examples are tested on a PC with GCC. The examples that call the STM32 HAL are checked against the headers for the STM32G4, but they have not been run on a board.

## Contents

| No. | Chapter | Topics |
| --- | --- | --- |
| 1 | System and state machine | Embedded and cyber-physical systems, V-model, cost, heat, choosing a microcontroller, polling, interrupt and DMA, software layers, callbacks, state machines in UML and C |
| 2 | Sensors and signal processing | Sampling, ADC and DAC, calibration, temperature sensors, look-up table, ring buffer, digital filters, IMU, complementary filter |
| 3 | Drives and control | DC motor, H-bridge, PWM, encoder, PID tuning and PID in C, cascade control, motion profiles, stepper, servo and BLDC motors |
| 4 | Low power, time and data | Power model, battery life, low-power modes, real-time clock, watchdog, data logging, CRC |
| 5 | Networks, Modbus and CAN | OSI model, topologies, serial interfaces, medium access, Modbus RTU, CAN frames, arbitration, filters and bit timing |
| 6 | USB | Line coding, packets, transfer types, bandwidth, enumeration, descriptors, On-The-Go |
| 7 | Ethernet, WiFi and MQTT | Ethernet, IP, TCP and UDP headers, WiFi, TLS, AT commands, JSON, MQTT packets and QoS |
| 8 | Bluetooth Low Energy | Roles, advertising and scanning, advertising data, link layer states, connection parameters, ATT and GATT, GATT design, security, AT commands |
| 9 | Numbers, characters, bits | ASCII table, byte order, two's complement, fixed point, bit operations, common mistakes in C |

## Building the PDF

You need a TeX distribution (TeX Live, MiKTeX or TinyTeX) with `latexmk`.

```sh
latexmk
```

The settings in `.latexmkrc` select pdfLaTeX and put auxiliary files in `build/`. The PDF is written to the project root. Without `latexmk`, run `pdflatex EmbSys1_Formelsammlung.tex` three times.

Overleaf should work as well, but this has not been tested: upload the repository as a ZIP file and set `EmbSys1_Formelsammlung.tex` as the main document.

## Checking the code

This command compiles the hardware-independent examples with GCC, with warnings treated as errors, and runs the tests:

```sh
bash code/pruefen.sh
```

Set `GCC` if the compiler is not in the path. Set `HAL_G4` to the folder of an STM32CubeIDE project for the STM32G4 (with `Core/Inc` and `Drivers`) to check the HAL examples against the real headers as well. CubeIDE copies only the headers of the modules that a project uses, so the script skips an example if a header is missing:

```sh
HAL_G4=/path/to/project bash code/pruefen.sh
```

## Project structure

```text
EmbSys1_Formelsammlung.tex   Main file
praeambel.tex                Packages, colors, font sizes, layout, boxes, macros
codestil.tex                 Code boxes and syntax highlighting, with instructions
titelbild.tex                Title graphic
kapitel/                     One file per chapter
grafiken/                    One file per figure (TikZ)
code/                        C examples shown in the PDF
code/test/                   Tests for the examples
```

All figures are drawn in LaTeX, there are no image files.

## Editing

**Change a text or formula:** open the matching file in `kapitel/`.

**Change a code box:** open the file in `code/`. The PDF shows the lines between two markers, for example `//<<pid` and `//>>pid`. Keep lines to 60 characters or fewer and run `code/pruefen.sh` afterwards.

**Add a code box:** put markers in a file in `code/` and call `\code{file}{region}`. The comments at the top of `codestil.tex` list all options.

**Change a figure:** open the matching file in `grafiken/`. A chapter includes it with `\grafik{name}`.

**Add a frame format:** use `\rahmen{width in mm/field/length, ...}`. A star before the field name (`8/*ID/11`) shades it blue.

**Add a chapter:** create a file in `kapitel/`, add an `\input` line to the main file and an entry to `\navigation` in `praeambel.tex`.

**Change the colors or font sizes:** edit the definitions at the top of `praeambel.tex`.

**Keep the page limit:** check the page count after each change. A few extra lines can push a box or table into the next column.

**Use a box:**

| Environment | Purpose |
| --- | --- |
| `\begin{formel}` | Key formulas (gray) |
| `\begin{rezept}{Title}` | Step-by-step procedure (blue) |
| `\begin{beispiel}{Title}` | Worked example (orange) |
| `\begin{achtung}` | Warning or common mistake (red), currently not used |
| `\begin{tabelle}` | Table with lines at the top and bottom |

**Common macros:**

| Macro | Meaning |
| --- | --- |
| `\thema{keyword}` | New paragraph with a bold keyword |
| `\eng{term}` | English technical term |
| `\cd{text}` | Code inside a sentence, without `\`, `%` and `#` |
| `\cdb{text}` | Code with a backslash (`\bs`) or a hash sign (`\#`) |
| `\siehe{label}` | Clickable cross-reference |

## Disclaimer

This is a student's summary, not official course material. It may contain errors, so use it at your own risk. Corrections are welcome as issues or pull requests.
