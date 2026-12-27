#ifndef GAME_CLSTREAM_CLSTREAM_H
#define GAME_CLSTREAM_CLSTREAM_H

/* game/clstream/ClStream.cpp: the streamed music and voice channels. A stream
 * is named by its slot index; the Play functions return it. These are the
 * callers' views: they test the IsActive, SetVolume, Stop and FadeOut
 * results as a byte and pass the Play and FadeOut arguments as unsigned int,
 * so ClStream.cpp (which returns int) keeps its own definitions. */

#ifdef __cplusplus
extern "C" {
#endif

void ClStream_UpdateAll(void);
unsigned char ClStream_IsActive(unsigned int i);
unsigned char ClStream_SetVolume(unsigned int i, unsigned char vol);
unsigned char ClStream_Stop(unsigned int i);
unsigned char ClStream_FadeOut(unsigned int index, unsigned int speed);
int ClStream_PlayStereo(const char *left, const char *right, unsigned int rate);
int ClStream_PlayMono(const char *path, unsigned int rate, unsigned int bus);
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
