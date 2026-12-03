#include "game/types/SavedGXState.h"

/* The camera texture keeps the GX state it changes, to put it back after. */
typedef struct NamCamTexture {
    unsigned char saved;
    SavedGXState gx;
} NamCamTexture;

void GXGetCullMode(int *mode);
void GXGetProjectionv(float *proj);
void GXGetViewportv(float *viewport);
void GXGetScissor(unsigned int *left, unsigned int *top, unsigned int *width, unsigned int *height);

void NamCamTexture_ctor(NamCamTexture *self) {
    self->saved = 1;
    GXGetCullMode(&self->gx.cullMode);
    GXGetProjectionv(self->gx.proj);
    GXGetViewportv(self->gx.viewport);
    GXGetScissor(&self->gx.scissor[0], &self->gx.scissor[1], &self->gx.scissor[2], &self->gx.scissor[3]);
}
