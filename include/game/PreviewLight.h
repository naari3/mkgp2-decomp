#ifndef GAME_PREVIEWLIGHT_H
#define GAME_PREVIEWLIGHT_H

/* The preview light set's functions (game/RenderTargetSingleton.cpp). */
#include "game/types/RenderTargetHolder.h"

extern "C" {

RenderTargetHolder *PreviewLight_Get(void);
int PreviewLight_Apply(RenderTargetHolder *h);
void PreviewLight_Deactivate(RenderTargetHolder *h);
void PreviewLight_Release(void);
int PreviewLight_Acquire(void);

}

#endif /* GAME_PREVIEWLIGHT_H */
