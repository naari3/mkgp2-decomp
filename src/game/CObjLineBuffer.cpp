/* Both setters at the end work on a clCamera, a C++ class: declare it
 * before the C part names it. */
#include "game/CObjLineBuffer.h"
#include "game/types/clCamera.h"
extern "C" {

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

} /* extern "C" */

int clCamera::SetMode(unsigned char value)
{
    mode = value;
    return 1;
}

extern "C" CameraFrustum *CObj_GetFrustum(struct clCamera *self)
{
    return &self->frustum;
}
