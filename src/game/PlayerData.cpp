/*
 * The player record file, 0x801D5D68..0x801D7920 (the original is a C++ file,
 * "game/card2.cpp" in its debug strings; the functions keep C linkage).
 * First the coin
 * mileage and counters, the item grants with their message pool (.rodata
 * 0x8039C718), and the course progress marks; then the record setup,
 * reset and the card tables. PlayerDataCard.cpp before it reads the same
 * pools, but the GC/1.2.5n unit PlayerData_AllCupsCleared3rd sits between
 * the two.
 */
#include "game/types/PlayerData.h"

extern "C" {

int GetCoinMilage(PlayerData *p) {
    return p->coinMilage;
}

void AddCoinMilage(PlayerData *p, int n) {
    p->coinMilage += n;
    if (p->coinMilage >= 99999) {
        p->coinMilage = 99999;
    }
}

void SetKartVariantOnPlayer(PlayerData *p, int v) {
    if (v < 0 || v >= 4) {
        v = 0;
    }
    p->kartVariant = v;
}

void PlayerData_SetVariant(PlayerData *p, int v) {
    if (v < 0 || v >= 13) {
        v = 0;
    }
    p->variant = v;
}

void PlayerData_IncPlayCount(PlayerData *p) {
    if (p->playCount < 50) {
        p->playCount++;
    }
}

#define PAIR(a, b) (p->unlockFlags[a] == 1 && p->unlockFlags[b] == 1)

static inline int ExcludePairs(PlayerData *p, int n) {
    if (PAIR(0x3D, 0x3E)) {
        n--;
    }
    if (PAIR(0x3F, 0x40)) {
        n--;
    }
    if (PAIR(0x41, 0x42)) {
        n--;
    }
    if (PAIR(0x43, 0x44)) {
        n--;
    }
    if (PAIR(0x64, 0x65)) {
        n--;
    }
    return n;
}

int PlayerData_GetItemTotal(PlayerData *p) {
    return ExcludePairs(p, 0x79);
}

int PlayerData_CountItems(PlayerData *p) {
    int n = 0;
    int i;
    for (i = 0; i < 0x79; i++) {
        if (p->unlockFlags[i] == 1) {
            n++;
        }
    }
    return ExcludePairs(p, n);
}

int PlayerData_HasExtraItem(PlayerData *p) {
    if (p->extraFlags[0] == 1 || p->extraFlags[1] == 1 || p->extraFlags[2] == 1) {
        return 1;
    }
    return 0;
}

#pragma push
#include "game/PlayerData_GrantItemPrivate.h"
#include "game/types/shared_data.h"
/* Shared player-card constant pool, 0x8039C718..0x8039D8C0. */
extern const float PlayerData_GrantItem_rodata_8039C718[255] = {
    1.0f, 0.699999988079071f, 0.8999999761581421f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f,
    66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f,
    66.66667175292969f, 0.0f, 0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f,
    66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f,
    0.0f, 500.0f, 66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f,
    66.66667175292969f, 4000.0f, 66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f,
    66.66667175292969f, 1000.0f, 66.66667175292969f, 2000.0f, 66.66667175292969f, 3000.0f, 66.66667175292969f, 4000.0f,
    66.66667175292969f, 5000.0f, 66.66667175292969f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f,
    83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f,
    83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f,
    83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f,
    0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f,
    83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f,
    83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f,
    83.33333587646484f, 5000.0f, 83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f,
    83.33333587646484f, 2000.0f, 83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f,
    83.33333587646484f, 0.0f, 0.0f, 500.0f, 83.33333587646484f, 1000.0f, 83.33333587646484f, 2000.0f,
    83.33333587646484f, 3000.0f, 83.33333587646484f, 4000.0f, 83.33333587646484f, 5000.0f, 83.33333587646484f,
};
#pragma pop
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CB14[61] = {
    57, 43, 45, 93, 92, 91, 46, 61,
    50, 78, 70, 74, 80, 8, 115, 113,
    60, 44, 62, 34, 27, 29, 105, 64,
    109, 82, 49, 26, 25, 90, 114, 84,
    28, 89, 118, 116, 110, 35, 85, 47,
    48, 116, 85, 114, 108, 62, 90, 84,
    110, 105, 64, 82, 28, 25, 29, 49,
    26, 34, 35, 89, 27,
};
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CC08[5] = {
    14, 4, 97, 39, 107,
};
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CC1C[44] = {
    256, 169, 172, 176, 173, 174, 175, 185,
    159, 160, 161, 178, 179, 168, 180, 192,
    181, 205, 177, 204, 163, 186, 187, 189,
    203, 182, 166, 162, 184, 190, 191, 183,
    170, 167, 197, 199, 200, 188, 196, 201,
    202, 194, 198, 94,
};
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CCCC[6] = {
    258, 252, 254, 253, 257, 254,
};
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CCE4[6] = {
    123, 124, 127, 128, 129, 126,
};
SHARED_STATIC const int PlayerData_GrantItem_rodata_8039CCFC[6] = {
    130, 131, 132, 134, 135, 133,
};
SHARED_STATIC const UnlockCategories lbl_8039CD14 = {
    {63, 51, 58}, {
        {PlayerData_GrantItem_rodata_8039CB14, 61}, {PlayerData_GrantItem_rodata_8039CC1C, 44}, {PlayerData_GrantItem_rodata_8039CCE4, 6},
        {PlayerData_GrantItem_rodata_8039CCFC, 6}, {PlayerData_GrantItem_rodata_8039CC08, 5}, {PlayerData_GrantItem_rodata_8039CCCC, 6},
        {lbl_8039CD14.first, 3}
    }
};
extern const int kItemBaseIdTable[121] = {
    57, 43, 45, 93, 92, 91, 61, 78,
    50, 70, 74, 80, 46, 8, 115, 113,
    60, 44, 62, 34, 155, 29, 105, 64,
    108, 82, 49, 150, 25, 48, 114, 109,
    28, 89, 116, 110, 35, 85, 148, 147,
    149, 153, 152, 157, 151, 154, 123, 124,
    127, 128, 129, 126, 130, 131, 132, 134,
    135, 133, 94, 47, 36, 2, 1, 68,
    67, 38, 37, 95, 96, 77, 11, 81,
    13, 117, 76, 10, 86, 12, 120, 66,
    18, 111, 20, 65, 59, 3, 88, 24,
    71, 72, 6, 52, 19, 55, 42, 9,
    119, 17, 56, 122, 4, 5, 97, 39,
    118, 107, 7, 121, 15, 106, 33, 136,
    137, 138, 139, 140, 142, 143, 144, 145,
    146,
};
extern const UnlockRemap kItemUnlockRemap[3] = {
    {61, 0, 63},
    {50, 1, 51},
    {57, 2, 58},
};
SHARED_STATIC const UnlockGrant kItemUnlockGrants[120] = {
    {36, 60, 49, -1, -1},
    {95, 67, 53, -1, -1},
    {96, 67, 53, -1, -1},
    {96, 68, 53, -1, -1},
    {95, 68, 53, -1, -1},
    {2, 61, 50, -1, -1},
    {1, 61, 50, -1, -1},
    {1, 62, 50, -1, -1},
    {2, 62, 50, -1, -1},
    {68, 63, 51, -1, -1},
    {67, 63, 51, -1, -1},
    {67, 64, 51, -1, -1},
    {68, 64, 51, -1, -1},
    {38, 65, 52, -1, -1},
    {37, 65, 52, -1, -1},
    {37, 66, 52, -1, -1},
    {38, 66, 52, -1, -1},
    {77, 69, 54, -1, -1},
    {117, 73, 58, -1, -1},
    {11, 70, 55, -1, -1},
    {81, 71, 56, -1, -1},
    {13, 72, 57, -1, -1},
    {76, 74, 59, -1, -1},
    {120, 78, 63, -1, -1},
    {10, 75, 60, -1, -1},
    {86, 76, 61, -1, -1},
    {12, 77, 62, -1, -1},
    {66, 79, 64, -1, -1},
    {65, 83, 68, -1, -1},
    {18, 80, 65, -1, -1},
    {111, 81, 66, -1, -1},
    {20, 82, 67, -1, -1},
    {59, 84, 69, -1, -1},
    {71, 88, 73, -1, -1},
    {3, 85, 70, -1, -1},
    {88, 86, 71, -1, -1},
    {24, 87, 72, -1, -1},
    {72, 89, 74, -1, -1},
    {55, 93, 78, -1, -1},
    {6, 90, 75, -1, -1},
    {52, 91, 76, -1, -1},
    {19, 92, 77, -1, -1},
    {42, 94, 79, -1, -1},
    {56, 98, 83, -1, -1},
    {9, 95, 80, -1, -1},
    {119, 96, 81, -1, -1},
    {17, 97, 82, -1, -1},
    {122, 99, 84, -1, -1},
    {118, 104, 88, -1, -1},
    {4, 100, 85, -1, -1},
    {5, 100, 85, -1, -1},
    {5, 101, 85, -1, -1},
    {4, 101, 85, -1, -1},
    {97, 102, 86, -1, -1},
    {39, 103, 87, -1, -1},
    {107, 105, 89, -1, -1},
    {106, 109, 93, -1, -1},
    {7, 106, 90, -1, -1},
    {121, 107, 91, -1, -1},
    {15, 108, 92, -1, -1},
    {33, 110, 94, -1, -1},
    {136, 111, 95, -1, -1},
    {137, 112, 96, -1, -1},
    {138, 113, 97, -1, -1},
    {139, 114, 98, -1, -1},
    {140, 115, 99, -1, -1},
    {142, 116, 100, -1, -1},
    {143, 117, 101, -1, -1},
    {144, 118, 102, -1, -1},
    {145, 119, 103, -1, -1},
    {146, 120, 104, -1, -1},
    {63, 6, 0, -1, -1},
    {51, 8, 1, -1, -1},
    {58, 0, 2, -1, -1},
    {115, 14, 3, -1, -1},
    {113, 15, 4, -1, -1},
    {60, 16, 5, -1, -1},
    {44, 17, 6, -1, -1},
    {62, 18, 7, -1, -1},
    {34, 19, 8, -1, -1},
    {155, 20, 9, -1, -1},
    {29, 21, 10, -1, -1},
    {105, 22, 11, -1, -1},
    {64, 23, 12, -1, -1},
    {108, 24, 13, -1, -1},
    {82, 25, 14, -1, -1},
    {49, 26, 15, -1, -1},
    {150, 27, 16, -1, -1},
    {25, 28, 17, -1, -1},
    {48, 29, 18, -1, -1},
    {114, 30, 19, -1, -1},
    {109, 31, 20, -1, -1},
    {28, 32, 21, -1, -1},
    {89, 33, 22, -1, -1},
    {116, 34, 23, -1, -1},
    {110, 35, 24, -1, -1},
    {35, 36, 25, -1, -1},
    {85, 37, 26, -1, -1},
    {148, 38, 27, -1, -1},
    {147, 39, 28, -1, -1},
    {149, 40, 29, -1, -1},
    {153, 41, 30, -1, -1},
    {152, 42, 31, -1, -1},
    {157, 43, 32, -1, -1},
    {151, 44, 33, -1, -1},
    {154, 45, 34, -1, -1},
    {123, 46, 35, -1, -1},
    {124, 47, 36, -1, -1},
    {127, 48, 37, -1, -1},
    {128, 49, 38, -1, -1},
    {129, 50, 39, -1, -1},
    {126, 51, 40, -1, -1},
    {130, 52, 41, -1, -1},
    {131, 53, 42, -1, -1},
    {132, 54, 43, -1, -1},
    {134, 55, 44, -1, -1},
    {135, 56, 45, -1, -1},
    {133, 57, 46, -1, -1},
    {94, 58, 47, -1, -1},
    {47, 59, 48, -1, -1},
};
extern void PlayStats_OnAllItemsUnlocked_Stub(void);
static inline int ExcludePairsFlags(PlayerData *p, int n) {
    if (p->unlockFlags[0x3D] == 1 && p->unlockFlags[0x3E] == 1) n--;
    if (p->unlockFlags[0x3F] == 1 && p->unlockFlags[0x40] == 1) n--;
    if (p->unlockFlags[0x41] == 1 && p->unlockFlags[0x42] == 1) n--;
    if (p->unlockFlags[0x43] == 1 && p->unlockFlags[0x44] == 1) n--;
    if (p->unlockFlags[0x64] == 1 && p->unlockFlags[0x65] == 1) n--;
    return n;
}
static inline int CountUnlocked(PlayerData *p) {
    int n = 0, i;
    for (i = 0; i < 0x79; i++) if (p->unlockFlags[i] == 1) n++;
    return ExcludePairsFlags(p, n);
}
static inline int CheckRemap(PlayerData *p, const UnlockRemap *r, int id) {
    if (r->baseId == id && p->extraFlags[r->flagIdx] == 1) return r->resultId;
    return -1;
}
static inline int Resolve(PlayerData *p, int idx) {
    const UnlockRemap *remap;
    int id, i, r;
    if (idx < 0 || (unsigned int)idx >= 0x79) return 0;
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemap(p, remap, id);
        if (r >= 0) { id = r; break; }
    }
    return id;
}
void PlayerData_GrantItem(PlayerData *p, int id, unsigned char select) {
    int before = CountUnlocked(p);
    int flagIdx;
    int i;
    for (i = 0; i < 120; i++) {
        const UnlockGrant *grant = &kItemUnlockGrants[i];
        if (id == grant->id) {
            flagIdx = grant->flagIdx;
            if (flagIdx >= 0) p->unlockFlags[flagIdx] = 1;
            flagIdx = grant->extraIdx;
            if (flagIdx >= 0) p->extraFlags[flagIdx] = 1;
        }
    }
    if (select == 1) {
        int after;
        for (i = 0; i < 0x79; i++) {
            if (id == Resolve(p, i)) { p->lastGetItem = i; break; }
        }
        after = CountUnlocked(p);
        if (before != after && after == ExcludePairsFlags(p, 0x79)) {
            p->allItems = 1;
            PlayStats_OnAllItemsUnlocked_Stub();
        }
    }
}

