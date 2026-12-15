/*
 * File:    FileManager.h
 * Author:  Ahmed Hussin
 * Purpose: Save / load the whole garage state to a text file.
 *          Works only through the public interfaces of the 4 structures.
 */
#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "ParkingArray.h"
#include "Stack.h"
#include "Queue.h"
#include "LinkedList.h"

class FileManager {
public:
    // Writes everything to a text file. Returns false if the file cannot be opened.
    static bool saveAll(const char* filename,
                        const ParkingArray& zoneA,
                        const Stack& zoneB,
                        const Queue& waiting,
                        const LinkedList& history);

    // Reads the file and fills the (empty) structures using
    // parkAt / push / enqueue / append.
    // File missing (first run): return true, leave everything empty.
    // File corrupted: return false, leave structures in a valid state.
    static bool loadAll(const char* filename,
                        ParkingArray& zoneA,
                        Stack& zoneB,
                        Queue& waiting,
                        LinkedList& history);
};

#endif
