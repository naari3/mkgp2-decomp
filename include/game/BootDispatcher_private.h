#ifndef BOOT_DISPATCHER_PRIVATE_H
#define BOOT_DISPATCHER_PRIVATE_H

#include "triforce/amsys.h"
#include "game/types/BootTimer.h"

#include "game/types/BackupData.h"
struct BootError {
    unsigned char code[3]; unsigned char pad03;
    unsigned int pad04, enabled;
    unsigned char pad0C[12];
};
#include "game/types/clCallback.h"
#include "game/types/BootHooks.h"
#include "game/types/BootColor.h"
struct BootVI { unsigned char pad00[0x48]; BootColor color; };
#endif
