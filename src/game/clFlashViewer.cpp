/* clFlashViewer: sprite animation browser, original deferred translation unit. */
#include "game/SpriteBrowser_private.h"
#include "game/types/SpriteObj.h"
#include "game/types/clJobRunner.h"

extern "C" {
void Frame_SetClearColor(int, int, int, int);
void SpriteAnim_SetFlag(BrowserSprite *, int);
void Sprite_Destroy(BrowserSprite *, int);
extern const float lbl_806DA034, lbl_806DA038;
}

struct clFlashViewer : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clFlashViewer();
    int animation;
    int repeat;
    int pad_C;
    BrowserSprite *sprite;

    clFlashViewer() {
        Frame_SetClearColor(0, 0x8F, 0, 0);
        animation = 0;
        repeat = 0;
        sprite = (BrowserSprite *)new SpriteObj(0, 1, 0);
        SpriteAnim_SetFlag(sprite, 1);
        sprite->SetPos(lbl_806DA034, lbl_806DA038);
    }
};

extern "C" clFlashViewer *clFlashViewer_Create() {
    return new clFlashViewer;
}

clFlashViewer::~clFlashViewer() {
    Sprite_Destroy(sprite, 1);
}

extern "C" {
extern const float lbl_806DA030, lbl_806DA03C, lbl_806DA040, lbl_806DA050;
extern const double lbl_806DA048;
void Sprite_SetupAnim(BrowserSprite *, int, int, int);
void SpriteAnim_SetFlag(BrowserSprite *, int);
void SprSlot_ClearAll();
void Sprite_AdvanceAnim(BrowserSprite *, float);
}

int clFlashViewer::Update() {
    float dt = lbl_806DA040;
    unsigned char changed = 0;
    clInputInterface *in = InputMgr_GetPlayer(GetInputManager(), 0);
    if (in->GetAccelerator() > lbl_806DA030) {
        if (in->IsPressed(0x2000)) {
            if ((animation += 10) >= 0x1EC) animation -= 0x1EC;
            changed = 1;
        }
        if (in->IsPressed(0x400)) {
            if ((animation -= 10) < 0) animation += 0x1EC;
            changed = 1;
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= lbl_806DA048) {
                if ((animation += 10) >= 0x1EC) animation -= 0x1EC;
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= lbl_806DA050) {
                if ((animation -= 10) < 0) animation += 0x1EC;
                changed = 1;
                repeat = 10;
            }
        }
    } else {
        if (in->IsPressed(0x2000)) {
            if ((++animation) >= 0x1EC) animation = 0;
            changed = 1;
        }
        if (in->IsPressed(0x400)) {
            if ((--animation) < 0) animation = 0x1EB;
            changed = 1;
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= lbl_806DA048) {
                if ((++animation) >= 0x1EC) animation -= 0x1EC;
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= lbl_806DA050) {
                if ((--animation) < 0) animation += 0x1EC;
                changed = 1;
                repeat = 10;
            }
        }
    }
    if (changed) {
        Sprite_SetupAnim(sprite, animation, 1, 0);
        SpriteAnim_SetFlag(sprite, 1);
        dt = lbl_806DA03C;
    }
    if (repeat > 0) repeat--;
    if (in->IsPressed(0x800)) {
        if (SpriteAnim_IsLooping(sprite)) SpriteAnim_SetFlag(sprite, 0);
        else SpriteAnim_SetFlag(sprite, 1);
    }
    SprSlot_ClearAll();
    Sprite_AdvanceAnim(sprite, dt);
    return -2;
}

extern "C" {
extern const char *const lbl_806DA028;
extern const char *const lbl_806DA02C;
extern const float lbl_806DA030, lbl_806DA034, lbl_806DA038, lbl_806DA03C;
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
void OverlayText(int, int, int, const char *, ...);
int SpriteAnim_GetName(BrowserSprite *);
float SpriteAnim_GetLength(BrowserSprite *);
float SpriteAnim_GetTime(BrowserSprite *);
unsigned char SpriteAnim_IsLooping(BrowserSprite *);
void SpriteAnim_Draw(BrowserSprite *);
void SpriteHandle_DrawAllLayersThunk1();
}
void clFlashViewer::Draw() {
    const char *states[2];
    states[0] = lbl_806DA028;
    states[1] = lbl_806DA02C;
    if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() <= lbl_806DA030) {
        OverlayText(2, 0, 0, "[FLASH TEST MODE]");
        OverlayText(2, 0, 1, " NAME-%03d : %s", animation, SpriteAnim_GetName(sprite));
        OverlayText(2, 0, 2, " FRAME    : %f (MAX %f)", SpriteAnim_GetTime(sprite), SpriteAnim_GetLength(sprite));
        OverlayText(2, 0, 3, " LOOP     : %s", states[SpriteAnim_IsLooping(sprite)]);
        sprite->SetPos(lbl_806DA034, lbl_806DA038);
    } else {
        sprite->SetPos(lbl_806DA03C, lbl_806DA03C);
    }
    SpriteAnim_Draw(sprite);
    SpriteHandle_DrawAllLayersThunk1();
}
