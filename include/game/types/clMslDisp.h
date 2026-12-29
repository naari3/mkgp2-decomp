#ifndef GAME_TYPES_CLMSLDISP_H
#define GAME_TYPES_CLMSLDISP_H

/* Missile lock-on marker (resource 0x1CB6), KartDriver::mslDisp. Update
 * places and draws the sprite; Draw is empty. */
class clMslDisp {
public:
    virtual ~clMslDisp();
    clMslDisp();
    void Draw();
    void Update();
    unsigned char flag; /* visible */
    float x, y;
    void SetPos(float x_, float y_) {
        x = x_;
        y = y_;
    }
};

#endif
