#ifndef RESULT_H
#define RESULT_H

// Local constants to match GlobalData.h

#define RESULT_MAX_LEGS 10
#define RESULT_MAX_RESULTS 1000


// --- Result structure ---
struct Result 

{

    int flightIndices[RESULT_MAX_LEGS];
    int legCount; // number of flights in route
    int pathCities[RESULT_MAX_LEGS + 1]; // city indices sequence
    int totalCost;
    int totalTravelTimeHours;
    int transitTimes[RESULT_MAX_LEGS]; // transit durations between legs in hours
    int transitCount;


};

extern Result results[RESULT_MAX_RESULTS];


extern int resultCount;

#endif