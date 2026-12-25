#ifndef GAME_CARD_BACKUP_CAPTURE_H
#define GAME_CARD_BACKUP_CAPTURE_H

#include "game/types/BackupData.h"

/* Keeps a copy of the player record in the card part of the backup, so that
 * the next boot can offer the card again if this save is interrupted. */
static inline void CardBackup_Capture(CardBackup *card, const PlayerData *player)
{
    PlayerData *dst = &card->player;
    card->captured = 1;
    *dst = *player;
}

#endif
