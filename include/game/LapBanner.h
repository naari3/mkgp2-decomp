#ifndef GAME_LAPBANNER_H
#define GAME_LAPBANNER_H

/* The lap banner scene's functions (LapBanner.c), as defined there. */

struct FinalLapBanner;

#ifdef __cplusplus
extern "C" {
#endif

void *LapBannerScene_Dtor(struct FinalLapBanner *self, short flag);
int LapBannerScene_RenderIfActive(struct FinalLapBanner *self);
void LapBannerScene_TriggerBannerAnim(struct FinalLapBanner *self);
int LapBannerScene_UpdateAndDriveAnim(struct FinalLapBanner *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LAPBANNER_H */
