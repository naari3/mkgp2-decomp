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

#endif /* GAME_POPUPINLINE_H */
