/* clEzNamCam2: the photo-taking scene, with its countdown digits
 * (clEzNamCamCount) and the task list it owns (clYTaskManager /
 * clMnTaskManager); one TU 0x801F2B70..0x801F4EB0.
 * `-inline deferred,auto -sym on`: definitions in reverse address order; the
 * template and inline members land in their headers' .text sections.
 * docs/notes/rtti_classes.md, "clEzNamCam2 family". */
#include "game/NamCamFlow_private.h"
#include "game/types/InputManager.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
#include "game/NamCamFlow_layout_private.h"
#include "game/NamCamFlow_missing_private.h"

/* Vertex texture coordinates and positions of the photo quad (written by
 * NamCamImage::Draw), and the photo position and scale. */
/* GX vertex arrays (GXSetArray in NamCamImage::Draw): 32-byte aligned,
 * which puts the unit's .data on a 32-byte boundary (0x804E52C0). */
short g_namCamTexCoords[16] __attribute__((aligned(32))) = {0};
short g_namCamQuadPos[8] __attribute__((aligned(32))) = {0};
short g_namCamPhotoPosX = 305;
short g_namCamPhotoPosY = 140;
float g_namCamFrameScale = 1.0f;

#include "game/types/GXStateSaver.h"

static inline void NamCamAddCountdown(clYTaskManager<clMnTaskInterface> *list, int id, int number) {
    list->Add(new clEzNamCamCount(id, number), 0);
}

static inline void NamCamDrawBorders() {
    ResCtrl rc;
    rc.mode = RESCTRL_TEV_COLOR;
    rc.SetSize(lbl_806DA580, lbl_806DA584);
    rc.Show(lbl_806DA588, lbl_806DA58C, lbl_806DA590);
    rc.SetColor(0x1BFFFF);
    rc.DrawOnce(0);
    const float (*a)[2] = kNamCamBorderA;
    const float (*b)[2] = kNamCamBorderB;
    for (int i = 0; i < 4; ++i, ++a, ++b) {
        rc.Clear();
        rc.resId = 0x50B;
        float firstX = a[0][0];
        float firstY = a[0][1];
        rc.Show(firstX, firstY, lbl_806DA590);
        rc.DrawOnce(0);
        rc.Clear();
        rc.resId = 0x50C;
        float y, x;
        x = b[0][0];
        y = b[0][1];
        rc.Show(x, y, lbl_806DA590);
        rc.DrawOnce(0);
    }
}

static inline void NamCamCopyCapture(NamCamFlow *self) {
    if (self->camera == 1) {
        G2D_End();
        GXTexModeSync();
        int width = g_backupData.namCamOffsetX;
        int height = g_backupData.namCamOffsetY;
        void *context = GetDisplayContext(GetDisplayBufferIndex());
        DrawNamCamImage(context,
            self->capture->buffers.p->pixels, 320, 240, 6,
            (unsigned short)((int)lbl_806DA5B4 - width),
            (unsigned short)((int)lbl_806DA5B8 - height),
            (unsigned short)((int)lbl_806DA5BC - width),
            (unsigned short)((int)lbl_806DA5C0 - height), 128, 128, 4);
        G2D_Begin(0);
        if (self->camera == 1) PCBComm_ResendDisplayContext();
    }
}

