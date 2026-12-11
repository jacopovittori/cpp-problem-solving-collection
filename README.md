# C++ Problem-Solving Collection
A collection of five C++ console programs built for my first-year *Programming Principles* coursework at the Open Institute of Technology (OPIT). Each folder focuses on a different core concept, from basic input validation to multi-file architecture.

## Folder Structure
- **`01_fuel_calculator/`** — Calculates fuel usage and trip cost using floating-point precision and basic input checks.
- **`02_drone_clearance/`** — Evaluates flight safety conditions (battery, wind speed, visibility, restricted zones) and reports all failed checks at once.
- **`03_pin_auth/`** — Simulates a 4-digit PIN login loop that separates out-of-range inputs from failed login attempts.
- **`04_paint_estimator/`** — Estimates paint cans and total cost across multiple walls using modular functions and pass-by-reference (`&`) parameters.
- **`05_greenhouse_monitor/`** — Monitors temperature and humidity readings using a multi-file setup (`Greenhouse.h`, `Greenhouse.cpp`, `main.cpp`) and overloaded functions.

## How to Compile & Run
You can compile any of the single-file programs with `g++`:

```bash
g++ -std=c++17 02_drone_clearance/main.cpp -o drone_check
./drone_check
```

For the multi-file greenhouse project, compile both .cpp files together:

```bash
g++ -std=c++17 05_greenhouse_monitor/main.cpp 05_greenhouse_monitor/Greenhouse.cpp -o greenhouse
./greenhouse
```
