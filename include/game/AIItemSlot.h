#ifndef GAME_AIITEMSLOT_H
#define GAME_AIITEMSLOT_H

struct AIItemSlot;
struct AIItemSlot *AIItemSlot_GetEntry(int idx);
void AIItemSlot_SetPosition(int idx, const void *src);
int AIItemSlot_GetGrantedItem(int idx);
int AIItemSlot_GetItemTarget(int idx);
int AIItemSlot_GetItemUse(int idx);
void AIItemSlot_SetGrantedItem(int idx, int item);
void AIItemSlot_SetItemTarget(int idx, int target);
void AIItemSlot_SetItemUse(int idx, int use);
void AIItemSlot_ResetAll(void);
void AIItemSlot_UpdateAll(void);

int AI_GetLapBonusSet(void);
void AI_SetLapBonusSet(int variant);

/* One CPU kart's shared state (g_aiItemSlots[8]): where the AI put it, and
 * the item it was handed / uses on whom. The VS host copies it into the
 * ring buffer (CommCpuSlot) and the clients copy it back. */
typedef struct AIItemSlot AIItemSlot;
struct AIItemSlot {
    /* 0x000 */ float pos[3];
    /* 0x00C */ float yaw;        /* clEnemyRunInterface's yaw and matrixYaw */
    /* 0x010 */ float matrixYaw;
    /* 0x014 */ int grantedItem;
    /* 0x018 */ int itemTarget;
    /* 0x01C */ int itemUse;
};

#endif /* GAME_AIITEMSLOT_H */
