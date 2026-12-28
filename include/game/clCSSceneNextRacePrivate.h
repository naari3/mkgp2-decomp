#ifndef GAME_CLCSSCENENEXTRACEPRIVATE_H
#define GAME_CLCSSCENENEXTRACEPRIVATE_H
#include "game/CourseTables.h"

#include "game/Rumble.h"

#include "game/misc3d/Draw2D.h"

/* Declarations for clCSSceneNextRace.cpp (next-race scene and its credit panel). */
extern "C" {
#include "game/CreditMgr.h"
#include "game/types/BackupData.h"

const char *Course_GetName(int id, int kind, int lang);
#include "game/ItemTables.h"
#include "game/types/ItemClassColor.h"
ItemClassColor *ItemClass_GetColor(int);
int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte);
#include "game/GetLangText.h"
}

#endif
