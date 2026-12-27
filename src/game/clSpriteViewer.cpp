/* clSpriteViewer: sprite resource browser of the debug menu ("[SPRITE TEST MODE]").
 * One original deferred translation unit (0x801D3A70..0x801D4118): the
 * factory, destructor, Update and Draw, written in reverse address order
 * because -inline deferred emits functions last-to-first. */
#include "game/sprite/Sprite.h"
#include "game/types/InputManager.h"
#include "game/ResourceTable.h"
#include "game/SpriteBrowser_private.h"
#include "game/types/clJobRunner.h"
#include "game/BootDispatcher.h"


/* Parameter list handed to the sprite (one value, -1 terminated); Update and
 * the factory write the value. */
short g_spriteViewerResList[2] = {0, -1};

struct clSpriteViewer : clJobRunner {
    virtual int Update();
    virtual void Draw();
    virtual ~clSpriteViewer();
    int resource;
    Sprite *sprite;
    int repeat;

    clSpriteViewer() {
        Frame_SetClearColor(0x20, 0x60, 0x60, 0);
        resource = 0;
        repeat = 0;
        g_spriteViewerResList[0] = resource;
        sprite = new Sprite(0x1EB, 1, g_spriteViewerResList);
        sprite->SetPos(100.0f, 100.0f);
        sprite->SetFlag(1);
    }
    void Reload() {
        sprite->Release();
        g_spriteViewerResList[0] = resource;
        sprite->Load(0x1EB, 1, g_spriteViewerResList);
    }
    void Reload(int value) {
        sprite->Release();
        g_spriteViewerResList[0] = value;
        sprite->Load(0x1EB, 1, g_spriteViewerResList);
    }
};

extern "C" clSpriteViewer *clSpriteViewer_Create() { return new clSpriteViewer; }

clSpriteViewer::~clSpriteViewer() { delete sprite; }

int clSpriteViewer::Update() {
    clInputInterface *in = GetInputManager()->GetPlayer(0);
    if (in->GetAccelerator() > 0.6f) {
        if (in->IsPressed(0x2000)) {
            if ((resource += 50) >= 0x2B00) {
                resource -= 0x2B00;
            }
            Reload();
        }
        if (in->IsPressed(0x400)) {
            if ((resource -= 50) < 0) {
                resource += 0x2B00;
            }
            Reload();
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= 0.5) {
                if ((resource += 50) >= 0x2B00) {
                    resource -= 0x2B00;
                }
                Reload(resource);
                repeat += 10;
            } else if (in->GetSteering() <= -0.5f) {
                if ((resource -= 50) < 0) {
                    resource += 0x2B00;
                }
                Reload(resource);
                repeat += 10;
            }
        }
    } else {
        if (in->IsPressed(0x2000)) {
            if ((++resource) >= 0x2B00) {
                resource -= 0x2B00;
            }
            Reload();
        }
        if (in->IsPressed(0x400)) {
            if ((--resource) < 0) {
                resource += 0x2B00;
            }
            Reload();
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= 0.5) {
                if ((++resource) >= 0x2B00) {
                    resource -= 0x2B00;
                }
                Reload(resource);
                repeat += 10;
            } else if (in->GetSteering() <= -0.5f) {
                if ((--resource) < 0) {
                    resource += 0x2B00;
                }
                Reload(resource);
                repeat += 10;
            }
        }
    }
    if (in->IsPressed(0x800)) {
        resource = 0;
    }
    if (in->GetBrake() > 0.6f) {
        sprite->SetPos(0.0f, 240.0f);
    } else {
        sprite->SetPos(320.0f, 240.0f);
    }
    if (repeat > 0) {
        repeat--;
    }
    SprSlot_ClearAll();
    sprite->AdvanceAnim(0.0165f);
    return -2;
}

void clSpriteViewer::Draw() {
    if (GetInputManager()->GetPlayer(0)->GetBrake() <= 0.6f) {
        OverlayText(2, 0, 0, "[SPRITE TEST MODE]");
        OverlayText(2, 0, 1, "ID   : %05d", resource);
        if (ResourceTable_GetFilePathPtr(resource) != 0) {
            OverlayText(2, 0, 2, "FILE : %s", ResourceTable_GetFilePathPtr(resource));
        }
        if (ResourceTable_GetName(resource) != 0) {
            OverlayText(2, 0, 3, "NAME : %s", ResourceTable_GetName(resource));
        }
    }
    sprite->Draw();
    SpriteHandle_DrawAllLayersThunk1();
}
