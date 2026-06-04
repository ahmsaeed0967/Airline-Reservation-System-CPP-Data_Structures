#ifndef DATALOADER_H
#define DATALOADER_H

// --- Thses are The Core data loading functions ---

void loadFlights();

void loadHotels();

int findRawHotelCost(const char* city);

bool isDuplicateFlight(const char* origin, const char* dest, const char* date, const char* dep, const char* arr, const char* airline);


#endif
