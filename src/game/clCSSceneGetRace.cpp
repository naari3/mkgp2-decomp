/* clCSSceneGetRace (0x80224ECC..0x802253EC): the "new race" banner (sprite
 * animation 0x68; clResultType00 runs it after the coin mileage), shown after
 * a Grand Prix race whose result improved the rank, except after rounds 3
 * and 7. A black screen fades in, the banner fades in and is held for 120
 * frames or until the button, then it fades out and the black screen is
 * taken away; in every other case the scene is done at once.
 * One TU with RTTI, so it owns the vtable __vt__16clCSSceneGetRace, the base list
 * clCSSceneGetRace_data_804EDF08, the type_info objects and the class-name strings.
 * Built with -inline deferred: the functions stand in the reverse of their
 * .text order. */
#include "game/Rumble.h"
/*
 * 0x80224ECC..0x802253EC: fade-in/out banner scene (vtable __vt__16clCSSceneGetRace,
 * base clSceneInterface __vt__16clSceneInterface). Fades the screen in, shows a sprite
 * for up to two seconds (or until the button is pressed) and fades out.
 */

#include "game/types/size_t.h"
#include "game/types/ResCtrl.h"
extern "C++" {
#include "game/types/operator_new.h"
}

#include "game/types/clMenuInput.h"

#include "game/types/Sprite.h"

#include "game/types/SpritePairOwner.h"

#include "game/types/RoundResult.h"

#include "game/clGame.h"
#include "game/CreditMgr.h"
#include "game/types/SpriteResourceId.h"
#include "game/SpriteHandle.h"
extern "C" {
void Sprite_CreateOnce(Sprite **out, const SpriteResourceId *resource, int enabled, float x, float y);
}

static inline void DeleteSprite(Sprite *&s) {
    if (s) {
        delete s;
        s = 0;
    }
}

#include "game/types/clSceneInterface.h"

struct clCSSceneGetRace : clSceneInterface {
    /* state: Update's steps; a scene with nothing to show starts at
     * FADE_OUT, already done */
    enum State {
        STATE_FADE_IN = 0,
        STATE_SHOW_IN = 1,
        STATE_SHOW = 2,       /* until a press or 120 frames */
        STATE_SHOW_OUT = 3,
        STATE_FADE_OUT = 4
    };
    SpritePairOwner *obj;
    int xc;
    int timer;
    int state;
    Sprite *spr[1];
    int fade;
    clCSSceneGetRace();
    ~clCSSceneGetRace();
    void Destroy();
    void Update();
    void Draw();
};
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"

static SpriteResourceId sBannerSprite = { 0x68 };

extern "C" clSceneInterface *clCSSceneGetRace_Create(void) { return new clCSSceneGetRace; }

void clCSSceneGetRace::Destroy() { delete this; }

/* After a GP race that improved the rank (not after the last rounds and not
 * when an ending follows), shows a banner (sprite 0x68) over a darkened
 * screen; otherwise the scene is done at once. */
clCSSceneGetRace::clCSSceneGetRace() {
    obj = 0;
    xc = 0;
    timer = 0;
    state = STATE_FADE_IN;
    spr[0] = 0;
    obj = new SpritePairOwner(-1, -1, -1, -1, 5);
    bool show = false;
    if (g_gameMode == GAMEMODE_GP && RoundResult_GetInstance()->rankImproved == 1 && g_roundIndex != ROUND_INDEX_LAST_NORMAL &&
        g_roundIndex != ROUND_INDEX_LAST) {
        show = true;
    }
    if (RoundResult_GetInstance()->ending >= 0) {
        done = 1;
        state = STATE_FADE_OUT;
    }
    CreditMgr_SetActiveSlot(1);
    InitRumbleController(1);
    if (!show) {
        state = STATE_FADE_OUT;
        done = 1;
    }
    Sprite_CreateOnce(&spr[0], &sBannerSprite, 1, 320.0f, 220.0f);
    spr[0]->alpha = 0.0f;
    ResCtrl rc;
    rc.mode = RESCTRL_TEV_COLOR;
    rc.SetSize(640.0f, 480.0f);
    rc.Show(320.0f, 240.0f);
    rc.SetColor(0);
    fade = rc.CreateHandle(3);
}

clCSSceneGetRace::~clCSSceneGetRace() {
    DestroyRumbleController();
    SpriteHandle_Destroy(fade);
    if (obj) {
        delete obj;
        obj = 0;
    }
    for (int i = 0; i < 1; i++) {
        DeleteSprite(spr[i]);
    }
}

/* Darkens the screen over 30 frames, fades the banner in, holds it 120 frames
 * or until the button, fades it out. Note: STATE_FADE_OUT clears the dark
 * layer at once rather than fading it. */
void clCSSceneGetRace::Update() {
    if (done == 1) {
        return;
    }
    bool pressed = false;
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE) {
        pressed = true;
    }
    switch (state) {
    case STATE_FADE_IN:
        SpriteHandle_SetCornerAlpha(fade, 255.0f * (timer / 30.0f));
        if (timer >= 30) {
            state = STATE_SHOW_IN;
            timer = 0;
        }
        break;
    case STATE_SHOW_IN:
        spr[0]->alpha = timer / 20.0f;
        if (timer >= 20) {
            state = STATE_SHOW;
            timer = 0;
        }
        break;
    case STATE_SHOW:
        if (timer >= 120 || pressed) {
            state = STATE_SHOW_OUT;
            timer = 0;
        }
        break;
    case STATE_SHOW_OUT:
        spr[0]->alpha = 1.0f - timer / 20.0f;
        if (timer >= 20) {
            state = STATE_FADE_OUT;
            timer = 0;
        }
        break;
    case STATE_FADE_OUT: {
        float alpha = 0.0f;
        SpriteHandle_SetCornerAlpha(fade, alpha);
    }
        if (timer >= 30) {
            done = 1;
        }
        break;
    }
    timer++;
    if (spr[0]) {
        spr[0]->AdvanceAnim(0.0165f);
    }
    obj->Tick();
    SpriteHandle_RecomputeCull(fade);
}

void clCSSceneGetRace::Draw() {
    if (spr[0]) {
        spr[0]->Draw();
    }
    obj->Draw();
}
