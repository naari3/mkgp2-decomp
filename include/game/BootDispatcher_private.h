#ifndef BOOT_DISPATCHER_PRIVATE_H
#define BOOT_DISPATCHER_PRIVATE_H

#include "triforce/amsys.h"
#include "game/types/BootTimer.h"

#include "game/types/BackupData.h"
#include "game/types/clCallback.h"
#include "game/types/BootHooks.h"
#include "game/types/BootColor.h"
struct BootVI { unsigned char pad00[0x48]; BootColor color; };
#endif
