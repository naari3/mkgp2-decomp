#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/size_t.h"
#include "game/singleton.h"
/* --- owned .rodata 0x8035C240..0x8035C678 (tools/own_data.py) --- */
#pragma force_active on
extern const char CoinSystem_Init_rodata_8035C240[1080] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 0, 109, 97, 114, 105, 111, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 107, 95, 107, 105, 114, 97, 49, 51, 46, 100, 97, 116, 0, 0, 0, 0 };
#pragma force_active reset
/* CoinSystem_Init (0x8013A778): C++ with compiler-emitted exception data
 * (-Cpp_exceptions on). The three CoinNormal models are `new`ed, so the
 * extab carries the operator delete cleanups. TU renames (see
 * tools/extab_user_renames.json): CoinNormal ctor -> clNormal3D_Construct,
 * CoinNormal dtor -> Object_DtorWithGXSync.
 * The row fill walks rows by byte offset alongside the spawn cursor; the
 * cursor is seeded before the for statement, and its declaration order
 * (i, offset, cursor) and increment order fix the register assignment.
 */
/* TU-local observed ownership and coin-row layouts. */
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
struct CoinNormal {
    unsigned char opaque[0x5c];
    CoinNormal(const char *, int);
    ~CoinNormal();
};
struct CoinSpawn { float x, y, z; unsigned int flags; };
struct CoinColumn { float first; unsigned char rest[12]; };
struct CoinRow {
    int mode;
    float x, y, z;
    int owner, count, state;
    float timer;
    unsigned char opaque20[0x14];
    float scale;
    unsigned char opaque38[0x34];
    int field6c;
    CoinColumn columns[5];
};
struct CoinProgress { unsigned char opaque[0x18]; int coins, coinGoal; };
extern "C" {
extern CoinNormal *lbl_806D1528, *lbl_806D152C, *lbl_806D1530;
extern CoinRow *lbl_806D1534;
extern int lbl_806D1538, CoinSystem_bss_806D153C, CoinSystem_bss_806D1540, CoinSystem_bss_806D1544;
extern unsigned char lbl_806D1548[8];
extern void *lbl_806D10A0;
extern int g_coinsCollectedBySlot[4];
extern const float lbl_806D73E8, lbl_806D7440;
unsigned char IsCardValid(void);
CoinSpawn *GetCoinSpawnTable(void);
unsigned char IsSpawnTableTerminator(const CoinSpawn *);
void MemoryManager_Free(void *);
void *FUN_8003b120(unsigned long);
void clNormal3D_SetFlags(CoinNormal *, unsigned int, void *);
void *Archive_GetRootJObj(CoinNormal *);
void HSD_JObjSetFlags(void *, unsigned int);
void RankLog_UpdateTechnicalFlag(void *, int);
unsigned char Terrain_GetGroundHeight(float *, float *, float *, unsigned int *);
CoinProgress *RoundResult_GetInstance(void);
}
static inline void CoinCleanup()
{
    if (lbl_806D1528) delete lbl_806D1528;
    if (lbl_806D152C) delete lbl_806D152C;
    if (lbl_806D1530) delete lbl_806D1530;
    if (lbl_806D1534) MemoryManager_Free(lbl_806D1534);
    lbl_806D1528 = 0; lbl_806D152C = 0; lbl_806D1530 = 0;
    lbl_806D1534 = 0; lbl_806D1538 = 0;
}
static inline void *CoinRankLog()
{
    return SINGLETON_INSTANCE(lbl_806D10A0);
}
static inline void CoinFill(CoinSpawn *table, int mode)
{
        int i;
        int offset;
        CoinSpawn *cursor;
        cursor = table;
        for (i = 0, offset = i; i < lbl_806D1538;
             ++cursor, offset += sizeof(CoinRow), ++i) {
            float height;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->x = cursor->x;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->y = cursor->y;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->z = cursor->z;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->mode = mode;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->state = 0;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->owner = 0;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->field6c = 0;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->count = -1;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->timer = lbl_806D73E8;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->scale = lbl_806D73E8;
            if ((cursor->flags & 1) && Terrain_GetGroundHeight(
                &((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->x, &height, 0, 0)) {
                ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->y = height;
            }
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->columns[0].first = lbl_806D7440;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->columns[1].first = lbl_806D7440;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->columns[2].first = lbl_806D7440;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->columns[3].first = lbl_806D7440;
            ((CoinRow *)((unsigned char *)lbl_806D1534 + offset))->columns[4].first = lbl_806D7440;
        }
}
extern "C" int CoinSystem_Init(CoinSpawn *table, int mode)
{
    const char *assets = CoinSystem_Init_rodata_8035C240;
    if (lbl_806D1538 != 0) CoinCleanup();
    if (mode == 0) goto fail;
    if (!IsCardValid()) mode = 1;
    lbl_806D1548[0] = 0;
    g_coinsCollectedBySlot[0] = 0; g_coinsCollectedBySlot[1] = 0;
    g_coinsCollectedBySlot[2] = 0; g_coinsCollectedBySlot[3] = 0;
    lbl_806D1528 = new CoinNormal(assets + 0x408, 1);
    lbl_806D152C = new CoinNormal(assets + 0x418, 1);
    lbl_806D1530 = new CoinNormal(assets + 0x428, 1);
    if (!lbl_806D1528 || !lbl_806D152C || !lbl_806D1530) goto fail;
    clNormal3D_SetFlags(lbl_806D1528, 0x40000000, 0);
    clNormal3D_SetFlags(lbl_806D152C, 0x40000000, 0);
    HSD_JObjSetFlags(Archive_GetRootJObj(lbl_806D1530), 0x200);
    if (!table) table = GetCoinSpawnTable();
    if (!table) goto fail;
    {
        CoinSpawn *cursor = table;
        lbl_806D1538 = 0;
        while (!IsSpawnTableTerminator(cursor)) {
            ++lbl_806D1538;
            ++cursor;
        }
    }
    if (lbl_806D1538 == 0) goto fail;
    {
        void *log = CoinRankLog();
        if (log) RankLog_UpdateTechnicalFlag(log, lbl_806D1538);
    }
    lbl_806D1534 = (CoinRow *)FUN_8003b120(lbl_806D1538 * sizeof(CoinRow));
    if (!lbl_806D1534) goto fail;
    CoinFill(table, mode);
    CoinSystem_bss_806D153C = 0; CoinSystem_bss_806D1540 = 0; CoinSystem_bss_806D1544 = 0;
    {
        CoinProgress *progress = RoundResult_GetInstance();
        progress->coinGoal = 0;
        progress->coins = 0;
        int count = lbl_806D1538;
        RoundResult_GetInstance()->coinGoal = count;
    }
    return 1;
fail:
    CoinCleanup();
    return 0;
}
#pragma cplusplus off
