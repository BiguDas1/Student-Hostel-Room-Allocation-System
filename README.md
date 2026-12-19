# Student-Hostel-Room-Allocation-System

The Student Hostel Room Allocation System is a modular, menu-driven console application written in C that automates student registration, room assignment, vacating workflows, and fee generation. All student and room records are persisted across sessions using binary file storage (`hostel_data.dat`), ensuring data is retained after the program closes.

> **Course:** C Programming (`U25RCSG01`) — Assignment 2: Mini Project (Topic 5)

---

## Problem Statement

Managing hostel rooms manually using registers or spreadsheets often leads to double-booking, outdated vacancy counts, calculation errors in hostel fees, and lost records during check-in or check-out.

This application solves that problem by providing a simple, menu-driven C system to:
* Register students with their department and guardian contact details
* Allocate AC and Non-AC rooms while checking live room capacity
* Handle student check-out (vacating) and automatically free up beds
* Calculate semester hostel fees with itemized receipts
* Save and reload student and room records across runs

---

## Features

* **Student Registration:** Records student ID, full name, department, and guardian contact details with active status tracking.
* **Tagged Contact Storage (Union):** Stores either a guardian's **mobile number** or **landline number** in shared memory using a `contactType` tag (`1 = Mobile`, `2 = Landline`) to display the active field accurately.
* **Smart Room Allocation:** Filters available rooms by preference (**AC** or **Non-AC**), prevents duplicate room assignment for the same student, and stops overbooking once a room reaches capacity.
* **Check-Out / Vacating Workflow:** Automatically decrements room occupancy and marks the student record as `Vacated` so the bed becomes available immediately.
* **Itemized Hostel Fee Receipt:** Calculates and displays payable fees automatically based on room type:
  * Base Room Fee: Rs. 15,000.00
  * AC Extra Charge: Rs. 5,000.00 *(AC rooms only)*
  * Mess Fee (per semester): Rs. 12,000.00
* **Live Hostel Status Report:** Displays room-by-room occupancy (`Available` / `Full`) alongside the full list of registered and vacated students.
* **Persistent Storage:** Automatically saves student and room records to `hostel_data.dat` on exit and reloads them on the next launch.

---

## Unique Feature

Unlike a basic hostel registration program that only appends names to a list and forgets them on exit, this project combines **capacity-aware AC/Non-AC matching with automatic cross-session binary persistence (`hostel_data.dat`)** and **real-time session tracking (`static` counters)** for registrations and room allocations—paired with a **tagged `union`** to save memory on guardian contact details.

Default demo setup includes 6 rooms (capacity: 2 students per room):
* **Rooms 101–103:** AC
* **Rooms 104–106:** Non-AC

---

## Algorithm

1. **Start** the program.
2. Call `initRooms()` to initialize 6 rooms (101–103 AC, 104–106 Non-AC; capacity 2 each).
3. Call `loadData()` to load existing student and room records from `hostel_data.dat` (if the file exists).
4. Display the main menu (options 1 to 6) and read the user's choice.
5. Execute the chosen operation:
   * **Choice 1 (`registerStudent`):** Read Student ID, name, department, and guardian contact type (`1 = Mobile`, `2 = Landline`). Store the contact in the `GuardianContact` union, set `roomNumber = -1` and `isActive = 1`, increment `studentCount` and `sessionRegCount`.
   * **Choice 2 (`allocateRoom`):** Search for the active student by ID. If no room is assigned yet, read room preference (`1 = AC`, `0 = Non-AC`), find the first matching room with `occupied < capacity`, assign the room, increment `occupied` and `allocationCount`.
   * **Choice 3 (`vacateRoom`):** Search for the active student by ID. If a room is assigned, decrement that room's `occupied` count, reset `roomNumber = -1`, and set `isActive = 0`.
   * **Choice 4 (`calculateHostelFee`):** Find the active student and their assigned room. Calculate `totalFee = baseFee + acCharge + messFee` (Rs. 5,000 AC charge only if AC) and print the itemized receipt.
   * **Choice 5 (`displayReport`):** Print the room availability table (`Available` / `Full`) and the list of all registered and vacated students.
   * **Choice 6 (`saveData` & Exit):** Write `studentCount`, `students`, `roomCount`, and `rooms` to `hostel_data.dat` and terminate.
6. Repeat steps 4–5 until the user selects **6 (Save & Exit)**.
7. **Stop**.

---

## C Concepts Used

| Concept | Implementation in This Project |
| :--- | :--- |
| **Arrays** | `Student students[MAX_STUDENTS]` and `Room rooms[MAX_ROOMS]` manage multiple records. |
| **Functions** | `registerStudent()`, `showStudentContact()`, `saveData()`, `loadData()`, `initRooms()`, `allocateRoom()`, `vacateRoom()`, `calculateHostelFee()`, and `displayReport()`. |
| **Pointers** | Records and arrays are passed and updated by reference (`Student *`, `Room *`, `HostelFee *`, `int *studentCount`). |
| **Structures** | Three structures: `Student`, `Room`, and `HostelFee`. |
| **Union** | `GuardianContact` shares memory between `mobile[15]` and `landline[15]`, controlled by a `contactType` tag. |
| **File Pointers** | `FILE *` with `fopen()`, `fread()`, `fwrite()`, and `fclose()` handles `hostel_data.dat` persistence. |
| **Storage Classes** | `extern` for shared config across files (`config.c` / `hostel.h`), `static` for session counters (`sessionRegCount`, `allocationCount`), `register` for loop counters, and `auto` for local fee variables. |

---

## Team Module Split

| Member | GitHub Username | Files Owned | Responsibilities |
| :--- | :--- | :--- | :--- |
| **Member 1:** [Member 1 Name] | @[member1-username] | `hostel.h`, `config.c`, `member1_student.c`, `README.md` | Shared header, `extern` config, main menu, student registration, union contact display, and file save/load |
| **Member 2:** [Member 2 Name] | @[member2-username] | `member2_room_fee.c`, output screenshots | Room initialization, AC/Non-AC allocation, check-out workflow, fee calculation receipt, and status report |

---

## How to Compile and Run

### Option 1: Using GCC (Terminal / Command Prompt)

1. Place `hostel.h`, `config.c`, `member1_student.c`, and `member2_room_fee.c` in the same folder.
2. Open Terminal or Command Prompt inside that folder and run:
   ```bash
   gcc config.c member1_student.c member2_room_fee.c -o hostel_app
   ```
3. Run the executable:
   * **Linux / macOS / Git Bash:** `./hostel_app`
   * **Windows (Command Prompt / PowerShell):** `hostel_app.exe`

### Option 2: Using Dev-C++

1. Create a new **Console Application (C)** project (`File → New → Project`).
2. Add `hostel.h`, `config.c`, `member1_student.c`, and `member2_room_fee.c` to the project (remove the default `main.c` so there is only one `main()`).
3. Press **F11** (Compile & Run).

---

## Output Screenshots

Screenshots of the working menu, registration, room allocation, fee receipt, and status report are uploaded in this repository.

---

## Links

* **GitHub Repository:** https://github.com/[member1-username]/Student-Hostel-Room-Allocation-System
* **GitHub Pages:** https://[member1-username].github.io/Student-Hostel-Room-Allocation-System/
