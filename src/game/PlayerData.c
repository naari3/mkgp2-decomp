/* ---- PlayerData_SetMissGp.c ---- */
void PlayerData_SetMissGp(char *self) {
    if (*(unsigned char *)(self + 0x19A) == 0) {
        *(unsigned char *)(self + 0x19A) = 1;
    }
}

/* ---- PlayerData_RecordRoundClear.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
#include "game/PlayerDataProgressPrivate.h"
extern int g_pendingEnding;
extern PlayerData g_playerData;
extern unsigned char g_allCupsComplete[3];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern void PlayStats_IncAllCupsCleared3rdMilestone(void);
extern void PlayStats_IncAllCupsClearedFinalMilestone(void);

static inline int CompletionStage(void) {
    int stage = 0;
    int count = 0;
    int i;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 4) count++;
    }
    if (count == 8) stage = 1;
    count = 0;
    for (i = 0; i < 8; i++) {
        int rank = g_playerData.cupRank[g_ccClass][i];
        if (rank >= 9) count++;
    }
    if (count == 8) stage = 2;
    return stage;
}
static inline unsigned char RankReached(PlayerData *p, int cc, int cup) {
    int rank;
    if (cc < 0 || cc > 2) return 0;
    if (cup < 1 || cup >= 17) return 0;
    if (cup >= 9) cup -= 9; else cup -= 1;
    rank = p->cupRank[(unsigned int)cc][cup];
    if (rank >= 4) return 1;
    return 0;
}
static inline unsigned char AllCupsComplete(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = 1; cup <= 8; cup++) {
        if (cup != 6 && RankReached(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}
void PlayerData_RecordRoundClear(PlayerData *self, int cup, int round, unsigned char update) {
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *self;
        int award = -1;
        int cc = g_ccClass;
        if (round <= 3) {
            if (self->cupRank[cc][cup] < round + 1) self->cupRank[cc][cup] = round + 1;
        } else {
            if (self->cupRank[cc][cup] < round + 2) self->cupRank[cc][cup] = round + 2;
        }
        if (old.cupRank[cc][cup] != self->cupRank[cc][cup]) {
            RoundResult *status = RoundResult_GetInstance();
            status->rankImproved = 1;
            if (cc == 1) award = 2;
            else if (cc == 2) award = 4;
            else award = 0;
            if ((signed char)g_backupData.region == 2 ||
                ((signed char)g_backupData.region == 1 && g_backupData.cardRw == 0)) {
                if (round == 3) {
                    if (CompletionStage() == 1) PlayStats_IncAllCupsCleared3rdMilestone();
                } else if (round == 7) {
                    award++;
                    if (CompletionStage() == 2) PlayStats_IncAllCupsClearedFinalMilestone();
                } else award = -1;
            } else if (cup + 1 == 6) {
                if (round == 3) PlayStats_IncAllCupsCleared3rdMilestone();
                else if (round == 7) {
                    PlayStats_IncAllCupsClearedFinalMilestone();
                    award++;
                } else award = -1;
            } else award = -1;
        }
        if (award >= 0) {
            g_pendingEnding = award;
            RoundResult_GetInstance()->ending = award;
        }
        if (AllCupsComplete(self, cc) == 1) g_allCupsComplete[cc] = 1;
        self->lastClearCupClass = cc;
        self->lastClearCupUra = round >= 4;
    }
}
#pragma pop

/* ---- PlayerData_RefreshAllCupsComplete.c ---- */
#include "game/PlayerDataProgressPrivate.h"
extern unsigned char g_allCupsComplete[3];
/* Same test as RankReached above without the unsigned index of the class
 * row; the two readers were compiled from different spellings. */
static inline unsigned char RankReachedSigned(PlayerData *p, int cc, int cup) {
    if (cc < 0 || cc > 2) return 0;
    if (cup < 1 || cup >= 17) return 0;
    if (cup >= 9) cup -= 9; else cup -= 1;
    { int rank = p->cupRank[cc][cup];
    if (rank >= 4) return 1; }
    return 0;
}
static inline unsigned char AllCupsCompleteSigned(PlayerData *self, int cc) {
    unsigned char all = 1;
    int cup;
    for (cup = 1; cup <= 8; cup++) {
        if (cup != 6 && RankReachedSigned(self, cc, cup) == 0) { all = 0; break; }
    }
    return all;
}
void PlayerData_RefreshAllCupsComplete(PlayerData *self) {
    int cc;
    for (cc = 0; cc < 3; cc++) {
        if (AllCupsCompleteSigned(self, cc) == 1) g_allCupsComplete[cc] = 1;
    }
}

