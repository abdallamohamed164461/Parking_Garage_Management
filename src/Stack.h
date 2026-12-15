/*
 * File:    Stack.h
 * Author:  Hussin
 * Purpose: Zone B - narrow dead-end lane (LIFO), array-based stack.
 */
#ifndef STACK_H
#define STACK_H

#include "Car.h"

class Stack {
private:
    Car* data;        // dynamic array
    int  capacity;
    int  topIndex;    // -1 when empty

public:
    Stack(int capacity = LANE_CAPACITY);
    ~Stack();
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // --- core operations ---
    bool push(const Car& c);                    // false if full
    bool pop(Car& out);                         // false if empty
    bool peek(Car& out) const;                  // top without removing; false if empty
    int  findByPlate(const char* plate) const;  // depth from top (0 = top), or -1
    void display() const;                       // prints TOP first, with depth numbers
    void clear();                               // remove all cars

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int index, Car& out) const;      // index 0 = BOTTOM of the stack
};

#endif
