#ifndef CARD_LOAD_SHADOW_MATCH_PRIVATE_H
#define CARD_LOAD_SHADOW_MATCH_PRIVATE_H
#include "game/types/PlayerData.h"

struct ShadowBackupSnapshot {
    unsigned char prefix000[0x64];
    unsigned char captured;
    unsigned char prefix065[0x90 - 0x65];
    PlayerData player;
};

extern PlayerData g_playerData;
extern struct ShadowBackupSnapshot lbl_80598A60;

#endif
