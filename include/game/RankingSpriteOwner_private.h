#ifndef RANKING_SPRITE_OWNER_PRIVATE_H
#define RANKING_SPRITE_OWNER_PRIVATE_H

#include "game/FlowScene.h"
#include "dolphin/mtx.h"

extern "C++" {
#include <memory>
}
struct RankingPlacement {
    float x, y, z, start, field10, field14, rx, ry;
    float RankingPlacementY() const;
    float RankingPlacementZ() const;
};

#endif
