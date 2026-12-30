#ifndef GAME_FACEEFFECT_H
#define GAME_FACEEFFECT_H

int FaceEffect_GetSlotFrameRes(int slot);
int FaceEffect_GetNameRes(int slot, int chara, unsigned char useSlotFrame);
/* The NamCam photo, the name plate (the wig of the chosen photo frame, see
 * FaceEffect_GetNameRes) and the coloured frame of a player slot; useSlotFrame
 * takes the frame from the PCB slot (and skips the card camera check) instead
 * of g_namCamFrameChoice. */
unsigned char FaceEffect_GetRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara, unsigned char useSlotFrame);
unsigned char FaceEffect_GetSlotRes(int *outPhoto, int *outName, int *outEmblem, int slot, int chara);

short FaceEffect_GetWigRes(int);
unsigned char FaceEffect_IsSlotActive(int);

/* C++ linkage, also where this header is included inside extern "C". */
extern "C++" {
unsigned char FaceEffect_IsWigRes(int id);
int FaceEffect_WigIndex(int id);
}

#endif /* GAME_FACEEFFECT_H */
