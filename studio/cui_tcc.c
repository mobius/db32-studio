#include <windows.h>
#include <time.h>
#include <string.h>
BOOL WINAPI SetThreadErrorMode(DWORD,DWORD *);
int gmtime_s(struct tm *,const time_t *);
static size_t bounded_length(const char *s,size_t n){size_t i=0;while(i<n&&s[i])i++;return i;}
#define strnlen bounded_length
#include "vendor/cui.c"
