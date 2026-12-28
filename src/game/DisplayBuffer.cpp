/* The four display buffers as texture palettes: each palette has one
 * descriptor, whose header is a 128x128 GX_TF_RGB565 texture over the display
 * context of that buffer. The lookup returns one palette by index.
 * The TU owns the three .bss arrays, so the loop addresses them from one pooled base.
 * Built as C++: C++ lays out the uninitialized arrays in definition order (C uses first-use order). */
#include "game/DisplayBuffer.h"
#include "game/types/TEXDescriptor.h"
#include "game/types/TEXHeader.h"
#include "game/clGame.h"
extern "C" {
TEXPalette g_displayBufferEntries[4];
TEXDescriptor g_displayBufferLinks[4];
TEXHeader g_displayBufferStates[4];
}

/* Wraps each of the 4 screens' 128x128 RGB565 buffers (GetDisplayContext)
 * in a one-texture TPL so they can be drawn like any other texture. */
extern "C" void DisplayBuffers_Reset(void) {
    TEXHeader *header;
    TEXDescriptor *descriptor;
    TEXPalette *palette;
    int i;
    header = g_displayBufferStates;
    descriptor = g_displayBufferLinks;
    palette = g_displayBufferEntries;
    for (i = 0; i <= 3; i++) {
        header->height = 128;
        header->width = 128;
        header->format = GX_TF_RGB565;
        header->data = GetDisplayContext(i);
        header->wrapS = GX_CLAMP;
        header->wrapT = GX_CLAMP;
        header->minFilter = GX_NEAR;
        header->magFilter = GX_NEAR;
        header->lodBias = 0.0f;
        header->edgeLODEnable = 0;
        header->minLOD = 0;
        palette->versionNumber = 0;
        header->maxLOD = 0;
        descriptor->tex = header;
        palette->numDescriptors = 1;
        header->unpacked = 0;
        palette->descriptorArray = descriptor;
        descriptor->clut = 0;
        header++;
        palette++;
        descriptor++;
    }
}

/* Out of range [0, 3]: the current display buffer. */
extern "C" TEXPalette *DisplayBuffer_GetByIndex(int idx) {
    if (idx < 0 || idx > 3) {
        idx = GetDisplayBufferIndex();
    }
    return &g_displayBufferEntries[idx];
}
