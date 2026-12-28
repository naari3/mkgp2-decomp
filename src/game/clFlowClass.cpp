/* clFlowClass (0x801C1F88..0x801C3470): the cc class select step of the
 * game flow (50/100/150 cc; holding pad bit 0x400 switches a solo game to
 * time attack, which offers only 100 and 150 cc). Built with deferred
 * inlining, so the definitions follow reverse address order. */
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/size_t.h"
#include "game/types/clFlowClass.h"
#include "game/types/clInputInterface.h"
#include "game/types/AnimIds.h"
#include "game/singleton.h"

#include "game/types/clMenuInput.h"
#include "game/speed_curves.h"

extern "C" {
extern int g_gameMode, g_currentSceneState; extern enum CcClass g_ccClass;
struct InputManager;
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
}
static inline float interpolate(float start, float end, int frame, float duration) {
    float step = (end - start) / duration;
    return step * frame + start;
}
#include "game/types/Sprite.h"
extern "C" {
#include "game/SpriteHandle.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/types/clMenuInput.h"
}

clFlowClass::clFlowClass() {
    SetSyncTarget(FLOW_CLASS);
    SpriteSystem_EnsureInit();
    PreloadResource(0x1B13);
    PreloadResource(RES_VS_WAIT_BAR);
    PreloadResource(0x1666);
    PreloadResource(0x1ADE);
    PreloadResource(0x1ADF);
    PreloadResource(0x1AE0);
    PreloadResource(0x166F);
    sprites[0] = new Sprite(0xE, 1, 0);
    if (g_gameMode == GAMEMODE_VS) {
        sprites[0]->SetPos(148.0f, 230.0f);
    } else {
        sprites[0]->SetPos(148.0f, 204.0f);
    }
    sprites[1] = 0;
    sprites[2] = 0;
    selectedSpecial = 0;
    indicatorStarted = 0;
    indicator = 0;
    elapsed = 0.0f;
    state = STATE_INTRO;
    unused40 = 0;
    advance = 0;
    selection = 1;
    result = -1;
    mode = GAMEMODE_GP;
    timeLeft = 20.0f;
    left = 0;
    right = 0;
    ticks = 0;
    startX = 0.0f;
    startY = 0.0f;
    fading = 0;
    if (g_gameMode != GAMEMODE_VS) {
        extra = new Sprite(0x47, 1, 0);
        count = 4;
    } else {
        extra = 0;
        count = 3;
    }
    if (extra != 0) {
        extra->SetPos(320.0f, 374.0f);
    }
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    InitBGM();
    SetupBgSprites(1);
    FlowTimer_Set(-1.0f);
    InitRumbleController(1);
    if (g_gameMode == GAMEMODE_VS) {
        FlowGuide_Open(0x1ADE);
    } else {
        FlowGuide_Open(0x1ADF);
    }
    EndScreenFade(0);
}

clFlowClass::~clFlowClass() {
    EndScreenFade(1);
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    }
    FlowTimer_Set(-1.0f);
    DestroyRumbleController();
    ReleaseResource(0x166F);
    ReleaseResource(0x1AE0);
    ReleaseResource(0x1ADF);
    ReleaseResource(0x1ADE);
    ReleaseResource(0x1666);
    ReleaseResource(RES_VS_WAIT_BAR);
    ReleaseResource(0x1B13);
    /* Written out one by one: the three class sprites are deleted last
         * to first, one by one.
         * not matching: for (int i = 2; i >= 0; i--) delete this->sprites[i];
         * (12-27, lane 2: the destructor's code changes). */
    delete this->sprites[2];
    delete this->sprites[1];
    delete this->sprites[0];
    delete this->indicator;
    SpriteSystem_ReleaseResources();
    if (g_gameMode == GAMEMODE_VS) {
        g_ccClass = (CcClass)SyncSlot_GetRecv()->choice.bytes.mode;
    }
}

/* Runs the class select: the three class sprites and the title come in,
 * the cursor moves until TickConfirm picks a class, the other entries go,
 * and the pick plays out. In versus the class the host sends (sync slot)
 * is shown before the flow ends. Returns the next flow (result), or -1
 * while it runs. */
