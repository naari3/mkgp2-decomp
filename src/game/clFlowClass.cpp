/* clFlowClass (0x801C1F88..0x801C3470): the cc class select step of the
 * game flow (50/100/150 cc; holding the cancel button switches a solo game to
 * time attack, which offers only 100 and 150 cc). Built with deferred
 * inlining, so the definitions follow reverse address order. */
#include "game/InputButtons.h"
#include "game/clFlow.h"
#include "game/GameIds.h"
#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/types/size_t.h"
#include "game/types/clFlowClass.h"
#include "game/types/clInputInterface.h"
#include "game/types/AnimIds.h"

#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/speed_curves.h"
#include "game/InputMgr.h"
#include "game/clGame.h"
#include "game/PCBCheck.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/Sprite.h"
#include "game/SpriteHandle.h"
#include "game/types/teSingleton.h"

extern "C" {
struct InputManager;
}
static float interpolate(float start, float end, int frame, float duration) {
    float step = (end - start) / duration;
    return step * frame + start;
}

clFlowClass::clFlowClass() {
    SetSyncTarget(FLOW_CLASS);
    SpriteSystem_EnsureInit();
    PreloadResource(RES_VS_WAIT_TEXT);
    PreloadResource(RES_VS_WAIT_BAR);
    PreloadResource(RES_CCSEL_50CC);
    PreloadResource(RES_TITLE_CLASS_VS);
    PreloadResource(RES_TITLE_CLASS_GP);
    PreloadResource(RES_TITLE_CLASS_TA);
    PreloadResource(RES_CCSEL_TA_HINT);
    sprites[0] = new Sprite(0xE);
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
    selection = CCCLASS_100;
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
        extra = new Sprite(0x47);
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
        FlowGuide_Open(RES_TITLE_CLASS_VS);
    } else {
        FlowGuide_Open(RES_TITLE_CLASS_GP);
    }
    EndScreenFade(0);
}

clFlowClass::~clFlowClass() {
    EndScreenFade(1);
    MenuInput_Disable();
    FlowTimer_Set(-1.0f);
    DestroyRumbleController();
    ReleaseResource(RES_CCSEL_TA_HINT);
    ReleaseResource(RES_TITLE_CLASS_TA);
    ReleaseResource(RES_TITLE_CLASS_GP);
    ReleaseResource(RES_TITLE_CLASS_VS);
    ReleaseResource(RES_CCSEL_50CC);
    ReleaseResource(RES_VS_WAIT_BAR);
    ReleaseResource(RES_VS_WAIT_TEXT);
    /* Written out one by one: the three class sprites are deleted last
         * to first, one by one.
         * not matching: for (int i = 2; i >= 0; i--) delete this->sprites[i];
         * (12-27, lane 2: the destructor's code changes). */
    delete sprites[2];
    delete sprites[1];
    delete sprites[0];
    delete indicator;
    SpriteSystem_ReleaseResources();
    if (g_gameMode == GAMEMODE_VS) {
        g_ccClass = (CcClass)SyncSlot_GetRecv()->choice.bytes.cc;
    }
}

/* Runs the class select: the three class sprites and the title come in,
 * the cursor moves until TickConfirm picks a class, the other entries go,
 * and the pick plays out. In versus the class the host sends (sync slot)
 * is shown before the flow ends. Returns the next flow (result), or -1
 * while it runs. */
