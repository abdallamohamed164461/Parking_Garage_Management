/*
 * File:    Config.h
 * Author:  Abdalla
 * Purpose: Global constants shared by all modules. FROZEN after first merge.
 */
#ifndef CONFIG_H
#define CONFIG_H

const int    SLOTS_COUNT    = 10;   // Zone A capacity (Array)
const int    LANE_CAPACITY  = 5;    // Zone B capacity (Stack)
const int    QUEUE_CAPACITY = 20;   // Waiting line capacity (Queue)
const int    PLATE_LEN      = 16;   // max 15 chars + '\0'
const double FEE_PER_HOUR   = 10.0; // fee per started hour (minimum 1 hour)

#endif