void NamCamImage::Draw() {
    if (!this->ready) return;
    float width = g_backupData.namCamOffsetX;
    float height = g_backupData.namCamOffsetY;
    int left = (int)(16.0f - width);
    int right = (int)(16.0f + width);
    int top = (int)(12.0f - height);
    int bottom = (int)(12.0f + height);
    short y;
    int halfHeight;
    int xLeft;
    int x0 = (int)(305.0f + (float)-(160 - left));
    int x1 = (int)(305.0f + (float)(160 - right));
    int y0 = (int)(140.0f + (float)-(120 - top));
    int y1 = (int)(140.0f + (float)(120 - bottom));
    int u0 = (int)(0.8f * (float)left);
    int u1 = (int)(0.8f * (lbl_806DA588 - (float)right));
    int v0 = (int)(1.0666667f * (float)top);
    int v1 = (int)(1.0666667f * (lbl_806DA58C - (float)bottom));
    g_namCamQuadPos[0] = x0; g_namCamQuadPos[1] = y0;
    g_namCamQuadPos[2] = x1; g_namCamQuadPos[3] = y0;
    g_namCamQuadPos[4] = x1; g_namCamQuadPos[5] = y1;
    g_namCamQuadPos[6] = x0; g_namCamQuadPos[7] = y1;
    g_namCamTexCoords[0] = u0; g_namCamTexCoords[1] = v0;
    g_namCamTexCoords[2] = u1; g_namCamTexCoords[3] = v0;
    g_namCamTexCoords[4] = u1; g_namCamTexCoords[5] = v1;
    g_namCamTexCoords[6] = u0; g_namCamTexCoords[7] = v1;
    ((GXStateSaver *)display.p)->Save();
    OverlayView_Setup(0);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXLoadTexObj(&this->texture, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, 8);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX8);
    GXSetArray(GX_VA_TEX0, g_namCamTexCoords, 4);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    short halfWidth;
    halfWidth = (short)(lbl_806DA594 * g_namCamFrameScale);
    halfHeight = (short)(lbl_806DA5F8 * g_namCamFrameScale);
    short x = g_namCamPhotoPosX;
    y = g_namCamPhotoPosY;
    xLeft = x - halfWidth;
    NamCamPosition(xLeft, y - halfHeight); NamCamTexCoord(0);
    NamCamPosition(halfWidth + x, y - halfHeight); NamCamTexCoord(1);
    NamCamPosition(halfWidth + x, halfHeight + y); NamCamTexCoord(2);
    NamCamPosition(xLeft, halfHeight + y); NamCamTexCoord(3);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    ((GXStateSaver *)display.p)->Restore();
}

clEzNamCamCount::~clEzNamCamCount() {}

void clEzNamCamCount::Update() {
    ResCtrl rc;
    rc.resId = digit + RES_NAMCAM_DIGIT_0;
    rc.Show(x, y, lbl_806DA590);
    rc.SetColor(0xFFFFFF00 | (unsigned char)fade->Value());
    rc.SetScale(scale.p->Value());
    rc.DrawOnce(layer);
    if (timer == 15)
        scale.p->Set(lbl_806DA5C8, lbl_806DA590, 5);
    else if (timer == 40)
        scale.p->Set(lbl_806DA590, lbl_806DA5D8, 5);
    else if (timer == 45)
        scale.p->Set(lbl_806DA5D8, lbl_806DA5DC, 15);
    if (timer == 45) fade->Set(255, 0, 15);
    fade->Step();
    scale.p->Step();
    timer++;
    if (timer > 60) finishState = 1;
}

void clEzNamCamCount::Draw() {}

clNamcamMenuInterface::~clNamcamMenuInterface() {}

