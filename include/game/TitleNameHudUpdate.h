#ifndef GAME_TITLENAMEHUDUPDATE_H
#define GAME_TITLENAMEHUDUPDATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HudPart;

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TITLENAMEHUDUPDATE_OWNER /* the callers' view; TitleNameHudUpdate.cpp defines it as `clTitleDisp2 *clTitleDisp2_Create(int layer)` */
struct HudPart *clTitleDisp2_Create(int layer);
#endif
void clTitleDisp2_Load(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void clTitleDisp2_Unload(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TITLENAMEHUDUPDATE_H */
