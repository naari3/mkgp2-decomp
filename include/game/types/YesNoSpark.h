#ifndef GAME_TYPES_YESNOSPARK_H
#define GAME_TYPES_YESNOSPARK_H

/* Declare before including (each user already does): clFloatCounter, clMnTaskInterface, VHolder */

struct YesNoSpark : clMnTaskInterface {
    VHolder<clFloatCounter> offset;
    VHolder<clFloatCounter> scale;
    VHolder<clFloatCounter> alpha;
    int layer;
    float x;
    float y;
    unsigned char flag;
    YesNoSpark(int id, int layer_, float x_, float y_, unsigned char flag_)
        : clMnTaskInterface(id), offset(new clFloatCounter(lbl_806DAB10)), scale(new clFloatCounter(lbl_806DAB10)), alpha(new clFloatCounter(lbl_806DAB10)),
          layer(layer_), x(x_), y(y_), flag(flag_) {
        Tween_Set(offset.p, 0x14, lbl_806DAB10, lbl_806DAB54);
        Tween_Set(scale.p, 0xA, lbl_806DAB18, lbl_806DAB20);
        Tween_Set(alpha.p, 0xA, lbl_806DAB10, lbl_806DAB20);
    }
    ~YesNoSpark();
    virtual void Update();
    virtual void Draw();
    virtual void _key2();
};

#endif /* GAME_TYPES_YESNOSPARK_H */
