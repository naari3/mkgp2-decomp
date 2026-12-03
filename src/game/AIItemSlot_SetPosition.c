#include "game/types/AIItemSlot.h"

extern AIItemSlot g_aiItemSlots[];
extern void *memcpy(void *dst, const void *src, unsigned long n);

void AIItemSlot_SetPosition(int idx, const void *src) {
    memcpy(&g_aiItemSlots[idx], src, 0xC);
}
