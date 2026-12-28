/*
	Helpers.h

	This file will have additional helpers, which will store the 
	conversion routines and other system dependent stuff.

	Copyright (c) 2026 - Terabyte Forever
*/
#pragma once
#include <Windows.h>
#include <type_traits>

// Converts MetaStock long dates (YYYYMMDD) to SYSTEMTIME or FILETIME.
template <typename T>
class MSDateConverter {
    static_assert(std::is_same<T, SYSTEMTIME>::value || std::is_same<T, FILETIME>::value,
                  "MSDateConverter supports only SYSTEMTIME and FILETIME");
public:
    explicit MSDateConverter(const long& lDate);
    ~MSDateConverter() {}

    bool IsValid() const { return m_valid; }
    const T& Get() const { return m_value; }   // all zeros if invalid

private:
    static bool FromFileTime(const FILETIME& ft, T& out);

    T    m_value;
    bool m_valid;
};