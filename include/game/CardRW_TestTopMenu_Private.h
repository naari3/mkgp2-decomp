#ifndef GAME_CARDRW_TESTTOPMENU_PRIVATE_H
#define GAME_CARDRW_TESTTOPMENU_PRIVATE_H
#include "game/TestMenuPage.h"
struct CardRWStep {
    CardRWStepFn run;
    const char *name;
};
#endif
