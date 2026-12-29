#ifndef GAME_TYPES_SPRITE_H
#define GAME_TYPES_SPRITE_H

struct SpriteAnimData;
struct SpriteAnimSample;

/* The 0x30-byte animated 2D sprite (game/sprite/Sprite.cpp). The
 * C sprite code calls the same object SpriteAnim (game/types/SpriteAnim.h). */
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
    Sprite(int anim, unsigned char preload = 1, short *params = 0); /* params: -1 terminated, or none; loop is not set */
    Sprite(int anim, int loop, float x, float y);
    Sprite(int anim, int loop, float x, float y, float scaleX, float scaleY, float rot, float alpha);
    ~Sprite();
    void SetPos(float px, float py) { x = px; y = py; }
    void SetScale(float s) { scaleX = s; scaleY = s; }
    void SetScale(float sx, float sy) { scaleX = sx; scaleY = sy; }
    void SetLayer(int l) { layer = l; }
    void SetAlpha(float a) { alpha = a; }
    void SetScaleY(float sy) { scaleY = sy; }
    /* Members defined in game/sprite/Sprite.cpp. */
    /* Replaces the first parameter of the sprite's file equal to key with
     * value: 1 if one was found, 0 if not or without a file. */
    int SetAnimParam(short key, short value);
    const char * GetName();
    unsigned char IsPlaying();
    float GetLength();
    float GetTime();
    int SeekEnd();
    int SetAnimTime(float t);
    unsigned char IsLooping();
    int SetLoop(int flag); /* loop: whether the animation repeats (IsLooping) */
    unsigned char Sample(int wanted, SpriteAnimSample *out);
    int Draw();
    unsigned char IsRunning();
    unsigned char AdvanceAnim(float dt);
    short * FindParam(short key);
    void SetupAnim(int id, unsigned char preload = 1, short *params = 0);
    int Release();
    int Preload();
    unsigned char Load(int id, unsigned char preload, short *params);
    void SetX(float x);
};

#endif /* GAME_TYPES_SPRITE_H */