/* ---- PlayerData_HasItem.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
#include "game/types/UnlockRemap.h"
extern int kItemBaseIdTable[];
extern UnlockRemap kItemUnlockRemap[3];

static inline int CheckRemap(unsigned char *self, UnlockRemap *r, int id) {
    if (r->baseId == id && self[r->flagIdx + 0x121] == 1) {
        return r->resultId;
    }
    return -1;
}

static inline int Resolve(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= 0x79) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemap(self, remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

extern int ItemAlias_DestToSource(int, signed char *);
unsigned char PlayerData_HasItem(unsigned char *self, int id, unsigned char aliases) {
    signed char idAlias = 0;
    int source = ItemAlias_DestToSource((unsigned char)id, &idAlias);
    int i;
    for (i = 0; i < 0x79; i++) {
        if (self[i + 0xA8] == 1) {
            int item = Resolve(self, i);
            unsigned char found = 0;
            if (aliases == 0) {
                if (id == item) found = 1;
            } else {
                signed char itemAlias = 0;
                int itemSource = ItemAlias_DestToSource((unsigned char)item, &itemAlias);
                if (itemSource == source) {
                    if (itemAlias == 1 && idAlias == 0) found = 1;
                    else if (itemAlias == 0 && idAlias == 0) found = 1;
                    else if (itemAlias == 1 && idAlias == 1) found = 1;
                }
                if (id == 0x3F && itemSource == 0x3D) found = 1;
                if (id == 0x3A && itemSource == 0x39) found = 1;
                if (id == 0x33 && itemSource == 0x32) found = 1;
            }
            if (found == 1) return 1;
        }
    }
    return 0;
}
#pragma pop

/* ---- PlayerData_Construct.c ---- */
#pragma push
#pragma exceptions on
#pragma use_lmw_stmw on
#include "game/PlayerDataConstructPrivate.h"
#include "game/CoinMilestone.h"
/* --- owned .rodata 0x8039D8C0..0x8039D9A4 (tools/own_data.py) --- */
/* ｍａｒｉｏ */
const char data_8049B530_rodata_8039D8C0[12] = "\x82\x8D\x82\x81\x82\x92\x82\x89\x82\x8F";
/* ｌｕｉｇｉ */
const char data_8049B530_rodata_8039D8CC[12] = "\x82\x8C\x82\x95\x82\x89\x82\x87\x82\x89";
/* ｗａｒｉｏ */
const char data_8049B530_rodata_8039D8D8[12] = "\x82\x97\x82\x81\x82\x92\x82\x89\x82\x8F";
/* ｐｅａｃｈ */
const char data_8049B530_rodata_8039D8E4[12] = "\x82\x90\x82\x85\x82\x81\x82\x83\x82\x88";
/* ｋｉｎｇ */
const char data_8049B530_rodata_8039D8F0[12] = "\x82\x8B\x82\x89\x82\x8E\x82\x87";
/* きのぴお */
const char data_8049B530_rodata_8039D8FC[12] = "\x82\xAB\x82\xCC\x82\xD2\x82\xA8";
/* ｔｏａｄ */
const char data_8049B530_rodata_8039D908[12] = "\x82\x94\x82\x8F\x82\x81\x82\x84";
/* どんきー */
const char data_8049B530_rodata_8039D914[12] = "\x82\xC7\x82\xF1\x82\xAB\x81\x5B";
/* よっしー */
const char data_8049B530_rodata_8039D920[12] = "\x82\xE6\x82\xC1\x82\xB5\x81\x5B";
/* ｙｏｓｈｉ */
const char data_8049B530_rodata_8039D92C[12] = "\x82\x99\x82\x8F\x82\x93\x82\x88\x82\x89";
/* ぱっくまん */
const char data_8049B530_rodata_8039D938[12] = "\x82\xCF\x82\xC1\x82\xAD\x82\xDC\x82\xF1";
/* みずまっく */
const char data_8049B530_rodata_8039D944[12] = "\x82\xDD\x82\xB8\x82\xDC\x82\xC1\x82\xAD";
/* Ｍｓ．ｐ */
const char data_8049B530_rodata_8039D950[12] = "\x82\x6C\x82\x93\x81\x44\x82\x90";
/* あかべい */
const char data_8049B530_rodata_8039D95C[12] = "\x82\xA0\x82\xA9\x82\xD7\x82\xA2";
/* わるいーじ */
const char data_8049B530_rodata_8039D968[12] = "\x82\xED\x82\xE9\x82\xA2\x81\x5B\x82\xB6";
/* ｗａｌｕ */
const char data_8049B530_rodata_8039D974[12] = "\x82\x97\x82\x81\x82\x8C\x82\x95";
/* まめっち */
const char data_8049B530_rodata_8039D980[12] = "\x82\xDC\x82\xDF\x82\xC1\x82\xBF";
/* ｍａｍｅ */
const char data_8049B530_rodata_8039D98C[24] = "\x82\x8D\x82\x81\x82\x8D\x82\x85";
extern int isJapanese(void);
extern char *strcpy(char *, const char *);
extern int rand(void);
extern const char *g_defaultPlayerNames[][2];
extern PlayerData g_playerData;
extern int g_roundIndex;
extern void CardReward_RollRandomItem(void);
extern void CardReward_Pick(int, int);
extern int CardReward_GetItem(void);
extern void PlayerData_GrantItem(void *, int, unsigned char);
extern int CoinMilestone_FindIndex(int);
extern CoinMilestone *CoinMilestone_Get(int);
extern int CardReward_PickForCategory(int);
extern int CardReward_GetPicked(void);
extern void DebugPrintf(const char *, ...);
extern const ConstructPool lbl_8039C718;

