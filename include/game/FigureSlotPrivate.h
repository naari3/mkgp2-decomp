#ifndef GAME_FIGURESLOTPRIVATE_H
#define GAME_FIGURESLOTPRIVATE_H
#include "game/types/size_t.h"
/* FigureSlot_Tick: one cup icon of clFlowCup. */
void* operator new(size_t);
void operator delete(void*) throw();
#include "game/types/Sprite.h"
#include "game/types/clFlowCup.h"
extern "C" {
extern CupIcon g_cupIconIds[];
unsigned char Sprite_AdvanceAnim(Sprite*,float);
void Sprite_SetupAnim(Sprite*,int,int,int);
void SpriteAnim_Preload(Sprite*);
void SpriteAnim_SetFlag(Sprite*,int);
}
#endif
