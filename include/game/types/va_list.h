#ifndef GAME_TYPES_VA_LIST_H
#define GAME_TYPES_VA_LIST_H

/* va_list for the variadic printf-style helpers: the MWCC PowerPC layout
 * under CodeWarrior (no MSL headers in the build), the host's <stdarg.h>
 * elsewhere. */
#if defined(__MWERKS__) && !defined(_MSL_VA_LIST_TYPE)
typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];
typedef __va_list va_list;

#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_end(ap)        ((void)0)
#else
#include <stdarg.h>
#endif

#endif /* GAME_TYPES_VA_LIST_H */
