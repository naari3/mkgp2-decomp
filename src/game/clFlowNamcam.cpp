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
#include "game/SoundIds.h"
#include "game/InputButtons.h"
#include "game/sprite/Sprite.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/GameIds.h"
#include "game/voice/RaceVoice.h"
#include "game/Rumble.h"
#include "game/clsound/ClSound.h"
#include "game/types/PlayerData.h"
#include "game/InputMgr.h"
#include "game/G2DLoad.h"
#include "game/PCBCheck.h"
#include "game/BootDispatcher.h"
#include "game/PlayerData.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/operator_new.h"
#include "game/types/BackupData.h"
#include "game/clGame.h"
#include "game/types/Sprite.h"
#include "game/types/NamCamCapture.h"
#include "game/types/clInputInterface.h"
#include "game/types/clFlowNamcam.h"
#include "game/SpriteHandle.h"
#include "game/clFlow.h"
#include "libc/stdlib.h"

extern "C" {
struct InputManager;
#include <dolphin/gx/GXManage.h>
/* clEzNamCam2's image copy; its header (NamCamFlow_missing_private.h) also
 * brings that unit's GX inlines, so the prototype is repeated here. */
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height, int format, unsigned short left, unsigned short top, unsigned short right, unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat);

extern unsigned char g_confirmFlag;

}

struct MileageEntry {
    int miles;
    short label, title;
};

/* ------------------------------------------------------------------ */
/* clFlowNamcam (0x801C5E00)                                          */
/* ------------------------------------------------------------------ */
/* Per-character (title, icon) animation ids, then the mileage frames. */
struct MileageCharacterAnims {
    short title;
    short icon;
};
static MileageCharacterAnims mileageCharacter[CHARA_COUNT] = {
    {RES_NAMCAM_FRAME_MARIO,RES_CP_MARIO_CAP}, /* CHARA_MARIO */
    {RES_NAMCAM_FRAME_LUIGI,RES_CP_CAP_LUIGI}, /* CHARA_LUIGI */
    {RES_NAMCAM_FRAME_WARIO,RES_CP_CAP_WARIO}, /* CHARA_WARIO */
    {RES_NAMCAM_FRAME_PEACH,RES_CP_CAP_PEACH}, /* CHARA_PEACH */
    {RES_NAMCAM_FRAME_BOWSER,RES_CP_CAP_BOWSER}, /* CHARA_BOWSER */
    {RES_NAMCAM_FRAME_TOAD,RES_CP_CAP_TOAD}, /* CHARA_TOAD */
    {RES_NAMCAM_FRAME_DK,RES_CP_CAP_DK}, /* CHARA_DK */
    {RES_NAMCAM_FRAME_YOSHI,RES_CP_CAP_YOSHI}, /* CHARA_YOSHI */
    {RES_NAMCAM_FRAME_PACMAN,RES_CP_CAP_PACMAN}, /* CHARA_PACMAN */
    {RES_NAMCAM_FRAME_MSPACMAN,RES_CP_CAP_MSPACMAN}, /* CHARA_MSPACMAN */
    {RES_NAMCAM_FRAME_BLINKY,RES_CP_CAP_BLINKY}, /* CHARA_BLINKY */
    {RES_NAMCAM_FRAME_WALUIGI,RES_CP_CAP_WALUIGI}, /* CHARA_WALUIGI */
    {RES_NAMCAM_FRAME_MAMETCH,RES_CP_CAP_MAMETCH} /* CHARA_MAMETCH */
};
static MileageEntry mileageEntries[NAMCAM_FRAMES - 1] = {
    {70,RES_CP_WIG_PROFESSOR,RES_NAMCAM_FRAME_WIG_PROFESSOR},{310,RES_CP_WIG_COWBOY,RES_NAMCAM_FRAME_WIG_COWBOY},{550,RES_CP_WIG_COLOURFUL,RES_NAMCAM_FRAME_WIG_COLOURFUL},
    {790,RES_CP_WIG_CLEOPATRA,RES_NAMCAM_FRAME_WIG_CLEOPATRA},{1030,RES_CP_WIG_PIRATE,RES_NAMCAM_FRAME_WIG_PIRATE},{1270,RES_CP_WIG_SAMURAI,RES_NAMCAM_FRAME_WIG_SAMURAI},
    {1510,RES_CP_WIG_BEAR,RES_NAMCAM_FRAME_WIG_BEAR},{1750,RES_CP_WIG_CAT,RES_NAMCAM_FRAME_WIG_CAT},{1990,RES_CP_WIG_HATTER,RES_NAMCAM_FRAME_WIG_HATTER},
    {2230,RES_CP_WIG_DINOSAUR,RES_NAMCAM_FRAME_WIG_DINOSAUR}
};

