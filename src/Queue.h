/*
 * File:    Queue.h
 * Author:  Elhosseny
 * Purpose: Waiting line (FIFO), linked-node queue with front and rear.
 */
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
    bool enqueue(const Car& c);                       // false if full
    bool dequeue(Car& out);                           // false if empty
    bool front(Car& out) const;                       // peek; false if empty
    int  findByPlate(const char* plate) const;        // position (0 = front) or -1
    bool removeByPlate(const char* plate, Car& out);  // waiting car gives up; false if not found
    void display() const;                             // front to rear with positions
    void clear();

    // --- state ---
    bool isEmpty() const;
    bool isFull() const;
    int  size() const;
    int  getCapacity() const;

    // --- used by FileManager ---
    bool getAt(int index, Car& out) const;            // index 0 = FRONT of the queue
};

#endif
