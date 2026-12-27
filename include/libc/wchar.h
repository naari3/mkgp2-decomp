#ifndef _WCHAR_H_
#define _WCHAR_H_

#include "libc/stdio.h"

#ifndef __cplusplus /* a keyword in C++ */
typedef unsigned short wchar_t;
#endif

int fwide(FILE *stream, int mode);

#endif
