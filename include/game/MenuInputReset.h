#ifndef GAME_MENUINPUTRESET_H
#define GAME_MENUINPUTRESET_H

#include "game/types/clMenuInput.h"
#include "game/StrPcbDevice.h"

/* The menu input made on first use, and the steering board told to let the
 * wheel go: what clFlow, clFlowTitle and clCGameKP do between two screens. */
static inline void MenuInput_CreateNeutral() {
    if (teSingleton<clMenuInput>::GetInstance() == 0) {
        new clMenuInput;
    }
    StrPcb_GetInstance()->ForceRunNeutral();
    StrPcb_GetInstance()->ResetCommandsNeutral(1);
}

/* Switches the menu input off if there is one. */
static inline void MenuInput_Disable() {
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    }
}

static inline void MenuInput_Enable() {
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
}

#endif /* GAME_MENUINPUTRESET_H */
