#ifndef GAME_BYVALUE_VFXSLOTMGR_UPDATE_H
#define GAME_BYVALUE_VFXSLOTMGR_UPDATE_H
/*
 * VfxSlotMgr_Update as its callers use it: the vectors go by value. The
 * definition (DrawEffectPool.cpp) takes them by address
 * (docs/notes/port_abi.md); the helper copies the arguments and passes
 * the copies on. Include this only in units that call the function,
 * never in the one that defines it.
 */
#include "game/types/Vec.h"

#ifdef __cplusplus
extern "C" {
#endif
void VfxSlotMgr_Update(const Vec *position, const Vec *target);
#ifdef __cplusplus
}
#endif

static inline void VfxSlotMgr_Update_ByValue(Vec position, Vec target)
{
    VfxSlotMgr_Update(&position, &target);
}

#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue

#endif
