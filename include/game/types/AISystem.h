#ifndef GAME_TYPES_AISYSTEM_H
#define GAME_TYPES_AISYSTEM_H

#include "game/types/clObjCollChecker.h"
#include "game/types/PathManager.h"

struct AISystem {
    unsigned char data[0x4];
    AISystem(PathManager *path, clObjCollChecker *coll, int flag);
};

#endif /* GAME_TYPES_AISYSTEM_H */
