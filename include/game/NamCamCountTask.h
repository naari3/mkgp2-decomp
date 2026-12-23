#ifndef GAME_NAMCAMCOUNTTASK_H
#define GAME_NAMCAMCOUNTTASK_H
/* Under -sym on the inline Finish is this header's .text, the last of the
 * unit (after clYTaskManager.h's). */
/* The countdown digit task ("3", "2", "1"). */
class clEzNamCamCount : public clMnTaskInterface {
public:
    std::auto_ptr<clIntCounter> fade;
    NamCamScaleHolder scale;
    int timer;
    float x, y;
    int resource;
    int layer;
    clEzNamCamCount(int id, int res) : clMnTaskInterface(id), fade(new clIntCounter),
        scale(new clFloatCounter(lbl_806DA59C)), timer(0),
        x(lbl_806DA59C), y(lbl_806DA59C), resource(res), layer(7) {
        if (res < 0 || res > 5) resource = 0;
        PreloadResource(resource + 0x68C);
        fade->Set(0, 255, 15);
        scale.p->Set(lbl_806DA5C4, lbl_806DA5C8, 15);
    }
    virtual ~clEzNamCamCount();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
};
#endif
