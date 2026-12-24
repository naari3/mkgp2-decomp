#ifndef GAME_SCENE_80163C68_PRIVATE_H
#define GAME_SCENE_80163C68_PRIVATE_H

// This caller passes the full integer alpha, before the callee narrows it.
#define DebugDraw_ScreenFill fn_80181790_ByteAlphaDeclaration
#include "game/DemoKartScene.h"
#include "game/clItemBoxManager.h"
#include "game/types/clItemBoxManager.h"
#include "game/LakituStart.h"
#include "game/LapBanner.h"
#include "game/Scene3D.h"
#undef DebugDraw_ScreenFill

extern "C" {
extern class clCarObject *g_carObjects[4];
extern struct ItemSelect *g_itemSelects[4];
extern struct clScreenEffect *g_screenEffect;
extern int g_totalLaps;
extern int g_currentLap;
void Jyugemu_Flag_Render(void *);
void Jyugemu_ReverseFlag_Render(void *);
void AISystem_RenderAll(void *, int);
void CollisionMgr_Render(void *);
void SoundDirection_DebugDraw();
struct KartDriver *GetKartSlotKartVariant(int);
void KartItem_TriggerStateAction(struct KartDriver *);
int KartItem_IsAtStartSlot(struct KartDriver *);
void CoinRows_DrawTimed();
#include "game/TransitionEffect.h"
void ItemSelect_DrawUIHelperIfActive(void *);
void HSD_LObjDeleteCurrentAll(int);
void DebugDraw_ScreenFill(clCamera *, int, int, int, int, int, float);
}

static inline clItemBoxManager *BoxManager() { return g_itemBoxManager == 0 ? 0 : g_itemBoxManager; }
static inline struct clScreenEffect *Transition() { return g_screenEffect == 0 ? 0 : g_screenEffect; }

#endif
