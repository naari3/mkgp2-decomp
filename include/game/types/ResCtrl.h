#ifndef GAME_TYPES_RESCTRL_H
#define GAME_TYPES_RESCTRL_H

/* A 2D sprite draw request: resource id, position, size, scale, corner
 * colours. The constructor (ResCtrl_Clear) is out of line; the empty
 * destructor is inline. */
struct ResCtrl {
    int resId;
    int pad_4, mode, textMode;
    unsigned char flag; /* 0x11..0x13 padding */
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY; /* 0x46..0x47 padding: no pad arrays, so a struct copy stays member-wise */
    int tail[4];
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetScale(float s) {
        scaleX = s;
        scaleY = s;
    }
    void SetScaleXY(float sx, float sy) {
        scaleX = sx;
        scaleY = sy;
    }
    void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    void SetPos(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};

#endif /* GAME_TYPES_RESCTRL_H */
