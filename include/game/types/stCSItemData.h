#ifndef GAME_TYPES_SHOWXFORM_H
#define GAME_TYPES_SHOWXFORM_H

#include "game/types/Vec.h"

/* How an item model is placed when a menu shows it: translation, rotation
 * (degrees) and scale. The name is the original's: the placement editor in
 * clCSSceneTest.cpp prints its table as
 * `static const stCSItemData CSData_ItemData[ SI_END ] = {`. */
typedef struct stCSItemData {
    Vec pos;
    Vec rot;
    float scale;
} stCSItemData;

#endif /* GAME_TYPES_SHOWXFORM_H */
