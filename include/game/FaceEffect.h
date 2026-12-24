#ifndef GAME_FACEEFFECT_H
#define GAME_FACEEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int FaceEffect_GetEmblemRes(int set);
int FaceEffect_GetNameRes(int character, int set, int alt);
#ifndef FACEEFFECT_OWNER /* the callers' view; FaceEffect.cpp defines it as `int FaceEffect_GetSlotRes(int *flag, int *name, int *emblem, int slot, int chara)` */
unsigned char FaceEffect_GetSlotRes(int *outVoice, int *outLine, int *outExtra, int set, int character);
#endif
unsigned char FaceEffect_IsEmblemId__Fi(int id);

#ifdef __cplusplus
}
#endif

#endif /* GAME_FACEEFFECT_H */
