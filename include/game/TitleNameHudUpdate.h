#ifndef GAME_TITLENAMEHUDUPDATE_H
#define GAME_TITLENAMEHUDUPDATE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct HudPart;

#ifdef __cplusplus
extern "C" {
#endif

struct HudPart *clTitleDisp2_Create(int layer);
void clTitleDisp2_Load(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TITLENAMEHUDUPDATE_H */
