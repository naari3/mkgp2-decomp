#ifndef GAME_LAPBANNER_H
#define GAME_LAPBANNER_H

/* The lap banner's destructor under its C name (LapBanner.cpp); its
 * members are in types/FinalLapBanner.h. */

#include "game/types/FinalLapBanner.h"

#ifdef __cplusplus
extern "C" {
#endif

void *LapBannerScene_Dtor(struct FinalLapBanner *self, short flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LAPBANNER_H */