int clFlowClass::Update() {
    RumbleUpdate();
    if (this->advance) {
        ++this->state;
        this->advance = 0;
    }
    this->elapsed += 1.0f;
    switch (this->state) {
    case STATE_INTRO: {
        if (!this->sprites[1] && this->elapsed > 3.0f) {
            this->sprites[1] = new Sprite(4, 1, 0);
            if (g_gameMode == GAMEMODE_VS) {
                this->sprites[1]->SetPos(320.0f, 230.0f);
            } else {
                this->sprites[1]->SetPos(320.0f, 204.0f);
            }
        }
        if (!this->sprites[2] && this->elapsed > 5.0f) {
            this->sprites[2] = new Sprite(9, 1, 0);
            if (g_gameMode == GAMEMODE_VS) {
                this->sprites[2]->SetPos(491.0f, 230.0f);
            } else {
                this->sprites[2]->SetPos(491.0f, 204.0f);
            }
        }
        if (g_gameMode != GAMEMODE_VS && !this->indicatorStarted && this->elapsed > 10.0f) {
            this->indicatorStarted = 1;
            this->indicator = new Sprite(0x14, 1, 314.0f, 360.0f);
        }
        for (int i = 0; i < 3; ++i) {
            AnimIds anims = { { 333, 2, 332 } };
            if (this->sprites[i] && !this->sprites[i]->AdvanceAnim(0.0165f)) {
                this->sprites[i]->SetupAnim(anims.values[i], 1, 0);
                this->sprites[i]->SetLoop(1);
                --this->count;
            }
        }
        if (this->extra && !this->extra->AdvanceAnim(0.0165f)) {
            this->extra->SetupAnim(0x46, 1, 0);
            this->extra->SetLoop(1);
            --this->count;
        }
        if (this->count == 0 && this->elapsed > 15.0f) {
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            FlowTimer_Set(this->timeLeft);
            this->left = new Sprite(0x9C, 1, 233.0f, 240.0f);
            this->right = new Sprite(0x9C, 1, 405.0f, 240.0f);
            SetRumbleOutput(0, 1);
            if (g_gameMode != GAMEMODE_VS) {
                SetRumbleOutput(1, 1);
            }
            this->advance = 1;
        }
        break;
    }
    case STATE_SELECT: {
        clInputInterface *player = GetInputManager()->GetPlayer(0);
        if (g_gameMode != GAMEMODE_VS) {
            if (player->GetHeld(0x400)) {
                SetRumbleMode(1, RUMBLE_FLASH, 1);
                if (!this->mode) {
                    this->sprites[1]->SetPos(208.0f, 204.0f);
                    this->sprites[2]->SetPos(431.0f, 204.0f);
                    g_gameMode = GAMEMODE_TA;
                    FlowGuide_SetText(0x1AE0);
                    FlowModeBanner_SetAnim(0);
                    this->mode = GAMEMODE_TA;
                    if (this->selection == 0) {
                        this->sprites[0]->SetupAnim(0x14D, 1, 0);
                        this->sprites[0]->SetLoop(1);
                        this->sprites[1]->SetupAnim(2, 1, 0);
                        this->sprites[1]->SetLoop(1);
                        PlaySelectChangeSE();
                        this->selection = 1;
                    }
                }
            } else if (this->mode == GAMEMODE_TA) {
                this->sprites[0]->SetPos(148.0f, 204.0f);
                this->sprites[1]->SetPos(320.0f, 204.0f);
                this->sprites[2]->SetPos(491.0f, 204.0f);
                g_gameMode = GAMEMODE_GP;
                FlowGuide_SetText(0x1ADF);
                FlowModeBanner_SetAnim(0);
                this->mode = GAMEMODE_GP;
            }
        }
        if (teSingleton<clMenuInput>::GetInstance()) {
            int old = this->selection;
            clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
            this->selection += in->dir;
            if (this->mode) {
                if (this->selection > 2) {
                    this->selection = 2;
                }
                if (this->selection < 1) {
                    this->selection = 1;
                }
            } else {
                if (this->selection > 2) {
                    this->selection = 2;
                }
                if (this->selection < 0) {
                    this->selection = 0;
                }
            }
            if (this->selection == 2) {
                this->selectedSpecial = 1;
            } else {
                this->selectedSpecial = 0;
            }
            if (old != this->selection) {
                AnimIds leave = { { 333, 331, 332 } };
                AnimIds enter = { { 12, 2, 7 } };
                this->sprites[old]->SetupAnim(leave.values[old], 1, 0);
                this->sprites[old]->SetLoop(1);
                this->sprites[this->selection]->SetupAnim(enter.values[this->selection], 1, 0);
                this->sprites[this->selection]->SetLoop(1);
                PlaySelectChangeSE();
            }
        }
        if (!this->mode) {
            this->left->SetPos(233.0f, 240.0f);
            if (this->selection == 0) {
                if (this->left) {
                    this->left->SetScale(1.0f, 1.0f);
                }
                if (this->right) {
                    this->right->SetScale(0.0f, 1.0f);
                }
            } else if (this->selection == 1) {
                if (this->left) {
                    this->left->SetScale(-1.0f, 1.0f);
                }
                if (this->right) {
                    this->right->SetScale(1.0f, 1.0f);
                }
            } else if (this->selection == 2) {
                if (this->left) {
                    this->left->SetScale(0.0f, 1.0f);
                }
                if (this->right) {
                    this->right->SetScale(-1.0f, 1.0f);
                }
            }
        } else {
            this->left->SetPos(320.0f, 240.0f);
            this->right->SetScale(0.0f, 0.0f);
            if (this->selection == 1) {
                if (this->left) {
                    this->left->SetScale(1.0f, 1.0f);
                }
            } else if (this->selection == 2) {
                if (this->left) {
                    this->left->SetScale(-1.0f, 1.0f);
                }
            }
        }
        if (this->left) {
            this->left->AdvanceAnim(0.0165f);
        }
        if (this->right) {
            this->right->AdvanceAnim(0.0165f);
        }
        for (int i = 0; i < 3; ++i) {
            if (this->sprites[i]) {
                this->sprites[i]->AdvanceAnim(0.0165f);
            }
        }
        if (this->indicator) {
            this->indicator->AdvanceAnim(0.0165f);
        }
        if (this->extra) {
            this->extra->AdvanceAnim(0.0165f);
        }
        if (this->TickConfirm() != -1) {
            delete this->left;
            delete this->right;
            this->left = 0;
            this->right = 0;
            this->advance = 1;
        }
        break;
    }
    case STATE_CLEAR_OTHERS:
        for (int i = 0; i < 3; ++i) {
            if (this->sprites[i] && !this->sprites[i]->AdvanceAnim(0.0165f) && i != this->selection) {
                delete this->sprites[i];
                this->sprites[i] = 0;
                --this->count;
            }
        }
        if (this->extra && !this->extra->AdvanceAnim(0.0165f)) {
            delete this->extra;
            this->extra = 0;
            --this->count;
        }
        if (this->count == 0) {
            this->advance = 1;
        }
        break;
    case STATE_CONFIRM: {
        AnimIds anims = { { 11, 1, 6 } };
        this->sprites[this->selection]->SetupAnim(anims.values[this->selection], 1, 0);
        this->sprites[this->selection]->AdvanceAnim(0.0165f);
        FlowGuide_Close();
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
        this->advance = 1;
        break;
    }
    case STATE_EXIT:
        if (!this->sprites[this->selection]->AdvanceAnim(0.0165f) && !FlowGuide_IsActive()) {
            return this->result;
        }
        break;
    case STATE_VS_SYNC:
        for (int i = 0; i < 3; ++i) {
            if (this->sprites[i] && !this->sprites[i]->AdvanceAnim(0.0165f)) {
                AnimIds anims = { { 12, 2, 7 } };
                this->sprites[i]->SetupAnim(anims.values[i], 1, 0);
                this->sprites[i]->SetLoop(1);
                SetSyncTarget(FLOW_CLASS + 1);
                this->fading = 1;
                StartScreenFade(0.0f);
            }
        }
        if (this->extra) {
            this->extra->AdvanceAnim(0.0165f);
        }
        if (g_currentSceneState == FLOW_CLASS + 1) {
            SetSyncTarget(FLOW_CLASS + 1);
            if (IsSyncReached()) {
                g_ccClass = (CcClass)SyncSlot_GetRecv()->choice.bytes.mode;
                this->result = FLOW_CHARA;
            }
            if (this->result != FLOW_CLASS + 1) {
                delete this->extra;
                this->extra = 0;
                this->selection = g_ccClass;
                this->advance = 1;
                this->ticks = 0;
                this->fading = 0;
                EndScreenFade(0);
                for (int i = 0; i < 3; ++i) {
                    AnimIds chosen = { { 13, 3, 8 } };
                    AnimIds other = { { 10, 0, 5 } };
                    if (this->sprites[i]) {
                        if (i == this->selection) {
                            this->sprites[i]->SetupAnim(chosen.values[i], 1, 0);
                            this->startX = this->sprites[i]->x;
                            this->startY = this->sprites[i]->y;
                        } else {
                            this->sprites[i]->SetupAnim(other.values[i], 1, 0);
                        }
                    }
                }
            }
        }
        break;
    case STATE_VS_SHOW_PICK:
        for (int i = 0; i < 3; ++i) {
            if (this->sprites[i] && !this->sprites[i]->AdvanceAnim(0.0165f)) {
                if (i == this->selection) {
                    AnimIds anims = { { 12, 2, 7 } };
                    this->sprites[i]->SetupAnim(anims.values[i], 1, 0);
                    this->sprites[i]->SetLoop(1);
                } else {
                    delete this->sprites[i];
                    this->sprites[i] = 0;
                }
            }
        }
        ++this->ticks;
        if (this->ticks >= 20 && this->ticks <= 39) {
            this->sprites[this->selection]->x = interpolate(this->startX, 320.0f, this->ticks - 20, 20.0f);
            this->sprites[this->selection]->y = interpolate(this->startY, 230.0f, this->ticks - 20, 20.0f);
        }
        if (this->ticks > 110) {
            AnimIds anims = { { 11, 1, 6 } };
            this->sprites[this->selection]->SetupAnim(anims.values[this->selection], 1, 0);
            this->advance = 1;
            this->count = 1;
            FlowGuide_Close();
        }
        break;
    case STATE_VS_EXIT:
        if (this->sprites[this->selection] && !this->sprites[this->selection]->AdvanceAnim(0.0165f)) {
            delete this->sprites[this->selection];
            this->sprites[this->selection] = 0;
            --this->count;
        }
        if (this->count == 0) {
            return this->result;
        }
        break;
    }
    return -1;
}

