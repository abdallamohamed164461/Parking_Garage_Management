/*
 * File:    Car.h
 * Author:  Abdalla
 * Purpose: Shared data types used by every module. FROZEN after first merge.
 */
#ifndef CAR_H
#define CAR_H

#include <ctime>
#include "Config.h"

// A car currently inside the garage or waiting in the queue
struct Car {
    char   plate[PLATE_LEN];  // unique ID, UPPERCASE, e.g. "ABC123"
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
