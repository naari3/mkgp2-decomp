#ifndef GAME_TYPES_FLASHPART_H
#define GAME_TYPES_FLASHPART_H

#include "game/types/FlashPoint.h"

/* One camera flash sprite of clDNFlash / clDNStartCamera; the methods are
 * defined in clDNFlash.cpp. */
struct FlashPart {
    unsigned char active;
    float scale;
    float alpha;
    float dscale;
    int life;
    FlashPoint *owner;
    void Tick();
    void Start(FlashPoint *pt);
    void Init();
    void StartPart(FlashPoint *pt);
};

#endif /* GAME_TYPES_FLASHPART_H */