#pragma push
/* The same lookup as Resolve above, reading the extra flags as bytes of
 * the card record. */
static inline int CheckRemapBytes(unsigned char *self, const UnlockRemap *r, int id) {
    if (r->baseId == id && self[r->flagIdx + 0x121] == 1) {
        return r->resultId;
    }
    return -1;
}
#pragma pop

int PlayerData_ResolveUnlockedIdByIndex(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    const UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= 0x79) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = CheckRemapBytes(self, remap, id);
        if (r >= 0) {
            id = r;
            break;
        }
    }
    return id;
}

#pragma push
#pragma use_lmw_stmw on
extern void SoundMgr_Play(int id);
extern void SetCardVolumeFlagByte(unsigned char flag);

void PlayerData_GrantSpecialItems(PlayerData *self, unsigned char a, unsigned char b, unsigned char c, int d) {
    if (a == 1) {
        PlayerData_GrantItem(self, 0x3A, 1);
    }
    if (b == 1) {
        PlayerData_GrantItem(self, 0x3F, 1);
    }
    if (c == 1) {
        PlayerData_GrantItem(self, 0x33, 1);
    }
    if (a == 1 || b == 1 || c == 1) {
        SoundMgr_Play(1);
        if (self->title == 0) {
            self->title = 0x72;
        }
    }
    self->volumeFlag = 1;
    SetCardVolumeFlagByte(self->volumeFlag);
    if (d == 0) {
        return;
    }
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on
#include "game/PlayerDataProgressPrivate.h"
extern int g_pendingEnding;
void PlayerData_RecordCupClear(PlayerData *self, int cup, int mode, unsigned char update) {
    int pending = g_pendingEnding;
    RoundResult *result = RoundResult_GetInstance();
    result->ending = pending;
    g_pendingEnding = -1;
    if (update) {
        PlayerData old = *self;
        int normalized = cup;
        int cc = g_ccClass;
        if (cup >= 9 && cup <= 16) normalized = cup - 8;
        if (mode == 0) {
            if (CupRank(&old, cc, normalized) < 5) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < 5) self->cupRank[cc][normalized - 1] = 5;
        } else {
            if (CupRank(&old, cc, normalized) < 10) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < 10) self->cupRank[cc][normalized - 1] = 10;
        }
    }
}
#pragma pop

