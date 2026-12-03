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
extern const float lbl_806D9C7C,lbl_806D9C80,lbl_806D9C70,lbl_806D9C84,lbl_806D9C88;
extern const float lbl_806D9C74,lbl_806D9C8C,lbl_806D9C90,lbl_806D9C94;
unsigned char Sprite_AdvanceAnim(Sprite*,float);
void Sprite_SetupAnim(Sprite*,int,int,int);
void Sprite_SetAnimParam(Sprite*,int,short);
void SpriteAnim_Preload(Sprite*);
void SpriteAnim_SetFlag(Sprite*,int);
void Sprite_Destroy(Sprite*,int);
}
#endif
