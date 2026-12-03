/* clSpriteViewer: sprite resource browser of the debug menu ("[SPRITE TEST MODE]").
 * One original deferred translation unit (0x801D3A70..0x801D4118): the
 * factory, destructor, Update and Draw, written in reverse address order
 * because -inline deferred emits functions last-to-first. */
#include "game/SpriteBrowser_private.h"
#include "game/types/clJobRunner.h"

extern "C" {
void Frame_SetClearColor(int, int, int, int);
void SpriteAnim_SetFlag(BrowserSprite *, int);
void Sprite_Destroy(BrowserSprite *, int);
int SpriteAnim_Release(BrowserSprite *);
int SpriteAnim_Load(BrowserSprite *, int, int, short *);
void SprSlot_ClearAll();
void Sprite_AdvanceAnim(BrowserSprite *, float);
const char *ResourceTable_GetFilePathPtr(int entry);
const char *fn_801228D4(int entry);
extern const float lbl_806DA058, lbl_806DA068, lbl_806DA06C, lbl_806DA070, lbl_806DA074, lbl_806DA078, lbl_806DA07C;
extern const double lbl_806DA060;
}

/* Parameter list handed to the sprite (one value, -1 terminated); Update and
 * the factory write the value. */
short lbl_806CFEA8[2] = {0, -1};

struct ViewerSprite {
    char pad0[0xC];
    float x;
    float y;
    char pad14[0x1C];

    ViewerSprite(int anim, int loop, short *arg);
};

struct clSpriteViewer : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clSpriteViewer();
    int resource;
    BrowserSprite *sprite;
    int repeat;

    clSpriteViewer() {
        Frame_SetClearColor(0x20, 0x60, 0x60, 0);
        resource = 0;
        repeat = 0;
        lbl_806CFEA8[0] = resource;
        sprite = (BrowserSprite *)new ViewerSprite(0x1EB, 1, lbl_806CFEA8);
        sprite->SetPos(lbl_806DA07C, lbl_806DA07C);
        SpriteAnim_SetFlag(sprite, 1);
    }
    void Reload() {
        SpriteAnim_Release(sprite);
        lbl_806CFEA8[0] = resource;
        SpriteAnim_Load(sprite, 0x1EB, 1, lbl_806CFEA8);
    }
    void Reload(int value) {
        SpriteAnim_Release(sprite);
        lbl_806CFEA8[0] = value;
        SpriteAnim_Load(sprite, 0x1EB, 1, lbl_806CFEA8);
    }
};

extern "C" clSpriteViewer *clSpriteViewer_Create() {
    return new clSpriteViewer;
}

clSpriteViewer::~clSpriteViewer() {
    Sprite_Destroy(sprite, 1);
}

int clSpriteViewer::Update() {
    clInputInterface *in = InputMgr_GetPlayer(GetInputManager(), 0);
    if (in->GetAccelerator() > lbl_806DA058) {
        if (in->IsPressed(0x2000)) {
            if ((resource += 50) >= 0x2B00) resource -= 0x2B00;
            Reload();
        }
        if (in->IsPressed(0x400)) {
            if ((resource -= 50) < 0) resource += 0x2B00;
            Reload();
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= lbl_806DA060) {
                if ((resource += 50) >= 0x2B00) resource -= 0x2B00;
                Reload(resource);
                repeat += 10;
            } else if (in->GetSteering() <= lbl_806DA068) {
                if ((resource -= 50) < 0) resource += 0x2B00;
                Reload(resource);
                repeat += 10;
            }
        }
    } else {
        if (in->IsPressed(0x2000)) {
            if ((++resource) >= 0x2B00) resource -= 0x2B00;
            Reload();
        }
        if (in->IsPressed(0x400)) {
            if ((--resource) < 0) resource += 0x2B00;
            Reload();
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= lbl_806DA060) {
                if ((++resource) >= 0x2B00) resource -= 0x2B00;
                Reload(resource);
                repeat += 10;
            } else if (in->GetSteering() <= lbl_806DA068) {
                if ((--resource) < 0) resource += 0x2B00;
                Reload(resource);
                repeat += 10;
            }
        }
    }
    if (in->IsPressed(0x800)) resource = 0;
    if (in->GetBrake() > lbl_806DA058) {
        sprite->SetPos(lbl_806DA06C, lbl_806DA070);
    } else {
        sprite->SetPos(lbl_806DA074, lbl_806DA070);
    }
    if (repeat > 0) repeat--;
    SprSlot_ClearAll();
    Sprite_AdvanceAnim(sprite, lbl_806DA078);
    return -2;
}

void clSpriteViewer::Draw() {
    if (InputMgr_GetPlayer(GetInputManager(), 0)->GetBrake() <= lbl_806DA058) {
        OverlayText(2, 0, 0, "[SPRITE TEST MODE]");
        OverlayText(2, 0, 1, "ID   : %05d", resource);
        if (ResourceTable_GetFilePathPtr(resource) != 0) {
            OverlayText(2, 0, 2, "FILE : %s", ResourceTable_GetFilePathPtr(resource));
        }
        if (fn_801228D4(resource) != 0) {
            OverlayText(2, 0, 3, "NAME : %s", fn_801228D4(resource));
        }
    }
    SpriteAnim_Draw(sprite);
    SpriteHandle_DrawAllLayersThunk1();
}
