#ifndef GAME_FIGURESLOTPRIVATE_H
#define GAME_FIGURESLOTPRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/types/size_t.h"
/* What clFlowCup::TickSlot, which animates one cup icon, needs: clFlowCup and
 * the icon table g_cupIconIds. */
extern "C++" {
#include "game/types/operator_new.h"
}
#include "game/types/Sprite.h"
#include "game/types/clFlowCup.h"
extern "C" {
extern CupIcon g_cupIconIds[];
}
#endif
