#ifndef GAME_FIGURESLOTPRIVATE_H
#define GAME_FIGURESLOTPRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/types/size_t.h"
/* FigureSlot_Tick: one cup icon of clFlowCup. */
extern "C++" {
void* operator new(size_t);
void operator delete(void*) throw();
}
#include "game/types/Sprite.h"
#include "game/types/clFlowCup.h"
extern "C" {
extern CupIcon g_cupIconIds[];
}
#endif
