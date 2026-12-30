#ifndef GAME_TYPES_CLDNSTARTCAMERA_H
#define GAME_TYPES_CLDNSTARTCAMERA_H

#include "game/types/FlashPart.h"
#include "game/types/clMapEffectParts.h"

struct HSD_JObj;
struct clNormal3D;

struct CamFlash {
    FlashPoint pt;
    FlashPart fp;
    int timer;
};

/* Waluigi Stadium's start-line cameramen and their flashes
 * (clDNStartCamera.cpp). */
class clDNStartCamera : public clMapEffectParts {
public:
    clNormal3D *flash;
    clNormal3D *cam;
    HSD_JObj *men[10];
    HSD_JObj *flashJoints[6];
    unsigned char hidden;
    CamFlash flashes[6];

    clDNStartCamera(HSD_JObj *at);
    virtual ~clDNStartCamera();
    virtual void Update();
    virtual void Draw();
    void UpdateFlash(int i);
};

#endif /* GAME_TYPES_CLDNSTARTCAMERA_H */
