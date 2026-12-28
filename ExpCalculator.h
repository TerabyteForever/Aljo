/*
	Calculate the expiration date for the VADE() function.

	Copyright (c) 2026 - Terabyte Forever
*/
#include <windows.h>
#include <cstdio>

// Shift a date by N days in order to calculate the 
// upcoming dates. This is handy, in order to calculate
// the expiration dates.
inline SYSTEMTIME AddDays(const SYSTEMTIME& st, int days)
{
    FILETIME ft;
    SystemTimeToFileTime(&st, &ft);

    ULARGE_INTEGER t;
    t.LowPart  = ft.dwLowDateTime;
    t.HighPart = ft.dwHighDateTime;
    t.QuadPart += days * 864000000000LL;

    ft.dwLowDateTime  = t.LowPart;
    ft.dwHighDateTime = t.HighPart;

    SYSTEMTIME out;
    FileTimeToSystemTime(&ft, &out);
    return out;
}

// Calculate the end of the month in SYSTEMTIME.
inline SYSTEMTIME EndOfMonth(WORD year, WORD month)
{
    SYSTEMTIME first = {};
    first.wYear  = (month == 12) ? year + 1 : year;
    first.wMonth = (month == 12) ? 1 : month + 1;
    first.wDay   = 1;
    return AddDays(first, -1);
}

// Calculate the month end, roll forward to Monday if it falls on a weekend.
inline SYSTEMTIME ExpirationDate(WORD year, WORD month)
{
    SYSTEMTIME d = EndOfMonth(year, month);
    if (d.wDayOfWeek == 6) return AddDays(d, 2);
    if (d.wDayOfWeek == 0) return AddDays(d, 1); 
    return d;
}

inline bool SameDate(const SYSTEMTIME& a, const SYSTEMTIME& b)
{
    return a.wYear == b.wYear && a.wMonth == b.wMonth && a.wDay == b.wDay;
}

inline bool IsExpirationDate(const SYSTEMTIME& day)
{
    WORD prevYear  = (day.wMonth == 1) ? day.wYear - 1 : day.wYear;
    WORD prevMonth = (day.wMonth == 1) ? 12 : day.wMonth - 1;

    return SameDate(day, ExpirationDate(day.wYear, day.wMonth))
        || SameDate(day, ExpirationDate(prevYear, prevMonth));
}