void clFlowClass::Draw() {
    if (this->extra != 0) {
        this->extra->Draw();
    }
    if (this->indicatorStarted != 0) {
        SprSlot_Create(0x166F, 5, 0, 0, 0);
        SprSlot_SetPos(320.0f, 378.0f);
        SprSlot_Commit();
        if (this->indicator != 0) {
            this->indicator->Draw();
        }
    }
    if (this->mode) {
        if (this->selection != 1 && this->sprites[1] != 0) {
            this->sprites[1]->Draw();
        }
        if (this->selection != 2 && this->sprites[2] != 0) {
            this->sprites[2]->Draw();
        }
    } else {
        if (this->selection != 0 && this->sprites[0] != 0) {
            this->sprites[0]->Draw();
        }
        if (this->selection != 1 && this->sprites[1] != 0) {
            this->sprites[1]->Draw();
        }
        if (this->selection != 2 && this->sprites[2] != 0) {
            this->sprites[2]->Draw();
        }
    }
    if (this->sprites[this->selection] != 0) {
        this->sprites[this->selection]->Draw();
    }
    if (this->left != 0) {
        this->left->Draw();
    }
    if (this->right != 0) {
        this->right->Draw();
    }
    if (this->extra != 0) {
        this->extra->SetPos(320.0f, 374.0f);
    }
}

