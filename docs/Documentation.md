# Parking Garage Management System — Project Documentation

## 1. Project Description and Objectives

### 1.1 Overview
The **Parking Garage Management System** is a C++ console application that simulates the daily operations of a multi-zone parking garage. Cars arriving at the garage are validated, assigned to an available parking area, tracked with entry timestamps, charged upon departure, and recorded in a persistent visit history.

All core data structures are implemented **from scratch** using C++ classes, pointers, and dynamic memory allocation (without using STL containers such as `std::vector`, `std::stack`, `std::queue`, or `std::list`).

### 1.2 Objectives
- Apply fundamental data structures (**Dynamic Array**, **Stack**, **Queue**, and **Singly Linked List**) to a practical real-world scenario.
- Justify the choice of each data structure based on the physical behavior of its corresponding garage zone.
- Implement core operations (**insert**, **delete**, **search**, and **display/traverse**) with proper input validation and edge-case handling.
- Ensure safe memory management with constructors, destructors, and disabled copy operations (no memory leaks).
- Persist the entire garage state between runs using text file handling (`data/garage_data.txt`).

---

## 2. System Architecture & Garage Layout

The garage is divided into three active areas and one history log:

| Area | Data Structure | Capacity | Principle |
|---|---|---:|---|
| **Zone A** (Main Slots) | Dynamic Array (`ParkingArray`) | 10 slots | Direct index access |
| **Zone B** (Narrow Dead-End Lane) | Array-based Stack (`Stack`) | 5 cars | LIFO (Last In, First Out) |
| **Waiting Line** | Linked-Node Queue (`Queue`) | 20 cars | FIFO (First In, First Out) |
| **Visit History** | Singly Linked List (`LinkedList`) | Dynamic | Sequential log of finished visits |

### Fee Calculation Rule
- Hourly rate (`FEE_PER_HOUR`): **10.00 / hour**.
- Minimum charge: **1 hour** (any started hour is rounded up using ceiling division).
- Cars that leave directly from the waiting line (Zone `'Q'`) are charged **0.00**.

---

## 3. Data Structures Used and Justification

### 3.1 Dynamic Array (`ParkingArray` — Zone A)
- **Role:** Manages the 10 main parking slots (`SLOTS_COUNT = 10`).
- **Why it was chosen:**
  - Parking slots in the main area are fixed in number and independent of each other.
  - A dynamic array (`Car* slots` and `bool* occupied`) allows **$O(1)$ direct access** by slot index when checking, occupying, or freeing a specific spot during parking or file loading (`parkAt`, `removeAt`, `getAt`).
  - Finding the first available slot is a simple linear scan over the `occupied` flags.

### 3.2 Stack (`Stack` — Zone B)
- **Role:** Manages a narrow dead-end lane with capacity for 5 cars (`LANE_CAPACITY = 5`).
- **Why it was chosen:**
  - In a single-lane dead-end alley, cars enter from one end and the last car that entered blocks the cars behind it—matching **LIFO (Last In, First Out)** behavior.
  - `push()` parks a new car at the top, and `pop()` removes the top car in **$O(1)$**.
  - When a car deeper in the lane needs to leave (`Garage::removeFromLane`), cars above it are temporarily popped into a temporary `Stack`, the target car is removed, and the moved cars are pushed back in their original order.

### 3.3 Queue (`Queue` — Waiting Line)
- **Role:** Manages up to 20 waiting cars (`QUEUE_CAPACITY = 20`) when both Zone A and Zone B are full.
- **Why it was chosen:**
  - Cars waiting outside must be served fairly in arrival order—matching **FIFO (First In, First Out)** behavior.
  - Implemented as a linked-node queue with `frontPtr` and `rearPtr` pointers so both `enqueue()` (at the rear) and `dequeue()` (from the front) run in **$O(1)$** time.
  - When a spot opens in Zone A or Zone B, `promoteFromQueue()` dequeues the front car and moves it into the garage, starting its parking timer at that moment.
  - Also supports `removeByPlate()` if a waiting driver decides to leave the line early.

