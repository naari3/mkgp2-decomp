#ifndef GAME_FACEEFFECT_H
#define GAME_FACEEFFECT_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

int FaceEffect_GetEmblemRes(int slot);
int FaceEffect_GetNameRes(int slot, int chara, unsigned char useSlotWins);
/* The NamCam photo, the name plate (an emblem with consecutive wins) and the
 * slot emblem of a player; useSlotWins takes the wins from the PCB slot
 * (and skips the card camera check) instead of g_consecutiveWinsTier. */
unsigned char FaceEffect_GetRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara, unsigned char useSlotWins);
unsigned char FaceEffect_GetSlotRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara);
unsigned char FaceEffect_IsEmblemId__Fi(int id);

}

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


extern "C" {

short FaceEffect_GetEmblemId(int);
unsigned char FaceEffect_IsSlotActive(int);

}

/* C++ linkage, also where this header is included inside extern "C". */
extern "C++" {
unsigned char FaceEffect_IsEmblemId(int id);
int FaceEffect_EmblemIndex(int id);
}

#endif /* GAME_FACEEFFECT_H */