clEzNamCam2::clEzNamCam2(int whichPlayer, int mode) : clNamcamMenuInterface(whichPlayer),
    state(STATE_FADE_IN), list(new clMnTaskManager) {
    if (!CameraAvailable_Get()) camera = 0;
    else if (CameraOff_Get() == 1) camera = 0;
    else camera = 1;
    SetSyncTarget(FLOW_NAMCAM);
    TextRenderer_GetInstance();
    PreloadResource(0x50B);
    PreloadResource(0x50C);
    PreloadResource(RES_NAMCAM_DIGIT_0);
    if (!isEnglishVersion()) {
        PreloadResource(RES_NAMCAM_CAMERA_UNAVAILABLE);
        PreloadResource(kNamCamModes[whichPlayer][0]);
        PreloadResource(kNamCamIcons[whichPlayer][0]);
    } else {
        PreloadResource(RES_NAMCAM_CAMERA_UNAVAILABLE_E);
        PreloadResource(kNamCamModes[whichPlayer][1]);
        PreloadResource(kNamCamIcons[whichPlayer][1]);
    }
    text = new NamCamText[3];
    text->font = 1;
    text->SetPos(lbl_806DA570[0], lbl_806DA570[1]);
    if (Sci2Card_IsCardInReader()) text->SetTextureW(g_playerData.name);
    else text->SetTexture(lbl_806DA5AC);
    text[1].color = 0xFFFFFFBF;
    (text + 1)->SetScale(lbl_806DA5B0, lbl_806DA5B0);
    text[2].color = 0xFFFFFFBF;
    (text + 2)->SetScale(lbl_806DA5B0, lbl_806DA5B0);
    /* fakematch (scheduling): the first label loads Y before X in both layouts.
     * natural: pass both coordinates from the position table directly.
     * Tried 12-24, all with the first label's table address in r3 and X
     * loaded first (5 instructions per layout): the plain call; the table as
     * two {x, y} pairs, passed by member, by reference, or through one
     * reassigned local (the FlowPanel form, docs/thread_tips.md); `&text[1]`
     * and a local for the text; an inline wrapper taking the floats by value
     * or by reference, for the first label or for both; a pointer stepped
     * over the table.
     * 12-25 (fable thread): exact without volatile when y is assigned twice
     * in ways that leave no code (`y = y;`, an adjustment loop that runs zero
     * times, `y = c ? y + 1.0f : y` in a helper called with false); none of
     * them reads better, so the volatile stays. A reference to an {x, y} pair
     * gives the order, with X read at 0(r4) instead of from the pool base
     * (4 lines). Loops over the two labels are not unrolled. */
    if (!isEnglishVersion()) {
        float y = (const volatile float &)kNamCamEnglish[1];
        (text + 1)->SetPos(kNamCamEnglish[0], y);
        (text + 1)->SetTexture(g_namCamHintJp[0]);
        (text + 2)->SetPos(kNamCamEnglish[2], kNamCamEnglish[3]);
        (text + 2)->SetTexture(g_namCamHintJp[1]);
    } else {
        float y = (const volatile float &)kNamCamJapanese[1];
        (text + 1)->SetPos(kNamCamJapanese[0], y);
        (text + 1)->SetTexture(g_namCamHintEn[0]);
        (text + 2)->SetPos(kNamCamJapanese[2], kNamCamJapanese[3]);
        (text + 2)->SetTexture(g_namCamHintEn[1]);
    }
}

/* 0x801F4BA0, in a file of its own: under -sym on its .text section is
 * created when it is generated, after the holders' header and before
 * clYTaskManager.h's. */
#include "src/game/NamCamFlow_mntask.inc"

clEzNamCam2::~clEzNamCam2() {
    list.p->KillAll();
    /* Normal array destruction uses the global array-delete runtime. */
    ::delete[] text;
    ReleaseResource(0x50B);
    ReleaseResource(0x50C);
    ReleaseResource(RES_NAMCAM_DIGIT_0);
    if (!isEnglishVersion()) {
        ReleaseResource(RES_NAMCAM_CAMERA_UNAVAILABLE);
        ReleaseResource(kNamCamModes[player][0]);
        ReleaseResource(kNamCamIcons[player][0]);
    } else {
        ReleaseResource(RES_NAMCAM_CAMERA_UNAVAILABLE_E);
        ReleaseResource(kNamCamModes[player][1]);
        ReleaseResource(kNamCamIcons[player][1]);
    }
    CardName_ReleaseTexture();
}

extern "C" NamCamFlow *clEzNamCam2_Create(int player, int mode) {
    return (NamCamFlow *)new clEzNamCam2(player, mode);
}

void clEzNamCam2::Destroy() { delete this; }

extern "C" void NamCam_DrawLabels(NamCamFlow *self) {
    ResCtrl rc;
    int player = GetDisplayBufferIndex();
    int role = player;
    if (g_localPcbRole >= 2)
        role = ((signed char *)SyncSlot_GetRecv())[player + 0x11];
    rc.Clear();
    rc.resId = kNamCamIcons[self->player][role];
    rc.Show(lbl_806DA588, lbl_806DA598, lbl_806DA590);
    rc.SetScale(0.75f);
    rc.DrawOnce(1);
    rc.Clear();
    int japanese = isEnglishVersion();
    int resource = 0x1A9;
    if (!japanese) resource = 0x50F;
    rc.resId = resource;
    rc.Show(kNamCamLabels[0], kNamCamLabels[1], lbl_806DA590);
    rc.DrawOnce(1);
    rc.Clear();
    if (isEnglishVersion() == 0) resource = kNamCamPlayerLabels[player][0];
    else resource = kNamCamPlayerLabels[player][1];
    rc.resId = resource;
    rc.Show(kNamCamLabels[2], kNamCamLabels[3], lbl_806DA590);
    rc.DrawOnce(1);
    rc.Clear();
    if (isEnglishVersion() == 0) rc.resId = kNamCamModes[self->player][0];
    else rc.resId = kNamCamModes[self->player][1];
    rc.Show(lbl_806DA578[0], lbl_806DA578[1], lbl_806DA590);
    rc.DrawOnce(1);
    TextRenderer_Draw(TextRenderer_GetInstance(), self->text, 1);
}

