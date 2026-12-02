/*
 * CardData_InitDefaults, 0x80090C88..0x80090FF0: resets the in-memory
 * card save image to a fresh card.
 *
 * The record type and its field names are in LegacyCardData.h.
 */

#include "game/types/LegacyCardData.h"

extern void *memset(void *dst, int c, unsigned long n);
int isJapanese(void);
void SetCardVolumeFlagByte(unsigned char v);

#pragma exceptions on

void CardData_InitDefaults(LegacyCardData *data, unsigned char applyVolume)
{
    int i;

    for (i = 0; i < 6; i++) {
        data->name[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        data->items[i] = 0;
    }
    {
        int j;
        for (j = 0; j < 0x64; j++) {
            data->getItemList[j] = 0;
        }
    }
    data->language = isJapanese();
    data->chara = -1;
    data->remain = 50;
    data->update = 0;
    data->volume = 2;
    memset(data, 0, 0xC);
    data->ura = 0;
    data->camera = 1;
    data->items[0] = 1;
    data->items[1] = 1;
    data->items[2] = 1;
    data->items[3] = 1;
    data->items[4] = 1;
    data->items[5] = 1;
    data->items[6] = 1;
    data->items[7] = 1;
    data->items[8] = 1;
    data->items[9] = 1;
    data->items[10] = 1;
    data->items[11] = 1;
    data->items[23] = 1;
    data->items[22] = 1;
    data->lastGetItem = 0xFF;
    data->title = 0;
    data->titleParam = 0xFF;
    data->volumeFlag = 0;
    if (applyVolume == 1) {
        SetCardVolumeFlagByte(data->volumeFlag);
    }
    for (i = 0; i < 0x30; i++) {
        data->gpResult[0][i] = 0;
    }
    data->playSundayCount = 0;
    data->playCount = 0;
    data->playTotal = 0;
    data->byte184 = 0;
    data->uraReset = data->ura;
    data->byte198 = 0;
    data->byte17F = 0;
    /* fakematch: testing the unrolled loop's final count makes MWCC
     * reschedule the restores and load LR before r31 and r30.
     * natural: fall through after clearing byte17F. */
    if (i == sizeof(data->gpResult) * 2) {
        return;
    }
}

#pragma exceptions reset
