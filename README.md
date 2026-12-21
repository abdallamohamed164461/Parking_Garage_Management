# 🚗 Parking Garage Management System

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:14452F,50:237A57,100:2F9E77&height=200&section=header&text=SMART%20PARKING%20SYSTEM&fontSize=32&fontColor=ffffff&animation=fadeIn&fontAlignY=38&desc=Organized%20Parking%20%7C%20Smart%20Data%20Structures&descAlignY=58&descSize=16" width="100%"/>

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&pause=1000&color=2F9E77&center=true&vCenter=true&width=650&lines=Welcome+to+our+Parking+Garage!;10+Slots+%7C+5+Stack+Spaces+%7C+20+Queue+Spaces;Powered+by+C%2B%2B+Data+Structures;Array+%7C+Stack+%7C+Queue+%7C+Linked+List" alt="Typing SVG"/>

<br/>

![C++](https://img.shields.io/badge/C%2B%2B-11%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Data Structures](https://img.shields.io/badge/Data_Structures-Implemented-2F9E77?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-macOS%20%7C%20Windows-lightgrey?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed-success?style=for-the-badge)

</div>

---

## 📖 Table of Contents

- [🚘 Garage Overview](#-garage-overview)
- [🅿️ Garage Layout](#️-garage-layout)
- [✨ Features](#-features)
- [🧠 Data Structures](#-data-structures)
- [🔄 How the System Works](#-how-the-system-works)
- [🏗️ System Architecture](#️-system-architecture)
- [📂 Project Structure](#-project-structure)
- [💾 File Handling](#-file-handling)
- [🚀 Getting Started](#-getting-started)
- [👥 Team](#-team)
- [🎓 Learning Outcomes](#-learning-outcomes)

---

## 🚘 Garage Overview

**Parking Garage Management System** is a C++ console application that simulates a real-world parking garage using fundamental Data Structures.

The system manages incoming cars, parking spaces, waiting lines, departures, parking fees, and visit history.

Instead of using ready-made STL containers, the core data structures are implemented manually to demonstrate how they work internally.

<div align="center">

```text
             🚘  WELCOME TO OUR GARAGE  🚘

          ┌───────────────────────────────┐
          │                               │
          │       🅿️ PARKING GARAGE        │
          │                               │
          │   🚗 Zone A    🏎️ Zone B      │
          │                               │
          │       🚙 Waiting Line         │
          │                               │
          └───────────────────────────────┘

               🚗  🚕  🚙  🏎️
                  ENTRY 🚦
```

</div>

---

## 🅿️ Garage Layout

The garage consists of three different parking areas, each managed by a different data structure.

### 🟩 Zone A — Array Parking

<badge color="success">10 Parking Slots</badge>

A fixed-size array that provides direct access to each parking slot.

```text
                  🅿️ ZONE A
          ┌──────────┬──────────┐
          │  01 🚗   │  02 🚙   │
          ├──────────┼──────────┤
          │  03 🚕   │  04 ⬜   │
          ├──────────┼──────────┤
          │  05 ⬜   │  06 🚘   │
          ├──────────┼──────────┤
          │  07 ⬜   │  08 ⬜   │
          ├──────────┼──────────┤
          │  09 🏎️   │  10 ⬜   │
          └──────────┴──────────┘

          🚗 = Occupied     ⬜ = Available
```

**How it works:**
- Each slot has a fixed index.
- The system searches for the first available slot.
- Cars can be parked or removed independently.

### 🟨 Zone B — Stack Parking

<badge color="warning">5 Parking Spaces</badge>

A stack-based parking lane following the **LIFO (Last In, First Out)** principle.

```text
                🅿️ ZONE B
             ┌──────────────┐
             │   TOP        │
             ├──────────────┤
             │   🚗 Car 05  │
             ├──────────────┤
             │   🚙 Car 04  │
             ├──────────────┤
             │   🚕 Car 03  │
             ├──────────────┤
             │   🚘 Car 02  │
             ├──────────────┤
             │   🏎️ Car 01  │
             └──────────────┘
                    ▲
                 BOTTOM

          Last In  → First Out
```

**How it works:**
- New cars are pushed onto the stack.
- The top car leaves first.
- To remove a car from the middle, cars above it are temporarily moved to another stack, then restored.

### 🟦 Waiting Line — Queue Parking

<badge color="info">20 Waiting Spaces</badge>

A linked-node queue following the **FIFO (First In, First Out)** principle.

```text
                  WAITING LINE

       FRONT                              REAR
         │                                 │
         ▼                                 ▼
      ┌──────┐   ┌──────┐   ┌──────┐   ┌──────┐
      │ 🚗 01│ → │ 🚙 02│ → │ 🚕 03│ → │ 🏎️ 04│ → ...
      └──────┘   └──────┘   └──────┘   └──────┘

       First In  ───────────────►  First Out
```

**How it works:**
- Cars enter at the rear.
- Cars leave from the front.
- The first waiting car gets the next available parking space.
- The queue has a maximum capacity of 20 cars.

### 📊 Garage Capacity

| Parking Area | Data Structure | Capacity |
|---|---|---:|
| 🟩 Zone A | Array | 10 |
| 🟨 Zone B | Stack | 5 |
| 🟦 Waiting Line | Linked Queue | 20 |
| 📚 History | Linked List | Dynamic |

**Total parking capacity: 35 cars** (including the waiting line).

---

## ✨ Features

| Feature | Description |
|---|---|
| 🚘 Park a Car | Assigns the first available parking location. |
| 🚗 Remove a Car | Removes a car from any parking area. |
| 🔍 Search Car | Finds a car and its current location. |
| 🅿️ Display Garage | Displays all parking areas. |
| 📚 Visit History | Stores completed parking visits. |
| 🔎 Search History | Searches previous visits by plate number. |
| 🗑️ Delete History | Deletes a selected history record. |
| 📊 Statistics | Shows occupancy and total revenue. |
| 💰 Fee Calculation | Calculates parking fees based on time. |
| 🔄 Auto Promotion | Moves waiting cars into available spaces. |
| 💾 Save & Load | Saves and restores the complete garage state. |

---

## 🧠 Data Structures

The project demonstrates four fundamental data structures implemented in C++.

### 1. Array

Used in Zone A.

- Fixed-size storage.
- Direct access using indexes.
- Finding the first free slot.

### 2. Stack

Used in Zone B.

- LIFO operations.
- `push()`, `pop()`, `peek()`.
- Temporary stack for removing cars from the middle.

### 3. Queue

Used in the waiting line.

- FIFO operations.
- `enqueue()` and `dequeue()`.
- Linked-node implementation.

### 4. Singly Linked List

Used for parking history.

- Dynamic memory allocation.
- Each node stores a parking record.
- Supports appending, searching, displaying, and deleting records.

---

## 🔄 How the System Works

### 🚘 1. Car Arrival

```text
             🚗 NEW CAR ARRIVES
                     │
                     ▼
              Validate Plate
                     │
                     ▼
              Check Duplicate
                     │
                     ▼
             Is Zone A Available?
                /          \
              YES           NO
               │             │
               ▼             ▼
           🟩 Zone A    Is Zone B Available?
                          /         \
                        YES          NO
                         │            │
                         ▼            ▼
                     🟨 Zone B    🟦 Waiting Queue
                                      │
                                      ▼
                                Queue Full?
                                  /     \
                                NO       YES
                                │         │
                                ▼         ▼
                             Enqueue    Reject
```

### 🚗 2. Car Departure

```text
               🚗 CAR WANTS TO LEAVE
                         │
                         ▼
                  Search Zone A
                         │
                  Not Found?
                         │
                         ▼
                  Search Zone B
                         │
                  Not Found?
                         │
                         ▼
                  Search Queue
                         │
                         ▼
                  Remove the Car
                         │
                         ▼
                  Calculate Fee
                         │
                         ▼
                  Add to History
                         │
                         ▼
              Is a Parking Space Free?
                         │
                         ▼
              Promote Next Waiting Car
```

### 🔁 3. Stack Removal Example

What happens when we need to remove a car that is not at the top?

```text
        ORIGINAL STACK

          ┌─────────┐
          │ 🚗 C    │
          ├─────────┤
          │ 🚙 B    │  ← Cars above target
          ├─────────┤
          │ 🚕 A    │  ← Target car
          └─────────┘

                 │
                 ▼

       MOVE CARS TO TEMP STACK

          Original          Temporary
          ┌───────┐         ┌───────┐
          │       │         │ 🚗 C  │
          ├───────┤         ├───────┤
          │ 🚕 A  │         │ 🚙 B  │
          └───────┘         └───────┘

                 │
                 ▼

             REMOVE A
                 │
                 ▼

          RESTORE THE CARS

          ┌─────────┐
          │ 🚗 C    │
          ├─────────┤
          │ 🚙 B    │
          └─────────┘

           Original order preserved!
```

---

## 🏗️ System Architecture

The project uses a modular architecture to separate user interaction, business logic, data structures, and file handling.

```text
                     ┌─────────────────────┐
                     │       main.cpp      │
                     │   Menu & Input      │
                     └──────────┬──────────┘
                                │
                                ▼
                     ┌─────────────────────┐
                     │      Garage.cpp     │
                     │   Business Logic    │
                     └──────────┬──────────┘
                                │
              ┌─────────────────┼─────────────────┐
              │                 │                 │
              ▼                 ▼                 ▼
       ┌────────────┐    ┌────────────┐    ┌────────────┐
       │ Parking    │    │   Stack    │    │   Queue    │
       │   Array    │    │  Zone B    │    │  Waiting   │
       └────────────┘    └────────────┘    └────────────┘
              │                 │                 │
              └─────────────────┼─────────────────┘
                                │
                                ▼
                        ┌──────────────┐
                        │  Linked List │
                        │   History    │
                        └──────────────┘

                     ┌─────────────────────┐
                     │    FileManager.cpp  │
                     │    Save / Load      │
                     └─────────────────────┘
```

---

## 📂 Project Structure

```text
Parking_Garage_Management/
│
├── src/
│   ├── main.cpp
│   │
│   ├── Garage.cpp
│   ├── Garage.h
│   │
│   ├── ParkingArray.cpp
│   ├── ParkingArray.h
│   │
│   ├── Stack.cpp
│   ├── Stack.h
│   │
│   ├── Queue.cpp
│   ├── Queue.h
│   │
│   ├── LinkedList.cpp
│   ├── LinkedList.h
│   │
│   ├── FileManager.cpp
│   └── FileManager.h
│
├── data/
│   └── garage_data.txt
│
├── .vscode/
│   └── tasks.json
│
└── README.md
```

---

## 💾 File Handling

The system uses file handling to preserve the complete garage state.

**Storage location:**

```text
data/garage_data.txt
```

The saved data includes:

- Zone A slots and parked cars.
- Zone B stack contents.
- Waiting queue contents.
- Completed parking history.

### 🔄 Persistence Workflow

```text
       🚀 APPLICATION STARTS
                 │
                 ▼
          Load Saved Data
                 │
                 ▼
          Manage the Garage
                 │
                 ▼
          User Exits Program
                 │
                 ▼
           Save All Data
                 │
                 ▼
          💾 DATA PERSISTED
```

The application also supports manual Save and Load operations through the menu.

---

## 💰 Parking Fee Calculation

The parking fee is based on the number of started hours.

```text
Charged Hours = Ceiling(Parking Duration / 1 Hour)

Parking Fee = Charged Hours × Hourly Rate
```

- Minimum charge: One hour.
- Each started hour is charged as a full hour.
- Cars removed from the waiting queue have a fee of zero.

---

## 🚀 Getting Started

### Prerequisites

- C++ compiler (GCC or Clang).
- C++11 or later.
- VS Code (optional).

### 1. Clone the Repository

```bash
git clone https://github.com/abdallamohamed164461/Parking_Garage_Management
```

### 2. Navigate to the Project

```bash
cd Parking_Garage_Management
```

### 3. Compile the Project

Using GCC:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -o garage
```

Using Clang:

```bash
clang++ -std=c++11 -Wall -Wextra src/*.cpp -o garage
```

### 4. Run the Application

```bash
./garage
```

---

## 🖥️ Application Menu

The application provides an interactive console menu:

```text
========================================
       🚗 PARKING GARAGE SYSTEM 🚗
========================================

  1. Park a Car
  2. Remove a Car
  3. Search for a Car
  4. Display Garage
  5. Display History
  6. Search History by Plate
  7. Delete History Record
  8. Show Statistics
  9. Save Data
 10. Load Data

  0. Exit

========================================
  Enter your choice:
```

---

## 👥 Team

Developed collaboratively as part of a Data Structures course.

| Team Member | Code | Responsibility |
|---|---|---|
| Abdalla Mohamed Abdalla | 25140323 | Main, Garage Integration & Parking Array |
| Hussin Antar Hussin | 25140410 | Stack |
| Ahmed Elhossieny Ezzat | 25140336 | Queue |
| Ahmed Hussien Shehata | 25140042 | Linked List & File Manager |



---

## 🎓 Learning Outcomes

This project helped us practice:

- Implementing data structures from scratch.
- Understanding Array, Stack, Queue, and Linked List.
- Working with pointers and dynamic memory allocation.
- Applying LIFO and FIFO principles to real-world problems.
- Integrating multiple data structures.
- Managing files and persistent data.
- Writing modular and maintainable C++ code.
- Collaborating through Git and GitHub.

---

<div align="center">

## 🚦 Thanks for Visiting!

**From incoming cars to organized parking — every data structure has a role.**

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:2F9E77,50:237A57,100:14452F&height=130&section=footer" width="100%"/>

⭐ **If you like this project, give it a star!**

Made with ❤️ and C++

</div>