/* Frame 0 (the character's) is always offered; frame i of 1 to 10 once the
 * card's coin mileage reaches mileageEntries[i - 1] (below the first step,
 * one random frame instead); all of them without card play. The photo is
 * skipped (on to FLOW_CUP or FLOW_COURSE) when the card's NamCam setting
 * is off outside versus, or the camera is missing or switched off;
 * otherwise the prompt voice plays and lamp 0 lights. */
clFlowNamcam::clFlowNamcam() {
    SetSyncTarget(FLOW_NAMCAM);
    PreloadResource(RES_NAMCAM_ALIGN_FACE_CAPTION);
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
            icons[i] = new Sprite(0x1b2, 0);
            icons[i]->SetAnimParam(RES_CP_MARIO_CAP, mileageCharacter[g_characterId].icon);
            icons[i]->Preload();
            labels[i] = new Sprite(0x1ae, 0);
            labels[i]->SetAnimParam(RES_NAMCAM_FRAME_MARIO, mileageCharacter[g_characterId].title);
            labels[i]->Preload();
        } else {
            if (available[i]) {
                icons[i] = new Sprite(0x1b3, 0);
                icons[i]->SetAnimParam(RES_CP_WIG_COLOURFUL, mileageEntries[i - 1].label);
                icons[i]->Preload();
                icons[i]->alpha = 0.7f;
                icons[i]->SetScale(0.6f);
                count++;
            } else {
                icons[i] = new Sprite(0x1b1);
            }
            labels[i] = new Sprite(0x1ae, 0);
            labels[i]->SetAnimParam(RES_NAMCAM_FRAME_MARIO, mileageEntries[i - 1].title);
            labels[i]->Preload();
        }
        icons[i]->SetPos(51.0f * (float)i + 65.0f, 308.0f);
        icons[i]->SetLoop(1);
        labels[i]->SetPos(320.0f, 137.0f);
        labels[i]->SetLoop(1);
    }
    background = new Sprite(0x1ad, 0, 320.0f, 240.0f);
    frameCursor = new Sprite(0x5e, 1, 65.0f, 308.0f);
    frameA = new Sprite(0x5f, 1, 320.0f, 240.0f);
    frameB = new Sprite(0x63, 1, 320.0f, 240.0f);
    slots[0] = new Sprite(0x60, 0, 320.0f, 440.0f);
    slots[1] = new Sprite(0x61, 0, 320.0f, 440.0f);
    complete = 0;
    captured = 0;
    slot = 0;
    selection = 0;
    counter = 0;
    countdownL = 0;
    countdownR = 0;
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
        ticks = 210;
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
    EndScreenFade(1);
    MenuInput_Disable();
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    delete prompt;
    delete slots[0];
    delete slots[1];
    delete frameB;
    delete frameA;
    delete frameCursor;
    delete background;
    delete countdownL;
    delete countdownR;
    delete namcam;
    for (int i = 0; i < NAMCAM_FRAMES; i++) {
        delete icons[i];
        delete labels[i];
    }
    ReleaseResource(RES_NAMCAM_ALIGN_FACE_CAPTION);
    SpriteHandle_ResetAll();
    SetupBgSprites(1);
}

/* ------------------------------------------------------------------ */
/* Update (0x801C5890)                                                */
/* ------------------------------------------------------------------ */
/* While ticks run (the camera prompt, or the 80 frames after the photo)
 * only the prompt animates; then the next flow is returned, or in versus
 * the cabinets are synchronised first (FLOW_COURSE_BT). Otherwise moves the
 * choice over the open frames and runs the countdown (Confirm). */
