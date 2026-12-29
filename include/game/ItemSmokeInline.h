#ifndef GAME_ITEMSMOKEINLINE_H
#define GAME_ITEMSMOKEINLINE_H

#include "game/DrawEffectPool.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectScatter.h"

/* `count` pieces of growing smoke thrown out from the item, hidden from the
 * first-person view of the kart it was aimed at. */
static inline void Item_SmokeBurst(int count, ItemObject *&item,
                                   float low, float high, int size, int kind, ItemWorkCommon *&work, float r, float g, float b)
{
    for (int i = 0; i < count; i++) {
        DrawEffect *piece = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (piece) {
            DrawEffect_ThrowFrom(piece, &item->position, 0.6f, low, high);
            DrawEffect_SetSmoke(piece, size, kind, work->target, r, g, b, SMOKE_FULL);
        }
    }
}

#endif /* GAME_ITEMSMOKEINLINE_H */
