#ifndef GAME_PREVIEWLIGHT_H
#define GAME_PREVIEWLIGHT_H

/* The preview light set's functions (game/PreviewLight.cpp). */
#include "game/types/PreviewLight.h"

extern "C" {

PreviewLight *PreviewLight_Get(void);
void PreviewLight_Release(void);
int PreviewLight_Acquire(void);

}

#endif /* GAME_PREVIEWLIGHT_H */
