#ifndef _DOLPHIN_TYPES_H_
#define _DOLPHIN_TYPES_H_

#include "dolphin/types_base.h"

#ifndef INT_MAX /* <climits> of the MSL headers may come first */
#define INT_MAX 2147483647
#endif

#ifndef NULL
#define NULL ((void*)0)
#endif

#include "libc/stdio.h"
#include "libc/stdarg.h"
#include "libc/string.h"
#include "libc/ctype.h"

#include "cmath.h"

#endif
