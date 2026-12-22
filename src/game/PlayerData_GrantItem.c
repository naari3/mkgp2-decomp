/*
 * PlayerData, 0x801D5D68..0x801D67F4: the coin mileage and counters, the
 * item grants with their message pool (.rodata 0x8039C718), and the course
 * progress marks. The PlayerData units from 0x801D4DC0 read the same pool,
 * so they are probably one file in the original; the GC/1.2.5n unit before
 * this one and PlayerData_Construct's typed view of the pool (PlayerData.c)
 * keep them apart for now.
 */
#include "game/types/PlayerData.h"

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
const float PlayerData_GrantItem_rodata_8039C718[255] = {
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
const int kItemBaseIdTable[121] = {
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
const UnlockRemap kItemUnlockRemap[3] = {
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
