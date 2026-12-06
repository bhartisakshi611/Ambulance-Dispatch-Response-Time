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
##sample output
--- Emergency Call Dispatch Simulation ---
CALL-01 -> AMB-101 (Basic) | Dist: 1.41 | ETA: 2.12 mins
CALL-02 -> AMB-102 (ICU) | Dist: 1.41 | ETA: 1.70 mins
CALL-03 -> AMB-103 (Basic) | Dist: 2.24 | ETA: 2.98 mins
CALL-04 -> AMB-104 (ICU) | Dist: 1.41 | ETA: 1.54 mins
CALL-05 -> AMB-105 (Basic) | Dist: 1.41 | ETA: 2.12 mins
CALL-06 -> AMB-102 (ICU) | Dist: 5.83 | ETA: 7.00 mins

================ RESPONSE TIME SUMMARY ================
Call ID   Req Type    Amb ID      Distance    Resp (mins)    Status
---------------------------------------------------------------
CALL-01   ANY         AMB-101     1.41        2.12           Dispatched & Released
CALL-02   ICU         AMB-102     1.41        1.70           Dispatched & Released
CALL-03   Basic       AMB-103     2.24        2.98           Dispatched & Released
CALL-04   ICU         AMB-104     1.41        1.54           Dispatched & Released
CALL-05   ANY         AMB-105     1.41        2.12           Dispatched & Released
CALL-06   ICU         AMB-102     5.83        7.00           Dispatched & Released
