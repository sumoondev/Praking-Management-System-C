# Parking-Management-System-C

**A simple Windows console parking management system written in C**

A lightweight console application (CLI) that manages vehicle entries and exits using binary file storage. It prints a receipt (fee: **Rs. 5 / hour**), lists vehicles currently parked, and keeps a history of vehicles that have left. The project is ideal for coursework, learning file I/O in C, or as a starting point for a more complete parking solution.

---

## Features

* Record vehicle entry time and vehicle number.
* Calculate parking fee based on time difference (Rs.5 per hour).
* Print a formatted receipt with entry/exit times and fee.
* List vehicles currently parked (with accrued fee so far).
* Maintain a history log of vehicles that have left (with entry and exit timestamps).
* Simple menu-driven console UI.

---

## Prerequisites

* A C compiler (e.g., `gcc`, MSVC)

*Note: This project was built and tested on Qb64*

---

## Getting Started

### Clone & Build

```bash
git clone https://github.com/sumoondev/Parking-Management-System-C.git
cd Parking-Management-System-C
```

#### Build

```bash
gcc -o ParkingManagement.exe main.c
```

---

### Run

```bash
# On Linux / macOS
./ParkingManagement

# On Windows
ParkingManagement.exe
```
<!-- ## Tech / Requirements

* **Platform:** Windows (uses `Windows.h`, `conio.h`, `system("cls")`, `getch()`).
* **Language:** C (C99/C11 compatible code style).
* **Compiler:** MinGW `gcc` or Microsoft Visual Studio (MSVC). MinGW is easiest for a quick command-line build.

Notes:

* The code uses `sleep()` in places but also includes `<Windows.h>`. If you get an undefined `sleep` error on Windows, replace `sleep(n)` with `Sleep((n) * 1000)` (Sleep takes milliseconds).
* `conio.h` and `getch()` are used for simple console input; they are available in typical Windows C toolchains.

---

## Files used by the program

* `vech_left.txt` — binary file used as the on-disk list of currently parked vehicles (stores `struct vech_data`).
* `out.txt` — binary file used to append records of vehicles that have left (stores `struct vech_left`).

> **Important:** Despite the `.txt` extension, these files are used in binary mode by the program. Do not manually edit them with a text editor unless you change the program to use textual formats.

---

## Build & Run

### Build with MinGW (GCC)

1. Install MinGW (or another GCC toolchain for Windows).
2. Open a Command Prompt in the project folder where the `.c` file is.
3. Compile:

```bash
gcc -o ParkingManagement.exe main.c
```

4. Run:

```bash
ParkingManagement.exe
```

### Build with Visual Studio (MSVC)

* Create a new Console Project, add the `.c` file to the project, and build.

### If you see errors about `sleep`

* Replace calls like `sleep(1);` with `Sleep(1000);` and ensure `<Windows.h>` is included.

--- -->

## How to use

1. Launch the executable.
2. The ASCII banner will show and then the main menu appears with options:

   * `1` Vehicle Entry
   * `2` Vehicle Exit
   * `3` Data Check
   * `4` Exit
3. Follow prompts to enter vehicle number (as `int`) and confirm where asked.
4. On exit, a receipt is printed and the vehicle is removed from `vech_left.txt` and appended to `out.txt`.
5. Use **Data Check** → **Vehicle left in Parking Lot** to see currently parked vehicles and accrued fees.

---

## Design notes & considerations

* **Data format:** Uses binary `fwrite`/`fread` with `struct` types. This is compact and fast but not portable between different compilers or architectures. If you plan portability or human-editable logs, switch to a text-based format (CSV/JSON).

* **Vehicle ID:** The program expects vehicle numbers as integers. For real license plates, change vehicle id to a string (e.g., `char plate[32];`) and update input/compare logic.

* **Concurrency & safety:** File operations are not locked—this is single-process code. If multiple processes might access the files, add locking.

* **Capacity:** A hardcoded capacity of `75` is used when computing available spots. Make this a constant or configurable value.

* **Error handling:** Current code sometimes calls `fclose()` immediately after `fopen()` failure — this should be fixed. Improve error messages and avoid recursion in menu calls (prefer loops).

---
<!-- 
## Suggested improvements / TODOs

1. Replace integer vehicle number with a string license plate (support letters and special formats).
2. Convert storage to a textual format (CSV or JSON) to ease inspection and editing.
3. Add command-line options (e.g., `--rate`, `--capacity`) or a small config file.
4. Make the program cross-platform (replace `system("cls")`, `getch()`, `Sleep` with portable alternatives or use a small terminal library).
5. Add unit tests for fee calculation and file I/O.
6. Add a simple Makefile or build script.
7. Add a simple GUI later (e.g., Win32/GTK/Qt) or a web front-end.

--- -->

## Example: change hourly rate or capacity

Search for the parking rate calculation in the code (function `calculateParkingFee`) and update the multiplier (currently `* 5`). Also change the `75` capacity value used in `Vehicle_Entry()` to your desired maximum.

---

## License

This project is released under the [**MIT License**](./LICENSE) — feel free to reuse and adapt for your learning or assignments.

---