#pragma push
#include "game/PlayerDataProgressPrivate.h"
void PlayerProgress_MarkCourseVisited(PlayerProgress *self) {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= 0 || cc > 2) return;
    self = (PlayerProgress *)((unsigned char *)self + (cc - 1) * 32);
    self = (PlayerProgress *)((unsigned char *)self + index);
    if (self->visited[0][0] == 0) {
        self->visited[0][0] = 1;
    }
}
#pragma pop

#include "game/PlayerDataProgressPrivate.h"
void PlayerProgress_MarkCourseCompleted(PlayerProgress *self) {
    int index = (g_cupId - 1) * 4 + g_longRoundFlag + g_reverseRoundFlag * 2;
    int cc = g_ccClass;
    if (cc <= 0 || cc > 2) return;
    self = (PlayerProgress *)((unsigned char *)self + (cc - 1) * 32);
    self = (PlayerProgress *)((unsigned char *)self + index);
    if (self->completed[0][0] == 0) {
        RoundResult *result = RoundResult_GetInstance();
        result->firstClear = 1;
        self->completed[0][0] = 1;
    }
}

/* ---- PlayerData.c (0x801D67F4) ---- */
#pragma use_lmw_stmw on
#include "game/types/text_word.h"
/* ---- PlayerData_SetMissGp.c ---- */
void PlayerData_SetMissGp(PlayerData *self) {
    if (self->missGp == 0) {
        self->missGp = 1;
    }
}