extern "C" void NamCam_TickCountdown(NamCamFlow *self) {
    int time;
    int id;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    if (!self->camera) {
        if (--self->timer <= 0) {
            self->state = clEzNamCam2::STATE_FLASH;
            self->timer = g_namCamReviewTime;
            self->state = clEzNamCam2::STATE_REVIEW;
            self->color = 0;
        }
        return;
    }
    int number = 3;
    time = 180;
    id = 6;
    do {
        if (self->timer == time) {
            NamCamAddCountdown(self->list, id, number);
            clMnTaskInterface *task = self->list->Find(id);
            if (task) {
                clEzNamCamCount *counter = dynamic_cast<clEzNamCamCount *>(task);
                counter->x = lbl_806DA5CC;
                counter->y = lbl_806DA5D0;
            }
            NamCamAddCountdown(self->list, id + 1, number);
            task = self->list->Find(id + 1);
            if (task) {
                clEzNamCamCount *counter = dynamic_cast<clEzNamCamCount *>(task);
                counter->x = lbl_806DA5D4;
                counter->y = lbl_806DA5D0;
            }
        }
        --number;
        time -= 60;
        id -= 2;
    } while (number > 0);
    --self->timer;
    /* fakematch (regalloc): the time is added to a zero, which gives self one more
     * interference edge. Plain C, but not shown to be the original's wording.
     * natural: UiSE_TimeVoice(self->timer);
     * Measured 12-24: the natural call has the target's instructions, the
     * reload of the timer included; only the saved registers are permuted
     * (self in r26 and the list in r31 where the target has self in r31 and
     * the list in r30). The decrement spelled other ways, inline accessors
     * for the timer and other declaration orders of number/time/id/input
     * leave self last.
     * Counted 12-24 (tools/helpers/coalesced_degree.py, docs/thread_tips.md
     * "Saved registers handed out by cost"): self has 11 machine neighbours,
     * 6 long-lived ones (number, input, id, time and the two list copies)
     * and 11 merged copies in the natural form, 28 in all, one below the 29
     * free registers, so it is pushed before the four locals and coloured
     * after them. The volatile reload adds a twelfth merged copy (the
     * loaded timer, merged into r3) and self is coloured first. What is
     * missing is therefore one merged copy that meets self, anywhere in
     * the function. Forms that do not supply it: a plain, long or unsigned
     * local for the timer, an inline wrapper around the call (by value, by
     * reference, with a copy of its parameter), inline wrappers around
     * GetInputManager or InputManager::GetPlayer (the result goes straight on),
     * a local for the manager, a second task local, the new object kept in
     * a local before Add. 12-25 (lane 1): int/long flips of the 10 names
     * the function reaches, headers included (typeclimb.py, 1024 sets): no
     * change.
     * 12-25 (fable thread): a local that is assigned twice is not folded into
     * the call (docs/thread_tips.md), so the volatile read is gone. `|=` works
     * as `+=` does; `t = t`, `t += 0` and a helper with an unused adjustment
     * do not. `UiSE_TimeVoice(--self->timer)` also gives every register, but
     * passes the value on without the reload (5 lines). No effect: the scene
     * as clEzNamCam2 with its holders, `n * 60` and `n * 2` for time and id,
     * helpers for the end test, and other wordings of clEzNamCamCount's
     * constructor. */
    int voiceTime = 0;
    voiceTime += self->timer;
    UiSE_TimeVoice(voiceTime);
    bool finish = false;
    if (self->capture->ready && self->timer <= g_namCamSkipTime && input->IsPressed(0x2000))
        finish = true;
    if (self->timer <= 0) finish = true;
    if (finish) {
        self->state = clEzNamCam2::STATE_FLASH;
        self->fade->Set(255, 0, 8);
        self->color = 0xFFFFFF00;
        UiSE_NamCamDone();
        self->list->KillAll();
    }
}

