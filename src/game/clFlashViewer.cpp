/* clFlashViewer: sprite animation browser, original deferred translation unit. */
#include "game/SpriteBrowser_private.h"
#include "game/types/clJobRunner.h"

extern "C" {
void Frame_SetClearColor(int, int, int, int);
void SpriteAnim_SetFlag(Sprite *, int);
void Sprite_Destroy(Sprite *, int);
}

struct clFlashViewer : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clFlashViewer();
    int animation;
    int repeat;
    int pad_C;
    Sprite *sprite;

    clFlashViewer() {
        Frame_SetClearColor(0, 0x8F, 0, 0);
        animation = 0;
        repeat = 0;
        sprite = new Sprite(0, 1, 0);
        SpriteAnim_SetFlag(sprite, 1);
        sprite->SetPos(320.0f, 240.0f);
    }
};

extern "C" clFlashViewer *clFlashViewer_Create() {
    return new clFlashViewer;
}

clFlashViewer::~clFlashViewer() {
    Sprite_Destroy(sprite, 1);
}

extern "C" {
void Sprite_SetupAnim(Sprite *, int, int, int);
void SpriteAnim_SetFlag(Sprite *, int);
void SprSlot_ClearAll();
void Sprite_AdvanceAnim(Sprite *, float);
}

int clFlashViewer::Update() {
    float dt = 0.016666f;
    unsigned char changed = 0;
    clInputInterface *in = InputMgr_GetPlayer(GetInputManager(), 0);
    if (in->GetAccelerator() > 0.6f) {
        if (in->IsPressed(0x2000)) {
            if ((animation += 10) >= 0x1EC) animation -= 0x1EC;
            changed = 1;
        }
        if (in->IsPressed(0x400)) {
            if ((animation -= 10) < 0) animation += 0x1EC;
            changed = 1;
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= 0.5) {
                if ((animation += 10) >= 0x1EC) animation -= 0x1EC;
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= (-0.5f)) {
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
            if (in->GetSteering() >= 0.5) {
                if ((++animation) >= 0x1EC) animation -= 0x1EC;
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= (-0.5f)) {
                if ((--animation) < 0) animation += 0x1EC;
                changed = 1;
                repeat = 10;
            }
        }
    }
    if (changed) {
        Sprite_SetupAnim(sprite, animation, 1, 0);
        SpriteAnim_SetFlag(sprite, 1);
        dt = 0.0f;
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
const char lbl_806DA020[] = "OFF";
const char lbl_806DA024[] = "ON";
const char *const lbl_806DA028 = lbl_806DA020;
const char *const lbl_806DA02C = lbl_806DA024;
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
void OverlayText(int, int, int, const char *, ...);
int SpriteAnim_GetName(Sprite *);
float SpriteAnim_GetLength(Sprite *);
float SpriteAnim_GetTime(Sprite *);
unsigned char SpriteAnim_IsLooping(Sprite *);
void SpriteAnim_Draw(Sprite *);
void SpriteHandle_DrawAllLayersThunk1();
}
void clFlashViewer::Draw() {
    const char *states[2];
    states[0] = lbl_806DA028;
    states[1] = lbl_806DA02C;
    if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() <= 0.6f) {
        OverlayText(2, 0, 0, "[FLASH TEST MODE]");
        OverlayText(2, 0, 1, " NAME-%03d : %s", animation, SpriteAnim_GetName(sprite));
        OverlayText(2, 0, 2, " FRAME    : %f (MAX %f)", SpriteAnim_GetTime(sprite), SpriteAnim_GetLength(sprite));
        OverlayText(2, 0, 3, " LOOP     : %s", states[SpriteAnim_IsLooping(sprite)]);
        sprite->SetPos(320.0f, 240.0f);
    } else {
        sprite->SetPos(0.0f, 0.0f);
    }
    SpriteAnim_Draw(sprite);
    SpriteHandle_DrawAllLayersThunk1();
}
