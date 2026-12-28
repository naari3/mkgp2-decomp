#ifndef GAME_CLSTREAM_CLSTREAM_H
#define GAME_CLSTREAM_CLSTREAM_H

/* game/clstream/ClStream.cpp: the streamed music and voice channels. A stream
 * is named by its slot index; the Play functions return it. */

#ifdef __cplusplus
extern "C" {
#endif

void ClStream_UpdateAll(void);
unsigned char ClStream_IsActive(unsigned int i);
unsigned char ClStream_SetVolume(unsigned int i, unsigned char vol);
unsigned char ClStream_Stop(unsigned int i);
unsigned char ClStream_FadeOut(unsigned int index, unsigned char speed);
int ClStream_PlayStereo(const char *left, const char *right, unsigned char rate);
int ClStream_PlayMono(const char *path, unsigned char rate, unsigned char bus);
void ClStream_SetAttractMode(unsigned char on);
void ClStream_SetBus1Volume(unsigned char volume);
void ClStream_SetBus0Volume(unsigned char volume);
void ClStream_SetAttractVolume(unsigned char volume);
void ClStream_SetGameVolume(unsigned char volume);
void ClStream_Shutdown(void);
void ClStream_Init(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLSTREAM_CLSTREAM_H */
