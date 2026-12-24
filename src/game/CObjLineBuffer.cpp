/* Both setters at the end work on a clCamera, a C++ class: declare it
 * before the C part names it. */
#define COBJLINEBUFFER_OWNER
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

/* The symbol keeps the name CObj_SetMode (tools/extab_user_renames.json),
 * which C units could still call. */
int clCamera::SetMode(unsigned char value)
{
    clCamera *self = this;
    self->mode = value;
    return 1;
}

extern "C" void *CObj_GetLineBufferPtr(struct clCamera *self)
{
    return self->projection;
}
