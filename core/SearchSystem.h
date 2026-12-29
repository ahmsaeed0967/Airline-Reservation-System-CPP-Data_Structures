#ifndef SEARCHSYSTEM_H
#define SEARCHSYSTEM_H

#include "../models/Node.h"
#include "../models/Flight.h"

// --- Search system functions ---
void dfsSearch(const Node graph[], int count, int current, int destination, int maxStops, int depth, int visited[], int pathCities[], int pathLen, int pathFlights[], int flightsLen, const char* requiredAirline, const char* transitCity, int minTransit, int maxTransit);
bool airlineMatches(const Flight& f, const char* airlineFilter);
bool pathIncludesTransitCity(const Node graph[], const int pathCities[], int pathLen, const char* transitCity);
long flightArrivalMinutes(const Flight& f);
long flightDepartureMinutes(const Flight& f);
void calculateCostAndTime(const Node graph[], const int pathFlights[], int flightsLen, const int pathCities[], int pathLen, int& outCost, int& outTravelHours, int transitTimes[], int& transitCount);
void addResult(const Node graph[], const int pathFlights[], int flightsLen, const int pathCities[], int pathLen);

#endif
