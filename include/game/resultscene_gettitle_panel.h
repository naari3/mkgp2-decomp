#ifndef GAME_RESULTSCENE_GETTITLE_PANEL_H
#define GAME_RESULTSCENE_GETTITLE_PANEL_H

#include "game/ChoicePanelInline.h"
#include "game/resultscene_shared.h"

/*
 * The functions of the title-result screen that the original kept in a
 * header: clCSPartsGetTitle::Finish and the whole ChoicePanel (included by
 * game/resultscene/resultscene_nm1.cpp after game/resultscene_shared.h).
 *
 * What shows it: the unit is compiled with -inline deferred and -sym on, and
 * its .text has these functions in a group of their own behind the .cpp's,
 * while their exception tables are generated right behind the function that
 * first names each (Finish through the class's table, ChoicePanel::Draw
 * behind clCSPartsGetTitle::Draw, ChoicePanel::Update and what it calls
 * behind clCSPartsGetTitle::Update, the constructor and destructor behind
 * the detail screen's). That is how inline functions of an included file
 * are generated. The other users of the panel (clFlowEntry, clMnCardT01,
 * the continue screens ...) come later in the link and call this copy.
 */

inline void clCSPartsGetTitle::Finish() { delete this; }

#endif /* GAME_RESULTSCENE_GETTITLE_PANEL_H */
