#ifndef GAME_TYPES_CLENAME3D_H
#define GAME_TYPES_CLENAME3D_H

/* The two sprites clEnemyFace draws beside a rival's face: clEName3D, the
 * driver name plate, and clENo3D, the player-number badge of network battle
 * (EName3D.cpp has their members). The includer defines Vec3c and
 * KartDriver first. C++ only. */
struct TextManager;

class clEName3D {
public:
    virtual ~clEName3D();
    KartDriver *kart;
    Vec3c pos;
    float scale;
    int prio;
    int big;
    TextManager *tex;
    void *list;

    clEName3D(KartDriver *k, int p);
    void Update();
    void Draw();
    void SetPos(const float *pos);
};

/* Badge position; its empty inline dtor is the shared Vec3c_Dtor. */
struct ENo3DPos {
    float x, y, z;
    ~ENo3DPos() {}
};

class clENo3D {
public:
    virtual ~clENo3D();
    KartDriver *kart;
    ENo3DPos pos;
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
