#include "game/types/PlayerData.h"
extern int isJapanese(void);
extern void *memset(void *, int, unsigned long);
extern void SetCardVolumeFlagByte(unsigned char);
extern unsigned char g_allCupsComplete[3];

/* fakematch (trace, post-RA scheduler): natural code is a void function with three
 * direct g_allCupsComplete[n] = 0 stores. Returning the loop's base pointer adds a
 * `mr r3, base` to the last block; register allocation coalesces and deletes it,
 * which makes MWCC schedule that block again after allocation and gives the
 * target's epilogue order (lwz r31 / lwz r0 / lwz r30). regalloc_patterns 96. */
unsigned char *PlayerData_Reset(PlayerData *self, unsigned char updateVolume) {
    int i;
    unsigned char *p;
    int j;
    for (i = 0; i < 6; i++) self->name[i] = 0;
    for (i = 0; i < 0x79; i++) self->unlockFlags[i] = 0;
    for (j = 0; j < 0x69; j++) self->extraFlags[j] = 0;
    self->selected[0] = -1;
    self->selected[1] = -1;
    self->selected[2] = -1;
    self->country = isJapanese();
    self->playsLeft = 50;
    self->update = 0;
    self->volume = 2;
    memset(self, 0, 12);
    self->camera = 1;
    self->live = 1;
    self->variant = 0;
    self->kartVariant = 0;
    self->coinMilage = 0;
    self->lastClearCupClass = 0;
    self->lastClearCupUra = 0;
    self->cardState = 2;
    self->streak = 0;
    self->unlockFlags[0] = 1;
    self->unlockFlags[1] = 1;
    self->unlockFlags[2] = 1;
    self->unlockFlags[3] = 1;
    self->unlockFlags[4] = 1;
    self->unlockFlags[5] = 1;
    self->unlockFlags[6] = 1;
    self->unlockFlags[7] = 1;
    self->unlockFlags[8] = 1;
    self->unlockFlags[9] = 1;
    self->unlockFlags[10] = 1;
    self->unlockFlags[11] = 1;
    self->unlockFlags[12] = 1;
    self->unlockFlags[13] = 1;
    self->lastGetItem = 127;
    self->title = 0;
    self->titleParam = 255;
    self->titleName = 0;
    self->volumeFlag = 0;
    if (updateVolume == 1) SetCardVolumeFlagByte(self->volumeFlag);
    self->cupRank[0][0] = 0;
    self->cupRank[0][1] = 0;
    self->cupRank[0][2] = 0;
    self->cupRank[0][3] = 0;
    self->cupRank[0][4] = 0;
    self->cupRank[0][5] = 0;
    self->cupRank[0][6] = 0;
    self->cupRank[0][7] = 0;
    self->cupRank[1][0] = 0;
    self->cupRank[1][1] = 0;
    self->cupRank[1][2] = 0;
    self->cupRank[1][3] = 0;
    self->cupRank[1][4] = 0;
    self->cupRank[1][5] = 0;
    self->cupRank[1][6] = 0;
    self->cupRank[1][7] = 0;
    self->cupRank[2][0] = 0;
    self->cupRank[2][1] = 0;
    self->cupRank[2][2] = 0;
    self->cupRank[2][3] = 0;
    self->cupRank[2][4] = 0;
    self->cupRank[2][5] = 0;
    self->cupRank[2][6] = 0;
    self->cupRank[2][7] = 0;
    for (p = g_allCupsComplete, i = 0; i < 3; i++) p[i] = 0;
    self->playCount = 0;
    self->allItems = 0;
    self->special = 0;
    self->legacyCard = 0;
    return p;
}
