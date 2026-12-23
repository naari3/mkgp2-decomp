/* 0x801998F8: debug overlay of a kart's terrain flags and grip values.
 * The TU owns its .rodata pool (an unused float table and the formats). */

extern "C" {
extern char *Terrain_FlagsToDebugString(int flags);
void OverlayText(int layer, int x, int y, const char *fmt, ...);

#include "game/KartMovement.h"

extern const float DebugOverlay_KartPhysics_rodata_8037DD78[3] = {1.0f, 0.7f, 0.9f};

void DebugOverlay_KartPhysics(KartMovement *k) {
    OverlayText(2, 2, 0x12, "left  %s", Terrain_FlagsToDebugString(k->terrainL));
    OverlayText(2, 2, 0x13, "right %s", Terrain_FlagsToDebugString(k->terrainR));
    OverlayText(2, 2, 0x14, "tns %f %f", k->posXYZ.x, k->posXYZ.z);
    OverlayText(2, 2, 0x15, "mue scale   %f", k->mueScale);
    OverlayText(2, 2, 0x16, "spd scale   %f", k->spdScale);
}
} /* extern "C" */
