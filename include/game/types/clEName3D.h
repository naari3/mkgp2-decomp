#ifndef GAME_TYPES_CLENAME3D_H
#define GAME_TYPES_CLENAME3D_H

#include "game/types/Vec3c.h"

struct KartDriver;

/* The two sprites clEnemyFace draws beside a rival's face: clEName3D, the
 * driver name plate, and clENo3D, the player-number badge of network battle
 * (EName3D.cpp has their members). C++ only. */
struct TextManager;

class clEName3D {
public:
    virtual ~clEName3D();
    KartDriver *kart;
    Vec3c pos;
    float scale;
    int prio;
    int battle; /* 1 in a linked battle: the name moves right to make room for the badge */
    TextManager *text;
    class TextRenderer *renderer;

    clEName3D(KartDriver *k, int p);
    void Update();
    void Draw();
    void SetPos(const float *pos);
};

class clENo3D {
public:
    virtual ~clENo3D();
    KartDriver *kart;
    Vec3c pos;
    float scale;
    int prio;
    unsigned char enabled;
    int resId;

    clENo3D(KartDriver *k, int p);
    void Update();
    void Draw();
    void SetPos(const float *pos);
};

#endif /* GAME_TYPES_CLENAME3D_H */