static inline int RollRareItem(void) {
    return rand() % 20 == 0;
}

static inline void GrantMilageItem(int character, const ConstructPool *pool) {
    int item;
    CardReward_PickForCategory(character);
    item = CardReward_GetPicked();
    PlayerData_GrantItem(&g_playerData, item, 1);
    DebugPrintf(pool->grantMessage, item, 0x22B);
}

void PlayerData_Construct(PlayerData *self, int character, int count, int b, int c,
    unsigned char freePlay, unsigned char allRare, unsigned char special,
    int value, int coins, unsigned char allItems) {
    const ConstructPool *pool = &lbl_8039C718;
    strcpy((char *)self->name, g_defaultPlayerNames[character][isJapanese()]);
    self->wins = value;
    self->coinMilage = coins;
    self->special = special;
    if (freePlay == 1) self->playsLeft = 0;
    if (special == 1) self->playsLeft = 0;
    if (self->special != 1) {
        ThreeModes modes = pool->defaults;
        int cc;
        int mode;
        int cup;
        int round;
        int i;
        modes.modes[0] = count;
        modes.modes[1] = b;
        modes.modes[2] = c;
        for (cc = 0; cc < 3; cc++) {
            count = modes.modes[cc];
            if (count > 0) {
                g_ccClass = cc;
                for (mode = 0; mode < count; mode++) {
                    for (cup = 1; cup < 9; cup++) {
                        g_cupId = cup;
                        for (round = 0; round < 4; round++) {
                            int r = round;
                            if (mode == 1) r = round + 4;
                            g_roundIndex = r;
                            CardReward_RollRandomItem();
                            CardReward_Pick(cup, round);
                            PlayerData_GrantItem(self, CardReward_GetItem(), 1);
                        }
                        self->cupRank[cc][cup - 1] = mode == 0 ? 5 : 10;
                    }
                }
            }
        }
        if (allItems == 1) {
            for (i = 14; i <= 59; i++) self->unlockFlags[i] = 1;
            for (i = 3; i <= 48; i++) self->extraFlags[i] = 1;
        }
        if (allRare == 1) {
            self->extraFlags[0] = 1;
            self->extraFlags[1] = 1;
            self->extraFlags[2] = 1;
        } else {
            self->extraFlags[0] = RollRareItem() != 0;
            self->extraFlags[1] = RollRareItem() != 0;
            self->extraFlags[2] = RollRareItem() != 0;
        }
        {
            int maximum;
            int mileage;
            maximum = -1;
            for (mileage = 0; mileage < coins; mileage++) {
                int index = CoinMilestone_FindIndex(mileage);
                if (index < 0) {
                    DebugPrintf(pool->mileageError, 0x219);
                    return;
                }
                if (maximum < index) {
                    CoinMilestone *entry;
                    maximum = index;
                    entry = CoinMilestone_Get(index);
                    if (entry != 0 && entry->type == 1) {
                        GrantMilageItem(character, pool);
                    }
                }
            }
        }
    }
}
#pragma pop

/* ---- PlayerData_Reset.c ---- */
#pragma push
#pragma exceptions on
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
#pragma pop