/* fakematch (assumed function): the photo position debug scene, rebuilt from
 * what it leaves behind (matching_rules §0, 2026-12-02 12:55Z: invented
 * print functions stay fakematches). Nothing in the game creates it, so the
 * linker drops its code, table and record; its coordinates, strings and
 * class name stay in the unit's .rodata (0x803BE5A4..0x803BE658). The bodies
 * are ours. */
#include "game/Profiler.h"
class clEzNamCamDebug : public clNamcamMenuInterface {
public:
    clEzNamCamDebug(int player) : clNamcamMenuInterface(player) {}
    virtual ~clEzNamCamDebug() {}
    virtual void Destroy() { delete this; }
    virtual void Update();
    virtual void Draw();
};

void clEzNamCamDebug::Draw() {
    static const float kPos[4][2] = {
        {160.0f, 400.0f}, {170.0f, 420.0f}, {200.0f, 400.0f}, {207.5f, 420.0f},
    };
    OverlayText((int)kPos[0][0], (int)kPos[0][1], 0, "PHOTO SCALE = %7.3f％", g_namCamFrameScale);
    OverlayText((int)kPos[1][0], (int)kPos[1][1], 0, "PHOTO POS X = %d", g_namCamPhotoPosX);
    OverlayText((int)kPos[2][0], (int)kPos[2][1], 0, "PHOTO POS Y = %d", g_namCamPhotoPosY);
    OverlayText((int)kPos[3][0], (int)kPos[3][1], 0, "FRAME SCALE = %7.3f％", g_namCamFrameScale);
}

void clEzNamCamDebug::Update() {}

/* The two sprite requests are written out member by member: with them the
 * function has 31 statements, one more than automatic inlining takes, so
 * clEzNamCam2::Draw calls it as the target does (docs/thread_tips.md, the 30
 * statement rule). */
extern "C" void NamCam_DrawPrompt(NamCamFlow *self) {
    ResCtrl rc;
    if (self->camera == 1) {
        rc.Clear();
        int japanese = isEnglishVersion();
        int resource = 0x1A8;
        if (!japanese) resource = 0x50E;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = kNamCamConfirm[0];
        rc.y = kNamCamConfirm[1];
        rc.z = lbl_806DA590;
        rc.DrawOnce(1);
    }
    if (self->camera == 0) {
        rc.Clear();
        int japanese = isEnglishVersion();
        int resource = 0x1A7;
        if (!japanese) resource = 0x50D;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = lbl_806DA588;
        rc.y = lbl_806DA594;
        rc.z = lbl_806DA590;
        rc.DrawOnce(1);
    } else if (self->timer <= g_namCamSkipTime) {
        TextRenderer_Draw(TextRenderer_GetInstance(), self->text + 1, 1);
        TextRenderer_Draw(TextRenderer_GetInstance(), self->text + 2, 1);
    }
}

/* The body uses the plain view through a cast of this (a local alias
 * moves the first mr below the first load). */
