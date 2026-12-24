/* clEzNamCam2: the photo-taking scene, with its countdown digits
 * (clEzNamCamCount) and the task list it owns (clYTaskManager /
 * clMnTaskManager); one TU 0x801F2B70..0x801F4EB0.
 * `-inline deferred,auto -sym on`: definitions in reverse address order; the
 * template and inline members land in their headers' .text sections.
 * docs/notes/rtti_classes.md, "clEzNamCam2 family".
 * The root cleanup uses __dt__16clSceneInterfaceFv via the per-TU EH name bridge. */
#include "game/NamCamFlow_private.h"
#include "game/NamCamFlow_layout_private.h"
#include "game/NamCamFlow_missing_private.h"

/* Vertex texture coordinates and positions of the photo quad (written by
 * NamCamImage::Draw), and the photo position and scale. */
/* FAKEMATCH: nine zero words at 0x804E529C, the size of this unit's three
 * weak counter tables (clCounterInterface, clFloatCounter, clIntCounter;
 * 3 words each). The original mwld zero-filled dropped weak tables in place
 * (see clEzTop in docs/notes/rtti_classes.md); ours removes them, so the
 * space is spelled out here. */
#pragma force_active on
static unsigned int NamCamFlow_droppedWeakTables[9] = {0};
#pragma force_active reset
short g_namCamTexCoords[16] = {0};
short g_namCamQuadPos[8] = {0};
short g_namCamPhotoPosX = 305;
short g_namCamPhotoPosY = 140;
float g_namCamFrameScale = 1.0f;

#include "game/types/NamCamTexture.h"

static inline void NamCamAddCountdown(clYTaskManager<clMnTaskInterface> *list, int id, int number) {
    list->Add(new clEzNamCamCount(id, number), 0);
}

static inline void NamCamDrawBorders() {
    ResCtrl rc;
    rc.mode = 2;
    rc.SetSize(lbl_806DA580, lbl_806DA584);
    rc.Show(lbl_806DA588, lbl_806DA58C, lbl_806DA590);
    rc.SetColor(0x1BFFFF);
    SpriteHandle_DrawOnce(&rc, 0);
    const float (*a)[2] = kNamCamBorderA;
    const float (*b)[2] = kNamCamBorderB;
    for (int i = 0; i < 4; ++i, ++a, ++b) {
        ResCtrl_Clear(&rc);
        rc.resId = 0x50B;
        float firstX = a[0][0];
        float firstY = a[0][1];
        rc.Show(firstX, firstY, lbl_806DA590);
        SpriteHandle_DrawOnce(&rc, 0);
        ResCtrl_Clear(&rc);
        rc.resId = 0x50C;
        float y, x;
        x = b[0][0];
        y = b[0][1];
        rc.Show(x, y, lbl_806DA590);
        SpriteHandle_DrawOnce(&rc, 0);
    }
}

