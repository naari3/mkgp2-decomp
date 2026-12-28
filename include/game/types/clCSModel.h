#ifndef GAME_TYPES_CLCSMODEL_H
#define GAME_TYPES_CLCSMODEL_H

#include "game/types/clCSModelInterface.h"

struct clNormal3D;

/* A 0x20-byte coloured 3D model (game/KartPreview.cpp): the constructor loads
 * `resource` into a clNormal3D; Draw renders it at (x, y) in (r, g, b, a). */
struct clCSModel : clCSModelInterface {
    clNormal3D *model;
    float x, y;
    float r, g, b, a;
    clCSModel(const char *file, unsigned char flag);
    virtual ~clCSModel();
    virtual void Draw();
    int SetScreenScale(float sx, float sy);
    int Exec();
    void SetPos(float x, float y, float z);
    void SetRotation(float rx, float ry, float rz);
    void SetAlpha(float a);
    void SetScreenPos(float x, float y);
    void SetScale(float x, float y, float z);
    void SetRotationY(float ry);
    void SetColor(float r, float g, float b, float a);
};

#endif /* GAME_TYPES_CLCSMODEL_H */
