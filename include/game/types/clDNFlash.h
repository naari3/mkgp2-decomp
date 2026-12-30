#ifndef GAME_TYPES_CLDNFLASH_H
#define GAME_TYPES_CLDNFLASH_H

#include "game/types/FlashPart.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;

/* Waluigi Stadium's camera flashes (clDNFlash.cpp). */
class clDNFlash : public clMapEffectParts {
public:
    clNormal3D *fx;
    int timer;
    unsigned char inside;
    int burst;
    int counts[9];
    FlashPoint points[9][30];
    FlashPart parts[20];
    FlashPart *free[2];

    clDNFlash(HSD_JObj *);
    virtual ~clDNFlash();
    virtual void Update();
    virtual void Draw();
    unsigned char Check();
    void Spawn();
};

#endif /* GAME_TYPES_CLDNFLASH_H */
