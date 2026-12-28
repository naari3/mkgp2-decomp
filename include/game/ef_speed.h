#ifndef GAME_EF_SPEED_H
#define GAME_EF_SPEED_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct SpeedInitOwner;

extern "C" {

bool EffectSpeed_ApplySpeedScale(struct SpeedInitOwner *o, float sec, float value);
bool EffectSpeed_TickTimer(struct SpeedInitOwner *o);
bool EffectSpeed_ApplyGripScale(struct SpeedInitOwner *o, float sec, float value);
void EffectSpeed_Stop(struct SpeedInitOwner *o);

}

#endif /* GAME_EF_SPEED_H */
