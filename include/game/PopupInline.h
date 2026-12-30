#ifndef GAME_POPUPINLINE_H
#define GAME_POPUPINLINE_H

/* Small accessors of the two-choice popup (ChoicePanel), for its own inline
 * code and for the result scenes. */

#include "game/BootDispatcher.h"
#include "game/types/PopupInfo.h"

/* The popups by language (resultscene/resultscene_nm1.cpp). */
extern "C" PopupInfo *g_popupInfoByLang[2];

static inline PopupInfo *PopupInfo_Get(int id) {
    return &g_popupInfoByLang[isEnglishVersion()][id];
}

#endif /* GAME_POPUPINLINE_H */
