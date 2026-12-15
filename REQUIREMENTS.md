# Parking Garage Management System: Requirements & Module Specification

Data Structures Course Project (C++), team of 4.

> This file is the **single source of truth** for the project. Read sections 1-3 fully, then read your own module in section 5. Do **not** change any interface (function names / signatures) without telling the integrator (Abdalla) first.

---

## Table of Contents
1. [Project Idea](#1-project-idea)
2. [Team & Module Ownership](#2-team--module-ownership)
3. [System Architecture & Data Flow](#3-system-architecture--data-flow)
4. [Shared Files (Config.h, Car.h)](#4-shared-files)
5. [Module Specifications](#5-module-specifications)
   - [Module A: ParkingArray + Integration (Abdalla)](#module-a--parkingarray--integration-abdalla)
   - [Module B: LinkedList + File Handling (Ahmed Hussin)](#module-b--linkedlist--file-handling-ahmed-hussin)
   - [Module C: Stack (Hussin)](#module-c--stack-hussin)
   - [Module D: Queue (Elhosseny)](#module-d--queue-elhosseny)
6. [Garage Logic (Integration Rules)](#6-garage-logic-integration-rules)
7. [Menu](#7-menu-mainCpp)
8. [File Format](#8-file-format)
9. [General Coding Rules](#9-general-coding-rules)
10. [Git Workflow](#10-git-workflow)
11. [Folder Structure](#11-folder-structure)
12. [Testing](#12-testing-each-module-alone-first)
13. [Definition of Done](#13-definition-of-done)
14. [Report & Demo](#14-report--demo)

---

## 1. Project Idea

A **console application** that manages a parking garage. The garage has two parking zones, a waiting line, and a history log. Each part is built with a **different data structure implemented from scratch** (no STL containers).

| Part of the garage | Real-world meaning | Data structure | Why this structure? |
|---|---|---|---|
| **Zone A: Main Slots** | 10 numbered parking slots; a car can enter/leave any slot at any time | **Array** | Fixed size, direct access by slot number in O(1) |
| **Zone B: Narrow Lane** | A dead-end lane (capacity 5). The last car in must be the first out | **Stack** | LIFO behaviour matches a dead-end lane exactly |
| **Waiting Line** | Cars waiting outside when the garage is full | **Queue** | FIFO: first car to arrive gets the first free spot (fairness) |
| **History Log** | Record of every car that has left (plate, times, fee) | **Linked List** | Grows without a fixed size; cheap insertion at the end |

Plus **File Handling**: the full garage state and history are saved to a text file and loaded again on the next run.

### Objectives
- Apply arrays, stacks, queues and linked lists in one realistic system.
- Handle edge cases: empty / full structures, duplicate plates, invalid input.
- No memory leaks (every `new` has a matching `delete`).
- Modular code: header + source file per module.

---

## 2. Team & Module Ownership

| Member | Module | Files owned | Depends on | Used by |
|---|---|---|---|---|
| **Abdalla** (integrator) | **A: ParkingArray + Garage + main + Menu + Report** | `ParkingArray.h/.cpp`, `Garage.h/.cpp`, `main.cpp`, `Config.h`, `Car.h`, `docs/` | B, C, D (through `Garage`) | Everyone |
| **Ahmed Hussin** | **B: LinkedList (history) + FileManager** | `LinkedList.h/.cpp`, `FileManager.h/.cpp` | `Car.h`, `Config.h`, and the *public getters* of A, C, D | `Garage`, `main` |
| **Hussin** | **C: Stack (narrow lane)** | `Stack.h/.cpp` | `Car.h`, `Config.h` | `Garage`, `FileManager` |
| **Elhosseny** | **D: Queue (waiting line)** | `Queue.h/.cpp` | `Car.h`, `Config.h` | `Garage`, `FileManager` |

**Rules of ownership**
- You only edit **your own files**. If you need a change in someone else's file, open a GitHub **Issue** and tag them.
- `Config.h` and `Car.h` are owned by Abdalla and are **frozen** after the first merge.
- Modules C and D are **independent**: they know nothing about each other, nor about the Garage.

---

## 3. System Architecture & Data Flow

```
                       +----------------------+
                       |   main.cpp  (Menu)   |   <- Abdalla
                       +----------+-----------+
                                  |
                       +----------v-----------+
                       |   Garage (logic)     |   <- Abdalla
                       +--+------+------+--+--+
                          |      |      |  |
          +---------------+      |      |  +----------------+
          |                      |      |                   |
 +--------v-------+   +----------v--+  +v------------+  +----v-----------+
 | ParkingArray   |   |   Stack     |  |   Queue     |  |  LinkedList    |
 | Zone A (Abdalla)|  | Zone B      |  | Waiting     |  | History        |
 |                |   | (Hussin)    |  | (Elhosseny) |  | (Ahmed Hussin) |
 +--------+-------+   +------+------+  +------+------+  +----+-----------+
          |                  |                |              |
          +------------------+----------------+--------------+
                                  |
                       +----------v-----------+
                       |    FileManager       |   <- Ahmed Hussin
                       |  save / load .txt    |
                       +----------------------+
```

### How a car moves through the system

```
 Car arrives
     |
     v
 Plate valid? --no--> reject
     | yes
 Plate already in garage/queue? --yes--> reject (duplicate)
     | no
 Zone A (Array) has a free slot? --yes--> park in Zone A
     | no
 Zone B (Stack) not full? --yes--> push onto Zone B
     | no
 Queue not full? --yes--> enqueue (wait)
     | no
 reject: "Garage and waiting line are full"

 Car leaves
     |
     v
 Find the car: Zone A / Zone B / Waiting Queue
     |
     v
 Remove it  -> create a Record (plate, entry, exit, fee) -> append to LinkedList
     |
     v
 A spot is now free and the Queue is not empty?
     --yes--> dequeue the first car and park it automatically
```

**Important principle:** each module is a *pure container*. It stores `Car` objects and offers operations. It never prints menus, never reads from `cin`, and never knows about the other containers. Only `display()` functions may use `cout`. All user interaction lives in `main.cpp` and `Garage`.

---

## 4. Shared Files

Abdalla pushes these **first** (in the PR `setup/common-headers`). Everybody starts from them.

### `src/Config.h`
```cpp
#ifndef CONFIG_H
#define CONFIG_H

const int    SLOTS_COUNT    = 10;   // Zone A capacity (Array)
const int    LANE_CAPACITY  = 5;    // Zone B capacity (Stack)
const int    QUEUE_CAPACITY = 20;   // Waiting line capacity (Queue)
const int    PLATE_LEN      = 16;   // max 15 chars + '\0'
const double FEE_PER_HOUR   = 10.0; // fee per started hour (min 1 hour)

#endif
```

### `src/Car.h`
```cpp
#ifndef CAR_H
#define CAR_H
#include <ctime>
#include "Config.h"

// A car currently inside the garage or waiting in the queue
struct Car {
    char   plate[PLATE_LEN];  // unique ID, e.g. "ABC123"
    time_t entryTime;         // when the car entered (or joined the queue)
};

// One finished visit, stored in the history linked list
struct Record {
    char   plate[PLATE_LEN];
    time_t entryTime;
    time_t exitTime;
    double fee;
    char   zone;              // 'A' = slots, 'B' = lane, 'Q' = left from queue
};

#endif
```

**Everybody stores `Car` / `Record` by value** (copy in, copy out). Plates are compared with `strcmp`. Plates are case-insensitive: `Garage` converts them to UPPERCASE **before** calling your functions, so you can compare with plain `strcmp`.

---

## 5. Module Specifications

### Common rules for every container
- Return `bool` for operations that can fail (`true` = success). Return results through **reference parameters** (`Car& out`).
- Never crash on empty/full/invalid input: check and return `false` (or `-1` for "not found").
- A **destructor** must free all dynamic memory. **Copy constructor and `operator=` are deleted** (`= delete`) to avoid double-free.
- Getters used by `FileManager` must be `const` and must not modify the structure.
- Provide `display() const` that prints nicely formatted output.

---

### Module A: ParkingArray + Integration (Abdalla)

**Responsibility:** Zone A (array of slots), the `Garage` class that connects everything, `main.cpp` with the menu, shared headers, README and the report.

**Data structure:** dynamic array `Car* slots` + `bool* occupied`, both allocated with `new[]` in the constructor.

#### `ParkingArray.h` (interface)
```cpp
#ifndef PARKINGARRAY_H
#define PARKINGARRAY_H
#include "Car.h"

class ParkingArray {
private:
    Car*  slots;       // dynamic array of cars
    bool* occupied;    // occupied[i] == true if slots[i] holds a car
    int   capacity;
    int   count;       // number of occupied slots
public:
    ParkingArray(int capacity = SLOTS_COUNT);
    ~ParkingArray();
    ParkingArray(const ParkingArray&) = delete;
    ParkingArray& operator=(const ParkingArray&) = delete;

    // --- core operations ---
    bool park(const Car& c, int& slotIndex);        // first free slot; false if full
    bool parkAt(int slot, const Car& c);            // specific slot; false if invalid/occupied
    bool removeAt(int slot, Car& out);              // false if invalid/empty slot
    bool removeByPlate(const char* plate, Car& out);// false if not found
    int  findByPlate(const char* plate) const;      // slot index or -1
    int  findFirstFree() const;                     // slot index or -1
    void display() const;                           // prints all slots (FREE / plate)

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;                              // occupied count
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int slot, Car& out) const;           // false if slot empty/invalid
};
#endif
```

#### Garage class (also Abdalla)
```cpp
class Garage {
    ParkingArray zoneA;
    Stack        zoneB;
    Queue        waiting;
    LinkedList   history;
public:
    bool parkCar(const char* plate);        // implements the arrival flow (Section 6)
    bool removeCar(const char* plate);      // implements the departure flow
    void searchCar(const char* plate) const;
    void displayAll() const;                // zone A, zone B, queue
    void displayHistory() const;
    void showStatistics() const;            // occupancy, revenue, queue length
    bool save(const char* file);            // calls FileManager
    bool load(const char* file);
};
```

#### Edge cases to handle
- Invalid slot index (negative / ≥ capacity), parking in an occupied slot, removing from an empty slot.
- `Garage` validates plates (1-15 chars, letters/digits/dash only) and uppercases them.

---

### Module B: LinkedList + File Handling (Ahmed Hussin)

**Responsibility:** (1) the **history log** as a **singly linked list** of `Record`, (2) **FileManager** for saving/loading the whole system.

**Data structure:** singly linked list with `head` and `tail` pointers. Each node is allocated with `new`; the destructor walks the list and `delete`s every node.

#### `LinkedList.h` (interface)
```cpp
#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "Car.h"

class LinkedList {
private:
    struct Node {
        Record data;
        Node*  next;
        Node(const Record& r) : data(r), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int   count;
public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // --- core operations ---
    bool append(const Record& r);                    // insert at the end, O(1) using tail
    bool removeAt(int index);                        // delete one record; false if invalid
    bool removeByPlate(const char* plate);           // delete FIRST match; false if none
    int  search(const char* plate) const;            // prints all visits of this plate, returns how many
    void display() const;                            // prints all records in order
    void clear();                                    // delete all nodes

    // --- state / stats ---
    bool   isEmpty() const;
    int    size() const;
    double totalRevenue() const;                     // sum of all fees

    // --- used by FileManager ---
    bool getAt(int index, Record& out) const;        // index 0 = oldest record
};
#endif
```

#### `FileManager.h` (interface)
`FileManager` works **only through the public interfaces** of the four structures, so it does not depend on `Garage`.

```cpp
#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include "ParkingArray.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"

class FileManager {
public:
    // Writes everything to a text file. Returns false if the file cannot be opened.
    static bool saveAll(const char* filename,
                        const ParkingArray& zoneA,
                        const Stack& zoneB,
                        const Queue& waiting,
                        const LinkedList& history);

    // Reads the file and fills the (empty) structures using
    // parkAt / push / enqueue / append.
    // If the file does not exist (first run): return true and leave everything empty.
    // If the file is corrupted: return false and leave structures in a valid state.
    static bool loadAll(const char* filename,
                        ParkingArray& zoneA,
                        Stack& zoneB,
                        Queue& waiting,
                        LinkedList& history);
};
#endif
```

#### Edge cases to handle
- File missing on first run (**not** an error), empty file, corrupted/short lines, lines with wrong number of fields.
- A loaded structure that becomes full while loading → stop and report corruption.
- Always close the file (`close()` or use `ofstream` / `ifstream` scope).
- Format: see [Section 8](#8-file-format).

---

### Module C: Stack (Hussin)

**Responsibility:** Zone B, the narrow dead-end lane. **LIFO**: the last car to enter is the first to leave.

**Data structure:** **array-based stack** using a dynamically allocated array (`new Car[capacity]`) and a `top` index. Fixed capacity = `LANE_CAPACITY` (5). Pushing onto a full stack must fail cleanly (no overflow).

#### `Stack.h` (interface)
```cpp
#ifndef STACK_H
#define STACK_H
#include "Car.h"

class Stack {
private:
    Car* data;       // dynamic array
    int  capacity;
    int  topIndex;   // -1 when empty
public:
    Stack(int capacity = LANE_CAPACITY);
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // --- core operations ---
    bool push(const Car& c);                  // false if full
    bool pop(Car& out);                       // false if empty
    bool peek(Car& out) const;                // look at top without removing; false if empty
    int  findByPlate(const char* plate) const;// depth from top (0 = top), or -1 if not found
    void display() const;                     // prints TOP first, with depth numbers
    void clear();                             // remove all cars

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int index, Car& out) const;    // index 0 = BOTTOM of the stack
};
#endif
```

> **Removing a car that is not on top** is *not* the Stack's job. `Garage` does it using a temporary `Stack`: pop cars above the target into the temp stack, pop the target, then push the others back. Your Stack just needs correct `push` / `pop` / `findByPlate`.

#### Edge cases to handle
- `pop` / `peek` on empty, `push` on full, `display` on empty ("Lane is empty").
- `getAt` with an out-of-range index.

---

### Module D: Queue (Elhosseny)

**Responsibility:** the waiting line. **FIFO**: the first car that arrived is the first one parked when a spot frees up.

**Data structure:** **linked-node queue** with `front` and `rear` pointers (each node allocated with `new`). Maximum length = `QUEUE_CAPACITY` (20). Careful: after the last `dequeue`, set **both** `front` and `rear` to `nullptr`.

#### `Queue.h` (interface)
```cpp
#ifndef QUEUE_H
#define QUEUE_H
#include "Car.h"

class Queue {
private:
    struct Node {
        Car   data;
        Node* next;
        Node(const Car& c) : data(c), next(nullptr) {}
    };
    Node* frontPtr;
    Node* rearPtr;
    int   count;
    int   capacity;
public:
    Queue(int capacity = QUEUE_CAPACITY);
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // --- core operations ---
    bool enqueue(const Car& c);                   // false if full
    bool dequeue(Car& out);                       // false if empty
    bool front(Car& out) const;                   // peek; false if empty
    int  findByPlate(const char* plate) const;    // position (0 = front) or -1
    bool removeByPlate(const char* plate, Car& out); // a waiting car gives up and leaves; false if not found
    void display() const;                         // prints from front to rear with position numbers
    void clear();

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int index, Car& out) const;        // index 0 = FRONT of the queue
};
#endif
```

#### Edge cases to handle
- `dequeue` on empty, `enqueue` on full.
- `removeByPlate` of the **front**, the **rear**, and a **middle** node: each needs different pointer handling (update `rearPtr` when the rear is removed).
- Queue becomes empty after a removal: both pointers must be `nullptr`.

---

## 6. Garage Logic (Integration Rules)

These rules are implemented by **Abdalla** in `Garage.cpp`. Other members should read them to understand how their module will be called.

**Arrival (`parkCar`)**
1. Validate the plate (1-15 chars, letters/digits/dash). Convert to UPPERCASE.
2. Duplicate check: `zoneA.findByPlate`, `zoneB.findByPlate`, `waiting.findByPlate`. If found anywhere → reject.
3. Build a `Car` with `entryTime = time(nullptr)`.
4. If `!zoneA.isFull()` → `zoneA.park(...)`.
5. Else if `!zoneB.isFull()` → `zoneB.push(...)`.
6. Else if `!waiting.isFull()` → `waiting.enqueue(...)`.
7. Else → reject: garage and queue are full.

**Departure (`removeCar`)**
1. Look in Zone A (`removeByPlate`) → zone `'A'`.
2. Else look in Zone B (`findByPlate`). If depth = 0 → `pop`. If depth > 0 → pop cars above into a temporary Stack, pop the target, push the others back (in the original order). Report how many cars had to move. Zone `'B'`.
3. Else look in the queue (`removeByPlate`) → zone `'Q'`, fee = 0.
4. Fee = `ceil(hours) * FEE_PER_HOUR`, minimum 1 hour.
5. Build a `Record` and `history.append(record)`.
6. **Promotion:** if the car left Zone A or Zone B and `!waiting.isEmpty()`, `dequeue` the first car and park it using the arrival rules (steps 4-5).

---

## 7. Menu (main.cpp)

```
===== PARKING GARAGE MANAGEMENT =====
1. Park a car (arrival)
2. Remove a car (departure)
3. Search for a car
4. Display garage (Zone A, Zone B, Waiting queue)
5. Display history
6. Search history by plate
7. Delete a history record
8. Statistics (occupancy, revenue)
9. Save to file
10. Load from file
0. Exit (auto-save)
```

- Input validation: reject non-numeric menu input (clear `cin` and ignore the bad line).
- On start: auto-load `data/garage_data.txt`. On exit: auto-save.

---

## 8. File Format

Plain text, `data/garage_data.txt`. Fields are separated by commas. Section headers are in square brackets. Times are stored as `time_t` numbers (seconds).

```
[SLOTS]
0,ABC123,1735000000
3,XYZ789,1735003600
[LANE]
LAN111,1735004000
LAN222,1735004500
[QUEUE]
WAI111,1735005000
[HISTORY]
OLD001,1734990000,1734997200,20.00,A
```

| Section | Line format | Order |
|---|---|---|
| `[SLOTS]` | `slotIndex,plate,entryTime` | any |
| `[LANE]` | `plate,entryTime` | **bottom → top** (the load order = push order) |
| `[QUEUE]` | `plate,entryTime` | **front → rear** (the load order = enqueue order) |
| `[HISTORY]` | `plate,entryTime,exitTime,fee,zone` | oldest → newest |

An empty section is simply a header with no lines below it.

---

## 9. General Coding Rules

- **Language:** C++11 or newer. **No STL containers** (`vector`, `stack`, `queue`, `list`, `map`, `string` is allowed only if truly needed, prefer `char[]`).
- **Memory:** every `new` has a `delete` / `delete[]`. Test with `valgrind` (Linux) or by running a loop of insert/remove.
- **Header guards** in every `.h`. No `using namespace std;` in headers.
- **Naming:** classes `PascalCase`, functions/variables `camelCase`, constants `UPPER_CASE`.
- **Comments:** each function gets a short comment (what it does, return meaning). Each file starts with a header comment: file name, author, purpose.
- **No I/O in data structures** except `display()`. No `cin` anywhere except `main.cpp` / `Garage`.
- **Formatting:** 4 spaces indentation, one class per file pair.
- Don't print raw errors from containers; return `false` and let `Garage` print a friendly message.

---

## 10. Git Workflow

`main` is **protected**. Nobody pushes to `main` directly. Only Abdalla merges Pull Requests.

| Member | Branch name |
|---|---|
| Abdalla | `setup/common-headers`, then `feature/array-garage-main` |
| Ahmed Hussin | `feature/linkedlist-filemanager` |
| Hussin | `feature/stack` |
| Elhosseny | `feature/queue` |

**Steps for every member**
```bash
git clone <repo-url>
cd parking-garage-ds
git pull origin main                         # get the shared headers
git checkout -b feature/<your-branch>
# ... write code, test your module ...
git add src/<YourFiles> tests/<YourTest>
git commit -m "Stack: implement push/pop/peek with tests"
git push origin feature/<your-branch>
# open a Pull Request on GitHub -> Abdalla reviews and merges
```

**Commit message style:** `<Module>: <what you did>`, e.g. `Queue: fix rear pointer after removeByPlate`.

**Order of work**
1. Abdalla merges `setup/common-headers` (Config.h, Car.h, all `.h` skeletons) → everyone pulls.
2. C (Stack), D (Queue), A (ParkingArray), B (LinkedList) work **in parallel** and test each module alone.
3. Each opens a PR when their module passes its test file.
4. B starts `FileManager` once C, D and A are merged (or against the headers, since the interfaces are frozen).
5. Abdalla builds `Garage` + `main`, integrates, fixes issues, writes the report.

---

## 11. Folder Structure

```
parking-garage-ds/
├── README.md
├── REQUIREMENTS.md          <- this file
├── .gitignore
├── src/
│   ├── Config.h
│   ├── Car.h
│   ├── ParkingArray.h / ParkingArray.cpp     (Abdalla)
│   ├── Garage.h / Garage.cpp                 (Abdalla)
│   ├── main.cpp                              (Abdalla)
│   ├── LinkedList.h / LinkedList.cpp         (Ahmed Hussin)
│   ├── FileManager.h / FileManager.cpp       (Ahmed Hussin)
│   ├── Stack.h / Stack.cpp                   (Hussin)
│   └── Queue.h / Queue.cpp                   (Elhosseny)
├── tests/
│   ├── test_parkingarray.cpp                 (Abdalla)
│   ├── test_linkedlist.cpp                   (Ahmed Hussin)
│   ├── test_stack.cpp                        (Hussin)
│   └── test_queue.cpp                        (Elhosseny)
├── data/
│   └── garage_data.txt
├── docs/
│   └── report.md
└── screenshots/
```

**Build the full program**
```bash
g++ -std=c++11 -Wall src/*.cpp -o garage
./garage
```

---

## 12. Testing: Each Module Alone First

Every member writes a small `tests/test_<module>.cpp` with its own `main()` and tests the module **without waiting for anyone else**:

```bash
g++ -std=c++11 -Wall tests/test_stack.cpp src/Stack.cpp -o test_stack
./test_stack
```

**Minimum checklist for each module**
- [ ] Insert into an empty structure
- [ ] Insert until full → the next insert returns `false`
- [ ] Remove from an empty structure → returns `false`
- [ ] Search for an existing and a non-existing plate
- [ ] `display()` on empty and non-empty
- [ ] Removal from first / middle / last position (where applicable)
- [ ] Insert and remove 1000 times in a loop → no crash, no leak
- [ ] `getAt` with valid and invalid indexes

---

## 13. Definition of Done

A module is **done** and ready for a Pull Request when:
- [ ] It compiles without warnings (`-Wall`).
- [ ] All functions of the interface in this file exist, with **exactly** the same names and signatures.
- [ ] Its own test file passes all the checks in Section 12.
- [ ] Destructor frees all memory; copy constructor / `operator=` are deleted.
- [ ] Every function has a short comment.
- [ ] The owner can **explain every line** of their code (there is an individual discussion in the demo).

---

## 14. Report & Demo

The report (3-5 pages, `docs/report.md`) is written by Abdalla, with each member contributing their own section:

| Section | Written by |
|---|---|
| Project description & objectives | Abdalla |
| Array + integration: justification & Big-O | Abdalla |
| Linked list + file handling: justification & Big-O | Ahmed Hussin |
| Stack: justification & Big-O | Hussin |
| Queue: justification & Big-O | Elhosseny |
| Screenshots of sample runs | Abdalla (everyone sends their test screenshots) |
| Team members & task distribution | Abdalla (use the table in Section 2) |

### Expected Big-O (n = number of items in the structure)

| Structure | Insert | Delete | Search | Display |
|---|---|---|---|---|
| Array (ParkingArray) | O(1) by slot / O(n) first-free | O(1) by slot / O(n) by plate | O(n) by plate | O(n) |
| Stack | O(1) | O(1) (top only) | O(n) | O(n) |
| Queue | O(1) | O(1) (front) / O(n) by plate | O(n) | O(n) |
| Linked List | O(1) at tail | O(n) | O(n) | O(n) |

**Demo:** each student runs and explains **their own module** (data structure choice, how the pointers/indexes work, and its complexity), then Abdalla demonstrates the full system.

---

*Questions about an interface? Open a GitHub Issue and tag @Abdalla before changing anything.*
