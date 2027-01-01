#ifndef GAME_TYPES_STR_FNS_H
#define GAME_TYPES_STR_FNS_H

/* MSL string and printf functions for units that build without the MSL C
 * headers (see mem_fns.h). */

#include "game/types/size_t.h"

extern "C" {

int sprintf(char *buffer, const char *format, ...);
size_t strlen(const char *str);

}

#endif /* GAME_TYPES_STR_FNS_H */
