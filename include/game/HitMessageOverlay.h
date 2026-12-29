#ifndef GAME_HITMESSAGEOVERLAY_H
#define GAME_HITMESSAGEOVERLAY_H

int HitMessageOverlay_Show(struct KartDriver *src, struct KartDriver *dst, unsigned char playSe);
int HitMessageOverlay_Init();
int HitMessageOverlay_Destroy();
int HitMessageOverlay_FrameUpdate();
extern "C" {
extern unsigned char g_hitMessageEnabled;


}

#endif /* GAME_HITMESSAGEOVERLAY_H */
