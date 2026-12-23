#ifndef GAME_TYPES_CLFALLDISP_H
#define GAME_TYPES_CLFALLDISP_H

extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}

class clIntCounter;
struct clFloatCounter;

/* The pulsing "ALL" banner above the face icons (resource 0xC6F),
 * KartDriver::fAllDisp (FAllDisp.cpp). */
class clFAllDisp {
public:
    virtual ~clFAllDisp();
    virtual void _pure() = 0;
    unsigned char visible;
    float x, y;
    std::auto_ptr<clIntCounter> fade;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> scale;

    clFAllDisp();
    void Update();
    void Draw();
};

#endif /* GAME_TYPES_CLFALLDISP_H */
