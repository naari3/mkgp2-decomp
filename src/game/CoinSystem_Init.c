#include "game/types/c_region.h"
C_REGION_BEGIN
#include "game/types/size_t.h"
#include "game/singleton.h"
/* --- owned .rodata 0x8035C240..0x8035C678 (tools/own_data.py) --- */
extern const char CoinSystem_Init_rodata_8035C240[1080] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 105, 116, 101, 109, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 0, 109, 97, 114, 105, 111, 95, 99, 111, 105, 110, 46, 100, 97, 116, 0, 0, 107, 95, 107, 105, 114, 97, 49, 51, 46, 100, 97, 116, 0, 0, 0, 0 };
/* CoinSystem_Init (0x8013A778): C++ with compiler-emitted exception data
 * (-Cpp_exceptions on). The three clNormal3D models are `new`ed, so the
 * extab carries the operator delete cleanups.
 * The row fill walks rows by byte offset alongside the spawn cursor; the
 * cursor is seeded before the for statement, and its declaration order
 * (i, offset, cursor) and increment order fix the register assignment.
 */
/* TU-local observed ownership and coin-row layouts. */
C_REGION_END
#pragma cplusplus on
void *operator new(size_t);
void operator delete(void *);
#include "game/types/clNormal3D.h"
#include "game/types/CoinSpawn.h"
#include "game/types/Coin.h"
#include "game/types/RoundResult.h"
extern "C" {
extern clNormal3D *g_itemCoinModel, *g_marioCoinModel, *g_coinSparkleModel;
extern Coin *g_coinRows;
extern int g_coinRowCount, g_coinSparkDelay, g_coinSparkAngleIdx, g_coinSparkYIdx;
extern unsigned char lbl_806D1548[8];
extern void *g_rankLog;
extern int g_coinsCollectedBySlot[4];
extern const float lbl_806D73E8, lbl_806D7440;
unsigned char IsCardValid(void);
CoinSpawn *GetCoinSpawnTable(void);
unsigned char IsSpawnTableTerminator(const CoinSpawn *);
void MemoryManager_Free(void *);
void *AllocArray(unsigned long);
void clNormal3D_SetFlags(clNormal3D *, unsigned int, void *);
void *Archive_GetRootJObj(clNormal3D *);
void HSD_JObjSetFlags(void *, unsigned int);
void RankLog_UpdateTechnicalFlag(void *, int);
unsigned char Terrain_GetGroundHeight(float *, float *, float *, unsigned int *);
}
static inline void CoinCleanup()
{
    if (g_itemCoinModel) delete g_itemCoinModel;
    if (g_marioCoinModel) delete g_marioCoinModel;
    if (g_coinSparkleModel) delete g_coinSparkleModel;
    if (g_coinRows) MemoryManager_Free(g_coinRows);
    g_itemCoinModel = 0; g_marioCoinModel = 0; g_coinSparkleModel = 0;
    g_coinRows = 0; g_coinRowCount = 0;
}
static inline void *CoinRankLog()
{
    return SINGLETON_INSTANCE(g_rankLog);
}
static inline void CoinFill(CoinSpawn *table, int mode)
{
        int i;
        int offset;
        CoinSpawn *cursor;
        cursor = table;
        for (i = 0, offset = i; i < g_coinRowCount;
             ++cursor, offset += sizeof(Coin), ++i) {
            float height;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.x = cursor->x;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.y = cursor->y;
            ((Coin *)((unsigned char *)g_coinRows + offset))->pos.z = cursor->z;
            ((Coin *)((unsigned char *)g_coinRows + offset))->mode = mode;
            ((Coin *)((unsigned char *)g_coinRows + offset))->state = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->owner = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->field6C = 0;
            ((Coin *)((unsigned char *)g_coinRows + offset))->count = -1;
            ((Coin *)((unsigned char *)g_coinRows + offset))->timer = lbl_806D73E8;
            ((Coin *)((unsigned char *)g_coinRows + offset))->scale = lbl_806D73E8;
            if ((cursor->flags & 1) && Terrain_GetGroundHeight(
                &((Coin *)((unsigned char *)g_coinRows + offset))->pos.x, &height, 0, 0)) {
                ((Coin *)((unsigned char *)g_coinRows + offset))->pos.y = height;
            }
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[0].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[1].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[2].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[3].life = lbl_806D7440;
            ((Coin *)((unsigned char *)g_coinRows + offset))->sparks[4].life = lbl_806D7440;
        }
}
extern "C" int CoinSystem_Init(CoinSpawn *table, int mode)
{
    const char *assets = CoinSystem_Init_rodata_8035C240;
    if (g_coinRowCount != 0) CoinCleanup();
    if (mode == 0) goto fail;
    if (!IsCardValid()) mode = 1;
    lbl_806D1548[0] = 0;
    g_coinsCollectedBySlot[0] = 0; g_coinsCollectedBySlot[1] = 0;
    g_coinsCollectedBySlot[2] = 0; g_coinsCollectedBySlot[3] = 0;
    g_itemCoinModel = new clNormal3D(assets + 0x408, 1);
    g_marioCoinModel = new clNormal3D(assets + 0x418, 1);
    g_coinSparkleModel = new clNormal3D(assets + 0x428, 1);
    if (!g_itemCoinModel || !g_marioCoinModel || !g_coinSparkleModel) goto fail;
    clNormal3D_SetFlags(g_itemCoinModel, 0x40000000, 0);
    clNormal3D_SetFlags(g_marioCoinModel, 0x40000000, 0);
    HSD_JObjSetFlags(Archive_GetRootJObj(g_coinSparkleModel), 0x200);
    if (!table) table = GetCoinSpawnTable();
    if (!table) goto fail;
    {
        CoinSpawn *cursor = table;
        g_coinRowCount = 0;
        while (!IsSpawnTableTerminator(cursor)) {
            ++g_coinRowCount;
            ++cursor;
        }
    }
    if (g_coinRowCount == 0) goto fail;
    {
        void *log = CoinRankLog();
        if (log) RankLog_UpdateTechnicalFlag(log, g_coinRowCount);
    }
    g_coinRows = (Coin *)AllocArray(g_coinRowCount * sizeof(Coin));
    if (!g_coinRows) goto fail;
    CoinFill(table, mode);
    g_coinSparkDelay = 0; g_coinSparkAngleIdx = 0; g_coinSparkYIdx = 0;
    {
        RoundResult *progress = RoundResult_GetInstance();
        progress->coinGoal = 0;
        progress->coins = 0;
        int count = g_coinRowCount;
        RoundResult_GetInstance()->coinGoal = count;
    }
    return 1;
fail:
    CoinCleanup();
    return 0;
}
