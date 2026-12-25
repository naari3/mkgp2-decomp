#ifndef _MSL_COMMON_WCSTOUL_H
#define _MSL_COMMON_WCSTOUL_H

#include <wstring.h>

#ifdef __cplusplus
extern "C" {
#endif

size_t wcstoul(wchar_t* str, wchar_t** end, int base);

size_t wcstol(wchar_t* str, wchar_t** end, int base);

#ifdef __cplusplus
}
#endif

#endif /* _MSL_COMMON_WCSTOUL_H */
