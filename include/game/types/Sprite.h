#ifndef GAME_TYPES_SPRITE_H
#define GAME_TYPES_SPRITE_H

struct SpriteAnimData;
struct SpriteAnimSample;

/* The 0x30-byte animated 2D sprite (game/sprite/Sprite.cpp). Constructors:
 * Sprite_InitWithAnim (anim, loop, params), SpriteAnim_Create (anim, loop,
 * x, y) and Sprite_CreateWithParams (anim, loop, x, y, scaleX, scaleY, rot,
 * alpha); the destructor is Sprite_Destroy. The C sprite code calls the
 * same object SpriteAnim (game/types/SpriteAnim.h). */
struct Sprite {
    /* 0x00 */ unsigned char loop;  /* the animation restarts at its end */
    /* 0x01 */ unsigned char pad01[0x3];
    /* 0x04 */ int layer;           /* Draw2D layer; 4 after loading */
    /* 0x08 */ float time;
    /* 0x0C */ float x;
    /* 0x10 */ float y;
    /* 0x14 */ float scaleX;
    /* 0x18 */ float scaleY;
    /* 0x1C */ float rot;
    /* 0x20 */ float alpha;
    /* 0x24 */ const char *name;    /* animation file name */
    /* 0x28 */ struct SpriteAnimData *data;
    /* 0x2C */ int pad2C;
#ifdef __cplusplus
    Sprite(int anim, unsigned char preload, short *params); /* params: -1 terminated, or none; loop is not set */
    Sprite(int anim, int loop, float x, float y);
    Sprite(int anim, int loop, float x, float y, float scaleX, float scaleY, float rot, float alpha);
    ~Sprite();
    void SetPos(float px, float py) { x = px; y = py; }
    void SetScale(float s) { scaleX = s; scaleY = s; }
    void SetScale(float sx, float sy) { scaleX = sx; scaleY = sy; }
    void SetLayer(int l) { layer = l; }
    void SetAlpha(float a) { alpha = a; }
    void SetScaleY(float sy) { scaleY = sy; }
    void SetAnimParam(short key, short value);
    /* Members defined in game/sprite/Sprite.cpp; their symbols keep the old
     * C names (SpriteAnim_* / Sprite_*), which C units still call. */
    const char * GetName();
    unsigned char IsPlaying();
    float GetLength();
    float GetTime();
    int SeekEnd();
    int SetAnimTime(float t);
    unsigned char IsLooping();
    int SetFlag(int flag);
    unsigned char Sample(int wanted, SpriteAnimSample *out);
    int Draw();
    unsigned char IsRunning();
    unsigned char AdvanceAnim(float dt);
    short * FindParam(short key);
    void SetupAnim(int id, unsigned char preload, short *params);
    int Release();
    int Preload();
    unsigned char Load(int id, unsigned char preload, short *params);
#endif
};
#ifndef __cplusplus
typedef struct Sprite Sprite;
#endif

#endif /* GAME_TYPES_SPRITE_H */
