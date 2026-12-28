#ifndef _WCHAR_H_
#define _WCHAR_H_

#include "libc/stddef.h"
#include "libc/stdio.h"

#ifndef __cplusplus /* a keyword in C++ */
typedef unsigned short wchar_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

int fwide(FILE *stream, int mode);

/* C++ units of the game keep 16 bit characters as unsigned short, which C++
 * does not take for wchar_t. */
#ifdef __cplusplus
size_t wcslen(const unsigned short *s);
unsigned short *wcscpy(unsigned short *dest, const unsigned short *src);
unsigned short *wcsncpy(unsigned short *dest, const unsigned short *src, size_t n);
int wcscmp(const unsigned short *s1, const unsigned short *s2);
}
#else
size_t wcslen(const wchar_t *s);
wchar_t *wcscpy(wchar_t *dest, const wchar_t *src);
wchar_t *wcsncpy(wchar_t *dest, const wchar_t *src, size_t n);
int wcscmp(const wchar_t *s1, const wchar_t *s2);
#endif

#endif
