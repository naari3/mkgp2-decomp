/* clFlashViewer: sprite animation browser, original deferred translation unit. */
#include "game/SpriteAnimIds.h"
#include "game/clFlashViewer.h"
#include "game/InputButtons.h"
#include "game/sprite/Sprite.h"
#include "game/types/InputManager.h"
#include "game/SpriteBrowser.h"
#include "game/clJobRunner.h"
#include "game/BootDispatcher.h"

/* The number of sprite animations the viewer steps through. */
enum FlashViewerLimit { FLASH_ANIMATION_COUNT = 0x1EC };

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
        sprite = new Sprite(SPR_ANI_100CC_NONSEL_END);
        sprite->SetLoop(1);
        sprite->SetPos(320.0f, 240.0f);
    }
};

extern "C" clJobRunner *clFlashViewer_Create() { return new clFlashViewer; }

clFlashViewer::~clFlashViewer() { delete sprite; }

/* Steps through the animations: item and cancel go one forward or back,
 * the steering repeats every 10 frames, and with the accelerator held each
 * step is 10. A new animation starts looping from its first frame; the
 * service button turns the loop on and off. */
int clFlashViewer::Update() {
    float dt = 0.016666f;
    unsigned char changed = 0;
    clInputInterface *in = GetInputManager()->GetPlayer(0);
    if (in->GetAccelerator() > 0.6f) {
        if (in->IsPressed(INPUT_ITEM)) {
            if ((animation += 10) >= FLASH_ANIMATION_COUNT) {
                animation -= FLASH_ANIMATION_COUNT;
            }
            changed = 1;
        }
        if (in->IsPressed(INPUT_CANCEL)) {
            if ((animation -= 10) < 0) {
                animation += FLASH_ANIMATION_COUNT;
            }
            changed = 1;
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= 0.5) {
                if ((animation += 10) >= FLASH_ANIMATION_COUNT) {
                    animation -= FLASH_ANIMATION_COUNT;
                }
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= -0.5f) {
                if ((animation -= 10) < 0) {
                    animation += FLASH_ANIMATION_COUNT;
                }
                changed = 1;
                repeat = 10;
            }
        }
    } else {
        if (in->IsPressed(INPUT_ITEM)) {
            if ((++animation) >= FLASH_ANIMATION_COUNT) {
                animation = 0;
            }
            changed = 1;
        }
        if (in->IsPressed(INPUT_CANCEL)) {
            if ((--animation) < 0) {
                animation = FLASH_ANIMATION_COUNT - 1;
            }
            changed = 1;
        }
        if (repeat <= 0) {
            if (in->GetSteering() >= 0.5) {
                if ((++animation) >= FLASH_ANIMATION_COUNT) {
                    animation -= FLASH_ANIMATION_COUNT;
                }
                changed = 1;
                repeat = 10;
            } else if (in->GetSteering() <= -0.5f) {
                if ((--animation) < 0) {
                    animation += FLASH_ANIMATION_COUNT;
                }
                changed = 1;
                repeat = 10;
            }
        }
    }
    if (changed) {
        sprite->SetupAnim(animation);
        sprite->SetLoop(1);
        dt = 0.0f;
    }
    if (repeat > 0) {
        repeat--;
    }
    if (in->IsPressed(INPUT_SERVICE)) {
        if (sprite->IsLooping()) {
            sprite->SetLoop(0);
        } else {
            sprite->SetLoop(1);
        }
    }
    SprSlot_ClearAll();
    sprite->AdvanceAnim(dt);
    return FLOWJUMP_STAY;
}

/* Shows the animation's number, name, time and loop state with the sprite
 * in the middle; holding the brake hides the text and moves the sprite to
 * the top left corner. */
void clFlashViewer::Draw() {
    const char *states[2] = {"OFF", "ON"};
    if (GetInputManager()->GetPlayer(0)->GetBrake() <= 0.6f) {
        OverlayText(2, 0, 0, "[FLASH TEST MODE]");
        OverlayText(2, 0, 1, " NAME-%03d : %s", animation, sprite->GetName());
        OverlayText(2, 0, 2, " FRAME    : %f (MAX %f)", sprite->GetTime(), sprite->GetLength());
        OverlayText(2, 0, 3, " LOOP     : %s", states[sprite->IsLooping()]);
        sprite->SetPos(320.0f, 240.0f);
    } else {
        sprite->SetPos(0.0f, 0.0f);
    }
    sprite->Draw();
    SpriteHandle_DrawAllLayersThunk1();
}
