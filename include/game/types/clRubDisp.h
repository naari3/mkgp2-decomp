#ifndef GAME_TYPES_CLRUBDISP_H
#define GAME_TYPES_CLRUBDISP_H

#include "game/types/VHolder.h"

struct clRubMark;
struct clRubBack;

/* The item roulette banner, KartDriver::rubDisp (ItemBanner.cpp): the item
 * icon and its flash behind it. */
struct clRubDisp {
    virtual ~clRubDisp();
    VHolder<clRubMark> icon;
    VHolder<clRubBack> flash;
    clRubDisp();
    void Update();
    void Show(int item);
};

#endif /* GAME_TYPES_CLRUBDISP_H */
