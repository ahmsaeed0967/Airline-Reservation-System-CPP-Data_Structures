#include "SearchSystem.h"
#include "GlobalData.h"
#include "../models/Result.h"
#include "../utils/StringUtils.h"
#include "../utils/DateTimeUtils.h"
#include <iostream>

bool airlineMatches(const Flight& f, const char* airlineFilter) {
    if (airlineFilter == NULL || airlineFilter[0] == '\0' || myStrCmp(airlineFilter, "NONE") == 0) return true;
    return (myStrCmp(f.airline, airlineFilter) == 0);
}

bool pathIncludesTransitCity(const Node graph[], const int pathCities[], int pathLen, const char* transitCity) {
    if (transitCity == NULL || transitCity[0] == '\0' || myStrCmp(transitCity, "NONE") == 0) return true;
    for (int i = 1; i < pathLen - 1; ++i) {
        if (myStrCmp(graph[pathCities[i]].city, transitCity) == 0) return true;
    }
    return false;
}

long flightArrivalMinutes(const Flight& f) {
    long depMin = dateTimeToMinutes(f.date, f.departureTime);
    long arrMin = dateTimeToMinutes(f.date, f.arrivalTime);
    if (arrMin < 0 || depMin < 0) return -1;
    if (arrMin < depMin) arrMin += 24L * 60L;
    return arrMin;
}

long flightDepartureMinutes(const Flight& f) {
    return dateTimeToMinutes(f.date, f.departureTime);
}

void calculateCostAndTime(const Node graph[], const int pathFlights[], int flightsLen, const int pathCities[], int pathLen, int& outCost, int& outTravelHours, int transitTimes[], int& transitCount) {
    outCost = 0; transitCount = 0;
    if (flightsLen <= 0) { outTravelHours = 0; return; }
    long firstDep = flightDepartureMinutes(flights[pathFlights[0]]);
    long lastArr = flightArrivalMinutes(flights[pathFlights[flightsLen - 1]]);
    for (int i = 0; i < flightsLen; ++i) outCost += flights[pathFlights[i]].price;
    for (int i = 0; i < flightsLen - 1; ++i) {
        long arr = flightArrivalMinutes(flights[pathFlights[i]]);
        long nextDep = flightDepartureMinutes(flights[pathFlights[i + 1]]);
        long transitMin = nextDep - arr;
        if (transitMin < 0) continue;
        int transitHours = (int)((transitMin + 59) / 60);
        transitTimes[transitCount++] = transitHours;
        if (transitHours > 12) outCost += graph[pathCities[i + 1]].hotelCost;
    }
    long totalMin = lastArr - firstDep;
    if (totalMin < 0) totalMin = 0;
    outTravelHours = (int)((totalMin + 59) / 60);
}

void addResult(const Node graph[], const int pathFlights[], int flightsLen, const int pathCities[], int pathLen) {
    if (resultCount >= MAX_RESULTS) return;
    Result& r = results[resultCount];
    r.legCount = flightsLen; r.transitCount = 0;
    for (int i = 0; i < flightsLen; ++i) r.flightIndices[i] = pathFlights[i];
    for (int i = 0; i < pathLen; ++i) r.pathCities[i] = pathCities[i];
    calculateCostAndTime(graph, pathFlights, flightsLen, pathCities, pathLen, r.totalCost, r.totalTravelTimeHours, r.transitTimes, r.transitCount);
    resultCount++;
}

void dfsSearch(const Node graph[], int count, int current, int destination, int maxStops, int depth, int visited[], int pathCities[], int pathLen, int pathFlights[], int flightsLen, const char* requiredAirline, const char* transitCity, int minTransit, int maxTransit) {
    if (flightsLen > 0 && (flightsLen - 1) > maxStops) return;
    if (current == destination && flightsLen > 0) {
        if (!pathIncludesTransitCity(graph, pathCities, pathLen, transitCity)) return;
        bool ok = true;
        for (int i = 0; i < flightsLen - 1; ++i) {
            long arr = flightArrivalMinutes(flights[pathFlights[i]]);
            long nextDep = flightDepartureMinutes(flights[pathFlights[i + 1]]);
            long transitMin = nextDep - arr;
            if (transitMin < 0) { ok = false; break; }
            int transitHours = (int)((transitMin + 59) / 60);
            if (minTransit != -1 && transitHours < minTransit) { ok = false; break; }
            if (maxTransit != -1 && transitHours > maxTransit) { ok = false; break; }
        }
        if (ok) addResult(graph, pathFlights, flightsLen, pathCities, pathLen);
        return;
    }
    for (int e = 0; e < graph[current].edgeCount; ++e) {
        Edge edge = graph[current].edges[e];
        int nxt = edge.destinationIndex;
        int fidx = edge.flightIndex;
        if (fidx < 0 || fidx >= flightCount) continue;
        if (flightsLen == 0) {
            if (!isSameDate(flights[fidx].date, currentSearchDate)) continue;
        }
        if (visited[nxt]) continue;
        if (flightsLen > 0) {
            long prevArr = flightArrivalMinutes(flights[pathFlights[flightsLen - 1]]);
            long thisDep = flightDepartureMinutes(flights[fidx]);
            if (prevArr < 0 || thisDep < 0) continue;
            if (thisDep < prevArr) continue;
            long transitMin = thisDep - prevArr;
            int transitHours = (int)((transitMin + 59) / 60);
            if (minTransit != -1 && transitHours < minTransit) continue;
            if (maxTransit != -1 && transitHours > maxTransit) continue;
        }
        visited[nxt] = 1;
        pathCities[pathLen] = nxt;
        pathFlights[flightsLen] = fidx;
        dfsSearch(graph, count, nxt, destination, maxStops, depth + 1, visited, pathCities, pathLen + 1, pathFlights, flightsLen + 1, requiredAirline, transitCity, minTransit, maxTransit);
        visited[nxt] = 0;
    }
}
