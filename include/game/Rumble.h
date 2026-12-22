#ifndef GAME_RUMBLE_H
#define GAME_RUMBLE_H

/* The rumble (lamp) controller (src/game/Rumble.cpp): two channels, each
 * either held on/off or driven by a timed mode, pushed to the cabinet
 * lamps every frame.
 *
 * SetRumbleOutput takes a bool: C++ callers normalise the flag at the
 * call. clCSSceneAttract.cpp keeps its own prototypes because it passes
 * an int there without that normalisation in the target. */

#ifdef __cplusplus
extern "C" {
#endif

int InitRumbleController(int deviceId);
void DestroyRumbleController(void);
void RumbleUpdate(void);
void SetRumbleMode(unsigned int ch, unsigned int mode, int duration);
#ifdef __cplusplus
void SetRumbleOutput(unsigned int ch, bool on);
#else
void SetRumbleOutput(unsigned int ch, unsigned char on);
#endif

#ifdef __cplusplus
}
#endif

#endif /* GAME_RUMBLE_H */
