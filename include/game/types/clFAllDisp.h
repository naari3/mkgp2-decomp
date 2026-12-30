#ifndef GAME_TYPES_CLFALLDISP_H
#define GAME_TYPES_CLFALLDISP_H

extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

class clIntCounter;
struct clFloatCounter;

/* The pulsing drop-point mark (0xC6F, tpl2_drop_point) shown while the local
 * player holds a pie, a dropped item or the Killer 2: KartDriver::fAllDisp. */
class clFAllDisp {
public:
    virtual ~clFAllDisp();
    unsigned char visible;
    float x, y;
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> scale;

    clFAllDisp();
    void Update();
    void Draw();
    void SetPos(float x_, float y_) {
        x = x_;
        y = y_;
    }
};

#endif /* GAME_TYPES_CLFALLDISP_H */
