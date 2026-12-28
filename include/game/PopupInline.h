#ifndef GAME_POPUPINLINE_H
#define GAME_POPUPINLINE_H

/* Small accessors of the two-choice popup (ChoicePanel), for its own inline
 * code and for the result scenes. */

#include "game/types/ChoicePanel.h"
#include "game/types/PopupInfo.h"
#include "game/types/TextManager.h"

static inline PopupInfo *PopupInfo_Get(int k) {
    return &g_popupInfoByLang[isEnglishVersion()][k];
}

static inline void PopupText_SetCol(TextManager *t, unsigned int c) {
    t->color = c;
}

static inline int Popup_CountIdle(ChoicePanel *o) {
    int cnt = 0;
    Sprite **it;
    for (it = o->sprites.begin(); it != o->sprites.end(); ++it) {
        if (!(*it)->IsRunning()) cnt++;
    }
    return cnt;
}

#endif /* GAME_POPUPINLINE_H */
