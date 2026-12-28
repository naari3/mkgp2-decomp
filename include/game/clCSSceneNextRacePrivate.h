#ifndef GAME_CLCSSCENENEXTRACEPRIVATE_H
#define GAME_CLCSSCENENEXTRACEPRIVATE_H


#include "game/Rumble.h"

#include "game/misc3d/Draw2D.h"

/* Declarations for clCSSceneNextRace.cpp (next-race scene and its credit panel). */
extern "C" {
#include "game/CreditMgr.h"
#include "game/types/BackupData.h"
}
extern "C" {
extern const float lbl_806D8880, lbl_806D8884, lbl_806D8888, lbl_806D888C, lbl_806D8890, lbl_806D8894;
extern const float lbl_806D8898, lbl_806D889C, lbl_806D88A0, lbl_806D88A4;
extern const char lbl_806D88A8[8];
extern const float lbl_806D88B0, lbl_806D88B4, lbl_806D88B8, lbl_806D88BC;
extern const float lbl_806D88C0, lbl_806D88C4, lbl_806D88C8;
int Cup_GetSpriteResource(int course, int kind, int variant);
const char *Course_GetName(int id, int kind, int lang);
const char *Round_GetName(int id, int lang);
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
ItemClassColor *ItemClass_GetColor(int);
int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte);
const char *GetLangText(unsigned int id, int lang);
}

#endif
