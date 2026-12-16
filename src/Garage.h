/*
 * File:    Garage.h
 * Author:  Abdalla
 * Purpose: Integration layer. Connects Zone A (array), Zone B (stack),
 *          the waiting queue and the history linked list.
 *          All user-facing messages are printed from here (not from the containers).
 */

#ifndef GARAGE_H
#define GARAGE_H

#include "ParkingArray.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"

class Garage {
private:
    ParkingArray zoneA;     // main slots
    Stack        zoneB;     // narrow dead-end lane
    Queue        waiting;   // waiting line
    LinkedList   history;   // finished visits

    // --- helpers (private) ---
    static bool isValidPlate(const char* plate);                        // 1-15 chars, letters/digits/dash
    static void normalizePlate(const char* in, char* out);              // copy + UPPERCASE
    bool   isPlateInGarage(const char* plate) const;                    // searches A, B and the queue
    bool   placeCar(const Car& c);                                      // A -> B (false if both full)
    double calculateFee(time_t entry, time_t exit) const;               // ceil(hours) * FEE_PER_HOUR, min 1 hour
    bool   removeFromLane(const char* plate, Car& out, int& movedCars); // uses a temporary Stack
    void   promoteFromQueue();                                          // after a spot frees up

public:
    Garage();
    ~Garage();

    // --- main operations ---
    bool parkCar(const char* plate);        // arrival flow   (REQUIREMENTS.md section 6)
    bool removeCar(const char* plate);      // departure flow (REQUIREMENTS.md section 6)
    void searchCar(const char* plate) const;

    // --- display ---
    void displayAll() const;                // Zone A, Zone B, waiting queue
    void displayHistory() const;
    void searchHistory(const char* plate) const;
    bool deleteHistoryRecord(int index);
    void showStatistics() const;            // occupancy, revenue, queue length

    // --- file handling (calls FileManager) ---
    bool save(const char* filename) const;
    bool load(const char* filename);
};

#endif
