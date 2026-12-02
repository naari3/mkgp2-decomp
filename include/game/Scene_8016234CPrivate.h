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
int Cup_GetSpriteResource(int, int, int);
const char *Course_GetName(int, int, int);
const char *Round_GetName(int, int);
int Item_GetDescriptorField8(int);
int Item_GetDescriptorFieldC(int);
ItemTransform162 *ItemClass_GetColor(int);
int Item_GetDescriptorField0(int, int);
int GetTextureByIdAndLang(int, int);
int Item_GetLocalizedName(int);
void Draw2D_SpriteAlpha(int, float, float, float, int, int);
void Draw2D_Sprite(int, float, float, int, int);
void Draw2D_TextF1Alpha(int, const char *, float, float, float, ...);
void Draw2D_TextF0Alpha(int, int, float, float, float, ...);
void Draw2D_TextF0RGBA(int, int, float, float, float, float, float, float, ...);
void SetRumbleOutput(int, int);
void RumbleUpdate();
}

#endif
