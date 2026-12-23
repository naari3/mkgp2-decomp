#ifndef GAME_TYPES_AISYSTEM_H
#define GAME_TYPES_AISYSTEM_H

#include "game/types/clObjCollChecker.h"
#include "game/types/PathManager.h"
extern "C" void MemoryManager_TimedFree(void *p);

class clEnemyThinkBoxInterface;

/* Holds the think box ThinkBox_Create made; frees it with
 * MemoryManager_TimedFree (AISystemBox_Dtor), not through its table. */
struct AISystemBox {
    clEnemyThinkBoxInterface *p;
    AISystemBox() : p(0) {}
    ~AISystemBox() { MemoryManager_TimedFree(p); }
    void reset(clEnemyThinkBoxInterface *q) {
        if (p != q) {
            MemoryManager_TimedFree(p);
            p = q;
        }
    }
};

/* The CPU kart system (ThinkBoxCreate.cpp): AI_SystemInit is the
 * constructor, ~AISystem (AI_SystemDtor) the destructor, RankingMgr_UpdatePositions
 * the per-frame update. The karts and pair records it drives are globals
 * (Read_U32, g_aiPairRecords). */
struct AISystem {
    AISystemBox box;
    AISystem(PathManager *path, clObjCollChecker *coll, int flag);
    ~AISystem();
};

#endif /* GAME_TYPES_AISYSTEM_H */
