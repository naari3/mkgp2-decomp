#ifndef GAME_FACEEFFECT_H
#define GAME_FACEEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int FaceEffect_GetEmblemRes(int slot);
int FaceEffect_GetNameRes(int slot, int chara, unsigned char useSlotWins);
/* The NamCam photo, the name plate (an emblem with consecutive wins) and the
 * slot emblem of a player; useSlotWins takes the wins from the PCB slot
 * (and skips the card camera check) instead of g_consecutiveWinsTier. */
unsigned char FaceEffect_GetRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara, unsigned char useSlotWins);
unsigned char FaceEffect_GetSlotRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara);
unsigned char FaceEffect_IsEmblemId__Fi(int id);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int FaceEffect_EmblemIndex__Fi(int id);
short FaceEffect_GetEmblemId(int);
unsigned char FaceEffect_IsSlotActive(int);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/* The same two functions by their C++ names (FaceEffect.cpp defines them
 * with C++ linkage, also where this header is included inside extern "C");
 * C units call them by the mangled symbols above. */
extern "C++" {
unsigned char FaceEffect_IsEmblemId(int id);
int FaceEffect_EmblemIndex(int id);
}
#endif

#endif /* GAME_FACEEFFECT_H */