#define self ((NamCamFlow *)this)
void clEzNamCam2::Update() {
    NamCamImage *image;
    void *pixels;
    NamCamSession *capture;
    NamCamBuffers *source;
    void *sourcePixels;
    NamCamBuffers *buffer;
    if (self->finished) return;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    clButtonLamp *sync;
    switch (self->state) {
    case clEzNamCam2::STATE_FADE_IN:
        sync = clButtonLamp_GetInstance();
        sync->mode[0] = 1;
        self->fade->Step();
        if (self->fade->Done()) self->state = clEzNamCam2::STATE_COUNTDOWN;
        break;
    case clEzNamCam2::STATE_COUNTDOWN:
        NamCam_TickCountdown(self);
        break;
    case clEzNamCam2::STATE_FLASH:
        sync = clButtonLamp_GetInstance();
        sync->mode[0] = 4;
        self->fade->Step();
        if (self->fade->Done()) {
            self->timer = g_namCamReviewTime;
            self->state = clEzNamCam2::STATE_REVIEW;
            self->color = 0;
        }
        break;
    case clEzNamCam2::STATE_REVIEW:
        sync = clButtonLamp_GetInstance();
        sync->mode[0] = 0;
        if (self->timer > 0) --self->timer;
        if (input->IsPressed(0x2500) || self->timer <= 0) {
            SetSyncTarget(FLOW_NAMCAM + 1); /* the photo step's second wait */
            self->state = clEzNamCam2::STATE_SYNC;
        }
        break;
    case clEzNamCam2::STATE_SYNC:
        if (IsSyncReached()) self->state = clEzNamCam2::STATE_COPY;
        break;
    case clEzNamCam2::STATE_COPY:
        NamCamCopyCapture(self);
        self->fade->Set(0, 255, 22);
        self->state = clEzNamCam2::STATE_FADE_OUT;
        break;
    case clEzNamCam2::STATE_FADE_OUT:
        self->fade->Step();
        if (self->fade->Done()) self->state = clEzNamCam2::STATE_FINISH;
        break;
    case clEzNamCam2::STATE_FINISH:
        self->finished = 1;
        self->state = -1;
        break;
    }
    NamCamDrawBorders();
    NamCam_DrawLabels(self);
    NamCam_DrawPrompt(self);
    if (self->state >= clEzNamCam2::STATE_FADE_IN && self->state <= clEzNamCam2::STATE_FLASH) {
        capture = self->capture;
        static int loadDelay = 0; /* frames to wait before the next capture is loaded */
        if (loadDelay > 0) --loadDelay;
        if (loadDelay <= 0) {
            char *handle;
            unsigned char descriptor[12];
            if (NamCam_PollImage(&handle, 0) == 1) {
                if (NamCam_LoadImage(handle, capture->pixels, descriptor) == 1) {
                    source = capture->buffers.p;
                    sourcePixels = capture->pixels;
                    memcpy(source->descriptor, descriptor, 12);
                    memcpy(source->pixels, sourcePixels, source->size);
                    buffer = capture->buffers.p;
                    image = capture->image.p;
                    pixels = buffer->pixels;
                    unsigned short *size = (unsigned short *)buffer->descriptor;
                    DCFlushRange(pixels, GXGetTexBufferSize(size[2], size[3], GX_TF_RGBA8, GX_FALSE, 0));
                    GXInitTexObj(&image->texture, pixels, size[2], size[3],
                        GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
                    GXInitTexObjLOD(&image->texture, GX_NEAR, GX_NEAR,
                        lbl_806DA59C, lbl_806DA59C, lbl_806DA59C, GX_FALSE, GX_FALSE, GX_ANISO_1);
                    image->ready = 1;
                }
                capture->ready = 1;
            }
            loadDelay = 0;
        }
    }
    self->list->Update();
    ResCtrl overlay;
    unsigned int color = self->color | (unsigned char)self->fade->Value();
    overlay.Clear();
    overlay.mode = RESCTRL_TEV_COLOR;
    overlay.SetSize(lbl_806DA580, lbl_806DA584);
    overlay.Show(lbl_806DA588, lbl_806DA58C, lbl_806DA590);
    overlay.SetColor(color);
    overlay.DrawOnce(7);
}
#undef self

void clEzNamCam2::Draw() {
    if (!done) {
        SpriteHandle_DrawSingleLayer(0);
        if (camera == 1) capture.p->image.p->Draw();
        SpriteHandle_DrawAllLayersThunk2();
    }
}

NamCamImage::NamCamImage() : ready(0),
    display((unsigned char *)new GXStateSaver), scratch(new unsigned char) {}

NamCamBuffers::NamCamBuffers() : size(0x4B000), pixels(0) {
    pixels = AllocArray(size);
}

NamCamSession::NamCamSession() : image(new NamCamImage), buffers(new NamCamBuffers),
    ready(0), pixels(AllocArray(0x4B000)) { NamCam_Init(); }

clNamcamMenuInterface::clNamcamMenuInterface(int whichPlayer) : capture(new NamCamSession),
    player(whichPlayer), fade(new clIntCounter), color(0) {
    if (!CameraAvailable_Get()) timer = g_namCamMenuTimeShort;
    else if (CameraOff_Get() == 1) timer = g_namCamMenuTimeShort;
    else timer = g_namCamMenuTime;
    fade->Set(255, 0, 22);
}