/* ---- PlayerData_RecordRoundClear.c ---- */
#pragma push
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
#include "game/types/UnlockRemap.h"

static inline int HeldRemap(unsigned char *self, const UnlockRemap *r, int id) {
    if (r->baseId == id && self[r->flagIdx + 0x121] == 1) {
        return r->resultId;
    }
    return -1;
}

static inline int ResolveHeld(unsigned char *self, int idx) {
    int id;
    int i;
    int r;
    const UnlockRemap *remap;

    if (idx < 0 || (unsigned int)idx >= 0x79) {
        return 0;
    }
    id = kItemBaseIdTable[idx];
    remap = kItemUnlockRemap;
    for (i = 0; i < 3; i++, remap++) {
        r = HeldRemap(self, remap, id);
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
            int item = ResolveHeld(self, i);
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
#include "game/PlayerDataConstructPrivate.h"
#include "game/CoinMilestone.h"
/* --- owned .rodata 0x8039D8C0..0x8039D9A4 (tools/own_data.py) --- */
extern const char data_8049B530_rodata_8039D8C0[12] = "ｍａｒｉｏ";
extern const char data_8049B530_rodata_8039D8CC[12] = "ｌｕｉｇｉ";
extern const char data_8049B530_rodata_8039D8D8[12] = "ｗａｒｉｏ";
extern const char data_8049B530_rodata_8039D8E4[12] = "ｐｅａｃｈ";
extern const char data_8049B530_rodata_8039D8F0[12] = "ｋｉｎｇ";
extern const char data_8049B530_rodata_8039D8FC[12] = "きのぴお";
extern const char data_8049B530_rodata_8039D908[12] = "ｔｏａｄ";
extern const char data_8049B530_rodata_8039D914[12] = "どんきー";
extern const char data_8049B530_rodata_8039D920[12] = "よっしー";
extern const char data_8049B530_rodata_8039D92C[12] = "ｙｏｓｈｉ";
extern const char data_8049B530_rodata_8039D938[12] = "ぱっくまん";
extern const char data_8049B530_rodata_8039D944[12] = "みずまっく";
extern const char data_8049B530_rodata_8039D950[12] = "Ｍｓ．ｐ";
extern const char data_8049B530_rodata_8039D95C[12] = "あかべい";
extern const char data_8049B530_rodata_8039D968[12] = "わるいーじ";
extern const char data_8049B530_rodata_8039D974[12] = "ｗａｌｕ";
extern const char data_8049B530_rodata_8039D980[12] = "まめっち";
extern const char data_8049B530_rodata_8039D98C[24] = "ｍａｍｅ";
/* Several of the tables and strings below are read by nothing;
 * force_active keeps them, as the original link did. */
#pragma force_active on

/* .data 0x8049B608..0x8049BB30: the default player names and the card field
 * layout PlayerDataCard.cpp reads. The tags of 8 bytes or less live in .sdata2
 * just before PlayerDataCard's pool (autodata/sdata2_806DA080.c); the tables
 * may belong to one unit with PlayerDataCard.cpp, but PlayerData_AllCupsCleared3rd
 * between them is built with another compiler. */
extern char clFlowBtPlease_data_806CFE88[];
extern char __RTTI__Q214nsFlowBtPlease13clPlayerPlate[];
extern char clJobRunner_RTTI_806CFE98[];
extern char __RTTI__13clFlashViewer[];
extern char clJobRunner_RTTI_806CFEAC[];
extern char __RTTI__14clSpriteViewer[];
extern char data_8049B530_data_806CFEC0[];
extern char __RTTI__10clFlowKart[];
extern char clFlowProcess_RTTI_806CFED8[];
extern char __RTTI__12clFlowFigure[];
extern char __RTTI__12clAdjustment[];
extern char lbl_806DA080[];
extern char lbl_806DA088[];
extern char lbl_806DA090[];
extern char lbl_806DA098[];
extern char lbl_806DA0A0[];
extern char lbl_806DA0A8[];
extern char lbl_806DA0B0[];
extern char lbl_806DA0B8[];
extern char lbl_806DA0C0[];
extern char lbl_806DA0C8[];
extern char lbl_806DA0D0[];
extern char lbl_806DA0D8[];
extern char lbl_806DA0E0[];
extern char lbl_806DA0E8[];
extern char lbl_806DA0F0[];
extern char lbl_806DA0F8[];
extern char lbl_806DA100[];
extern char lbl_806DA108[];
extern const char *g_defaultPlayerNames[13][2] = {
    (char *)&lbl_806DA080,
    (char *)&data_8049B530_rodata_8039D8C0,
    (char *)&lbl_806DA088,
    (char *)&data_8049B530_rodata_8039D8CC,
    (char *)&lbl_806DA090,
    (char *)&data_8049B530_rodata_8039D8D8,
    (char *)&lbl_806DA098,
    (char *)&data_8049B530_rodata_8039D8E4,
    (char *)&lbl_806DA0A0,
    (char *)&data_8049B530_rodata_8039D8F0,
    (char *)&data_8049B530_rodata_8039D8FC,
    (char *)&data_8049B530_rodata_8039D908,
    (char *)&data_8049B530_rodata_8039D914,
    (char *)&lbl_806DA0A8,
    (char *)&data_8049B530_rodata_8039D920,
    (char *)&data_8049B530_rodata_8039D92C,
    (char *)&data_8049B530_rodata_8039D938,
    (char *)&lbl_806DA0B0,
    (char *)&data_8049B530_rodata_8039D944,
    (char *)&data_8049B530_rodata_8039D950,
    (char *)&data_8049B530_rodata_8039D95C,
    (char *)&lbl_806DA0B8,
    (char *)&data_8049B530_rodata_8039D968,
    (char *)&data_8049B530_rodata_8039D974,
    (char *)&data_8049B530_rodata_8039D980,
    (char *)&data_8049B530_rodata_8039D98C
};
void *g_cardVersionBitFields[12] = {
    (void *)"APP-CODE",
    (void *)0x8,
    (void *)0x3,
    0,
    (void *)"CHECKSUM",
    (void *)0x8,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C0,
    (void *)0x3,
    (void *)0x1,
    0
};
void *g_cardFieldLayout[292] = {
    (void *)"APP-CODE",
    (void *)0x8,
    (void *)0x3,
    0,
    (void *)"CHECKSUM",
    (void *)0x8,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C0,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0C8,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"CAMERA-TAG",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0D0,
    (void *)0x6,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0D8,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0E0,
    (void *)0x8,
    (void *)0x5,
    0,
    (void *)"LAST_CHARA_TAG",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"LAST_KART_TAG",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0E8,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)"TITLE-PARAM",
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0F0,
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)&lbl_806DA0F8,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)&lbl_806DA100,
    (void *)0xA,
    (void *)0x1,
    0,
    (void *)"GET-ITEM-LIST",
    (void *)0x1,
    (void *)0x69,
    0,
    (void *)"LAST-GET-ITEM",
    (void *)0x7,
    (void *)0x1,
    0,
    (void *)"COIN_MILAGE_TAG",
    (void *)0x11,
    (void *)0x1,
    0,
    (void *)"ITEMPACK-1",
    (void *)0x7,
    (void *)0x3,
    0,
    (void *)"RESULT-GP-50-MR",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-DK",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-WC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-PC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-KP",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-RB",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-YI",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-50-DN",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-MR",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-DK",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-WC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-PC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-KP",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-RB",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-YI",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-100-DN",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-MR",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-DK",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-WC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-PC",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-KP",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-RB",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-YI",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"RESULT-GP-150-DN",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"GHOST-MR",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-DK",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-WC",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-PC",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-KP",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-RB",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-YI",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"GHOST-DN",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-MR",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-DK",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-WC",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-PC",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-KP",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-RB",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-YI",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)"WIN-GHOST-DN",
    (void *)0x1,
    (void *)0x4,
    0,
    (void *)&lbl_806DA108,
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"PLAYCOUNT-TAG",
    (void *)0x6,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-TA",
    (void *)0x13,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-STG",
    (void *)0x3,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-CRS",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-DIR",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"TITLE-PARAM2",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-CLASS",
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-CHARA",
    (void *)0x4,
    (void *)0x1,
    0,
    (void *)"TA-RECORD-KART",
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)"LAST-CLEAR-CUP-CLASS-TAG",
    (void *)0x2,
    (void *)0x1,
    0,
    (void *)"LAST-CLEAR-CUP-URA-TAG",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"LIVE-TAG",
    (void *)0x1,
    (void *)0x1,
    0,
    (void *)"RANKIN-TAG",
    (void *)0x1,
    (void *)0x5,
    0
};
/* The rest of the unit's .rodata: tag tables nothing reads, then the format
 * strings of card2.cpp's pack, unpack and dump code, which the original
 * build compiled out. With -rostr the tag literals above land in .rodata in
 * the order the tables name them, before these objects. */
