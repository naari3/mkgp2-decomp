#ifndef GAME_DNSTARTGATEAREA_H
#define GAME_DNSTARTGATEAREA_H

#include "game/types/Rect.h"

/* The ground around the start gate of Waluigi Stadium: the gate and the men
 * beside it are shown only while the camera or the kart is inside. A static
 * table of the header: clDNStartCamera and clDNStartDino each have a copy. */
static const Rect kDnStartGateArea = {300.0f, -7900.0f, 1500.0f, -300.0f};

#endif
