#ifndef GAME_PREVIEWLIGHT_H
#define GAME_PREVIEWLIGHT_H

/* The preview light set's functions (game/RenderTargetSingleton.cpp). */
#include "game/types/RenderTargetHolder.h"

#ifdef __cplusplus
extern "C" {
#endif

RenderTargetHolder *PreviewLight_Get(void);
int PreviewLight_Apply(RenderTargetHolder *h);
void PreviewLight_Deactivate(RenderTargetHolder *h);
void PreviewLight_Release(void);
int PreviewLight_Acquire(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PREVIEWLIGHT_H */
