#ifndef GAME_TYPES_AISYSTEM_H
#define GAME_TYPES_AISYSTEM_H

#include "game/types/clObjCollChecker.h"
#include "game/types/PathManager.h"
extern "C++" {
#include <memory>
}

class clEnemyThinkBoxInterface;

/* The CPU kart system (clEnemyThinkBox.cpp): AI_SystemInit is the
 * constructor, ~AISystem (AI_SystemDtor) the destructor, RankingMgr_UpdatePositions
 * the per-frame update. The karts and pair records it drives are globals
 * (Read_U32, g_aiPairRecords). */
struct AISystem {
    /* The think box ThinkBox_Create made. */
    std::auto_ptr<clEnemyThinkBoxInterface> box;
    AISystem(PathManager *path, clObjCollChecker *coll, int flag);
    ~AISystem();
};

#endif /* GAME_TYPES_AISYSTEM_H */
