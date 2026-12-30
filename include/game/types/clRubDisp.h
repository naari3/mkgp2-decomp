#ifndef GAME_TYPES_CLRUBDISP_H
#define GAME_TYPES_CLRUBDISP_H

extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

struct clRubMark;
struct clRubBack;

/* The item roulette banner, KartDriver::rubDisp (clRubDisp.cpp): "hit the
 * rival" with the item's name, and the burst behind them. */
struct clRubDisp {
    virtual ~clRubDisp();
    std::auto_ptr<clRubMark> icon;
    std::auto_ptr<clRubBack> flash;
    clRubDisp();
    void Update();
    void Show(int item);
};

#endif /* GAME_TYPES_CLRUBDISP_H */
