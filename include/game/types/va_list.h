#ifndef GAME_TYPES_VA_LIST_H
#define GAME_TYPES_VA_LIST_H

/* va_list: libc/stdarg.h under CodeWarrior, the host's <stdarg.h> elsewhere. */
#ifdef __MWERKS__
#include "libc/stdarg.h"
#else
#include <stdarg.h>
#endif

#endif /* GAME_TYPES_VA_LIST_H */
