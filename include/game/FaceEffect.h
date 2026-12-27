#ifndef GAME_FACEEFFECT_H
#define GAME_FACEEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int FaceEffect_GetEmblemRes(int set);
int FaceEffect_GetNameRes(int character, int set, int alt);
unsigned char FaceEffect_GetRes(int *outFlag, int *outName, int *outEmblem, int slot, int chara, unsigned char useSlot);
unsigned char FaceEffect_GetSlotRes(int *outVoice, int *outLine, int *outExtra, int set, int character);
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
