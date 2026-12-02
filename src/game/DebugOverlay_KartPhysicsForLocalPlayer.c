#include "game/types/CarObjectView.h"

extern CarObjectView *g_playerCarObject;

extern void DebugOverlay_KartPhysics(void *physics);

void DebugOverlay_KartPhysicsForLocalPlayer(void) {
    if (g_playerCarObject != 0) {
        DebugOverlay_KartPhysics(g_playerCarObject->movement);
    }
}
