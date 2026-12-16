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
    char   plate[PLATE_LEN];  // "ABC123"  مثلا هيبقي كدا 
    time_t entryTime;         // اول لما العربيه تدخل علشان يحسب الوقت 
};

// history دا علشان ال
struct Record {
    char   plate[PLATE_LEN];
    time_t entryTime;
    time_t exitTime;
    double fee;
    char   zone;              
};

#endif
