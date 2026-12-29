#ifndef DATETIMEUTILS_H
#define DATETIMEUTILS_H


// --- Date and time helpers ---

bool isLeapYear(int y);

int daysInMonth(int y, int m);

bool parseDate(const char* s, int& y, int& m, int& d);

long dateToDays(int y, int m, int d);

bool isSameDate(const char* d1, const char* d2);

void nextDay(const char* dateStr, char* outDate);

void prevDay(const char* dateStr, char* outDate);

int timeToMinutes(const char* t);

long dateTimeToMinutes(const char* dateStr, const char* timeStr);

#endif
