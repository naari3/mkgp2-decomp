#ifndef MENU_MODE_LANE_PRIVATE_H
#define MENU_MODE_LANE_PRIVATE_H
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/types/PlayerData.h"
#include "game/InputJumpMode.h"
extern "C++" {
}
#include "game/types/MenuMode.h"
extern "C" {
extern int g_cupId, g_localPcbRole, g_gameMode, g_roundIndex;
extern enum CharacterId g_characterId;
extern enum CcClass g_ccClass;
extern int g_kartVariant, g_raceRewardItem;
extern unsigned char g_raceTimerOn, g_lakituStartAnimDone, g_namCamPhotoTaken;
extern unsigned char g_ezTopFirstCreate, g_ezTopUseMenuSystem, g_autoAccelerate;
#include "game/clYokome.h"
#include "game/CupRoundTable.h"
#include "game/SpriteHandle.h"
#include "game/clRom.h"
#include "game/types/operator_new.h"
}
#endif
