#ifndef GAME_EF_SPEED_H
#define GAME_EF_SPEED_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpeedInitOwner;

#ifdef __cplusplus
extern "C" {
#endif

bool EffectSpeed_ApplySpeedScale(struct SpeedInitOwner *o, float sec, float value);
bool EffectSpeed_TickTimer(struct SpeedInitOwner *o);
bool InterpolationStep(struct SpeedInitOwner *o, float sec, float value);
void MediaBoard_SendAndCheck(struct SpeedInitOwner *o);

#ifdef __cplusplus
}
#endif

#endif /* GAME_EF_SPEED_H */
