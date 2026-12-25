#ifndef GAME_JVSINPUT_H
#define GAME_JVSINPUT_H

/* The JVS I/O board's samples, see JvsInput.cpp. */
#ifdef __cplusplus
extern "C" {
#endif

/* [0..3] operator buttons (current, previous, pressed, released),
 * [4..11] analog channels, [12..15] coin counters. */
extern unsigned short g_jvsOperatorBits[16];
/* Four words for each player: current, previous, pressed, released. */
extern volatile unsigned short g_jvsPlayerButtons[16];

int JvsInput_Poll(void);
void JvsInput_ClearBuffers(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_JVSINPUT_H */
