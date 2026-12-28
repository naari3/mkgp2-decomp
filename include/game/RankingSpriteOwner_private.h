#ifndef RANKING_SPRITE_OWNER_PRIVATE_H
#define RANKING_SPRITE_OWNER_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/FlowScene.h"
#include "dolphin/mtx.h"

#include "game/types/Sprite.h"
#include "game/types/KartDriver.h"
#include "game/AIOwn.h"
extern "C++" {
#include <memory>
}
struct RankingPlacement {
    float x, y, z, start, field10, field14, rx, ry;
    float RankingPlacementY() const;
    float RankingPlacementZ() const;
};
#include "game/types/FadeTrack.h"

#endif
