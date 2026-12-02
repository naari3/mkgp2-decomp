#ifndef SPRITE_BROWSER_PRIVATE_H
#define SPRITE_BROWSER_PRIVATE_H
struct BrowserInput {
    virtual void v0();
    virtual void v1();
    virtual float axis();
    virtual void v3();
    virtual float right();
    virtual float left();
    virtual unsigned char pressed(int);
};
struct BrowserSprite {
    char pad0[0xC];
    float x, y;
    void SetPos(float px, float py) { x = px; y = py; }
};
struct SpriteBrowser {
    void *__vt__9clCGameKP;
    int animation;
    int repeat;
    int pad_C;
    BrowserSprite *sprite;
};
extern "C" {
void *GetInputManager();
BrowserInput *InputMgr_GetPlayer(void *, int);
void OverlayText(int, int, int, const char *, ...);
unsigned char SpriteAnim_IsLooping(BrowserSprite *);
void SpriteAnim_Draw(BrowserSprite *);
void SpriteHandle_DrawAllLayersThunk1();
}
#endif
