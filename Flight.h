#ifndef EDGE_H
#define EDGE_H

// Edge represents the connection between two cities (nodes).
// It stores all required flight details according to the rubrics

struct Edge

{
    int destinationIndex; // Index of the destination city node
    int flightIndex; // Reference to the original flight in the global array

    // Copying details directly on the edge for easy logical traversal.

    char airline[50];
    char date[15];
    int price;
    char departureTime[15];
    char arrivalTime[15];

};

#endif
