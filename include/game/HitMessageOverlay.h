#ifndef GAME_HITMESSAGEOVERLAY_H
#define GAME_HITMESSAGEOVERLAY_H

extern "C" {
extern unsigned char g_hitMessageEnabled;
}

extern "C" {

int HitMessageOverlay_Show(struct KartDriver *src, struct KartDriver *dst, unsigned char playSe);
int HitMessageOverlay_Init();
int HitMessageOverlay_Destroy();
int HitMessageOverlay_FrameUpdate();

}

#endif /* GAME_HITMESSAGEOVERLAY_H */