int clFlowClass::Update() {
    RumbleUpdate();
    if (advance) {
        ++state;
        advance = 0;
    }
    elapsed += 1.0f;
    switch (state) {
    case STATE_INTRO: {
        if (!sprites[1] && elapsed > 3.0f) {
            sprites[1] = new Sprite(4);
            if (g_gameMode == GAMEMODE_VS) {
                sprites[1]->SetPos(320.0f, 230.0f);
            } else {
                sprites[1]->SetPos(320.0f, 204.0f);
            }
        }
        if (!sprites[2] && elapsed > 5.0f) {
            sprites[2] = new Sprite(9);
            if (g_gameMode == GAMEMODE_VS) {
                sprites[2]->SetPos(491.0f, 230.0f);
            } else {
                sprites[2]->SetPos(491.0f, 204.0f);
            }
        }
        if (g_gameMode != GAMEMODE_VS && !indicatorStarted && elapsed > 10.0f) {
            indicatorStarted = 1;
            indicator = new Sprite(0x14, 1, 314.0f, 360.0f);
        }
        for (int i = 0; i < 3; ++i) {
            AnimIds anims = { { 333, 2, 332 } };
            if (sprites[i] && !sprites[i]->AdvanceAnim(0.0165f)) {
                sprites[i]->SetupAnim(anims.values[i]);
                sprites[i]->SetLoop(1);
                --count;
            }
        }
        if (extra && !extra->AdvanceAnim(0.0165f)) {
            extra->SetupAnim(0x46);
            extra->SetLoop(1);
            --count;
        }
        if (count == 0 && elapsed > 15.0f) {
            g_flowHintFade = 1;
            g_flowHintVariant = 0;
            FlowTimer_Set(timeLeft);
            left = new Sprite(0x9C, 1, 233.0f, 240.0f);
            right = new Sprite(0x9C, 1, 405.0f, 240.0f);
            SetRumbleOutput(0, 1);
            if (g_gameMode != GAMEMODE_VS) {
                SetRumbleOutput(1, 1);
            }
            advance = 1;
        }
        break;
    }
    case STATE_SELECT: {
        clInputInterface *player = GetInputManager()->GetPlayer(0);
        if (g_gameMode != GAMEMODE_VS) {
            if (player->GetHeld(INPUT_CANCEL)) {
                SetRumbleMode(1, RUMBLE_FLASH, 1);
                if (!mode) {
                    sprites[1]->SetPos(208.0f, 204.0f);
                    sprites[2]->SetPos(431.0f, 204.0f);
                    g_gameMode = GAMEMODE_TA;
                    FlowGuide_SetText(RES_TITLE_CLASS_TA);
                    FlowModeBanner_SetAnim(0);
                    mode = GAMEMODE_TA;
                    if (selection == CCCLASS_50) {
                        sprites[0]->SetupAnim(0x14D);
                        sprites[0]->SetLoop(1);
                        sprites[1]->SetupAnim(2);
                        sprites[1]->SetLoop(1);
                        PlaySelectChangeSE();
                        selection = CCCLASS_100;
                    }
                }
            } else if (mode == GAMEMODE_TA) {
                sprites[0]->SetPos(148.0f, 204.0f);
                sprites[1]->SetPos(320.0f, 204.0f);
                sprites[2]->SetPos(491.0f, 204.0f);
                g_gameMode = GAMEMODE_GP;
                FlowGuide_SetText(RES_TITLE_CLASS_GP);
                FlowModeBanner_SetAnim(0);
                mode = GAMEMODE_GP;
            }
        }
        if (teSingleton<clMenuInput>::GetInstance()) {
            int old = selection;
            clMenuInput *in = teSingleton<clMenuInput>::GetInstance();
            selection += in->dir;
            if (mode) {
                if (selection > CCCLASS_150) {
                    selection = CCCLASS_150;
                }
                if (selection < CCCLASS_100) {
                    selection = CCCLASS_100;
                }
            } else {
                if (selection > CCCLASS_150) {
                    selection = CCCLASS_150;
                }
                if (selection < CCCLASS_50) {
                    selection = CCCLASS_50;
                }
            }
            if (selection == CCCLASS_150) {
                selectedSpecial = 1;
            } else {
                selectedSpecial = 0;
            }
            if (old != selection) {
                AnimIds leave = { { 333, 331, 332 } };
                AnimIds enter = { { 12, 2, 7 } };
                sprites[old]->SetupAnim(leave.values[old]);
                sprites[old]->SetLoop(1);
                sprites[selection]->SetupAnim(enter.values[selection]);
                sprites[selection]->SetLoop(1);
                PlaySelectChangeSE();
            }
        }
        if (!mode) {
            left->SetPos(233.0f, 240.0f);
            if (selection == CCCLASS_50) {
                if (left) {
                    left->SetScale(1.0f, 1.0f);
                }
                if (right) {
                    right->SetScale(0.0f, 1.0f);
                }
            } else if (selection == CCCLASS_100) {
                if (left) {
                    left->SetScale(-1.0f, 1.0f);
                }
                if (right) {
                    right->SetScale(1.0f, 1.0f);
                }
            } else if (selection == CCCLASS_150) {
                if (left) {
                    left->SetScale(0.0f, 1.0f);
                }
                if (right) {
                    right->SetScale(-1.0f, 1.0f);
                }
            }
        } else {
            left->SetPos(320.0f, 240.0f);
            right->SetScale(0.0f, 0.0f);
            if (selection == CCCLASS_100) {
                if (left) {
                    left->SetScale(1.0f, 1.0f);
                }
            } else if (selection == CCCLASS_150) {
                if (left) {
                    left->SetScale(-1.0f, 1.0f);
                }
            }
        }
        if (left) {
            left->AdvanceAnim(0.0165f);
        }
        if (right) {
            right->AdvanceAnim(0.0165f);
        }
        for (int i = 0; i < 3; ++i) {
            if (sprites[i]) {
                sprites[i]->AdvanceAnim(0.0165f);
            }
        }
        if (indicator) {
            indicator->AdvanceAnim(0.0165f);
        }
        if (extra) {
            extra->AdvanceAnim(0.0165f);
        }
        if (TickConfirm() != -1) {
            delete left;
            delete right;
            left = 0;
            right = 0;
            advance = 1;
        }
        break;
    }
    case STATE_CLEAR_OTHERS:
        for (int i = 0; i < 3; ++i) {
            if (sprites[i] && !sprites[i]->AdvanceAnim(0.0165f) && i != selection) {
                delete sprites[i];
                sprites[i] = 0;
                --count;
            }
        }
        if (extra && !extra->AdvanceAnim(0.0165f)) {
            delete extra;
            extra = 0;
            --count;
        }
        if (count == 0) {
            advance = 1;
        }
        break;
    case STATE_CONFIRM: {
        AnimIds anims = { { 11, 1, 6 } };
        sprites[selection]->SetupAnim(anims.values[selection]);
        sprites[selection]->AdvanceAnim(0.0165f);
        FlowGuide_Close();
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
        advance = 1;
        break;
    }
    case STATE_EXIT:
        if (!sprites[selection]->AdvanceAnim(0.0165f) && !FlowGuide_IsActive()) {
            return result;
        }
        break;
    case STATE_VS_SYNC:
        for (int i = 0; i < 3; ++i) {
            if (sprites[i] && !sprites[i]->AdvanceAnim(0.0165f)) {
                AnimIds anims = { { 12, 2, 7 } };
                sprites[i]->SetupAnim(anims.values[i]);
                sprites[i]->SetLoop(1);
                SetSyncTarget(FLOW_CLASS + 1);
                fading = 1;
                StartScreenFade(0.0f);
            }
        }
        if (extra) {
            extra->AdvanceAnim(0.0165f);
        }
        if (g_currentSceneState == FLOW_CLASS + 1) {
            SetSyncTarget(FLOW_CLASS + 1);
            if (IsSyncReached()) {
                g_ccClass = (CcClass)SyncSlot_GetRecv()->choice.bytes.cc;
                result = FLOW_CHARA;
            }
            if (result != FLOW_CLASS + 1) {
                delete extra;
                extra = 0;
                selection = g_ccClass;
                advance = 1;
                ticks = 0;
                fading = 0;
                EndScreenFade(0);
                for (int i = 0; i < 3; ++i) {
                    AnimIds chosen = { { 13, 3, 8 } };
                    AnimIds other = { { 10, 0, 5 } };
                    if (sprites[i]) {
                        if (i == selection) {
                            sprites[i]->SetupAnim(chosen.values[i]);
                            startX = sprites[i]->x;
                            startY = sprites[i]->y;
                        } else {
                            sprites[i]->SetupAnim(other.values[i]);
                        }
                    }
                }
            }
        }
        break;
    case STATE_VS_SHOW_PICK:
        for (int i = 0; i < 3; ++i) {
            if (sprites[i] && !sprites[i]->AdvanceAnim(0.0165f)) {
                if (i == selection) {
                    AnimIds anims = { { 12, 2, 7 } };
                    sprites[i]->SetupAnim(anims.values[i]);
                    sprites[i]->SetLoop(1);
                } else {
                    delete sprites[i];
                    sprites[i] = 0;
                }
            }
        }
        ++ticks;
        if (ticks >= 20 && ticks <= 39) {
            sprites[selection]->x = interpolate(startX, 320.0f, ticks - 20, 20.0f);
            sprites[selection]->y = interpolate(startY, 230.0f, ticks - 20, 20.0f);
        }
        if (ticks > 110) {
            AnimIds anims = { { 11, 1, 6 } };
            sprites[selection]->SetupAnim(anims.values[selection]);
            advance = 1;
            count = 1;
            FlowGuide_Close();
        }
        break;
    case STATE_VS_EXIT:
        if (sprites[selection] && !sprites[selection]->AdvanceAnim(0.0165f)) {
            delete sprites[selection];
            sprites[selection] = 0;
            --count;
        }
        if (count == 0) {
            return result;
        }
        break;
    }
    return -1;
}

