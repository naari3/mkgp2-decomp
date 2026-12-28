#ifndef GAME_JVSINPUT_H
#define GAME_JVSINPUT_H

/* The JVS I/O board's samples, see JvsInput.cpp. */
extern "C" {

/* [0..3] operator buttons (current, previous, pressed, released),
 * [4..11] analog channels (4 steering, 5 accel, 6 brake), [12..15] coin
 * counters. */
extern unsigned short g_jvsOperatorBits[16];
/* Four words for each player: current, previous, pressed, released. */
extern volatile unsigned short g_jvsPlayerButtons[16];

int JvsInput_Poll(void);
void JvsInput_ClearBuffers(void);

}

#endif /* GAME_JVSINPUT_H */
