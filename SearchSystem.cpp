#include "GraphManager.h"

#include "GlobalData.h"

#include "DataLoader.h"

#include "../utils/StringUtils.h"


#include <iostream>

int findCityIndex(Node graph[], int count,const char* city) 
{
    for (int i = 0; i < count; ++i) 
    {
        if (myStrCmp(graph[i].city, city) == 0) 
            return i;

    }

    return -1;

}

void addCityIfNew(Node graph[], int& count,

    const char* city) 
{
    if (findCityIndex(graph, count, city) != -1) 
        return;

    if (count >= MAX_CITIES) 
        return;

    myStrCpy(graph[count].city, city);

    graph[count].edgeCount = 0;

    graph[count].hotelCost = findRawHotelCost(city);
    count++;
}

void buildMainGraph() 
{
    mainGraphCityCount = 0;
    for (int i = 0; i < flightCount; ++i) 
    {
        addCityIfNew(mainGraph, mainGraphCityCount, flights[i].origin);
        addCityIfNew(mainGraph, mainGraphCityCount, flights[i].destination);

    }

    for (int i = 0; i < mainGraphCityCount; ++i) 
        mainGraph[i].edgeCount = 0;

    for (int i = 0; i < flightCount; ++i) 
    {
        int o = findCityIndex(mainGraph, mainGraphCityCount, flights[i].origin);

        int d = findCityIndex(mainGraph, mainGraphCityCount, flights[i].destination);

        if (o == -1 || d == -1) 
            continue;

        if (mainGraph[o].edgeCount >= 100) 
            continue;

        mainGraph[o].edges[mainGraph[o].edgeCount].destinationIndex = d;
        mainGraph[o].edges[mainGraph[o].edgeCount].flightIndex = i;

        myStrCpy(mainGraph[o].edges[mainGraph[o].edgeCount].airline, flights[i].airline);
        myStrCpy(mainGraph[o].edges[mainGraph[o].edgeCount].date, flights[i].date);

        mainGraph[o].edges[mainGraph[o].edgeCount].price = flights[i].price;

        myStrCpy(mainGraph[o].edges[mainGraph[o].edgeCount].departureTime, flights[i].departureTime);
        myStrCpy(mainGraph[o].edges[mainGraph[o].edgeCount].arrivalTime, flights[i].arrivalTime);

        mainGraph[o].edgeCount++;
    }

}

void generateSubGraph(const char* airlineFilter) 
{
    subGraphCityCount = 0;
    for (int i = 0; i < mainGraphCityCount; ++i) 
    {
        addCityIfNew(subGraph, subGraphCityCount, mainGraph[i].city);

    }

    for (int i = 0; i < subGraphCityCount; ++i)
        subGraph[i].edgeCount = 0;

    for (int i = 0; i < flightCount; ++i) 
    {
        if (airlineFilter != NULL && myStrCmp(airlineFilter, "NONE") != 0 && myStrCmp(airlineFilter, "") != 0) 
        {
            if (myStrCmp(flights[i].airline, airlineFilter) != 0)
                continue;
        }

        int o = findCityIndex(subGraph, subGraphCityCount, flights[i].origin);
        int d = findCityIndex(subGraph, subGraphCityCount, flights[i].destination);

        if (o != -1 && d != -1 && subGraph[o].edgeCount < 100)
        {
            subGraph[o].edges[subGraph[o].edgeCount].destinationIndex = d;
            subGraph[o].edges[subGraph[o].edgeCount].flightIndex = i;

            myStrCpy(subGraph[o].edges[subGraph[o].edgeCount].airline, flights[i].airline);
            myStrCpy(subGraph[o].edges[subGraph[o].edgeCount].date, flights[i].date);

            subGraph[o].edges[subGraph[o].edgeCount].price = flights[i].price;

            myStrCpy(subGraph[o].edges[subGraph[o].edgeCount].departureTime, flights[i].departureTime);
            myStrCpy(subGraph[o].edges[subGraph[o].edgeCount].arrivalTime, flights[i].arrivalTime);

            subGraph[o].edgeCount++;

        }
    }
}