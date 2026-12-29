#ifndef GAME_CLROMTABLE_PURGEALL_H
#define GAME_CLROMTABLE_PURGEALL_H

#include "game/types/ClRomEntry.h"

int ClRomTable_PurgeAll(void);
#ifdef __cplusplus
extern "C" {
#endif

extern struct ClRomEntry g_clRomTable[40]; /* the loaded file table (.bss) */

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLROMTABLE_PURGEALL_H */
