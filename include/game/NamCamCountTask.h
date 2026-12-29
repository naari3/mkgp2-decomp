#ifndef GAME_NAMCAMCOUNTTASK_H
#define GAME_NAMCAMCOUNTTASK_H
#include "game/types/clYTaskInterface.h"
#include "game/types/clCounters.h"
#include <memory>
#include "game/SpriteHandle.h"
/* Under -sym on the inline Finish is this header's .text, the last of the
 * unit (after clYTaskManager.h's). */
/* The countdown digit images: digit n is RES_NAMCAM_DIGIT_0 + n (0..5). */
enum NamCamCountResource { RES_NAMCAM_DIGIT_0 = 0x68C };

/* The countdown digit task ("3", "2", "1"). */
class clEzNamCamCount : public clMnTaskInterface {
public:
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> scale;
    int timer;
    float x, y;
    int digit;
    int layer;
    clEzNamCamCount(int id, int number) : clMnTaskInterface(id), fade(new clIntCounter),
        scale(new clFloatCounter), timer(0),
        x(0.0f), y(0.0f), digit(number), layer(7) {
        if (number < 0 || number > 5) digit = 0;
        PreloadResource(digit + RES_NAMCAM_DIGIT_0);
        fade->Set(0, 255, 15);
        scale->Set(0.25f, 1.1f, 15);
    }
    virtual ~clEzNamCamCount();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
};
#endif
