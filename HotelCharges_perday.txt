#ifndef STRINGUTILS_H
#define STRINGUTILS_H

// --- Helper string functions (manual) ---

int myStrLen(const char* s);

void myStrCpy(char* dest, const char* src);

int myStrCmp(const char* a, const char* b);

int myAtoi(const char* s);

void substr(const char* s, int l, int r, char* dest);

int tokenize(char* line, char tokens[][60], int maxTokens);

#endif
