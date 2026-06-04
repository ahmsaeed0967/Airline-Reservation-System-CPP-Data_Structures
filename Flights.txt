#include "StringUtils.h"

int myStrLen(const char* s)
{
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}


void myStrCpy(char* dest, const char* src) 
{
    int i = 0;
    while (src[i] != '\0') 
    {
        dest[i] = src[i];
        i++;
    }

    dest[i] = '\0';

}

int myStrCmp(const char* a, const char* b) 
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') 
    {
        if (a[i] < b[i]) 
            return -1;

        if (a[i] > b[i])
            return 1;

        i++;
    }

    if (a[i] == '\0' && b[i] == '\0') 
        return 0;

    if (a[i] == '\0') 
        return -1;

    return 1;
}

int myAtoi(const char* s)
{
    int i = 0; int sign = 1; if (s[0] == '-')
    {
        sign = -1; i = 1;
    }

    int val = 0;

    while (s[i] >= '0' && s[i] <= '9') 
    {
        val = val * 10 + (s[i] - '0');
        i++;
    }
    return val * sign;
}

void substr(const char* s, int l, int r, char* dest)
{
    int idx = 0;
    for (int i = l; i < r; ++i) dest[idx++] = s[i];
    dest[idx] = '\0';
}

int tokenize(char* line, char tokens[][60], int maxTokens) 
{
    int n = 0;
    int i = 0;

    int len = myStrLen(line);

    while (i < len && n < maxTokens) 
    {
        while (i < len && (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')) i++;
        if (i >= len) 
            break;

        int start = i;

        while (i < len && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') 
            i++;

        substr(line, start, i, tokens[n]);
        n++;
    }
    return n;
}
