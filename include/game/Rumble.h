#ifndef GAME_RUMBLE_H
#define GAME_RUMBLE_H

/* The rumble (lamp) controller (src/game/Rumble.cpp): two channels, each
 * either held on/off or driven by a timed mode, pushed to the cabinet
 * lamps every frame.
 *
 * SetRumbleOutput takes a bool: C++ callers normalise the flag at the
 * call. */

/* SetRumbleMode's modes, as RumbleState::Tick plays them; a mode ends after
 * duration frames (a negative duration never ends it). */
enum RumbleMode {
    RUMBLE_STEADY = 0,      /* the held on/off state (SetRumbleOutput) */
    RUMBLE_FLASH = 1,       /* inverted for one frame */
    RUMBLE_BLINK_SLOW = 2,  /* toggled every 10 frames */
    RUMBLE_BLINK_FAST = 3,  /* toggled every 4 frames */
    RUMBLE_FLICKER = 4,     /* toggled every frame */
    RUMBLE_MODE_COUNT
};

extern "C" {

/* useJvs: 1 drives the lamps through clButtonLamp (JVS), 0 through the
 * StrPcb status bits. Returns 1 once g_rumble exists. */
int InitRumbleController(int useJvs);
void DestroyRumbleController(void);
void RumbleUpdate(void);
void SetRumbleMode(unsigned int ch, unsigned int mode, int duration);
void SetRumbleOutput(unsigned int ch, bool on);

}

/* Stops both rumble motors of the wheel. */
static inline void StopRumble() {
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
}

#endif /* GAME_RUMBLE_H */
