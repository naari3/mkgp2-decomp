#ifndef GAME_CHOICEPANELCLASS_H
#define GAME_CHOICEPANELCLASS_H

/* What a unit that owns a yes/no panel includes first: the panel as the
 * class it is (std::vector lists, owning sprite slots), so that
 * game/ChoicePanelInline.h can follow the unit's own headers.
 *
 * TextManager comes here with its inline destructor on purpose. A header
 * included later may define TEXTMANAGER_EXTERN_DTOR (game/FlowScene.h does);
 * the panel's destructor is then estimated at 502 and expanded into its
 * caller, where the target calls it (513 with the inline destructor;
 * docs/thread_tips.md, "Where a function lands in a -sym on unit"). */
#include <vector>
#define CHOICEPANEL_INLINE
struct Sprite;
#include "game/types/TextManager.h"
#define CHOICEPANEL_SPRITE_LIST std::vector<Sprite *>
#define CHOICEPANEL_TEXT_LIST std::vector<TextManager *>
#define RESULTSCENE_INLINE_SPRITE_HOLDER
#include "game/types/SpriteHolder.h"
#define CHOICEPANEL_PART SpriteHolder

#endif /* GAME_CHOICEPANELCLASS_H */