static inline void NamCamCopyCapture(NamCamFlow *self) {
    if (self->camera == 1) {
        GX_BeginDraw();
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
        GX_EndDraw(0);
        if (self->camera == 1) ResetIOPorts();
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
    NamCamTexture_ctor(this->display.p);
    OverlayView_Setup(0);
    GXSetZCompLoc(0);
    GXSetZMode(0, 7, 1);
    GXLoadTexObj(this->texture, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 0, 3, 0);
    GXSetVtxAttrFmt(0, 13, 1, 2, 8);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(13, 2);
    GXSetArray(13, g_namCamTexCoords, 4);
    GXBegin(128, 0, 4);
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
    GXSetZCompLoc(1);
    GXSetZMode(1, 3, 1);
    NamCamTexture_Restore(this->display.p);
}

clEzNamCamCount::~clEzNamCamCount() {}

void clEzNamCamCount::Update() {
    clEzNamCamCount *self = this;
    ResCtrl rc;
    rc.resId = self->resource + 0x68C;
    rc.Show(self->x, self->y, lbl_806DA590);
    rc.SetColor(0xFFFFFF00 | (unsigned char)self->fade->Value());
    rc.SetScale(self->scale.p->Value());
    SpriteHandle_DrawOnce(&rc, self->layer);
    if (self->timer == 15)
        self->scale.p->Set(lbl_806DA5C8, lbl_806DA590, 5);
    else if (self->timer == 40)
        self->scale.p->Set(lbl_806DA590, lbl_806DA5D8, 5);
    else if (self->timer == 45)
        self->scale.p->Set(lbl_806DA5D8, lbl_806DA5DC, 15);
    if (self->timer == 45) self->fade->Set(255, 0, 15);
    self->fade->Step();
    self->scale.p->Step();
    self->timer++;
    if (self->timer > 60) self->finishState = 1;
}

void clEzNamCamCount::Draw() {}

clNamcamMenuInterface::~clNamcamMenuInterface() {}

clEzNamCam2::clEzNamCam2(int whichPlayer, int mode) : clNamcamMenuInterface(whichPlayer),
    state(0), list(new clMnTaskManager) {
    if (!GetVBlankFlag()) camera = 0;
    else if (VBlankValue_Get() == 1) camera = 0;
    else camera = 1;
    SetSyncTarget(19);
    TextRenderer_GetInstance();
    PreloadResource(0x50B);
    PreloadResource(0x50C);
    PreloadResource(0x68C);
    if (!isJapanese()) {
        PreloadResource(0x50D);
        PreloadResource(kNamCamModes[whichPlayer][0]);
        PreloadResource(kNamCamIcons[whichPlayer][0]);
    } else {
        PreloadResource(0x1A7);
        PreloadResource(kNamCamModes[whichPlayer][1]);
        PreloadResource(kNamCamIcons[whichPlayer][1]);
    }
    text = new NamCamText[3];
    text->font = 1;
    TexMgr_SetPos(text, lbl_806DA570[0], lbl_806DA570[1]);
    if (Sci2Card_IsCardInReader()) TexMgr_SetTextureW(text, &g_playerData);
    else TexMgr_SetTexture(text, lbl_806DA5AC);
    text[1].color = 0xFFFFFFBF;
    TexMgr_SetScale(text + 1, lbl_806DA5B0, lbl_806DA5B0);
    text[2].color = 0xFFFFFFBF;
    TexMgr_SetScale(text + 2, lbl_806DA5B0, lbl_806DA5B0);
    /* fakematch (scheduling): the first label loads Y before X in both layouts.
     * natural: pass both coordinates from the position table directly.
     * Tried 12-24, all with the first label's table address in r3 and X
     * loaded first (5 instructions per layout): the plain call; the table as
     * two {x, y} pairs, passed by member, by reference, or through one
     * reassigned local (the FlowPanel form, docs/thread_tips.md); `&text[1]`
     * and a local for the text; an inline wrapper taking the floats by value
     * or by reference, for the first label or for both; a pointer stepped
     * over the table. */
    if (!isJapanese()) {
        float y = (const volatile float &)kNamCamEnglish[1];
        TexMgr_SetPos(text + 1, kNamCamEnglish[0], y);
        TexMgr_SetTexture(text + 1, g_namCamHintJp[0]);
        TexMgr_SetPos(text + 2, kNamCamEnglish[2], kNamCamEnglish[3]);
        TexMgr_SetTexture(text + 2, g_namCamHintJp[1]);
    } else {
        float y = (const volatile float &)kNamCamJapanese[1];
        TexMgr_SetPos(text + 1, kNamCamJapanese[0], y);
        TexMgr_SetTexture(text + 1, g_namCamHintEn[0]);
        TexMgr_SetPos(text + 2, kNamCamJapanese[2], kNamCamJapanese[3]);
        TexMgr_SetTexture(text + 2, g_namCamHintEn[1]);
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
    ReleaseResource(0x68C);
    if (!isJapanese()) {
        ReleaseResource(0x50D);
        ReleaseResource(kNamCamModes[player][0]);
        ReleaseResource(kNamCamIcons[player][0]);
    } else {
        ReleaseResource(0x1A7);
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
    ResCtrl_Clear(&rc);
    rc.resId = kNamCamIcons[self->player][role];
    rc.Show(lbl_806DA588, lbl_806DA598, lbl_806DA590);
    rc.SetScale(0.75f);
    SpriteHandle_DrawOnce(&rc, 1);
    ResCtrl_Clear(&rc);
    int japanese = isJapanese();
    int resource = 0x1A9;
    if (!japanese) resource = 0x50F;
    rc.resId = resource;
    rc.Show(kNamCamLabels[0], kNamCamLabels[1], lbl_806DA590);
    SpriteHandle_DrawOnce(&rc, 1);
    ResCtrl_Clear(&rc);
    if (isJapanese() == 0) resource = kNamCamPlayerLabels[player][0];
    else resource = kNamCamPlayerLabels[player][1];
    rc.resId = resource;
    rc.Show(kNamCamLabels[2], kNamCamLabels[3], lbl_806DA590);
    SpriteHandle_DrawOnce(&rc, 1);
    ResCtrl_Clear(&rc);
    if (isJapanese() == 0) rc.resId = kNamCamModes[self->player][0];
    else rc.resId = kNamCamModes[self->player][1];
    rc.Show(lbl_806DA578[0], lbl_806DA578[1], lbl_806DA590);
    SpriteHandle_DrawOnce(&rc, 1);
    TextRenderer_Draw(TextRenderer_GetInstance(), self->text, 1);
}

extern "C" void NamCam_TickCountdown(NamCamFlow *self) {
    int time;
    int id;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    if (!self->camera) {
        if (--self->timer <= 0) {
            self->state = 2;
            self->timer = lbl_806DA858;
            self->state = 3;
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
    /* fakematch (regalloc): the counted reload gives self one more interference edge.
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
     * GetInputManager or InputMgr_GetPlayer (the result goes straight on),
     * a local for the manager, a second task local, the new object kept in
     * a local before Add. */
    int timer = (const volatile int &)self->timer;
    UiSE_TimeVoice(timer);
    bool finish = false;
    if (self->capture->ready && self->timer <= lbl_806DA854 && input->IsPressed(0x2000))
        finish = true;
    if (self->timer <= 0) finish = true;
    if (finish) {
        self->state = 2;
        self->fade->Set(255, 0, 8);
        self->color = 0xFFFFFF00;
        UiSE_NamCamDone();
        self->list->KillAll();
    }
}

/* The photo position debug scene. Nothing in the game creates it, so the
 * linker drops its code, table and record; its coordinates, strings and
 * class name stay in the unit's .rodata (0x803BE5A4..0x803BE658). */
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
 * NamCamFlow::Draw calls it as the target does (docs/thread_tips.md, the 30
 * statement rule). */
extern "C" void NamCam_DrawPrompt(NamCamFlow *self) {
    ResCtrl rc;
    if (self->camera == 1) {
        ResCtrl_Clear(&rc);
        int japanese = isJapanese();
        int resource = 0x1A8;
        if (!japanese) resource = 0x50E;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = kNamCamConfirm[0];
        rc.y = kNamCamConfirm[1];
        rc.z = lbl_806DA590;
        SpriteHandle_DrawOnce(&rc, 1);
    }
    if (self->camera == 0) {
        ResCtrl_Clear(&rc);
        int japanese = isJapanese();
        int resource = 0x1A7;
        if (!japanese) resource = 0x50D;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = lbl_806DA588;
        rc.y = lbl_806DA594;
        rc.z = lbl_806DA590;
        SpriteHandle_DrawOnce(&rc, 1);
    } else if (self->timer <= lbl_806DA854) {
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
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    clButtonLamp *sync;
    switch (self->state) {
    case 0:
        sync = PcbLink_GetInstance();
        sync->mode[0] = 1;
        self->fade->Step();
        if (self->fade->Done()) self->state = 1;
        break;
    case 1:
        NamCam_TickCountdown(self);
        break;
    case 2:
        sync = PcbLink_GetInstance();
        sync->mode[0] = 4;
        self->fade->Step();
        if (self->fade->Done()) {
            self->timer = lbl_806DA858;
            self->state = 3;
            self->color = 0;
        }
        break;
    case 3:
        sync = PcbLink_GetInstance();
        sync->mode[0] = 0;
        if (self->timer > 0) --self->timer;
        if (input->IsPressed(0x2500) || self->timer <= 0) {
            SetSyncTarget(20);
            self->state = 4;
        }
        break;
    case 4:
        if (IsSyncReached()) self->state = 5;
        break;
    case 5:
        NamCamCopyCapture(self);
        self->fade->Set(0, 255, 22);
        self->state = 6;
        break;
    case 6:
        self->fade->Step();
        if (self->fade->Done()) self->state = 7;
        break;
    case 7:
        self->finished = 1;
        self->state = -1;
        break;
    }
    NamCamDrawBorders();
    NamCam_DrawLabels(self);
    NamCam_DrawPrompt(self);
    if (self->state >= 0 && self->state <= 2) {
        capture = self->capture;
        if (!g_namCamLoadDelayInit) { g_namCamLoadDelay = 0; g_namCamLoadDelayInit = 1; }
        if (g_namCamLoadDelay > 0) --g_namCamLoadDelay;
        if (g_namCamLoadDelay <= 0) {
            void *handle;
            unsigned char descriptor[12];
            if (NamCam_GetImageHandle(&handle, 0) == 1) {
                if (NamCam_LoadImage(handle, capture->pixels, descriptor) == 1) {
                    source = capture->buffers.p;
                    sourcePixels = capture->pixels;
                    memcpy(source->descriptor, descriptor, 12);
                    memcpy(source->pixels, sourcePixels, source->size);
                    buffer = capture->buffers.p;
                    image = capture->image.p;
                    pixels = buffer->pixels;
                    unsigned short *size = (unsigned short *)buffer->descriptor;
                    DCFlushRange(pixels, GXGetTexBufferSize(size[2], size[3], 6, 0, 0));
                    GXInitTexObj(image->texture, pixels, size[2], size[3],
                        6, 0, 0, 0);
                    GXInitTexObjLOD(image->texture, 0, 0,
                        lbl_806DA59C, lbl_806DA59C, lbl_806DA59C, 0, 0, 0);
                    image->ready = 1;
                }
                capture->ready = 1;
            }
            g_namCamLoadDelay = 0;
        }
    }
    self->list->Update();
    ResCtrl overlay;
    unsigned int color = self->color | (unsigned char)self->fade->Value();
    ResCtrl_Clear(&overlay);
    overlay.mode = 2;
    overlay.SetSize(lbl_806DA580, lbl_806DA584);
    overlay.Show(lbl_806DA588, lbl_806DA58C, lbl_806DA590);
    overlay.SetColor(color);
    SpriteHandle_DrawOnce(&overlay, 7);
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
    display((unsigned char *)new NamCamTexture), scratch(new unsigned char) {}

NamCamBuffers::NamCamBuffers() : size(0x4B000), pixels(0) {
    pixels = AllocArray(size);
}

NamCamSession::NamCamSession() : image(new NamCamImage), buffers(new NamCamBuffers),
    ready(0), pixels(AllocArray(0x4B000)) { NamCam_Init(); }

clNamcamMenuInterface::clNamcamMenuInterface(int whichPlayer) : capture(new NamCamSession),
    player(whichPlayer), fade(new clIntCounter), color(0) {
    if (!GetVBlankFlag()) timer = lbl_806DA850;
    else if (VBlankValue_Get() == 1) timer = lbl_806DA850;
    else timer = lbl_806DA84C;
    fade->Set(255, 0, 22);
}
