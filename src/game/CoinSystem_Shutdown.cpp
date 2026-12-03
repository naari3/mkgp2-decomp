/*
 * 0x8013A6F8..0x8013A778: coin system shutdown.
 */

#include "game/types/ModelPair.h"
#include "game/types/clNormal3D.h"

/* TOP-END */

extern "C" {
void MemoryManager_Free(void *p);
extern clNormal3D *g_itemCoinModel;
extern clNormal3D *g_marioCoinModel;
extern clNormal3D *g_coinSparkleModel;
extern void *g_coinRows;
extern int g_coinRowCount;
void CoinSystem_Shutdown(void);

}


extern "C" void CoinSystem_Shutdown(void)
{
    if (g_itemCoinModel) delete g_itemCoinModel;
    if (g_marioCoinModel) delete g_marioCoinModel;
    if (g_coinSparkleModel) delete g_coinSparkleModel;
    if (g_coinRows) MemoryManager_Free(g_coinRows);
    g_itemCoinModel = 0;
    g_marioCoinModel = 0;
    g_coinSparkleModel = 0;
    g_coinRows = 0;
    g_coinRowCount = 0;
}

