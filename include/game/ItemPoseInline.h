#ifndef GAME_ITEMPOSEINLINE_H
#define GAME_ITEMPOSEINLINE_H

/* An item's 3D model as the menus show it. In its own header so that only
 * its users carry the inline. */

#include "game/DegToRad.h"
#include "game/types/clCSModel.h"
#include "game/types/stCSItemData.h"

/* Places, turns and sizes the item's model by its row of the display table
 * (Item_GetDisplayXform), `size` times the table's units. */
static inline void Item_PoseModel(clCSModel *&model, stCSItemData *&pose, float size)
{
    model->SetPos(size * pose->pos.x, size * pose->pos.y, size * pose->pos.z);
    model->SetRotation(MTXDegToRad(pose->rot.x), MTXDegToRad(pose->rot.y), MTXDegToRad(pose->rot.z));
    float scale = size * pose->scale;
    model->SetScale(scale, scale, scale);
}

#endif /* GAME_ITEMPOSEINLINE_H */
