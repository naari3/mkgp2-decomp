#ifndef GAME_SCENE_8016234C_PRIVATE_H
#define GAME_SCENE_8016234C_PRIVATE_H

/* Declarations for clCSSceneNextRace.cpp (next-race scene and its credit panel). */
extern "C" {
void clCSPartsYNWindow_SetTimer(void *, int);
int CreditMgr_GetCreditCount(int);
int CreditMgr_GetCoinsPerCredit(int);
void CreditMgr_SetActiveSlot(int);
#include "game/types/BackupData.h"
extern BackupData lbl_80598A60;
}
struct ItemTransform162 { float x, y, z, scale; };
extern "C" {
extern const float lbl_806D8880, lbl_806D8884, lbl_806D8888, lbl_806D888C, lbl_806D8890, lbl_806D8894;
extern const float lbl_806D8898, lbl_806D889C, lbl_806D88A0, lbl_806D88A4;
extern const char lbl_806D88A8[8];
extern const float lbl_806D88B0, lbl_806D88B4, lbl_806D88B8, lbl_806D88BC;
extern const float lbl_806D88C0, lbl_806D88C4, lbl_806D88C8;
int fn_8013BEF4(int, int, int);
const char *fn_8013C100(int, int, int);
const char *fn_8013C204(int, int);
int Item_GetDescriptorField8(int);
int Item_GetDescriptorFieldC(int);
ItemTransform162 *fn_8013BEC8(int);
int Item_GetDescriptorField0(int, int);
int GetTextureByIdAndLang(int, int);
int Item_GetLocalizedName(int);
#ifdef __MWERKS__
void Draw2D_SpriteAlpha(int, int, int, float, float, float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteAlpha(int, int, float, float, float, int);
static inline void fn_801695E0_Reordered(int a0, int a1, int a2, float a3, float a4, float a5) { Draw2D_SpriteAlpha(a0, a1, a3, a4, a5, a2); }
#define Draw2D_SpriteAlpha fn_801695E0_Reordered
#endif
#ifdef __MWERKS__
void Draw2D_Sprite(int, int, int, float, float);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_Sprite(int, int, float, float, int);
static inline void fn_801698B4_Reordered(int a0, int a1, int a2, float a3, float a4) { Draw2D_Sprite(a0, a1, a3, a4, a2); }
#define Draw2D_Sprite fn_801698B4_Reordered
#endif
void Draw2D_TextF1Alpha(int, const char *, float, float, float, ...);
void Draw2D_TextF0Alpha(int, int, float, float, float, ...);
void Draw2D_TextF0RGBA(int, int, float, float, float, float, float, float, ...);
void SetRumbleOutput(int, int);
void RumbleUpdate();
}

#endif
