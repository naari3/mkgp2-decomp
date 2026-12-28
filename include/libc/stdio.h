#ifndef _STDIO_H_
#define _STDIO_H_

#include "libc/stdarg.h"

/* MSL's FILE, kept at its size and alignment (0x48 bytes, word aligned):
 * no unit in this tree reads its fields, but making the type incomplete
 * changes the image (checked 12-25). The SDK headers' copy of the field
 * layout does not agree with MSL's file_struc.h, so neither is written out. */
typedef struct
{
    int words[0x48 / 4];
} FILE;

#ifdef __cplusplus
extern "C" {
#endif
int puts(const char *s);
int printf(const char *, ...);
int sprintf(char *s, const char *format, ...);
int snprintf(char *s, unsigned long n, const char *format, ...);
int vprintf(const char *format, va_list arg);
int vsprintf(char *s, const char *format, va_list arg);
#ifdef __cplusplus
}
#endif

#endif
