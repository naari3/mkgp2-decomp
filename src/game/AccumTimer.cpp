/*
 * The time slots of the sprite profiler (game/types/AccumTimer.h): in frames,
 * added up and never read or cleared in this build. ASSUMED: the file. The
 * array lies between Item.cpp's .bss and SpriteHandle.cpp's, and is not
 * SpriteHandle's own: that unit addresses its .bss from behind it.
 */
#include "game/types/AccumTimer.h"

float g_spriteProfileTimes[8];
