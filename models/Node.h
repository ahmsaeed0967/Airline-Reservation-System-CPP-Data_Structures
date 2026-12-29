#ifndef NODE_H
#define NODE_H

#include "Edge.h"

// Node represents a city (Vertex). It contains the city name and hotel price.
struct Node
{

    char city[50];
    int hotelCost; // Hotel price information stored in the respective city vertex
    Edge edges[100]; // Array of flights departing from this city
    int edgeCount; // Number of departures

};

#endif
