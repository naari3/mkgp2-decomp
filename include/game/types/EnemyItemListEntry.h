#ifndef GAME_TYPES_ENEMYITEMLISTENTRY_H
#define GAME_TYPES_ENEMYITEMLISTENTRY_H

#include "game/types/KartCond.h"

typedef struct EnemyItemListEntry {
    KartCond cond;
    int listIds[8];  /* indices into g_aiItemLists, -1 unused; one is picked at random */
} EnemyItemListEntry;

#endif /* GAME_TYPES_ENEMYITEMLISTENTRY_H */
