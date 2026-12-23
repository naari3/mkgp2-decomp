#ifndef GAME_FN_801D5F74_PRIVATE_H
#define GAME_FN_801D5F74_PRIVATE_H

#include "game/PlayerDataProgressPrivate.h"

/* The unlock table records; PlayerData_GrantItem_rodata_8039C718 is not declared here because this
 * TU owns the actual constant pool. */
#include "game/types/UnlockRemap.h"
#include "game/types/UnlockGrant.h"
typedef struct UnlockCategory { const int *ids; int count; } UnlockCategory;
typedef struct UnlockCategories {
    int gold[3]; /* the three gold item ids */
    UnlockCategory categories[7];
} UnlockCategories;

#endif
