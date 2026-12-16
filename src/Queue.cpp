/*
 * File:    Queue.cpp
 * Author:  Elhosseny
 * Purpose: Waiting line (FIFO) using a linked-node queue.
 */

#include "Queue.h"
#include <iostream>
#include <cstring>

using namespace std;

// Constructor
Queue::Queue(int capacity) {
    frontPtr = nullptr;
    rearPtr = nullptr;
    count = 0;
    this->capacity = capacity;
}

// Destructor
Queue::~Queue() {
    clear();
}

// Add a car at the rear
bool Queue::enqueue(const Car& c) {

    if (isFull()) {
        return false;
    }

    Node* newNode = new Node(c);

    if (isEmpty()) {
        frontPtr = newNode;
        rearPtr = newNode;
    }
    else {
        rearPtr->next = newNode;
        rearPtr = newNode;
    }

    count++;

    return true;
}

// Remove the first car
bool Queue::dequeue(Car& out) {

    if (isEmpty()) {
        return false;
    }

    Node* temp = frontPtr;

    out = frontPtr->data;

    frontPtr = frontPtr->next;

    delete temp;

    count--;

    if (frontPtr == nullptr) {
        rearPtr = nullptr;
    }

    return true;
}

// Get the first car without removing it
bool Queue::front(Car& out) const {

    if (isEmpty()) {
        return false;
    }

    out = frontPtr->data;

    return true;
}

// Search for a car by plate
int Queue::findByPlate(const char* plate) const {

    Node* current = frontPtr;
    int position = 0;

    while (current != nullptr) {

        if (strcmp(current->data.plate, plate) == 0) {
            return position;
        }

        current = current->next;
        position++;
    }

    return -1;
}

// Remove a specific car
bool Queue::removeByPlate(const char* plate, Car& out) {

    Node* current = frontPtr;
    Node* previous = nullptr;

    while (current != nullptr) {

        if (strcmp(current->data.plate, plate) == 0) {

            out = current->data;

            if (previous == nullptr) {
                frontPtr = current->next;
            }
            else {
                previous->next = current->next;
            }

            if (current == rearPtr) {
                rearPtr = previous;
            }

            delete current;
            count--;

            if (frontPtr == nullptr) {
                rearPtr = nullptr;
            }

            return true;
        }

        previous = current;
        current = current->next;
    }

    return false;
}

// Display all cars
void Queue::display() const {

    if (isEmpty()) {
        cout << "Waiting Queue is empty.\n";
        return;
    }

    Node* current = frontPtr;
    int position = 0;

    cout << "Waiting Queue:\n";

    while (current != nullptr) {

        cout << position << " - "
        << current->data.plate << endl;

        current = current->next;
        position++;
    }
}

// Delete all nodes
void Queue::clear() {

    Node* current = frontPtr;

    while (current != nullptr) {

        Node* temp = current;
        current = current->next;

        delete temp;
    }

    frontPtr = nullptr;
    rearPtr = nullptr;
    count = 0;
}

// Check if empty
bool Queue::isEmpty() const {
    return count == 0;
}

// Check if full
bool Queue::isFull() const {
    return count >= capacity;
}

// Return current size
int Queue::size() const {
    return count;
}

// Return maximum capacity
int Queue::getCapacity() const {
    return capacity;
}

// Get car by index
bool Queue::getAt(int index, Car& out) const {

    if (index < 0 || index >= count) {
        return false;
    }

    Node* current = frontPtr;

    for (int i = 0; i < index; i++) {
        current = current->next;
    }

    out = current->data;

    return true;
}
