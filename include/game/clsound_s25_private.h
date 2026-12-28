#ifndef GAME_CLSOUND_S25_PRIVATE_H
#define GAME_CLSOUND_S25_PRIVATE_H
/* Layouts follow dolphin/dvd.h and musyx/musyx.h. Their umbrella includes
 * require unavailable C library headers in the game compiler profile. */
#include "game/types/DVDFileInfo.h"
struct ClStream;
extern "C" {
extern int DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
extern int DVDReadPrio(DVDFileInfo *fileInfo, void *addr, int length, int offset, int prio);
extern int DVDClose(DVDFileInfo *fileInfo);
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
extern void sndSetHooks(SND_HOOKS *hooks);
extern int sndInit(unsigned char voices, unsigned char music, unsigned char sfx, unsigned char studios, unsigned int flags, unsigned int aramSize);
extern unsigned char sndPushGroup(void *prjData, unsigned short gid, void *samples, void *sampdir, void *pool);
extern unsigned char sndAuxCallbackPrepareReverbHI(SND_AUX_REVERBHI *rev);
extern unsigned char sndAuxCallbackPrepareChorus(SND_AUX_CHORUS *ch);
extern void sndAuxCallbackReverbHI(unsigned char reason, void *info, void *user);
extern void sndAuxCallbackChorus(unsigned char reason, void *info, void *user);
extern void sndSetAuxProcessingCallbacks(unsigned char studio,
    void (*auxA)(unsigned char reason, void *info, void *user), void *userA, unsigned char midiA, unsigned int seqIDA,
    void (*auxB)(unsigned char reason, void *info, void *user), void *userB, unsigned char midiB, unsigned int seqIDB);
extern void sndVolume(unsigned char volume, unsigned short time, unsigned char volGroup);
void sndStreamMixParameter(unsigned int stid, unsigned char vol, unsigned char pan, unsigned char span, unsigned char fxvol);
void sndStreamFrq(unsigned int stid, unsigned int frq);
void sndStreamADPCMParameter(unsigned int stid, void *adpcmInfo);
void sndStreamARAMUpdate(unsigned int stid, unsigned int off1, unsigned int len1, unsigned int off2, unsigned int len2);
unsigned char sndStreamActivate(unsigned int stid);
void sndStreamDeactivate(unsigned int stid);
void sndStreamFree(unsigned int stid);
unsigned int sndStreamAllocEx(unsigned int prio, void *buffer, unsigned int samples, unsigned int frq,
    unsigned int vol, unsigned int pan, unsigned int span, unsigned int auxa, unsigned int auxb, unsigned int studio,
    unsigned int flags, int (*updateFunction)(int buffer1, unsigned int len1, int buffer2, unsigned int len2, ClStream *user),
    ClStream *user, unsigned int adpcmInfo);
extern void sndQuit(void);
extern unsigned int sndFXCheck(unsigned int vid);
extern unsigned char sndFXKeyOff(unsigned int vid);
extern unsigned int sndFXStartEx(unsigned short fid, unsigned int vol, unsigned char pan, unsigned char studio);
extern void sndFXCtrl(unsigned int vid, unsigned char ctrl, unsigned int value);
extern void sndFXCtrl14(unsigned int vid, unsigned char ctrl, unsigned short value);
}
#endif
