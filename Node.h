#ifndef FLIGHT_H
#define FLIGHT_H

// Struct to store raw flight details from the text file.


struct Flight 
{

    char origin[50];
    char destination[50];
    char date[15];
    char departureTime[15];
    char arrivalTime[15];
    int price;
    char airline[50];

};

#endif