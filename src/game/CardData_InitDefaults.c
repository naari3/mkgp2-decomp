/*
 * CardData_InitDefaults, 0x80090C88..0x80090FF0: resets the in-memory
 * card save image to a fresh card.
 *
 * Member names follow the card fields CardSaveData_Parser reads them from
 * (CHARA, VOLUME, LAST-GET-ITEM, URA, REMAIN, UPDATE, TITLE, TITLE-PARAM,
 * CAMERA-TAG, PLAY-SUNDAYCOUNT-TAG, PLAYCOUNT-TAG; playTotal is their sum).
 */

typedef struct CardData {
    unsigned short header[6]; /* 0x000 */
    signed char chara; /* 0x00C */
    unsigned char volume; /* 0x00D */
    unsigned char lastGetItem; /* 0x00E */
    unsigned char name[0x30]; /* 0x00F */
    unsigned char pad03F;
    int ura; /* 0x040 */
    int field44; /* 0x044 */
    unsigned char pad048[0xB4 - 0x48];
    unsigned char unlocks[0x3C]; /* 0x0B4 */
    unsigned char records[0x64]; /* 0x0F0 */
    unsigned char pad154[0x16C - 0x154];
    unsigned char remain; /* 0x16C */
    unsigned char update; /* 0x16D */
    unsigned char pad16E[0x17B - 0x16E];
    unsigned char title; /* 0x17B */
    unsigned char titleParam; /* 0x17C */
    unsigned char camera; /* 0x17D */
    unsigned char volumeFlag; /* 0x17E */
    unsigned char field17F; /* 0x17F */
    int language; /* 0x180 */
    unsigned char field184; /* 0x184 */
    unsigned char pad185[3];
    int playSundayCount; /* 0x188 */
    int playCount; /* 0x18C */
    int playTotal; /* 0x190 */
    unsigned char pad194[4];
    unsigned char field198; /* 0x198 */
} CardData;

extern void *memset(void *dst, int c, unsigned long n);
int isJapanese(void);
void SetCardVolumeFlagByte(unsigned char v);

#pragma exceptions on

void CardData_InitDefaults(CardData *data, unsigned char applyVolume)
{
    int i;

    for (i = 0; i < 6; i++) {
        data->header[i] = 0;
    }
    for (i = 0; i < 0x3C; i++) {
        data->unlocks[i] = 0;
    }
    {
        int j;
        for (j = 0; j < 0x64; j++) {
            data->records[j] = 0;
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
    data->unlocks[0] = 1;
    data->unlocks[1] = 1;
    data->unlocks[2] = 1;
    data->unlocks[3] = 1;
    data->unlocks[4] = 1;
    data->unlocks[5] = 1;
    data->unlocks[6] = 1;
    data->unlocks[7] = 1;
    data->unlocks[8] = 1;
    data->unlocks[9] = 1;
    data->unlocks[10] = 1;
    data->unlocks[11] = 1;
    data->unlocks[23] = 1;
    data->unlocks[22] = 1;
    data->lastGetItem = 0xFF;
    data->title = 0;
    data->titleParam = 0xFF;
    data->volumeFlag = 0;
    if (applyVolume == 1) {
        SetCardVolumeFlagByte(data->volumeFlag);
    }
    for (i = 0; i < 0x30; i++) {
        data->name[i] = 0;
    }
    data->playSundayCount = 0;
    data->playCount = 0;
    data->playTotal = 0;
    data->field184 = 0;
    data->field44 = data->ura;
    data->field198 = 0;
    data->field17F = 0;
    /* fakematch: testing the unrolled loop's final count makes MWCC
     * reschedule the restores and load LR before r31 and r30.
     * natural: fall through after clearing field17F. */
    if (i == sizeof(data->name)) {
        return;
    }
}

#pragma exceptions reset