void *const lbl_8039DE0C[22] = {
    (void *)"RESULT-GP-MR",
    (void *)"RESULT-GP-DK",
    (void *)"RESULT-GP-WC",
    (void *)"RESULT-GP-PC",
    (void *)"RESULT-GP-KP",
    (void *)"RESULT-GP-RB",
    (void *)"GHOST-MR",
    (void *)"GHOST-DK",
    (void *)"GHOST-WC",
    (void *)"GHOST-PC",
    (void *)"GHOST-KP",
    (void *)"GHOST-RB",
    (void *)"GHOST-YI",
    (void *)"GHOST-DN",
    (void *)"WIN-GHOST-MR",
    (void *)"WIN-GHOST-DK",
    (void *)"WIN-GHOST-WC",
    (void *)"WIN-GHOST-PC",
    (void *)"WIN-GHOST-KP",
    (void *)"WIN-GHOST-RB",
    (void *)"WIN-GHOST-YI",
    (void *)"WIN-GHOST-DN"
};
extern const char lbl_8039DE64[] = "ITEMPACK-2";
void *const lbl_8039DED0[6] = {
    (void *)"RESULT-CG-MR",
    (void *)"RESULT-CG-DK",
    (void *)"RESULT-CG-WC",
    (void *)"RESULT-CG-PC",
    (void *)"RESULT-CG-KP",
    (void *)"RESULT-CG-RB"
};
void *const lbl_8039DFD8[36] = {
    (void *)"BATTLE-WIN-MR-TAG",
    (void *)"BATTLE-LOSE-MR-TAG",
    (void *)"BATTLE-WIN-DK-TAG",
    (void *)"BATTLE-LOSE-DK-TAG",
    (void *)"BATTLE-WIN-WC-TAG",
    (void *)"BATTLE-LOSE-WC-TAG",
    (void *)"BATTLE-WIN-PC-TAG",
    (void *)"BATTLE-LOSE-PC-TAG",
    (void *)"BATTLE-WIN-KP-TAG",
    (void *)"BATTLE-LOSE-KP-TAG",
    (void *)"BATTLE-WIN-RB-TAG",
    (void *)"BATTLE-LOSE-RB-TAG",
    (void *)"RESULT-GP-50-MR",
    (void *)"RESULT-GP-50-DK",
    (void *)"RESULT-GP-50-WC",
    (void *)"RESULT-GP-50-PC",
    (void *)"RESULT-GP-50-KP",
    (void *)"RESULT-GP-50-RB",
    (void *)"RESULT-GP-50-YI",
    (void *)"RESULT-GP-50-DN",
    (void *)"RESULT-GP-100-MR",
    (void *)"RESULT-GP-100-DK",
    (void *)"RESULT-GP-100-WC",
    (void *)"RESULT-GP-100-PC",
    (void *)"RESULT-GP-100-KP",
    (void *)"RESULT-GP-100-RB",
    (void *)"RESULT-GP-100-YI",
    (void *)"RESULT-GP-100-DN",
    (void *)"RESULT-GP-150-MR",
    (void *)"RESULT-GP-150-DK",
    (void *)"RESULT-GP-150-WC",
    (void *)"RESULT-GP-150-PC",
    (void *)"RESULT-GP-150-KP",
    (void *)"RESULT-GP-150-RB",
    (void *)"RESULT-GP-150-YI",
    (void *)"RESULT-GP-150-DN"
};
extern const char lbl_8039E068[] = "bad name string\n";
extern const char lbl_8039E07C[] = "checksum calc %d backup %d\n";
extern const char lbl_8039E098[] = "check sum error\n";
extern const char lbl_8039E0AC[] = "app code ";
extern const char lbl_8039E0B8[] = "version %d\n";
extern const char lbl_8039E0C4[] = "******** card unpack **********\n";
extern const char lbl_8039E0E8[] = "memory null\n";
extern const char lbl_8039E0F8[] = "_gamecard.unpack is failed\n";
extern const char lbl_8039E114[] = "convertR2 is failed\n";
extern const char lbl_8039E12C[] = "convert!!\n";
extern const char lbl_8039E138[] = "no card data\n";
extern const char lbl_8039E148[] = "card memory %d(byte) %d(bit) remain %d(bit)\n";
extern const char lbl_8039E178[] = "******** card pack **********\n";
extern const char lbl_8039E198[] = "card memory %d(byte) %d(bit)\n";
extern const char lbl_8039E1B8[] = "over card memory %d\n";
extern const char lbl_8039E1D0[] = "name           : ";
extern const char lbl_8039E1E4[] = "volume         : %d\n";
extern const char lbl_8039E1FC[] = "wins           : %d\n";
extern const char lbl_8039E214[] = "lose           : %d\n";
extern const char lbl_8039E22C[] = "ta_record      : %d\n";
extern const char lbl_8039E244[] = "ta_recStg      : %d\n";
extern const char lbl_8039E25C[] = "ta_recCrs      : %d\n";
extern const char lbl_8039E274[] = "ta_recDir      : %d\n";
extern const char lbl_8039E28C[] = "ta_recClass    : %d\n";
extern const char lbl_8039E2A4[] = "ta_recChara    : %d\n";
extern const char lbl_8039E2BC[] = "ta_recKart     : %d\n";
extern const char lbl_8039E2D4[] = "play_count     : %d\n";
extern const char lbl_8039E2EC[] = "used           : %d\n";
extern const char lbl_8039E304[] = "update         : %d\n";
extern const char lbl_8039E31C[] = "miss_gp        : %d\n";
extern const char lbl_8039E334[] = "title_id       : %d\n";
extern const char lbl_8039E34C[] = "title_param    : %d\n";
extern const char lbl_8039E364[] = "title_name     : %d\n";
extern const char lbl_8039E37C[] = "chara          : %d\n";
extern const char lbl_8039E394[] = "kart           : %d\n";
extern const char lbl_8039E3AC[] = "camera_use     : %d\n";
extern const char lbl_8039E3C4[] = "in_flag        : %d\n";
extern const char lbl_8039E3DC[] = "location       : %d\n";
extern const char lbl_8039E3F4[] = "coin_milage    : %d\n";
extern const char lbl_8039E40C[] = "last_get_item  : %d\n";
extern const char lbl_8039E424[] = "itempack       : %d, %d, %d\n";
extern const char lbl_8039E444[] = "所持アイテム数 : %d\n";
extern const char lbl_8039E45C[] = "保存アイテム数 : %d\n";
extern const char lbl_8039E474[] = "results(stage%02d) : %d, %d, %d\n";
extern const char lbl_8039E498[] = "ghost[%d][%02d] - win : %d - %d\n";
extern const char lbl_8039E4BC[] = "MilageMax!! - game/card2.cpp %d\n";
extern const char lbl_8039E4E0[] = "GetMilageItem: %d - game/card2.cpp %d\n";
#pragma force_active reset
extern int isJapanese(void);
extern char *strcpy(char *, const char *);
extern int rand(void);
extern const char *g_defaultPlayerNames[][2];
extern PlayerData g_playerData;
extern int g_roundIndex;
extern void CardReward_RollRandomItem(void);
extern void CardReward_Pick(int, int);
extern int CardReward_GetItem(void);
extern int CoinMilestone_FindIndex(int);
extern CoinMilestone *CoinMilestone_Get(int);
extern int CardReward_PickForCategory(int);
extern int CardReward_GetPicked(void);
extern void DebugPrintf(const char *, ...);

static inline int RollRareItem(void) {
    return (rand() % 20 == 0) ? 1 : 0;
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
    const ConstructPool *pool = (const ConstructPool *)PlayerData_GrantItem_rodata_8039C718;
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

}
