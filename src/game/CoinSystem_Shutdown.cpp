/*
 * 0x8013A6F8..0x8013A778: coin system shutdown.
 */
#pragma cplusplus on

#include "game/types/ModelPair.h"

/* TOP-END */

extern "C" {
void MemoryManager_Free(void *p);
void Object_DtorWithGXSync(void *o, int flag);
extern void *g_itemCoinModel;
extern void *g_marioCoinModel;
extern void *g_coinSparkleModel;
extern void *g_coinRows;
extern int g_coinRowCount;
void CoinSystem_Shutdown(void);

}


extern "C" void CoinSystem_Shutdown(void)
{
    if (g_itemCoinModel) Object_DtorWithGXSync(g_itemCoinModel, 1);
    if (g_marioCoinModel) Object_DtorWithGXSync(g_marioCoinModel, 1);
    if (g_coinSparkleModel) Object_DtorWithGXSync(g_coinSparkleModel, 1);
    if (g_coinRows) MemoryManager_Free(g_coinRows);
    g_itemCoinModel = 0;
    g_marioCoinModel = 0;
    g_coinSparkleModel = 0;
    g_coinRows = 0;
    g_coinRowCount = 0;
}