### 3.4 Singly Linked List (`LinkedList` — Visit History)
- **Role:** Stores completed visit records (`Record`: plate, entryTime, exitTime, fee, zone).
- **Why it was chosen:**
  - The number of completed visits grows dynamically over time without a fixed upper limit.
  - A singly linked list with `head` and `tail` pointers allows **$O(1)$** insertion at the end (`append`) whenever a car exits.
  - Supports searching by plate (`search`), deleting a record by index (`removeAt`) or plate (`removeByPlate`), displaying all records (`display`), and computing total revenue (`totalRevenue`).

---

## 4. Time Complexity (Big-O Analysis)

Let $n$ be the number of elements in the corresponding structure (or capacity for Zone A).

| Structure | Operation | Time Complexity | Notes |
|---|---|---:|---|
| **ParkingArray** (Zone A) | `parkAt(slot)` / `removeAt(slot)` | $O(1)$ | Direct array index access |
| | `park()` (first free slot) | $O(n)$ | Scans `occupied[]` for first `false` |
| | `findByPlate()` / `removeByPlate()` | $O(n)$ | Linear scan comparing plates |
| | `display()` | $O(n)$ | Iterates through all slots |
| **Stack** (Zone B) | `push()` / `pop()` / `peek()` | $O(1)$ | Modifies/reads `topIndex` |
| | `findByPlate()` | $O(n)$ | Scans from `topIndex` down to `0` |
| | `removeFromLane()` (in `Garage`) | $O(n)$ | Moves cars to temp stack and back |
| | `display()` | $O(n)$ | Prints from top to bottom |
| **Queue** (Waiting Line) | `enqueue()` / `dequeue()` / `front()` | $O(1)$ | Uses `frontPtr` and `rearPtr` |
| | `findByPlate()` / `removeByPlate()` | $O(n)$ | Traverses linked nodes from front |
| | `display()` | $O(n)$ | Traverses all nodes |
| **LinkedList** (History) | `append()` | $O(1)$ | Uses `tail` pointer |
| | `removeAt(index)` | $O(n)$ | $O(1)$ at index `0`; $O(n)$ otherwise |
| | `search()` / `removeByPlate()` | $O(n)$ | Traverses from `head` |
| | `display()` / `totalRevenue()` | $O(n)$ | Traverses all nodes |
| **FileManager** | `saveAll()` / `loadAll()` | $O(A + B + Q + H)$ | Linear in total stored items |

*Space Complexity:* $O(A + B + Q + H)$ for storing active cars and history nodes in dynamic memory.

---

## 5. File Handling & Edge Cases

- **Persistence (`FileManager`):** Saves and loads Zone A (with slot indices), Zone B (bottom-to-top to preserve stack order), Waiting Queue (front-to-rear to preserve FIFO order), and History records into `data/garage_data.txt`.
- **Safe Saving:** Writes to a temporary `.tmp` file first, verifies `flush()` / `fail()`, and then replaces the target file so existing data is not lost if a write error occurs.
- **Validation & Edge Cases:**
  - Plate validation (`1–15` characters, letters/digits/dash only, normalized to uppercase).
  - Duplicate plate rejection across Zone A, Zone B, and the Waiting Queue.
  - Handling full/empty states for all structures and corrupted/missing save files.

---

## 6. Sample Run Screenshots

> Place your terminal screenshots in the `screenshots/` folder and embed them in the Word document:
>
> 1. **Main Menu & Initial Load** (`screenshots/01_menu.png`)
> 2. **Parking Cars & Display Garage** (`screenshots/02_park_display.png`)
> 3. **Removing a Car & Printed Receipt** (`screenshots/03_remove_receipt.png`)
> 4. **History, Statistics & Save/Load** (`screenshots/04_history_stats_save.png`)

---

## 7. Team Members and Task Distribution

| Team Member | Code | Assigned Modules & Responsibilities |
|---|---|---|
| **Abdalla Mohamed Abdalla** | `25140323` | `main.cpp` (Menu & CLI), `Garage.h/.cpp` (System integration, fee calculation, lane removal, queue promotion), `ParkingArray.h/.cpp` (Zone A) |
| **Hussin Antar Hussin** | `25140410` | `Stack.h/.cpp` (Zone B LIFO lane implementation and testing) |
| **Ahmed Elhossieny Ezzat** | `25140336` | `Queue.h/.cpp` (Linked-node FIFO waiting line implementation and testing) |
| **Ahmed Hussien Shehata** | `25140042` | `LinkedList.h/.cpp` (History singly linked list), `FileManager.h/.cpp` (Save/Load persistence and validation) |
