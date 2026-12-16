/*
 * File:    ParkingArray.cpp
 * Author:  Abdalla
 * Purpose: Zone A - fixed parking slots using a dynamic array.
 */

#include "ParkingArray.h"
#include <iostream>
#include <cstring>

using namespace std;

// Constructor: allocate memory for slots and occupied arrays.
ParkingArray::ParkingArray(int capacity){
    this->capacity = capacity;

    if (capacity <= 0)
    {
        this->capacity = 0;
    }

    count = 0;
    slots = nullptr;
    occupied = nullptr;

    if (this->capacity > 0)
    {
        slots = new Car[this->capacity];
        occupied = new bool[this->capacity];

            // بنعمل كل الاماكن تبقي فاضيه 
            for (int i = 0; i < this->capacity; i++){
                    occupied[i] = false;
            }
    }
}

// Destructor: free dynamically allocated memory.
ParkingArray::~ParkingArray(){
    delete[] slots;
    delete[] occupied;
}

// Park a car in the first available slot.
bool ParkingArray::park(const Car& c, int& slotIndex){
    slotIndex = findFirstFree();

    if (slotIndex == -1)
    {
        return false;
    }

return parkAt(slotIndex, c);
}

// Park a car in a specific slot.
bool ParkingArray::parkAt(int slot, const Car& c){
    if (slot < 0 || slot >= capacity){
        return false;
    }

    if (occupied[slot]){
        return false;
    }

    slots[slot] = c;
    occupied[slot] = true;
    count++;

return true;
}

// Remove a car from a specific slot.
bool ParkingArray::removeAt(int slot, Car& out){
    if (slot < 0 || slot >= capacity){
        return false;
    }

    if (!occupied[slot]){
        return false;
    }

    out = slots[slot];
    occupied[slot] = false;
    count--;

return true;
}

// Find a car by its plate and remove it.
bool ParkingArray::removeByPlate(const char* plate, Car& out){
    int index = findByPlate(plate);
    
    if (index == -1){
        return false;
    }

return removeAt(index, out);
}

// Search for a car by plate.
// Returns the slot index or -1 if not found.
int ParkingArray::findByPlate(const char* plate)const{
    if (plate == nullptr){
        return -1;
    }

    for (int i = 0;i < capacity;i++){
        //  دي فانكشن بتقارن الاتنين ب بعض ، مش هينفع استخدم (==) علشان نوعها
        // char , وهيقارن مكانهم فالميموري مش الكلام زات نفسه
        if (occupied[i] && strcmp(slots[i].plate, plate) == 0){
            return i;
        }
        // String Compare
    }
    return -1;
}

// Find the first available slot , OR -1 if No free.
int ParkingArray::findFirstFree() const{
    for (int i = 0; i < capacity; i++){
        if (!occupied[i]){
            return i;
        }
    }
    return -1;
}

// Display all parking slots.
void ParkingArray::display() const{
    cout << "\n========== ZONE A ==========\n";

    if (isEmpty()){
        cout << "All parking slots are empty.\n";
        return;
    }
    for (int i = 0; i < capacity; i++){
        cout << "Slot " << i << ": ";
        if (occupied[i]){
            cout << slots[i].plate << endl;
        }
        else{
            cout << "FREE" << endl;
        }
    }
    cout << "----------------------------\n";
    cout<< "Occupied slots: " << count
        << "/" << capacity << "\n";
}

// Check if the array is empty.
bool ParkingArray::isEmpty() const{
    return count == 0; // true if count = 0 ;
}

// Check if the array is full.
bool ParkingArray::isFull() const{
    return count == capacity; //  صح بردو لو عدد عربيات = المساحه بتاعتهم
}

// Return the number of occupied slots.
int ParkingArray::size() const{
    return count; 
}

// Return the total capacity.
int ParkingArray::getCapacity() const{
    return capacity;
}

// Get a car from a specific slot without removing it.
bool ParkingArray::getAt(int slot, Car& out) const{
    if (slot < 0 || slot >= capacity){
        return false;
    }

    if (!occupied[slot]){
        return false;
    }
    out = slots[slot];

    return true;
}
