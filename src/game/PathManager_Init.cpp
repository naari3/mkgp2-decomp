/* PathManager_Init @ 0x8003D1F4: the path manager constructor. The path
 * manager embeds the path cursor at offset 0 (PathCursor_InitFromPath /
 * PathCursor_Free); types/PathManager.h has the layout. */

#include "game/types/PathManager.h"

PathManager::PathManager(void *pathKey, CarObject *car, void *driver, float *x, float *y, float *z) : cursor(0)
{
    DetachAll();
    DetachAll();
    cursor.ResetToPath((Waypoint *)pathKey);
    if (x != 0) {
        RegisterCarObject(x, y, z, car, driver, 0);
    }
}

