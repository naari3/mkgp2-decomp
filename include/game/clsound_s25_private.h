#ifndef GAME_CLSOUND_S25_PRIVATE_H
#define GAME_CLSOUND_S25_PRIVATE_H
/* Layouts follow dolphin/dvd.h and musyx/musyx.h. Their umbrella includes
 * require unavailable C library headers in the game compiler profile. */
#include "game/types/DVDFileInfo.h"
struct ClStream;
#ifdef __cplusplus
extern "C" {
#endif
extern int DVDOpen(const char *, DVDFileInfo *);
extern int DVDReadPrio(DVDFileInfo *, void *, int, int, int);
extern int DVDClose(DVDFileInfo *);
typedef struct SND_AUX_REVERBHI {
    unsigned char work[0x1c4];
    unsigned char tempDisableFX, pad[3];
    float coloration, mix, time, damping, preDelay, crosstalk;
} SND_AUX_REVERBHI;
typedef struct SND_AUX_CHORUS {
    unsigned char work[0x90];
    unsigned int baseDelay, variation, period;
} SND_AUX_CHORUS;
typedef struct SND_HOOKS { void *alloc, *free; } SND_HOOKS;
extern void sndSetHooks(SND_HOOKS *);
extern int sndInit(unsigned char, unsigned char, unsigned char, unsigned char, unsigned int, unsigned int);
extern unsigned char sndPushGroup(void *, unsigned short, void *, void *, void *);
extern unsigned char sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI *);
extern unsigned char sndAuxCallbackPrepareChorus(SND_AUX_CHORUS *);
extern void sndAuxCallbackReverbHI(unsigned char, void *, void *);
extern void sndAuxCallbackChorus(unsigned char, void *, void *);
extern void sndSetAuxProcessingCallbacks(unsigned char, void (*)(unsigned char, void *, void *), void *, unsigned char, unsigned int, void (*)(unsigned char, void *, void *), void *, unsigned char, unsigned int);
extern void sndVolume(unsigned char, unsigned short, unsigned char);
void sndStreamMixParameter(unsigned int, unsigned char, unsigned char, unsigned char, unsigned char);
void sndStreamFrq(unsigned int, unsigned int);
void sndStreamADPCMParameter(unsigned int, void *);
void sndStreamARAMUpdate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
unsigned char sndStreamActivate(unsigned int);
void sndStreamDeactivate(unsigned int);
void sndStreamFree(unsigned int handle);
unsigned int sndStreamAllocEx(unsigned int, void *, unsigned int, unsigned int,
    unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
    unsigned int, int (*)(int, unsigned int, int, unsigned int, ClStream *), ClStream *, unsigned int);
extern void sndQuit(void);
extern unsigned int sndFXCheck(unsigned int);
extern unsigned char sndFXKeyOff(unsigned int);
extern unsigned int sndFXStartEx(unsigned short, unsigned int, unsigned char, unsigned char);
extern void sndFXCtrl(unsigned int, unsigned char, unsigned int);
extern void sndFXCtrl14(unsigned int, unsigned char, unsigned short);
#ifdef __cplusplus
}
#endif
#endif
