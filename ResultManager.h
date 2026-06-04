#ifndef GLOBALDATA_H
#define GLOBALDATA_H

#include "../models/Flight.h"

#include "../models/Node.h"

#include "../models/Result.h"


// --- Limits ---
const int MAX_FLIGHTS = 1000;
const int MAX_CITIES = 500;
const int MAX_RESULTS = 1000;
const int MAX_LEGS = 10; // allow up to 9 stops (but we'll limit to 3 stops in search)


// --- Global storage ---
extern Flight flights[MAX_FLIGHTS];
extern int flightCount;

extern Node mainGraph[MAX_CITIES]; // The main comprehensive graph
extern int mainGraphCityCount;

extern Node subGraph[MAX_CITIES]; // Graph filtered by user preferences
extern int subGraphCityCount;


// Temporary cache for raw hotel data from file. We map this later to mainGraph nodes.
extern char rawHotelCity[MAX_CITIES][50];
extern int rawHotelCost[MAX_CITIES];
extern int rawHotelCount;


extern int allowedFlightGlobal[MAX_FLIGHTS]; // 1 if flight allowed in current search (based on airline)
extern char currentSearchDate[15]; // date currently being searched


extern Result results[MAX_RESULTS];
extern int resultCount;


#endif