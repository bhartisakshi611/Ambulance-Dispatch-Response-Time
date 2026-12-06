# Ambulance Dispatch & Response-Time Tracker

A console-based Object-Oriented Programming (OOP) simulation written in standard C++ (without STL) for II Year, III Semester (CS) — Rajasthan Technical University (RTU).

## Overview
This project simulates an emergency ambulance control room. Ambulances are stored with a base grid location `(x, y)`, type (`Basic` or `ICU`), speed, and availability status. Emergency calls are handled by selecting the nearest free ambulance, calculating estimated response time from distance and speed, marking the ambulance busy during dispatch, releasing it upon completion, and handling cases where no suitable ambulance is available.

## OOP Concepts & Features
* **Array of Objects:** Maintains a fixed-size array of `Ambulance` objects inside `ControlRoom`.
* **Function Overloading:** Two overloaded `dispatch()` functions — one for any nearest free ambulance and one for a specific required ambulance type (`Basic` or `ICU`).
* **Classes, Structs & Constructors:** `Location` (`struct`), `Ambulance`, `ControlRoom`, and custom exception `NoAmbulanceException`.
* **Exception Handling:** Throws `NoAmbulanceException` when no suitable free ambulance is available for a call.
* **File Handling:** Reads input data from files and handles missing files or malformed lines gracefully without crashing.
* **Simulation & Response-Time Table:** Runs a console simulation with 5 ambulances and 6 calls, displaying a summary response-time table at the end.

## Project Files
* `README.md` — Project documentation and setup instructions
* `ambulances.txt` — Ambulance fleet records (ID, type, coordinates, speed)
* `calls.txt` — Emergency call requests (call ID, coordinates, required type)
* `main.cpp` — C++ source code implementing the simulation

## How to Compile and Run
```bash
g++ -std=c++11 main.cpp -o tracker
./tracker# Ambulance Dispatch & Response-Time Tracker

A console-based Object-Oriented Programming (OOP) simulation written in standard C++ (without STL) for II Year, III Semester (CS) — Rajasthan Technical University (RTU).

## Overview
This project simulates an emergency ambulance control room. Ambulances are stored with a base grid location `(x, y)`, type (`Basic` or `ICU`), speed, and availability status. Emergency calls are handled by selecting the nearest free ambulance, calculating estimated response time from distance and speed, marking the ambulance busy during dispatch, releasing it upon completion, and handling cases where no suitable ambulance is available.

## OOP Concepts & Features
* **Array of Objects:** Maintains a fixed-size array of `Ambulance` objects inside `ControlRoom`.
* **Function Overloading:** Two overloaded `dispatch()` functions — one for any nearest free ambulance and one for a specific required ambulance type (`Basic` or `ICU`).
* **Classes, Structs & Constructors:** `Location` (`struct`), `Ambulance`, `ControlRoom`, and custom exception `NoAmbulanceException`.
* **Exception Handling:** Throws `NoAmbulanceException` when no suitable free ambulance is available for a call.
* **File Handling:** Reads input data from files and handles missing files or malformed lines gracefully without crashing.
* **Simulation & Response-Time Table:** Runs a console simulation with 5 ambulances and 6 calls, displaying a summary response-time table at the end.

## Project Files
* `README.md` — Project documentation and setup instructions
* `ambulances.txt` — Ambulance fleet records (ID, type, coordinates, speed)
* `calls.txt` — Emergency call requests (call ID, coordinates, required type)
* `main.cpp` — C++ source code implementing the simulation

## How to Compile and Run
```bash
g++ -std=c++11 main.cpp -o tracker
./tracker
