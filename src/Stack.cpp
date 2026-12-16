/*
 * File:    Stack.cpp
 * Author:  Hussin saqr
 * Purpose: Zone B - narrow dead-end lane (LIFO), array-based stack.
 */
#include "Stack.h"
#include <iostream>
#include <cstring>

// **constructor ^^^ destructor 

// makes an empty stack (topIndex = -1 means no cars)
Stack::Stack(int capacity) {
    if (capacity < 0) {
        capacity = 0;
    }
    this->capacity = capacity;
    data = new Car[capacity];
    topIndex = -1;
}

// frees the array we made with new[]
Stack::~Stack() {
    delete[] data;
}

// **core operations

// puts a car on top. returns false if the lane is full
bool Stack::push(const Car& c) {
    if (isFull()) {
        return false;
    }
    topIndex++;
    data[topIndex] = c;
    return true;
}

// takes the top car out and gives it in out. returns false if the lane is empty
bool Stack::pop(Car& out) {
    if (isEmpty()) {
        return false;
    }
    out = data[topIndex];
    topIndex--;
    return true;
}

// shows the top car without removing it. returns false if the lane is empty
bool Stack::peek(Car& out) const {
    if (isEmpty()) {
        return false;
    }
    out = data[topIndex];
    return true;
}

// searches for a plate from the top. returns the depth (0 = top) or -1 if not found
int Stack::findByPlate(const char* plate) const {
    if (plate == nullptr) {
    return -1;
    }
    for (int i = topIndex; i >= 0; i--) {
        if (strcmp(data[i].plate, plate) == 0) {
            return topIndex - i;
        }
    }
    return -1;
}

// removes all cars (we just reset topIndex)
void Stack::clear() {
    topIndex = -1;
}

// **state

// true if there are no cars
bool Stack::isEmpty() const {
    return topIndex == -1;
}

// true if the lane is full
bool Stack::isFull() const {
    return topIndex == capacity - 1;
}

// returns the number of cars
int Stack::size() const {
    return topIndex + 1;
}

// returns the max number of cars
int Stack::getCapacity() const {
    return capacity;
}

// **used by FileManager 

// gets the car at an index (0 = bottom). returns false if the index is wrong
bool Stack::getAt(int index, Car& out) const {
    if (index < 0 || index > topIndex) {
        return false;
    }
    out = data[index];
    return true;
}

// **display 

// prints the lane, top car first, with depth numbers
void Stack::display() const {
    if (isEmpty()) {
        std::cout << "Lane is empty" << std::endl;
        return;
    }
    std::cout << "--- Zone B (Narrow Lane) ---" << std::endl;
    for (int i = topIndex; i >= 0; i--) {
        std::cout << "Depth " << (topIndex - i) << ": " << data[i].plate;
        if (i == topIndex) {
            std::cout << "  <-- TOP";
        }
        std::cout << std::endl;
    }
}