/* Draws the class buttons with the selected one on top (in time attack
 * the 50cc button is not drawn), the arrows, and once started the
 * indicator. Moving extra to (320, 374) again after drawing changes
 * nothing: the constructor put it there. */
void clFlowClass::Draw() {
    if (extra != 0) {
        extra->Draw();
    }
    if (indicatorStarted != 0) {
        SprSlot_Create(RES_CCSEL_TA_HINT, 5);
        SprSlot_SetPos(320.0f, 378.0f);
        SprSlot_Commit();
        if (indicator != 0) {
            indicator->Draw();
        }
    }
    if (mode) {
        if (selection != CCCLASS_100 && sprites[1] != 0) {
            sprites[1]->Draw();
        }
        if (selection != CCCLASS_150 && sprites[2] != 0) {
            sprites[2]->Draw();
        }
    } else {
        if (selection != CCCLASS_50 && sprites[0] != 0) {
            sprites[0]->Draw();
        }
        if (selection != CCCLASS_100 && sprites[1] != 0) {
            sprites[1]->Draw();
        }
        if (selection != CCCLASS_150 && sprites[2] != 0) {
            sprites[2]->Draw();
        }
    }
    if (sprites[selection] != 0) {
        sprites[selection]->Draw();
    }
    if (left != 0) {
        left->Draw();
    }
    if (right != 0) {
        right->Draw();
    }
    if (extra != 0) {
        extra->SetPos(320.0f, 374.0f);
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
    if (result != -1) return result;
    timeLeft -= 1.0f / 60.0f;
    GetInputManager()->GetPlayer(0);
    if (teSingleton<clMenuInput>::GetInstance()->held == MENUCMD_DECIDE || timeLeft < 0.0f) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        MenuInput_Disable();
        if (selection == CCCLASS_50) {
            g_ccClass = CCCLASS_50;
        }
        if (selection == CCCLASS_100) {
            g_ccClass = CCCLASS_100;
        }
        if (selection == CCCLASS_150) {
            g_ccClass = CCCLASS_150;
        }
        if (g_gameMode != GAMEMODE_VS) {
            g_gameMode = mode != 0;
            result = FLOW_CHARA;
            count = 3;
            for (int i = 0; i < 3; i++) {
                if (sprites[i]) {
                    if (i == selection) {
                        sprites[i]->SetupAnim(selected.values[i]);
                    } else {
                        sprites[i]->SetupAnim(normal.values[i]);
                    }
                }
            }
        } else {
            result = FLOW_CLASS + 1;
            state = clFlowClass::STATE_VS_DECIDED;
            for (int i = 0; i < 3; i++) {
                if (sprites[i] && i == selection) {
                    sprites[i]->SetupAnim(selected.values[i]);
                }
            }
        }
        /* Original bug: releases 0x18 and 0x1C as sprite handles, although
         * Update keeps flags there (perhaps left from another version of
         * the flow); a flag of 1 hits sprite handle 1 (original_bugs.md). */
        if (selectedSpecial) {
            SpriteHandle_Destroy(selectedSpecial);
        }
        if (indicatorStarted) {
            SpriteHandle_Destroy(indicatorStarted);
        }
        if (extra) {
            extra->SetupAnim(0x45);
        }
        delete indicator;
        indicator = 0;
        selectedSpecial = 0;
        indicatorStarted = 0;
        timeLeft = -1.0f;
        g_flowHintFade = -1;
        PlayDecideSE();
    }
    FlowTimer_Set(timeLeft);
    return result;
}
}