int clFlowNamcam::Update() {
    int prev;

    RumbleUpdate();
    if (ticks != 0) {
        background->AdvanceAnim(0.0165f);
        frameCursor->AdvanceAnim(0.0165f);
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
    clMenuInput *input = teSingleton<clMenuInput>::GetInstance();
    if (input != 0) {
        prev = selection;
        if (teSingleton<clMenuInput>::GetInstance()->dir > 0) {
            for (int n = NAMCAM_FRAMES; n != 0; n--) {
                if (++selection >= NAMCAM_FRAMES) {
                    selection = 0;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        } else if (teSingleton<clMenuInput>::GetInstance()->dir < 0) {
            for (int n = NAMCAM_FRAMES; n != 0; n--) {
                if (--selection < 0) {
                    selection = NAMCAM_FRAMES - 1;
                }
                if (available[selection] != 0) {
                    break;
                }
            }
        }
        if (prev != selection) {
            icons[prev]->alpha = 0.7f;
            Sprite *spr = icons[prev];
            spr->SetScale(0.6f);
            icons[selection]->alpha = 1.0f;
            spr = icons[selection];
            spr->SetScale(1.0f);
            spr = frameCursor;
            spr->SetPos(51.0f * (float)selection + 65.0f, 308.0f);
            PlayCursorMoveSE();
        }
    }
    for (int i = 0; i < NAMCAM_FRAMES; i++) {
        icons[i]->AdvanceAnim(0.0165f);
        labels[i]->AdvanceAnim(0.0165f);
    }
    frameCursor->AdvanceAnim(0.0165f);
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
    background->Draw();
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    float dw = g_backupData.panel.namCamOffsetX;
    float dh = g_backupData.panel.namCamOffsetY;
    if (skip == 0) {
        namcam->Draw(98.0f, 2.0f, 542.0f, 286.0f, dw, dh);
    }
    for (int i = 0; i < NAMCAM_FRAMES; i++) {
        if (i != selection) {
            icons[i]->Draw();
        }
    }
    frameCursor->Draw();
    labels[selection]->Draw();
    icons[selection]->Draw();
    SprSlot_Create(0x18dd, 5);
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
        if (countdownL != 0) {
            countdownL->Draw();
        }
        if (countdownR != 0) {
            countdownR->Draw();
        }
    }
    if (ticks != 0) {
        if (prompt != 0) {
            prompt->Draw();
        }
    }
    if (skip != 0) {
        SprSlot_Create(RES_NAMCAM_CAMERA_UNAVAILABLE, 5);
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
 * or the camera is ready and the item button is pressed, the photo is taken
 * (if the camera is ready: the camera frame is drawn into the display
 * buffer, shifted by the operator's offsets) and the next flow is picked:
 * the cup select for a Grand Prix, the course select for time attack.
 * The frame picked goes to g_namCamFrameChoice (the name plate and the
 * title of a wig frame). Returns -1 until then (also on that frame), then
 * the next flow. */
int clFlowNamcam::Confirm() {
    clInputInterface *player;

    if (next != -1) {
        return next;
    }
    counter++;
    if (counter == 360) {
        countdownL = new Sprite(0x5b);
        countdownR = new Sprite(0x5b);
        countdownL->SetPos(124.0f, 148.0f);
        countdownR->SetPos(514.0f, 148.0f);
    }
    if (counter == 480) {
        PlaySoundDSP(0x276);
    }
    if (counter == 540) {
        PlaySoundDSP(0x277);
    }
    if (counter == 600) {
        PlaySoundDSP(0x278);
    }
    unsigned char confirmed = 0;
    player = GetInputManager()->GetPlayer(0);
    if (countdownL != 0) {
        if (countdownL->AdvanceAnim(0.0165f) == 0) {
            confirmed = 1;
        }
    }
    if (namcam->ready != 0) {
        if (player->GetPressed(INPUT_ITEM) != 0) {
            confirmed = 1;
        }
    }
    if (countdownR != 0) {
        countdownR->AdvanceAnim(0.0165f);
    }
    if (confirmed != 0) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
        delete countdownL;
        delete countdownR;
        countdownL = 0;
        countdownR = 0;
        if (namcam->ready != 0) {
            /* cfgY before cfgX: the order decides whether `this` or cfgX is
             * given r31. */
            int cfgY;

            G2D_End();
            GXTexModeSync();
            int cfgX = g_backupData.panel.namCamOffsetX;
            cfgY = g_backupData.panel.namCamOffsetY;
            void *ctx = GetDisplayContext(GetDisplayBufferIndex());
            DrawNamCamFrame(ctx, namcam->tex, cfgX, cfgY);
            G2D_Begin(0);
            captured = 1;
            SoundMgr_Play(SE_NAMCAM_CONFIRM);
            g_namCamPhotoTaken = 1;
            g_confirmFlag = 1;
        }
        g_namCamFrameChoice = selection;
        if (g_gameMode == GAMEMODE_GP) {
            next = FLOW_CUP;
        } else if (g_gameMode == GAMEMODE_TA) {
            next = FLOW_COURSE;
        }
        ticks = 80;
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

    DrawNamCamImage(ctx, tex, 320, 240, 6, (int)left - x - 7, (int)top - y - 10, (int)right - x - 7,
                    (int)bottom - y - 10, 128, 128, 4);
}
