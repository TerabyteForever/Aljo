#include "Helpers.h"

template <typename T>
MSDateConverter<T>::MSDateConverter(const long& lDate)
    : m_value(), m_valid(false)
{
    if (lDate < 16010101L || lDate > 99991231L)
        return;

    SYSTEMTIME st = {0};
    st.wYear  = static_cast<WORD>(lDate / 10000);
    st.wMonth = static_cast<WORD>(lDate / 100 % 100);
    st.wDay   = static_cast<WORD>(lDate % 100);

    FILETIME ft;
    if (SystemTimeToFileTime(&st, &ft))
        m_valid = FromFileTime(ft, m_value);
}

template <>
inline bool MSDateConverter<FILETIME>::FromFileTime(const FILETIME& ft, FILETIME& out)
{
    out = ft;
    return true;
}

template <>
inline bool MSDateConverter<SYSTEMTIME>::FromFileTime(const FILETIME& ft, SYSTEMTIME& out)
{
    return FileTimeToSystemTime(&ft, &out) != FALSE;
}

template class MSDateConverter<SYSTEMTIME>;
template class MSDateConverter<FILETIME>;