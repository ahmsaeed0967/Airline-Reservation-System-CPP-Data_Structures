#include "GlobalData.h"
#include "../models/Result.h"


// --- Thees are the  Global storage definitions ---


Flight flights[MAX_FLIGHTS];
int flightCount = 0;

Node mainGraph[MAX_CITIES];
int mainGraphCityCount = 0;

Node subGraph[MAX_CITIES];
int subGraphCityCount = 0;

char rawHotelCity[MAX_CITIES][50];
int rawHotelCost[MAX_CITIES];
int rawHotelCount = 0;

int allowedFlightGlobal[MAX_FLIGHTS];
char currentSearchDate[15];

Result results[MAX_RESULTS];
int resultCount = 0;
