#include "DateTimeUtils.h"

#include "StringUtils.h"

bool isLeapYear(int y) 
{
    if (y % 400 == 0) 
        return true;

    if (y % 100 == 0) 
        return false;

    if (y % 4 == 0) 
        return true;

    return false;
}

int daysInMonth(int y, int m) 
{
    int mdays[13] = {
            0,
            31,
            28,
            31,
            30,
            31,
            30,
            31,
            31,
            30,
            31,
            30,
            31
    };

    if (m == 2 && isLeapYear(y)) 
        return 29;

    return mdays[m];
}

bool parseDate(const char* s, int& y, int& m, int& d) 
{
    int nums[3] = {
            0,
            0,
            0
    };

    int numCount = 0;

    int i = 0;
    while (s[i] != '\0' && numCount < 3) 
    {
        while (s[i] != '\0' && (s[i] < '0' || s[i] > '9')) i++;

        if (s[i] == '\0') 
            break;

        int val = 0;

        while (s[i] >= '0' && s[i] <= '9') 
        {
            val = val * 10 + (s[i] - '0');
            i++;
        }

        nums[numCount++] = val;
    }

    if (numCount < 3) 
        return false;

    int n1 = nums[0];
    int n2 = nums[1];
    int n3 = nums[2];


    if (n1 > 31) 
    {
        y = n1;
        m = n2;
        d = n3;
    }

    else if (n3 > 31) 
    {
        if (n2 > 12) 
        {
            m = n1;
            d = n2;
            y = n3;
        }
        else if (n1 > 12) 
        {
            d = n1;
            m = n2;
            y = n3;
        }
        else 
        {
            d = n1;
            m = n2;
            y = n3;
        }
    }
    else 
    {
        d = n1;
        m = n2;
        y = n3;
    }

    if (y < 100) 
        y += 2000;

    if (m < 1 || m > 12) 
        return false;

    if (d < 1 || d > daysInMonth(y, m))
        return false;

    return true;
}

long dateToDays(int y, int m, int d) 
{
    long days = 0;
    for (int year = 2000; year < y; ++year) 
        days += 365 + (isLeapYear(year) ? 1 : 0);

    for (int month = 1; month < m; ++month) 
        days += daysInMonth(y, month);

    days += (d - 1);

    return days;
}

bool isSameDate(const char* d1,const char* d2) 
{
    int y1, m1, day1, y2, m2, day2;

    if (parseDate(d1, y1, m1, day1) && parseDate(d2, y2, m2, day2)) 
    {
        return (y1 == y2 && m1 == m2 && day1 == day2);
    }

    return (myStrCmp(d1, d2) == 0);
}

void nextDay(const char* dateStr, char* outDate) 
{
    int y, m, d;
    if (!parseDate(dateStr, y, m, d)) 
    {
        outDate[0] = '\0';
        return;
    }

    d++;
    if (d > daysInMonth(y, m)) 
    {
        d = 1;
        m++;
        if (m > 12) 
        {
            m = 1;
            y++;
        }

    }

    char buf[15];
    int pos = 0;
    int ytmp = y;
    char tmp[10];
    int tp = 0;

    if (ytmp == 0) 
    {
        tmp[tp++] = '0';
    }

    while (ytmp > 0) 
    {
        tmp[tp++] = (char)('0' + (ytmp % 10));
        ytmp /= 10;
    }

    for (int i = tp - 1; i >= 0; i--) 
        buf[pos++] = tmp[i];

    buf[pos++] = '-';

    if (m < 10) 
        buf[pos++] = '0', buf[pos++] = '0' + m;

    else 
    {
        buf[pos++] = '0' + (m / 10);
        buf[pos++] = '0' + (m % 10);
    }

    buf[pos++] = '-';

    if (d < 10) 
        buf[pos++] = '0', buf[pos++] = '0' + d;

    else 
    {
        buf[pos++] = '0' + (d / 10);
        buf[pos++] = '0' + (d % 10);
    }

    buf[pos] = '\0';
    myStrCpy(outDate, buf);

}

void prevDay(const char* dateStr, char* outDate)
{
    int y, m, d;

    if (!parseDate(dateStr, y, m, d)) 
    {
        outDate[0] = '\0';
        return;
    }

    d--;
    if (d < 1) 
    {
        m--;
        if (m < 1) 
        {
            m = 12;
            y--;
        }
        d = daysInMonth(y, m);

    }

    char buf[15];
    int pos = 0;
    int ytmp = y;
    char tmp[10];
    int tp = 0;

    if (ytmp == 0) 
    {
        tmp[tp++] = '0';
    }

    while (ytmp > 0) 
    {
        tmp[tp++] = (char)('0' + (ytmp % 10));
        ytmp /= 10;
    }

    for (int i = tp - 1; i >= 0; i--) 
        buf[pos++] = tmp[i];

    buf[pos++] = '-';

    if (m < 10) 
        buf[pos++] = '0', buf[pos++] = '0' + m;

    else 
    {
        buf[pos++] = '0' + (m / 10);
        buf[pos++] = '0' + (m % 10);
    }

    buf[pos++] = '-';

    if (d < 10) 
        buf[pos++] = '0', buf[pos++] = '0' + d;

    else 
    {
        buf[pos++] = '0' + (d / 10);
        buf[pos++] = '0' + (d % 10);
    }

    buf[pos] = '\0';
    myStrCpy(outDate, buf);
}

int timeToMinutes(const char* t) 
{
    int i = 0;
    char buf[4];
    int j = 0;
    while (t[i] != ':' && t[i] != '\0') 
    {
        buf[j++] = t[i++];
    }

    buf[j] = '\0';
    int hh = myAtoi(buf);

    if (t[i] != ':') 
        return -1;
    i++;
    j = 0;

    while (t[i] != '\0') 
    {
        buf[j++] = t[i++];
    }

    buf[j] = '\0';
    int mm = myAtoi(buf);
    return hh * 60 + mm;
}

long dateTimeToMinutes(const char* dateStr,const char* timeStr) 
{
    int y, m, d;
    if (!parseDate(dateStr, y, m, d)) 
        return -1;

    long days = dateToDays(y, m, d);

    int minutes = timeToMinutes(timeStr);

    if (minutes < 0) 
        return -1;

    return days * 24L * 60L + minutes;
}