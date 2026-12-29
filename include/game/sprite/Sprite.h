#ifndef GAME_SPRITE_SPRITE_H
#define GAME_SPRITE_SPRITE_H

/* The animated 2D sprite functions (src/game/sprite/Sprite.cpp and
 * src/game/sprite/SpriteAnimData.cpp) and the object they work on, struct
 * Sprite. Only the functions other files call are declared here. */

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
    void SetX(float px) { x = px; }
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
};

extern "C" {

struct SpriteAnimSample;

/* The sprite system and the animation resources. */
int SpriteSystem_EnsureInit(void);
int SpriteSystem_Begin(void);
int SpriteSystem_End(unsigned char force);
int SpriteSystem_ReleaseResources(void);
struct SpriteAnimData;
SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params);
int SpriteAnimData_Preload(SpriteAnimData *d);
int SpriteAnimData_Free(SpriteAnimData *d);

/* The immediate sprite slot (SprSlot_Create, then the setters, then
 * SprSlot_Commit). */
void SprSlot_Create(int id, int layer, short addR = 0, short addG = 0, short addB = 0);
void SprSlot_SetPos(float x, float y);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_SetColorOffset(short r, short g, short b, short a);
void SprSlot_SetUV(void *uv);
void SprSlot_Commit(void);
void SprSlot_ClearAll(void);

}

#endif /* GAME_SPRITE_SPRITE_H */
