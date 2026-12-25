#ifndef GAME_CLROMTABLE_PURGEALL_H
#define GAME_CLROMTABLE_PURGEALL_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#include "game/types/ClRomEntry.h"

#ifdef __cplusplus
extern "C" {
#endif

int ClRomTable_PurgeAll(void);
extern struct ClRomEntry g_clRomTable[40]; /* the loaded file table (.bss) */

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLROMTABLE_PURGEALL_H */
