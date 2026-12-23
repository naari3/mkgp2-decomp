#ifndef GAME_LAPBANNER_H
#define GAME_LAPBANNER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void LapBannerScene_RenderIfActive(void *p);
void LapBannerScene_TriggerBannerAnim(void *banner);
void LapBannerScene_UpdateAndDriveAnim(void *banner);

#ifdef __cplusplus
}
#endif

#endif /* GAME_LAPBANNER_H */
