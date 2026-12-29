#include "ResultManager.h"
#include "GlobalData.h"
#include "../models/Result.h"
#include <iostream>

using namespace std;

void sortResults(int byChoice) {
    for (int i = 0; i < resultCount; ++i) {
        int sel = i;
        for (int j = i + 1; j < resultCount; ++j) {
            bool take = false;
            if (byChoice == 1) {
                if (results[j].totalCost < results[sel].totalCost) take = true;
            } else {
                if (results[j].totalTravelTimeHours < results[sel].totalTravelTimeHours) take = true;
            }
            if (take) sel = j;
        }
        if (sel != i) {
            Result tmp = results[i];
            results[i] = results[sel];
            results[sel] = tmp;
        }
    }
}

void printResults(const Node graph[], int choice) {
    if (resultCount == 0) return;
    if (choice == 1) cout << "\nResults sorted by: Minimum Cost\n\n";
    else cout << "\nResults sorted by: Minimum Travel Time\n\n";
    cout << "========== AVAILABLE FLIGHTS ==========\n\n";
    for (int r = 0; r < resultCount; ++r) {
        Result& res = results[r];
        cout << "Option " << (r + 1) << ":" << endl;
        cout << "Route: ";
        for (int i = 0; i < res.legCount + 1; ++i) {
            cout << graph[res.pathCities[i]].city;
            if (i < res.legCount) cout << " -> ";
        }
        cout << endl;
        cout << "Airlines: ";
        for (int i = 0; i < res.legCount; ++i) {
            cout << flights[res.flightIndices[i]].airline;
            if (i < res.legCount - 1) cout << ", ";
        }
        cout << "\nDate: " << flights[res.flightIndices[0]].date << "\n\n";
        cout << "Departure: " << flights[res.flightIndices[0]].departureTime << endl;
        cout << "Arrival: " << flights[res.flightIndices[res.legCount - 1]].arrivalTime << "\n\n";
        for (int i = 0; i < res.transitCount; ++i) {
            cout << "Transit at " << graph[res.pathCities[i + 1]].city << ": " << res.transitTimes[i] << " hours" << endl;
        }
        if (res.transitCount > 0) cout << endl;
        cout << "Total Travel Time: " << res.totalTravelTimeHours << " hours" << endl;
        cout << "Total Cost: PKR " << res.totalCost << endl;
        cout << "\n--------------------------------------\n\n";
    }
}
