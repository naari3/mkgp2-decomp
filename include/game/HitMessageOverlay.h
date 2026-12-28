#ifndef GAME_HITMESSAGEOVERLAY_H
#define GAME_HITMESSAGEOVERLAY_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern unsigned char g_hitMessageEnabled;
}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

int HitMessageOverlay_Show(struct KartDriver *src, struct KartDriver *dst, unsigned char playSe);
int HitMessageOverlay_Init(void);
int HitMessageOverlay_Destroy(void);
int HitMessageOverlay_FrameUpdate(void);

}

#endif /* GAME_HITMESSAGEOVERLAY_H */
