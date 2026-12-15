/*
 * File:    LinkedList.h
 * Author:  Ahmed Hussin
 * Purpose: History log - singly linked list of finished visits (Record).
 */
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
    bool append(const Record& r);              // insert at the end, O(1) using tail
    bool removeAt(int index);                  // delete one record; false if invalid
    bool removeByPlate(const char* plate);     // delete FIRST match; false if none
    int  search(const char* plate) const;      // prints all visits of this plate, returns how many
    void display() const;                      // prints all records in order
    void clear();                              // delete all nodes

    // --- state / stats ---
    bool   isEmpty() const;
    int    size() const;
    double totalRevenue() const;               // sum of all fees

    // --- used by FileManager ---
    bool getAt(int index, Record& out) const;  // index 0 = oldest record
};

#endif
