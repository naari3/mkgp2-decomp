#ifndef GAME_FIGURESLOTPRIVATE_H
#define GAME_FIGURESLOTPRIVATE_H
#include "game/types/size_t.h"
/* Observed Sprite and clFlowCup ABI; compatible with clFlowCup.c. */
void* operator new(size_t);
void operator delete(void*) throw();
#include "game/types/Sprite.h"
struct FigureSlot { int state,phase,ticks; Sprite* sprite; };
struct FigureSlotView {
    char pad00[0x20]; FigureSlot slots[9];
    char padb0[0x118-0xb0]; unsigned char second;
    char pad119[0x154-0x119]; unsigned char unlock0,unlock1;
};
struct FigurePosition { short label,sub; float x,y; };
extern "C" {
extern FigurePosition g_cupIconIds[];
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
