#include <iostream>

#include "core/GlobalData.h"
#include "core/DataLoader.h"
#include "core/GraphManager.h"
#include "core/SearchSystem.h"
#include "core/ResultManager.h"

#include "utils/StringUtils.h"
#include "utils/DateTimeUtils.h"

#include "auth/AuthenticateSystem.h"


using namespace std;

int main() 
{
	loadFlights();
	loadHotels();

	buildMainGraph();

	if (!authenticate()) 
	{
		return 0;
	}

	while (true)
	{
		cout << "\n===== AIRLINE RESERVATION SYSTEM =====\n\n";
		cout << "1. Search Flights\n";
		cout << "2. Exit\n\n";
		cout << "Enter choice: ";

		char choiceBuf[10];
		cin.getline(choiceBuf, 10);

		if (choiceBuf[0] == '2')
			break;

		if (choiceBuf[0] != '1') 
		{
			cout << "Invalid choice. Please explicitly enter 1 or 2.\n";
			continue;

		}

		if (flightCount == 0) 
		{
			cout << "No routes found (no flights loaded)" << endl;
			return 0;
		}

		char origin[50], destination[50], date[15];
		char airline[50] = "NONE", transitCity[50] = "NONE", buffer[100];

		int choice, minTransit = -1, maxTransit = -1, directOnly = 0;

		cout << "\nEnter Origin City: ";
		cin.getline(origin, 50);

		cout << "Enter Destination City: ";
		cin.getline(destination, 50);

		cout << "Enter Travel Date (Any Format: 09/06/2026, 2026-06-09): ";
		cin.getline(date, 15);

		int testY, testM, testD;
		if (!parseDate(date, testY, testM, testD)) 
		{
			cout << "\n[!] Error: Invalid Date format entered. Please try again!\n";
			continue;
		}

		cout << "\nDo you want to filter by Airline? (y/n): ";

		cin.getline(buffer, 100);

		if (buffer[0] == 'y' || buffer[0] == 'Y')
		{
			cout << "Enter Airline Name: ";
			cin.getline(airline, 50);
		}

		cout << "Do you want to specify Transit Location? (y/n): ";
		cin.getline(buffer, 100);

		if (buffer[0] == 'y' || buffer[0] == 'Y')
		{
			cout << "Enter Transit City: ";
			cin.getline(transitCity, 50);
		}

		cout << "Do you want to specify Transit Duration? (y/n): ";

		cin.getline(buffer, 100);

		if (buffer[0] == 'y' || buffer[0] == 'Y') 
		{
			cout << "Enter Min Transit Hours: ";
			cin.getline(buffer, 100);
			minTransit = myAtoi(buffer);
			cout << "Enter Max Transit Hours: ";
			cin.getline(buffer, 100);
			maxTransit = myAtoi(buffer);
		}

		cout << "\nSelect Optimization Criteria:\n";

		cout << "1. Minimum Cost\n";
		cout << "2. Minimum Time\n";
		cout << "\nEnter choice: ";
		cin.getline(buffer, 100);

		choice = (buffer[0] == '2') ? 2 : 1;
		cout << "\nDo you want ONLY direct flights? (y/n): ";
		cin.getline(buffer, 100);

		directOnly = (buffer[0] == 'y' || buffer[0] == 'Y') ? 1 : 0;

		cout << "\n\n 3. PROCESSING MESSAGE \n";

		cout << "Searching best flight options...\n";
		cout << "Please wait...\n\n";

		generateSubGraph(airline);

		int originIdx = findCityIndex(subGraph, subGraphCityCount, origin);
		int destIdx = findCityIndex(subGraph, subGraphCityCount, destination);

		if (originIdx == -1 || destIdx == -1) 
		{
			cout << "\n[!] Error: Invalid Origin or Destination city entered.\n";
			cout << "Please ensure correct spelling and valid cities!\n";
			continue;
		}

		resultCount = 0;

		int visited[MAX_CITIES];
		int pathCities[MAX_LEGS + 1];
		int pathFlights[MAX_LEGS];
		int maxStops = (directOnly == 1) ? 0 : 3;

		myStrCpy(currentSearchDate, date);

		for (int i = 0; i < subGraphCityCount; ++i) visited[i] = 0;
		visited[originIdx] = 1;
		pathCities[0] = originIdx;
		dfsSearch(subGraph, subGraphCityCount, originIdx, destIdx, maxStops, 0, visited, pathCities, 1, pathFlights, 0, airline, transitCity, minTransit, maxTransit);
		if (resultCount == 0) 
		{

			cout << "No flights found on selected date.\n\n";
			cout << "Checking nearby dates...\n\n";
			char prevD[15], nextD[15];
			prevDay(date, prevD);
			nextDay(date, nextD);
			char altDates[2][15];
			myStrCpy(altDates[0], prevD);
			myStrCpy(altDates[1], nextD);
			for (int dtry = 0; dtry < 2; ++dtry) 
			{
				myStrCpy(currentSearchDate, altDates[dtry]);

				for (int i = 0; i < subGraphCityCount; ++i) visited[i] = 0;
				visited[originIdx] = 1;
				pathCities[0] = originIdx;
				dfsSearch(subGraph, subGraphCityCount, originIdx, destIdx, maxStops, 0, visited, pathCities, 1, pathFlights, 0, airline, transitCity, minTransit, maxTransit);
			}

			if (resultCount > 0) 
			{
				cout << "Flights found on:\n";
				cout << prevD << " and " << nextD << "\n";
			}

		}

		if (resultCount == 0) 
		{
			cout << "No flights available for given constraints.\n";
		}

		else 
		{
			sortResults(choice);
			printResults(subGraph, choice);
		}

	}

	return 0;
}