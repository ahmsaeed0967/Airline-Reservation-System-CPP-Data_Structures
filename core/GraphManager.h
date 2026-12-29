#ifndef GRAPHMANAGER_H
#define GRAPHMANAGER_H

#include "../models/Node.h"

// --- Graph management functions ---

int findCityIndex(Node graph[], int count, const char* city);

void addCityIfNew(Node graph[], int& count, const char* city);

void buildMainGraph();

void generateSubGraph(const char* airlineFilter);

#endif
