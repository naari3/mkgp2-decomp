#ifndef MSL_WSTRING_H
#define MSL_WSTRING_H

#include <cstddef>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct wString {
    wchar_t* buffer;
    size_t capacity; /* characters the buffer holds */
    size_t length;   /* characters written so far */
} wString;

size_t wcslen(const wchar_t*);
wchar_t* wcscpy(wchar_t*, const wchar_t*);
wchar_t* wcsncpy(wchar_t*, const wchar_t*, size_t);
wchar_t* wcscat(wchar_t*, const wchar_t*);
int wcscmp(const wchar_t*, const wchar_t*);
wchar_t* wcschr(const wchar_t*, wchar_t);

#ifdef __cplusplus
}
#endif

#endif
