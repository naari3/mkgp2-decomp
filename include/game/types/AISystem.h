#ifndef GAME_TYPES_AISYSTEM_H
#define GAME_TYPES_AISYSTEM_H

#include "game/types/clObjCollChecker.h"
#include "game/PathManager.h"
extern "C++" {
#include <memory>
}

class clEnemyThinkBoxInterface;
class clEnemyThink;

extern "C" {
extern clEnemyThink *g_enemyThinks[8]; /* clEnemyThinkBox.cpp */
}

/* The CPU kart system (clEnemyThinkBox.cpp): the constructor and
 * destructor, the per-frame Update and the debug RenderAll. The karts and pair records it drives are globals
 * (g_enemyThinks, g_aiPairRecords). */
struct clEnemyThinkManager {
    /* The think box ThinkBox_Create made. */
    std::auto_ptr<clEnemyThinkBoxInterface> box;
    clEnemyThinkManager(PathManager *path, clObjCollChecker *coll, int flag);
    ~clEnemyThinkManager();
    void RenderAll(int context);
    void Update();
    void UpdateAll();
    void UpdateKart(int i);
    clEnemyThinkBoxInterface *GetThinkBox();
};

#endif /* GAME_TYPES_AISYSTEM_H */
