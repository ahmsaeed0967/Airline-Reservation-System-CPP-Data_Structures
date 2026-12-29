#include "DataLoader.h"

#include "GlobalData.h"

#include "../utils/StringUtils.h"


#include <fstream>
using namespace std;


bool isDuplicateFlight(const char* origin, const char* dest, const char* date, const char* dep, const char* arr, const char* airline)
{
	for (int i = 0; i < flightCount; ++i) 
	{
		if (myStrCmp(flights[i].origin, origin) == 0 &&
			myStrCmp(flights[i].destination, dest) == 0 &&
			myStrCmp(flights[i].date, date) == 0 &&
			myStrCmp(flights[i].departureTime, dep) == 0 &&
			myStrCmp(flights[i].arrivalTime, arr) == 0 && myStrCmp(flights[i].airline, airline) == 0)
		{
			return true;
		}

	}
	return false;

}

void loadFlights() 
{
	ifstream fin("../../Flights.txt");

	flightCount = 0;
	if (!fin.is_open()) 
	{
		fin.open("Flights.txt");
		if (!fin.is_open()) return;
	}

	char line[512];

	while (fin.getline(line, 512))
	{
		if (line[0] == '\0')
			continue;

		char tokens[10][60];

		int tcount = tokenize(line, tokens, 10);
		if (tcount < 7) 
			continue;

		if (flightCount >= MAX_FLIGHTS) 
			break;

		if (!isDuplicateFlight(tokens[0], tokens[1], tokens[2], tokens[3], tokens[4], tokens[6]))
		{
			myStrCpy(flights[flightCount].origin, tokens[0]);
			myStrCpy(flights[flightCount].destination, tokens[1]);
			myStrCpy(flights[flightCount].date, tokens[2]);
			myStrCpy(flights[flightCount].departureTime, tokens[3]);
			myStrCpy(flights[flightCount].arrivalTime, tokens[4]);

			flights[flightCount].price = myAtoi(tokens[5]);
			myStrCpy(flights[flightCount].airline, tokens[6]);

			flightCount++;

		}
	}

	fin.close();

}


void loadHotels() 
{
	ifstream fin("../../HotelCharges_perday.txt");

	rawHotelCount = 0;
	if (!fin.is_open()) 
	{
		fin.open("HotelCharges_perday.txt");
		if (!fin.is_open()) 
			return;
	}

	char line[256];
	while (fin.getline(line, 256)) 
	{
		if (line[0] == '\0') 
			continue;

		char tokens[4][60];

		int tcount = tokenize(line, tokens, 4);

		if (tcount < 2) 
			continue;

		if (rawHotelCount >= MAX_CITIES) 
			break;

		myStrCpy(rawHotelCity[rawHotelCount], tokens[0]);

		rawHotelCost[rawHotelCount] = myAtoi(tokens[1]);
		rawHotelCount++;

	}
	fin.close();
}

int findRawHotelCost(const char* city) 
{
	for (int i = 0; i < rawHotelCount; ++i) 
	{
		if (myStrCmp(rawHotelCity[i], city) == 0) return rawHotelCost[i];
	}

	return 0;
}
