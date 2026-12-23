/* Both setters at the end work on a clCamera, a C++ class: declare it
 * before the C part names it. */
#pragma cplusplus on
#include "game/types/clCamera.h"
#pragma cplusplus reset

/* One more display mode that counts as enabled, besides 1, 2 and 4. Nothing
 * in the linked program sets it. */
int g_enabledDisplayMode;

unsigned char IsDisplayModeEnabled(int mode)
{
    if (mode == 1) {
        return 1;
    }
    if (mode == 2) {
        return 1;
    }
    if (mode == 4) {
        return 1;
    }
    return mode == g_enabledDisplayMode;
}

int Object_SetByte10_Return1(struct clCamera *self, unsigned char value)
{
    self->flagA = value;
    return 1;
}

void *CObj_GetLineBufferPtr(struct clCamera *self)
{
    return self->projection;
}
