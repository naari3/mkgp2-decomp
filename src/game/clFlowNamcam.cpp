/*
 * clFlowNamcam: the "take your NamCam photo / pick a frame" flow scene.
 *
 *   Confirm      @ 0x801C53A0 (non-virtual helper of Update)
 *   Draw         @ 0x801C569C
 *   Update       @ 0x801C5890
 *   ~clFlowNamcam @ 0x801C5C34
 *   clFlowNamcam @ 0x801C5E00
 *
 * Built with -inline deferred,auto, which emits functions last-to-first, so the source runs
 * in reverse address order (constructor first). See docs/notes/rtti_classes.md.
 * The RTTI names "clFlowNamcam"/"clFlowProcess" (.rodata 0x8039B1F8) and the
 * typeinfos (.sdata 0x806CFDD0) belong to this TU too.
 *
 * Update: the NamCam capture pump is an inline NamCamCapture member, which puts
 * the namcam pointer in r30 as in the target.
 */
#include "game/sprite/Sprite.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/GameIds.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/singleton.h"
#include "game/types/PlayerData.h"
#include "game/types/clMenuInput.h"
#include "game/types/clFlowProcess.h"


extern "C" {

struct InputManager;
#include "game/InputMgr.h"
#include "game/G2DLoad.h"
#include <dolphin/gx/GXManage.h>
/* clEzNamCam2's image copy; its header (NamCamFlow_missing_private.h) also
 * brings that unit's GX inlines, so the prototype is repeated here. */
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height, int format, unsigned short left, unsigned short top, unsigned short right, unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat);
#include "game/CardCreate_Page.h"
#include "game/PCBCheck.h"
#include "game/BootDispatcher.h"
#include "game/NamCam.h"
#include "game/PlayerData.h"
/* MSL's <stdlib.h> is not on the game units' include path */
int rand(void);
#include "game/SpriteGroupCreate.h"
#include "game/types/operator_new.h"

#include "game/types/BackupData.h"
#include "game/clGame.h"
extern unsigned char g_confirmFlag;

}

#include "game/types/Sprite.h"


#include "game/types/NamCamCapture.h"

#include "game/types/clInputInterface.h"


struct MileageEntry {
    int miles;
    short label, title;
};

#include "game/types/clFlowNamcam.h"
#include "game/SpriteHandle.h"
#include "game/clFlow.h"
#include "game/types/clMenuInput.h"

/* ------------------------------------------------------------------ */
/* clFlowNamcam (0x801C5E00)                                          */
/* ------------------------------------------------------------------ */
/* Per-character (title, icon) animation ids, then the mileage frames. */
static short mileageCharacter[CHARA_COUNT][2] = {
    {0x1cb7,0xc32}, /* CHARA_MARIO */
    {0x1cb8,0xc33}, /* CHARA_LUIGI */
    {0x1cc1,0xc3c}, /* CHARA_WARIO */
    {0x1cbb,0xc36}, /* CHARA_PEACH */
    {0x1cc3,0xc3e}, /* CHARA_BOWSER */
    {0x1cc0,0xc3b}, /* CHARA_TOAD */
    {0x1cc2,0xc3d}, /* CHARA_DK */
    {0x1cbc,0xc37}, /* CHARA_YOSHI */
    {0x1cb9,0xc34}, /* CHARA_PACMAN */
    {0x1cbf,0xc3a}, /* CHARA_MSPACMAN */
    {0x1cbd,0xc38}, /* CHARA_BLINKY */
    {0x1cba,0xc35}, /* CHARA_WALUIGI */
    {0x1cbe,0xc39} /* CHARA_MAMETCH */
};
static MileageEntry mileageEntries[NAMCAM_FRAMES - 1] = {
    {70,0xc44,0x1cc9},{310,0xc40,0x1cc5},{550,0xc3f,0x1cc4},
    {790,0xc41,0x1cc6},{1030,0xc42,0x1cc7},{1270,0xc45,0x1cca},
    {1510,0xc47,0x1ccc},{1750,0xc43,0x1cc8},{1990,0xc48,0x1ccd},
    {2230,0xc46,0x1ccb}
};

