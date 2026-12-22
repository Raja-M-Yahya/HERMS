# Hospital Emergency and Resource Management (HERMS)

CSC241OOP semester project (BEE-3A, Fall 2026) — Level 3 final application. A C++17 + SFML desktop app for a classroom emergency department. Use fictional names only; priorities are chosen by the operator and are not medical decisions.

**Team:** [add names and roll numbers]
**Repository:** `https://github.com/YOUR-USERNAME/hospital-emergency-resource-management`

![Dashboard](docs/screenshots/ui_dashboard.png)

## Features

- Register patients with priority (Routine / Urgent / Critical); the header always shows the next patient to treat
- Add beds (ward or ICU) and equipment, assign them to patients, and release them
- Add doctors, book appointments (no double booking), complete or cancel them
- Discharge a patient: frees all resources and cancels booked appointments
- Itemised bill per patient: registration fee, bed/equipment charges, consultation fees; mark paid, save to `bill_P<id>.txt`
- Save / Load / Ctrl+S, plus autosave when the window closes (`hospital_data.txt`)
- Every error is shown in the status bar with an error code; the program keeps running

## OOP concepts (from the lab manuals)

| Lab | Concept | Where in the code |
|---|---|---|
| 05 | Static members | `Patient::patientCount`, `Doctor::doctorCount`, `Appointment::appointmentCount`, `TextBox::cursorClock`, `Validator` |
| 06 | Operator overloading | `Patient::operator>`, `TimeSlot::operator==` and `operator<`, `Bill::operator+=`, friend `operator<<` |
| 07, 08 | Inheritance | `Person → Patient, Doctor`; `Resource → Bed, Equipment`; `Screen → 5 screens` |
| 09 | Composition | `Patient` has a `Bill`; `Bill` has `BillItem[30]`; `Appointment` has a `TimeSlot`; `HospitalApp` has the department |
| 10 | Abstract classes, polymorphism | Pure virtual `getCharge()`, `getRole()`, `draw()`; `Resource* resources[40]`, `Screen* screens[5]` |
| 11 | Exception handling | `HospitalException` (code + message), thrown by the model, caught in `HospitalApp` |
| — | File handling | `saveData()`, `loadData()`, `saveBill()` with `ofstream` / `ifstream` |

## Build in Visual Studio (Windows)

1. Download **SFML 2.6.x** for your Visual Studio version (for example *Visual C++ 17 (2022) - 64-bit*) from sfml-dev.org and unzip it, e.g. to `C:\SFML-2.6.2`. Do **not** use SFML 3 — its API is different.
2. Create an empty C++ project (x64). Add every `.h` file from `include` and every `.cpp` file from `src`. Do not add the `tests` folder.
3. Project Properties (All Configurations, x64):
   - C/C++ → General → Additional Include Directories: `$(ProjectDir)include;C:\SFML-2.6.2\include`
   - C/C++ → Language → C++ Language Standard: ISO C++17
   - Linker → General → Additional Library Directories: `C:\SFML-2.6.2\lib`
   - Linker → Input → Additional Dependencies: Debug `sfml-graphics-d.lib;sfml-window-d.lib;sfml-system-d.lib`, Release `sfml-graphics.lib;sfml-window.lib;sfml-system.lib`
4. Copy the DLLs from `C:\SFML-2.6.2\bin` next to the `.exe` (or into the project folder).
5. Keep the `assets` folder in the project folder (the program also looks one to three folders up), then press Ctrl+F5.

## Build with CMake

```bat
cmake -S . -B build -DSFML_DIR=C:/SFML-2.6.2/lib/cmake/SFML
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

On Linux install `libsfml-dev` and run `./build/hospital_app`. CMake copies `assets` next to the program. Without SFML, CMake still builds the model and the test program.

## Demo script (about 5 minutes)

1. Delete `hospital_data.txt` for a clean start.
2. **Patients:** register Demo-A (Routine), Demo-B and Demo-C (Critical), Demo-D (Urgent). The header shows *Next: P2 Demo-B*.
3. **Beds & Equipment:** *Use next waiting patient*, click bed #101, *Assign*; assign #201 to patient 2. Try #101 for patient 4 → *Error 3*.
4. Add equipment 204 *Oxygen Pump*, fee 800.
5. **Doctors:** book P1 with D1 at 10:30; then P4 with D1 at 10:30 → rejected. Click the appointment row → *Complete* (Rs 1500 billed).
6. **Patients:** click P2 → *Discharge* (bed and ventilator freed, bill Rs 5500).
7. **Billing:** open P2 → *Mark as paid* → *Save to file*.
8. Close the window, open it again: everything is restored.

## Project layout

| Path | Contents |
|---|---|
| `include/`, `src/` | 13 model classes and 10 SFML interface classes (one `.h` and `.cpp` per class) |
| `tests/hospital_tests.cpp` | 49 checks on the model (no window needed) |
| `assets/fonts/` | DejaVu Sans fonts (free license in `LICENSE-DejaVu.txt`) |
| `docs/` | Level 3 report, UML diagrams (`.png` and editable Mermaid `.mmd`), screenshots, and the Level 2 documents |
