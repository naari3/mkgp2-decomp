#ifndef GAME_ITEMLAUNCHINLINE_H
#define GAME_ITEMLAUNCHINLINE_H

/* Throwing an item off the kart that holds it. In its own header so that
 * only its users carry the inline. */

#include "game/ItemFinish.h"
#include "game/types/ItemObject.h"
#include "game/Item.h"
#include "game/ItemStateInline.h"

/* Take the sprite off the kart's matrix and launch the item `distance`
 * ahead, bent by `bend`, from `origin` (0: the kart). */
inline void ItemObject::DetachAndLaunch(float distance, float bend, const Vec *origin)
{
    sprite.SetMatrixSourceEnabled(0);
    Item_InitLaunchFromKart(distance, bend, this, origin);
}

/* The holder chose to let the item go: show the sprite, clear the request
 * (`*launch`) and take the sprite off the kart's matrix. */
inline void ItemObject::LetGo(signed char *launch)
{
    sprite.animated = 1;
    *launch = 0;
    sprite.SetMatrixSourceEnabled(0);
}

/* The holder chose to throw: show the sprite, clear the request
 * (`*launch`), launch the item and go on to the next step. */
inline void ItemObject::Throw(signed char *launch, float distance, float bend, const Vec *origin)
{
    sprite.animated = 1;
    *launch = 0;
    DetachAndLaunch(distance, bend, origin);
    NextStep();
}

/* What the holder chose for the held item: throw it ahead or drop it. */
inline void ItemObject::ThrowOrDiscard(signed char *launch, float distance, float bend)
{
    switch (*launch) {
    case ITEM_LAUNCH_RELEASE:
        Throw(launch, distance, bend, 0);
        break;
    case ITEM_LAUNCH_DISCARD:
        Discard(launch);
        break;
    }
}

/* Launches the item, which is free of the kart already, and goes on to the
 * next step. */
inline void ItemObject::Launch(float distance, float bend, Vec &origin)
{
    Item_InitLaunchFromKart(distance, bend, this, &origin);
    NextStep();
}

#endif /* GAME_ITEMLAUNCHINLINE_H */
