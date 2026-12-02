#ifndef GAME_TYPES_CARDBACKUPSNAPSHOT_H
#define GAME_TYPES_CARDBACKUPSNAPSHOT_H

#include "game/types/PlayerData.h"

/* The card part of the backup record lbl_80598A60, from its start: the
 * player record captured when a save starts (CaptureSnapshot) and the
 * receipt counter. The rest of the record is BackupData. */
typedef struct CardBackupSnapshot {
    unsigned char prefix000[0x64];
    /* 0x064 */ unsigned char captured;
    unsigned char prefix065[0x90 - 0x65];
    /* 0x090 */ PlayerData player;
    /* 0x26C */ int receiptCount; /* nsWakeup's printer check reads it as its cleaning count */
} CardBackupSnapshot;

#endif /* GAME_TYPES_CARDBACKUPSNAPSHOT_H */