/* Frame 0 (the character's) is always offered; frame i of 1 to 10 once the
 * card's coin mileage reaches mileageEntries[i - 1] (below the first step,
 * one random frame instead); all of them without card play. The photo is
 * skipped (on to FLOW_CUP or FLOW_COURSE) when the card's NamCam setting
 * is off outside versus, or the camera is missing or switched off;
 * otherwise the prompt voice plays and lamp 0 lights. */
clFlowNamcam::clFlowNamcam() {
    SetSyncTarget(FLOW_NAMCAM);
    PreloadResource(0x18dd);
    for (int i = 0; i < NAMCAM_FRAMES; i++) {
        available[i] = 0;
    }
    available[0] = 1;
    if (GetCoinMilage(&g_playerData) < mileageEntries[0].miles) {
        available[rand() % (NAMCAM_FRAMES - 1) + 1] = 1;
    } else {
        for (int i = 1; i < NAMCAM_FRAMES; i++) {
            if (GetCoinMilage(&g_playerData) >= mileageEntries[i - 1].miles) {
                available[i] = 1;
            }
        }
    }
    if (!IsCardPlayAvailable()) {
        for (int i = 1; i < NAMCAM_FRAMES; i++) {
            available[i] = 1;
        }
    }
    for (int i = 0; i < NAMCAM_FRAMES; i++) {
        if (i == 0) {
            icons[i] = new Sprite(0x1b2, 0, 0);
            icons[i]->SetAnimParam(0xc32, mileageCharacter[g_characterId][1]);
            icons[i]->Preload();
            labels[i] = new Sprite(0x1ae, 0, 0);
            labels[i]->SetAnimParam(0x1cb7, mileageCharacter[g_characterId][0]);
            labels[i]->Preload();
        } else {
            if (available[i]) {
                icons[i] = new Sprite(0x1b3, 0, 0);
                icons[i]->SetAnimParam(0xc3f, mileageEntries[i - 1].label);
                icons[i]->Preload();
                icons[i]->alpha = 0.7f;
                icons[i]->SetScale(0.6f);
                count++;
            } else {
                icons[i] = new Sprite(0x1b1, 1, 0);
            }
            labels[i] = new Sprite(0x1ae, 0, 0);
            labels[i]->SetAnimParam(0x1cb7, mileageEntries[i - 1].title);
            labels[i]->Preload();
        }
        icons[i]->SetPos(51.0f * (float)i + 65.0f, 308.0f);
        icons[i]->SetFlag(1);
        labels[i]->SetPos(320.0f, 137.0f);
        labels[i]->SetFlag(1);
    }
    background = new Sprite(0x1ad, 0, 320.0f, 240.0f);
    title = new Sprite(0x5e, 1, 65.0f, 308.0f);
    frameA = new Sprite(0x5f, 1, 320.0f, 240.0f);
    frameB = new Sprite(0x63, 1, 320.0f, 240.0f);
    slots[0] = new Sprite(0x60, 0, 320.0f, 440.0f);
    slots[1] = new Sprite(0x61, 0, 320.0f, 440.0f);
    complete = 0;
    captured = 0;
    slot = 0;
    selection = 0;
    counter = 0;
    cursorL = 0;
    cursorR = 0;
    syncWait = 0;
    namcam = new NamCamCapture;
    next = -1;
    namcam->Start();
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
    }
    SetupBgSprites(0);
    g_confirmFlag = 0;
    unsigned char allow = 1;
    if (g_gameMode != GAMEMODE_VS && !g_playerData.camera) {
        allow = 0;
    }
    if (!allow || !CameraAvailable_Get() || CameraOff_Get() == 1) {
        if (g_gameMode == GAMEMODE_GP) {
            next = FLOW_CUP;
        } else if (g_gameMode == GAMEMODE_TA) {
            next = FLOW_COURSE;
        }
        skip = 1;
        prompt = 0;
        ticks = 0xd2;
    } else {
        skip = 0;
        prompt = new Sprite(0xcd, 0, 0.0f, 0.0f);
        ticks = 0;
        PlaySoundDSP(0x272);
        InitRumbleController(1);
        SetRumbleOutput(0, 1);
    }
    EndScreenFade(0);
}

