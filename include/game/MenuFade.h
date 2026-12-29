#ifndef GAME_MENUFADE_H
#define GAME_MENUFADE_H

#include <memory>
#include "game/types/clCounters.h"
#include "game/types/ResCtrl.h"

/* The black fade over the screen, one step a frame. */
static inline void DrawFade(std::auto_ptr<clIntCounter> &fade) {
    ResCtrl ctrl;
    unsigned char a = fade->Value();
    ctrl.FillScreen();
    ctrl.SetColor(a);
    ctrl.DrawOnce(7);
    fade->Step();
}

#endif /* GAME_MENUFADE_H */
