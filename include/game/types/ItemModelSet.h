#ifndef GAME_TYPES_ITEMMODELSET_H
#define GAME_TYPES_ITEMMODELSET_H

#include "game/types/clNormal3D.h"

/* The item-box model set g_itemModelSet owns: up to 30 models per item
 * list (three lists, chosen by service mode) plus one box model per list.
 * ItemModelSet_GetInstance and ItemModelSet_Destroy each define the inline
 * member they use (game/ModelBank.cpp). */
struct ItemModelSet {
    clNormal3D *objs[3][30];
    clNormal3D *extra[3];
    inline ItemModelSet();
    inline ~ItemModelSet();
};

#endif /* GAME_TYPES_ITEMMODELSET_H */