/* ------------------------------------------------------------------ */
/* ~clFlowNamcam (0x801C5C34)                                         */
/* ------------------------------------------------------------------ */
clFlowNamcam::~clFlowNamcam() {
    int i;

    EndScreenFade(1);
    if (teSingleton<clMenuInput>::GetInstance()) {
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
    }
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    delete prompt;
    delete slots[0];
    delete slots[1];
    delete frameB;
    delete frameA;
    delete title;
    delete background;
    delete cursorL;
    delete cursorR;
    delete namcam;
    for (i = 0; i < NAMCAM_FRAMES; i++) {
        delete icons[i];
        delete labels[i];
    }
    ReleaseResource(0x18DD);
    SpriteHandle_ResetAll();
    SetupBgSprites(1);
}

/* ------------------------------------------------------------------ */
/* Update (0x801C5890)                                                */
/* ------------------------------------------------------------------ */
int clFlowNamcam::Update() {
    int i;
    int prev;
    int n;
    clMenuInput *input;

    RumbleUpdate();
    if (ticks != 0) {
        background->AdvanceAnim(0.0165f);
        title->AdvanceAnim(0.0165f);
        if (prompt != 0) {
            prompt->AdvanceAnim(0.033f);
        }
        if (--ticks == 0) {
            complete = 1;
            StartScreenFade(-57.0f);
            return next;
        }
        return -1;
    }
    if (complete != 0) {
        background->AdvanceAnim(0.0165f);
        SetSyncTarget(FLOW_NAMCAM + 1);
        if (syncWait == 0) {
            if (IsSyncReached() != 0) {
                syncWait = 8;
            }
        } else {
            if (--syncWait <= 0) {
                if (captured != 0) {
                    PCBComm_ResendDisplayContext();
                }
                next = FLOW_COURSE_BT;
            }
        }
        return next;
    }
    background->AdvanceAnim(0.0165f);
    namcam->Pump();
    input = teSingleton<clMenuInput>::GetInstance();
    if (input != 0) {
        prev = selection;
        if (teSingleton<clMenuInput>::GetInstance()->dir > 0) {
            for (n = 0xb; n != 0; n--) {
                if (++selection >= 0xb) {
                    selection = 0;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        } else if (teSingleton<clMenuInput>::GetInstance()->dir < 0) {
            for (n = 0xb; n != 0; n--) {
                if (--selection < 0) {
                    selection = 0xa;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        }
        if (prev != selection) {
            Sprite *spr;

            icons[prev]->alpha = 0.7f;
            spr = icons[prev];
            spr->SetScale(0.6f);
            icons[selection]->alpha = 1.0f;
            spr = icons[selection];
            spr->SetScale(1.0f);
            spr = title;
            spr->SetPos(51.0f * (float)selection + 65.0f, 308.0f);
            PlayCursorMoveSE();
        }
    }
    for (i = 0; i < 0xb; i++) {
        icons[i]->AdvanceAnim(0.0165f);
        labels[i]->AdvanceAnim(0.0165f);
    }
    title->AdvanceAnim(0.0165f);
    if (slots[slot] != 0) {
        if (slots[slot]->AdvanceAnim(0.0165f) == 0) {
            slot = (slot + 1) % 2;
            slots[slot]->SetAnimTime(0.0f);
        }
    }
    if (frameA != 0) {
        frameA->AdvanceAnim(0.0165f);
    }
    if (frameB != 0) {
        frameB->AdvanceAnim(0.0165f);
    }
    return Confirm();
}

/* ------------------------------------------------------------------ */
/* Draw (0x801C569C)                                                  */
/* ------------------------------------------------------------------ */
void clFlowNamcam::Draw() {
    int i;
    float dw;
    float dh;

    background->Draw();
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    dw = g_backupData.panel.namCamOffsetX;
    dh = g_backupData.panel.namCamOffsetY;
    if (skip == 0) {
        namcam->Draw(98.0f, 2.0f, 542.0f, 286.0f, dw, dh);
    }
    for (i = 0; i < 0xb; i++) {
        if (i != selection) {
            icons[i]->Draw();
        }
    }
    title->Draw();
    labels[selection]->Draw();
    icons[selection]->Draw();
    SprSlot_Create(0x18dd, 5, 0, 0, 0);
    SprSlot_SetPos(320.0f, 388.0f);
    SprSlot_Commit();
    if (ticks == 0 && complete == 0) {
        if (slots[slot] != 0) {
            slots[slot]->Draw();
        }
        if (frameA != 0) {
            frameA->Draw();
        }
        if (frameB != 0) {
            frameB->Draw();
        }
        if (cursorL != 0) {
            cursorL->Draw();
        }
        if (cursorR != 0) {
            cursorR->Draw();
        }
    }
    if (ticks != 0) {
        if (prompt != 0) {
            prompt->Draw();
        }
    }
    if (skip != 0) {
        SprSlot_Create(RES_NAMCAM_CAMERA_UNAVAILABLE, 5, 0, 0, 0);
        SprSlot_SetPos(320.0f, 160.0f);
        SprSlot_Commit();
    }
}

/* ------------------------------------------------------------------ */
/* Confirm (0x801C53A0)                                               */
/* ------------------------------------------------------------------ */
/* The camera frame, shifted by the operator's offsets. */
void DrawNamCamFrame(void *ctx, void *tex, int x, int y);

/* The photo countdown: the countdown sprites come at frame 360 and sounds
 * 0x276-0x278 play at 480, 540 and 600. When the countdown animation ends,
 * or the camera is ready and button 0x2000 is pressed, the photo is taken
 * (if the camera is ready: the camera frame is drawn into the display
 * buffer, shifted by the operator's offsets) and the next flow is picked:
 * the cup select for a Grand Prix, the course select for time attack.
 * Returns -1 until then (also on that frame), then the next flow. */
int clFlowNamcam::Confirm() {
    clInputInterface *player;
    unsigned char confirmed;

    if (next != -1) {
        return next;
    }
    counter++;
    if (counter == 0x168) {
        cursorL = new Sprite(0x5b, 1, 0);
        cursorR = new Sprite(0x5b, 1, 0);
        cursorL->SetPos(124.0f, 148.0f);
        cursorR->SetPos(514.0f, 148.0f);
    }
    if (counter == 0x1e0) {
        PlaySoundDSP(0x276);
    }
    if (counter == 0x21c) {
        PlaySoundDSP(0x277);
    }
    if (counter == 0x258) {
        PlaySoundDSP(0x278);
    }
    confirmed = 0;
    player = GetInputManager()->GetPlayer(0);
    if (cursorL != 0) {
        if (cursorL->AdvanceAnim(0.0165f) == 0) {
            confirmed = 1;
        }
    }
    if (namcam->ready != 0) {
        if (player->GetPressed(0x2000) != 0) {
            confirmed = 1;
        }
    }
    if (cursorR != 0) {
        cursorR->AdvanceAnim(0.0165f);
    }
    if (confirmed != 0) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        delete cursorL;
        delete cursorR;
        cursorL = 0;
        cursorR = 0;
        if (namcam->ready != 0) {
            void *ctx;
            /* cfgY before cfgX: the order decides whether `this` or cfgX is
             * given r31. */
            int cfgY;
            int cfgX;

            G2D_End();
            GXTexModeSync();
            cfgX = g_backupData.panel.namCamOffsetX;
            cfgY = g_backupData.panel.namCamOffsetY;
            ctx = GetDisplayContext(GetDisplayBufferIndex());
            DrawNamCamFrame(ctx, namcam->tex, cfgX, cfgY);
            G2D_Begin(0);
            captured = 1;
            SoundMgr_Play(0x16);
            g_namCamPhotoTaken = 1;
            g_confirmFlag = 1;
        }
        g_consecutiveWinsTier = selection;
        if (g_gameMode == GAMEMODE_GP) {
            next = FLOW_CUP;
        } else if (g_gameMode == GAMEMODE_TA) {
            next = FLOW_COURSE;
        }
        ticks = 0x50;
        return -1;
    }
    return next;
}

/* Emitted first (deferred), so its four edges open the constant pool; Confirm
 * holds it expanded and the linker drops this copy. The edges go through
 * locals: that keeps their conversion to int in the code. The name is a guess. */
void DrawNamCamFrame(void *ctx, void *tex, int x, int y) {
    float left = 96.75f;
    float top = 32.375f;
    float right = 239.25f;
    float bottom = 207.625f;

    DrawNamCamImage(ctx, tex, 0x140, 0xf0, 6, (int)left - x - 7, (int)top - y - 0xa, (int)right - x - 7,
                    (int)bottom - y - 0xa, 0x80, 0x80, 4);
}
