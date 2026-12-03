#include "game/types/c_region.h"
C_REGION_BEGIN
/* Observed 92-byte storage only. Real constructor preserves implicit return-this.
 * Prior six plain-C schedule/local/register probes are not repeated.
 * Ghidra unavailable: authoritative target and full Load ASM establish the ABI.
 * filename and the full incoming useSkin word are forwarded; Load masks its byte.
 */
C_REGION_END
#pragma cplusplus on

#include "game/types/clNormal3D.h"

extern "C" const float lbl_806D237C; /* Original DOL BF800000: -1.0f. */

extern "C" int clNormal3D_Load(clNormal3D *self, const void *filename, int mode, int useSkinModel);

clNormal3D::clNormal3D(const char *filename, int useSkinModel) {
    float defaultF = lbl_806D237C;

    archive    = (void *)0;
    sceneData  = (void *)0;
    jobjRoot   = (void *)0;
    scaleSpeed = defaultF;
    flag_03    = 0;
    pos_18     = 0;
    pos_1c     = 0;
    pos_20     = 0;
    flag_01    = 0;
    jobjRoot   = (void *)0;   /* intentional double-store */
    modelM     = (void *)0;
    flag_38    = 0;
    flag_39    = 0;
    jobjList   = (void *)0;
    jobjCount  = -1;
    animIdx    = 0;
    enabled    = 1;
    alpha_4c   = defaultF;
    alpha_50   = defaultF;
    alpha_54   = defaultF;
    alpha_58   = defaultF;
    clNormal3D_Load(this, filename, 0, useSkinModel);
}
