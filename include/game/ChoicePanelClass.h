#ifndef GAME_CHOICEPANELCLASS_H
#define GAME_CHOICEPANELCLASS_H

/* What a unit that owns a yes/no panel includes first: the panel as the
 * class it is (std::vector lists, owning sprite slots), so that
 * game/ChoicePanelInline.h can follow the unit's own headers.
 *
 * TextManager's destructor must be inline: with a declaration only, the
 * panel's destructor is estimated at 502 and expanded into its caller, where
 * the target calls it (513 with the inline destructor; docs/thread_tips.md,
 * "Where a function lands in a -sym on unit"). */
#include <vector>
struct Sprite;
#include "game/types/TextManager.h"
#include "game/types/SpriteHolder.h"
#define CHOICEPANEL_PART SpriteHolder

#endif /* GAME_CHOICEPANELCLASS_H */
