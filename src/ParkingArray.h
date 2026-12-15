/*
 * File:    ParkingArray.h
 * Author:  Abdalla
 * Purpose: Zone A - fixed number of parking slots (dynamic array).
 */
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
    bool park(const Car& c, int& slotIndex);          // first free slot; false if full
    bool parkAt(int slot, const Car& c);              // specific slot; false if invalid/occupied
    bool removeAt(int slot, Car& out);                // false if invalid/empty slot
    bool removeByPlate(const char* plate, Car& out);  // false if not found
    int  findByPlate(const char* plate) const;        // slot index or -1
    int  findFirstFree() const;                       // slot index or -1
    void display() const;                             // prints all slots (FREE / plate)

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;                                // occupied count
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int slot, Car& out) const;             // false if slot empty/invalid
};

#endif