/* ---- clFlowClass::TickConfirm (first in .text: -inline deferred emits in reverse order) ---- */
#include "game/FlowScene.h"
extern "C" {
/* Counts the time left down; a press (clMenuInput::held) or the time
 * running out picks the class under the cursor (g_ccClass). A solo game
 * then sets g_gameMode from the mode and goes on to the character select;
 * versus waits for the other cabinets (STATE_VS_DECIDED). Returns the next
 * flow once picked, else -1. */
int clFlowClass::TickConfirm() {
    AnimIds selected = { { 13, 3, 8 } };
    AnimIds normal = { { 10, 0, 5 } };
    if (this->result != -1) return this->result;
    this->timeLeft -= 0.016666668f;
    GetInputManager()->GetPlayer(0);
    if (teSingleton<clMenuInput>::GetInstance()->held == 1 || this->timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        if (teSingleton<clMenuInput>::GetInstance()) {
            teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
        }
        if (this->selection == 0) {
            g_ccClass = CCCLASS_50;
        }
        if (this->selection == 1) {
            g_ccClass = CCCLASS_100;
        }
        if (this->selection == 2) {
            g_ccClass = CCCLASS_150;
        }
        if (g_gameMode != GAMEMODE_VS) {
            g_gameMode = this->mode != 0;
            this->result = FLOW_CHARA;
            this->count = 3;
            for (int i = 0; i < 3; i++) {
                if (this->sprites[i]) {
                    if (i == this->selection) {
                        this->sprites[i]->SetupAnim(selected.values[i], 1, 0);
                    } else {
                        this->sprites[i]->SetupAnim(normal.values[i], 1, 0);
                    }
                }
            }
        } else {
            this->result = FLOW_CLASS + 1;
            this->state = clFlowClass::STATE_VS_DECIDED;
            for (int i = 0; i < 3; i++) {
                if (this->sprites[i] && i == this->selection) {
                    this->sprites[i]->SetupAnim(selected.values[i], 1, 0);
                }
            }
        }
        /* Releases 0x18 and 0x1C as sprite handles, although Update keeps
         * flags there: this tick is from another version of the flow. */
        if (this->selectedSpecial) {
            SpriteHandle_Destroy(this->selectedSpecial);
        }
        if (this->indicatorStarted) {
            SpriteHandle_Destroy(this->indicatorStarted);
        }
        if (this->extra) {
            this->extra->SetupAnim(0x45, 1, 0);
        }
        delete this->indicator;
        this->indicator = 0;
        this->selectedSpecial = 0;
        this->indicatorStarted = 0;
        this->timeLeft = -1.0f;
        g_flowHintFade = -1;
        PlayDecideSE();
    }
    FlowTimer_Set(this->timeLeft);
    return this->result;
}
}
