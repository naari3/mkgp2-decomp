/* clEzNamCam2: the photo-taking scene, with its countdown digits
 * (clEzNamCamCount) and the task list it owns (clYTaskManager /
 * clMnTaskManager); one TU 0x801F2B70..0x801F4EB0.
 * `-inline deferred,auto -sym on`: definitions in reverse address order; the
 * template and inline members land in their headers' .text sections.
 * docs/notes/rtti_classes.md, "clEzNamCam2 family". */
#include "game/NamCam.h"
#include "game/PCBCheck.h"
#include "game/TextRenderer_Draw.h"
#include "game/Sci2CardRW.h"
#include "game/types/size_t.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include "game/NamCamCountTask.h"
#include "game/clGame.h"
#include "game/types/clInputInterface.h"
#include "game/InputMgr.h"

#include <dolphin/gx/GXStruct.h>

/* Private views of the camera capture flow, inferred from target accesses. */
#include "game/types/operator_new.h"

/* What the camera image's two owners point to. ASSUMED: the target deletes the
 * GX state saver and an unused one-byte object through the same destructor, so
 * both are held as one type, one byte large with an empty destructor (the
 * second null check inside the owner's destructor). */
struct NamCamByte {
    unsigned char value;
    ~NamCamByte() {}
};
struct NamCamImage {
    unsigned char ready;
    char pad01[3];
    std::auto_ptr<NamCamByte> display;
    std::auto_ptr<NamCamByte> scratch;
    GXTexObj texture;
    NamCamImage();
    void Draw();
};
struct NamCamBuffers {
    int size;
    char *pixels;
    char descriptor[0xC];
    NamCamBuffers();
    ~NamCamBuffers() {
        if (pixels) { delete[] pixels; pixels = 0; }
    }
};
/* The clEzNamCam2 camera session: image and buffer owners plus the pixel
 * buffer (not the attract/photo-flow NamCamCapture in types/). */
struct NamCamSession {
    std::auto_ptr<NamCamImage> image;
    std::auto_ptr<NamCamBuffers> buffers;
    unsigned char ready;
    char pad09[3];
    char *pixels;
    NamCamSession();
    ~NamCamSession() { NamCam_End(); delete[] pixels; }
};

/* The scene list the camera scene owns (its destructor is defined here, in
 * NamCamFlow_mntask.inc). */
#include "game/types/clMnTaskManager.h"

/* The camera scenes' base: capture, fade and the countdown timer. */
class clNamcamMenuInterface : public clSceneInterface {
public:
    std::auto_ptr<NamCamSession> capture;
    int player;
    std::auto_ptr<clIntCounter> fade;
    int color;
    int timer;
    unsigned char camera;
    char pad1D[3];
    clNamcamMenuInterface(int player);
    virtual ~clNamcamMenuInterface();
};
/* The photo-taking scene. */
class clEzNamCam2 : public clNamcamMenuInterface {
public:
    /* state: Update's steps */
    enum State {
        STATE_FADE_IN = 0,
        STATE_COUNTDOWN = 1,   /* TickCountdown; without a camera it skips to REVIEW */
        STATE_FLASH = 2,       /* the shot: fades out of white */
        STATE_REVIEW = 3,      /* until a press or the timer runs out */
        STATE_SYNC = 4,
        STATE_COPY = 5,        /* copies the capture */
        STATE_FADE_OUT = 6,
        STATE_FINISH = 7
    };
    int state;
    std::auto_ptr<clMnTaskManager> list;
    TextManager *text;
    clEzNamCam2(int player, int mode);
    virtual ~clEzNamCam2();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void DrawLabels();
    void TickCountdown();
    void DrawPrompt();
    void CopyCapture();
};

extern "C" {
extern const int g_namCamSkipTime;
struct PcbSyncSnapshot;
struct InputManager;
void UiSE_TimeVoice(int);
void UiSE_NamCamDone();
extern const int g_namCamReviewTime;
extern const int g_namCamMenuTimeShort, g_namCamMenuTime;
extern const char *const g_namCamHintJp[], *const g_namCamHintEn[]; /* clMnPopupText.cpp */
}
#include "game/InputButtons.h"
#include "game/types/InputManager.h"
#include "game/types/ResCtrl.h"
#include "game/GameIds.h"
/* Native shared layout and resource tables, 803BDF20..803BE56C. */
struct NamCamPoolPrefix { float layout[255]; int palette[14][3]; };
static const NamCamPoolPrefix kNamCamPrefix = {
{
    1.0f,
    0.7f,
    0.9f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    66.66667f,
    1000.0f,
    66.66667f,
    2000.0f,
    66.66667f,
    3000.0f,
    66.66667f,
    4000.0f,
    66.66667f,
    5000.0f,
    66.66667f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f,
    0.0f,
    0.0f,
    500.0f,
    83.333336f,
    1000.0f,
    83.333336f,
    2000.0f,
    83.333336f,
    3000.0f,
    83.333336f,
    4000.0f,
    83.333336f,
    5000.0f,
    83.333336f
},
{
    {0x60, 0xff, 0x0},
    {0xc8, 0x40, 0x0},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff},
    {0x0, 0x60, 0xff}
}
};
#include "game/types/shared_data.h"
#include "game/types/Vec2.h"
SHARED_STATIC const Vec2 kNamCamBorderA[4] = {
    {96.0f, 144.0f},
    {288.0f, 144.0f},
    {480.0f, 144.0f},
    {608.0f, 144.0f}
};
SHARED_STATIC const Vec2 kNamCamBorderB[4] = {
    {96.0f, 384.0f},
    {288.0f, 384.0f},
    {480.0f, 384.0f},
    {608.0f, 384.0f}
};
static const Vec2 kNamCamLabels[2] = {
    {139.0f, 54.0f},
    {195.0f, 59.0f}
};
/* A resource id in the Japanese and the English version. */
struct NamCamLangRes {
    int jp;
    int en;
};
static const NamCamLangRes kNamCamPlayerLabels[4] = {
    {0x510, 0x1aa},
    {0x511, 0x1ab},
    {0x512, 0x1ac},
    {0x513, 0x1ad}
};
static const Vec2 kNamCamConfirm[2] = {
    {320.0f, 348.0f},
    {320.0f, 348.0f}
};
static const int kNamCamIcons[11][4] = {
    {0x55c, 0x55d, 0x55e, 0x55f},
    {0x558, 0x559, 0x55a, 0x55b},
    {0x56c, 0x56d, 0x56e, 0x56f},
    {0x568, 0x569, 0x56a, 0x56b},
    {0x554, 0x555, 0x556, 0x557},
    {0x550, 0x551, 0x552, 0x553},
    {0x54c, 0x54d, 0x54e, 0x54f},
    {0x570, 0x571, 0x572, 0x573},
    {0x564, 0x565, 0x566, 0x567},
    {0x560, 0x561, 0x562, 0x563},
    {0x548, 0x549, 0x54a, 0x54b}
};
static const NamCamLangRes kNamCamModes[11] = {
    {0x71e, 0x259},
    {0x71f, 0x25a},
    {0x722, 0x25d},
    {0x720, 0x25b},
    {0x723, 0x25e},
    {0x724, 0x25f},
    {0x725, 0x260},
    {0x721, 0x25c},
    {0x728, 0x263},
    {0x727, 0x262},
    {0x726, 0x261}
};
static const Vec2 kNamCamEnglish[2] = {
    {160.0f, 400.0f},
    {170.0f, 420.0f}
};
static const Vec2 kNamCamJapanese[2] = {
    {200.0f, 400.0f},
    {207.5f, 420.0f}
};
#include "game/types/Vec2.h"
#include "game/clTPLLoad.h"
#include "game/types/clButtonLamp.h"
#include "game/types/BackupData.h"
#include "game/G2DLoad.h"

#include <dolphin/gx.h>
#include <dolphin/os/OSCache.h>
/* GXPosition2s16 and GXTexCoord1x8 written out: the SDK inlines from
 * dolphin/gx/GXVert.h change the code of clEzNamCam2's Draw. */
static inline void NamCamPosition(short x, short y) {
    *(volatile short *)0xCC008000 = x;
    *(volatile short *)0xCC008000 = y;
}
static inline void NamCamTexCoord(unsigned char index) {
    *(volatile unsigned char *)0xCC008000 = index;
}

extern "C" {
void DrawNamCamImage(void *dst, void *src, unsigned short width, unsigned short height, int format, unsigned short left, unsigned short top, unsigned short right, unsigned short bottom, unsigned short outWidth, unsigned short outHeight, int outFormat);
#ifdef __MWERKS__ /* elsewhere kNamCamBorderA/B are defined under these names (clEzNamCam2.cpp) */
extern const Vec2 kNamCamBorderA[4], kNamCamBorderB[4];
#endif
extern short g_namCamQuadPos[8], g_namCamTexCoords[16];
extern short g_namCamPhotoPosX, g_namCamPhotoPosY;
extern float g_namCamFrameScale;
}
#include "game/types/GXStateSaver.h"
#include "game/Profiler.h"

/* Vertex texture coordinates and positions of the photo quad (written by
 * NamCamImage::Draw), and the photo position and scale. */
/* GX vertex arrays (GXSetArray in NamCamImage::Draw): 32-byte aligned,
 * which puts the unit's .data on a 32-byte boundary (0x804E52C0). */
short g_namCamTexCoords[16] __attribute__((aligned(32))) = {0};
short g_namCamQuadPos[8] __attribute__((aligned(32))) = {0};
static const float kNamCamNamePos[2] = {100.0f, 98.0f};
static const float kNamCamModePos[2] = {139.0f, 150.0f};
short g_namCamPhotoPosX = 305;
short g_namCamPhotoPosY = 140;
float g_namCamFrameScale = 1.0f;

inline void clMnTaskManager::AddCountdown(int id, int number) {
    Add(new clEzNamCamCount(id, number), 0);
}

/* The blue checked frame round the camera picture. */
static void NamCamDrawBorders() {
    ResCtrl rc;
    rc.FillScreen();
    rc.SetColor(0x1BFFFF);
    rc.DrawOnce(0);
    const Vec2 *a = kNamCamBorderA;
    const Vec2 *b = kNamCamBorderB;
    for (int i = 0; i < 4; ++i, ++a, ++b) {
        rc.Clear();
        rc.resId = RES_NAMCAM_BG_TALL;
        float firstX = a->x;
        float firstY = a->y;
        rc.Show(firstX, firstY);
        rc.DrawOnce(0);
        rc.Clear();
        rc.resId = RES_NAMCAM_BG_SQUARE;
        float y;
        float x = b->x;
        y = b->y;
        rc.Show(x, y);
        rc.DrawOnce(0);
    }
}

/* With the camera on, puts the 320x240 camera picture into the display
 * context at its screen rectangle (moved by the operator offsets), then
 * resends the context. */
inline void clEzNamCam2::CopyCapture() {
    if (camera == 1) {
        G2D_End();
        GXTexModeSync();
        int offsetX = g_backupData.panel.namCamOffsetX;
        int offsetY = g_backupData.panel.namCamOffsetY;
        /* The picture's rectangle on the screen, moved by the operator's offsets. */
        float left = 100.75f;
        float top = 38.0f;
        float right = 243.25f;
        float bottom = 202.0f;
        void *context = GetDisplayContext(GetDisplayBufferIndex());
        DrawNamCamImage(context,
            capture->buffers->pixels, 320, 240, 6,
            (unsigned short)((int)left - offsetX),
            (unsigned short)((int)top - offsetY),
            (unsigned short)((int)right - offsetX),
            (unsigned short)((int)bottom - offsetY), 128, 128, 4);
        G2D_Begin(0);
        if (camera == 1) PCBComm_ResendDisplayContext();
    }
}

/* Draws the live camera picture at g_namCamPhotoPosX/Y, cropped by the
 * operator's name camera offsets (g_backupData.panel.namCamOffsetX/Y) and
 * scaled by g_namCamFrameScale. */
void NamCamImage::Draw() {
    if (!ready) return;
    float offsetX = g_backupData.panel.namCamOffsetX;
    float offsetY = g_backupData.panel.namCamOffsetY;
    int left = (int)(16.0f - offsetX);
    int right = (int)(16.0f + offsetX);
    int top = (int)(12.0f - offsetY);
    int bottom = (int)(12.0f + offsetY);
    short y;
    int halfHeight;
    int xLeft;
    int x0 = (int)(305.0f + (float)-(160 - left));
    int x1 = (int)(305.0f + (float)(160 - right));
    int y0 = (int)(140.0f + (float)-(120 - top));
    int y1 = (int)(140.0f + (float)(120 - bottom));
    int u0 = (int)(0.8f * (float)left);
    int u1 = (int)(0.8f * (320.0f - (float)right));
    int v0 = (int)((16.0f / 15.0f) * (float)top);
    int v1 = (int)((16.0f / 15.0f) * (240.0f - (float)bottom));
    g_namCamQuadPos[0] = x0; g_namCamQuadPos[1] = y0;
    g_namCamQuadPos[2] = x1; g_namCamQuadPos[3] = y0;
    g_namCamQuadPos[4] = x1; g_namCamQuadPos[5] = y1;
    g_namCamQuadPos[6] = x0; g_namCamQuadPos[7] = y1;
    g_namCamTexCoords[0] = u0; g_namCamTexCoords[1] = v0;
    g_namCamTexCoords[2] = u1; g_namCamTexCoords[3] = v0;
    g_namCamTexCoords[4] = u1; g_namCamTexCoords[5] = v1;
    g_namCamTexCoords[6] = u0; g_namCamTexCoords[7] = v1;
    ((GXStateSaver *)display.get())->Save();
    OverlayView_Setup(0);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXLoadTexObj(&texture, GX_TEXMAP0);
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
    short halfWidth = (short)(160.0f * g_namCamFrameScale);
    halfHeight = (short)(120.0f * g_namCamFrameScale);
    short x = g_namCamPhotoPosX;
    y = g_namCamPhotoPosY;
    xLeft = x - halfWidth;
    NamCamPosition(xLeft, y - halfHeight); NamCamTexCoord(0);
    NamCamPosition(halfWidth + x, y - halfHeight); NamCamTexCoord(1);
    NamCamPosition(halfWidth + x, halfHeight + y); NamCamTexCoord(2);
    NamCamPosition(xLeft, halfHeight + y); NamCamTexCoord(3);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    ((GXStateSaver *)display.get())->Restore();
}

clEzNamCamCount::~clEzNamCamCount() {}

/* Draws the countdown digit: a small bounce at frame 15, a squeeze at 40,
 * then it grows and fades out from 45; done after 60 frames. */
void clEzNamCamCount::Update() {
    ResCtrl rc;
    rc.resId = digit + RES_NAMCAM_DIGIT_0;
    rc.Show(x, y);
    rc.SetColor(0xFFFFFF00 | (unsigned char)fade->Value());
    rc.SetScale(scale->Value());
    rc.DrawOnce(layer);
    if (timer == 15)
        scale->Set(1.1f, 1.0f, 5);
    else if (timer == 40)
        scale->Set(1.0f, 0.85f, 5);
    else if (timer == 45)
        scale->Set(0.85f, 1.5f, 15);
    if (timer == 45) fade->Set(255, 0, 15);
    fade->Step();
    scale->Step();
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
    TextRenderer::GetInstance();
    PreloadResource(RES_NAMCAM_BG_TALL);
    PreloadResource(RES_NAMCAM_BG_SQUARE);
    PreloadResource(RES_NAMCAM_DIGIT_0);
    if (!isEnglishVersion()) {
        PreloadResource(RES_NAMCAM_CAMERA_UNAVAILABLE);
        PreloadResource(kNamCamModes[whichPlayer].jp);
        PreloadResource(kNamCamIcons[whichPlayer][0]);
    } else {
        PreloadResource(RES_NAMCAM_CAMERA_UNAVAILABLE_E);
        PreloadResource(kNamCamModes[whichPlayer].en);
        PreloadResource(kNamCamIcons[whichPlayer][1]);
    }
    text = new TextManager[3];
    text->font = 1;
    text->SetPos(kNamCamNamePos[0], kNamCamNamePos[1]);
    if (Sci2Card_IsCardInReader()) text->SetTextureW(g_playerData.name);
    else text->SetTexture("　");
    text[1].color = 0xFFFFFFBF;
    (text + 1)->SetScale(1.25f, 1.25f);
    text[2].color = 0xFFFFFFBF;
    (text + 2)->SetScale(1.25f, 1.25f);
    /* One height for all the labels: with a local that is assigned only once,
     * or with both coordinates passed from the table, X is loaded first. */
    float y;
    if (!isEnglishVersion()) {
        y = kNamCamEnglish[0].y;
        (text + 1)->SetPos(kNamCamEnglish[0].x, y);
        (text + 1)->SetTexture(g_namCamHintJp[0]);
        y = kNamCamEnglish[1].y;
        (text + 2)->SetPos(kNamCamEnglish[1].x, y);
        (text + 2)->SetTexture(g_namCamHintJp[1]);
    } else {
        y = kNamCamJapanese[0].y;
        (text + 1)->SetPos(kNamCamJapanese[0].x, y);
        (text + 1)->SetTexture(g_namCamHintEn[0]);
        y = kNamCamJapanese[1].y;
        (text + 2)->SetPos(kNamCamJapanese[1].x, y);
        (text + 2)->SetTexture(g_namCamHintEn[1]);
    }
}

/* 0x801F4BA0, in a file of its own: under -sym on its .text section is
 * created when it is generated, after the holders' header and before
 * clYTaskManager.h's. */
#include "src/game/NamCamFlow_mntask.inc"

clEzNamCam2::~clEzNamCam2() {
    list->KillAll();
    /* Normal array destruction uses the global array-delete runtime. */
    ::delete[] text;
    ReleaseResource(RES_NAMCAM_BG_TALL);
    ReleaseResource(RES_NAMCAM_BG_SQUARE);
    ReleaseResource(RES_NAMCAM_DIGIT_0);
    if (!isEnglishVersion()) {
        ReleaseResource(RES_NAMCAM_CAMERA_UNAVAILABLE);
        ReleaseResource(kNamCamModes[player].jp);
        ReleaseResource(kNamCamIcons[player][0]);
    } else {
        ReleaseResource(RES_NAMCAM_CAMERA_UNAVAILABLE_E);
        ReleaseResource(kNamCamModes[player].en);
        ReleaseResource(kNamCamIcons[player][1]);
    }
    CardName_ReleaseTexture();
}

extern "C" clSceneInterface *clEzNamCam2_Create(int player, int mode) {
    return new clEzNamCam2(player, mode);
}

void clEzNamCam2::Destroy() { delete this; }

/* The player icon (for a linked game by the slot's role), the face label,
 * the player label, the mode label and the message text. */
void clEzNamCam2::DrawLabels() {
    ResCtrl rc;
    int player = GetDisplayBufferIndex();
    int role = player;
    if (g_localPcbRole >= PCBROLE_GROUP)
        role = ((signed char *)SyncSlot_GetRecv())[player + 0x11];
    rc.Clear();
    rc.resId = kNamCamIcons[this->player][role];
    rc.Show(320.0f, 144.0f);
    rc.SetScale(0.75f);
    rc.DrawOnce(1);
    rc.Clear();
    int english = isEnglishVersion();
    int resource = RES_NAMCAM_FACE_LABEL_E;
    if (!english) resource = RES_NAMCAM_FACE_LABEL;
    rc.resId = resource;
    rc.Show(kNamCamLabels[0].x, kNamCamLabels[0].y);
    rc.DrawOnce(1);
    rc.Clear();
    if (isEnglishVersion() == 0) resource = kNamCamPlayerLabels[player].jp;
    else resource = kNamCamPlayerLabels[player].en;
    rc.resId = resource;
    rc.Show(kNamCamLabels[1].x, kNamCamLabels[1].y);
    rc.DrawOnce(1);
    rc.Clear();
    if (isEnglishVersion() == 0) rc.resId = kNamCamModes[this->player].jp;
    else rc.resId = kNamCamModes[this->player].en;
    rc.Show(kNamCamModePos[0], kNamCamModePos[1]);
    rc.DrawOnce(1);
    TextRenderer::GetInstance()->Draw(text, 1);
}

/* The photo countdown: the "3", "2", "1" pairs appear at 180, 120 and 60
 * frames left. The photo is taken when the time is up, or earlier with the
 * item button once a picture has arrived. Without a camera the step only
 * waits and goes on to the review. */
void clEzNamCam2::TickCountdown() {
    int time;
    int id;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    if (!camera) {
        if (--timer <= 0) {
            state = clEzNamCam2::STATE_FLASH;
            timer = g_namCamReviewTime;
            state = clEzNamCam2::STATE_REVIEW;
            color = 0;
        }
        return;
    }
    int number = 3;
    time = 180;
    id = 6;
    do {
        if (timer == time) {
            list->AddCountdown(id, number);
            clMnTaskInterface *task = list->Find(id);
            if (task) {
                clEzNamCamCount *counter = dynamic_cast<clEzNamCamCount *>(task);
                counter->x = 108.0f;
                counter->y = 180.0f;
            }
            list->AddCountdown(id + 1, number);
            task = list->Find(id + 1);
            if (task) {
                clEzNamCamCount *counter = dynamic_cast<clEzNamCamCount *>(task);
                counter->x = 532.0f;
                counter->y = 180.0f;
            }
        }
        --number;
        time -= 60;
        id -= 2;
    } while (number > 0);
    --timer;
    /* fakematch (regalloc): the time is added to a zero, which gives `this` one more
     * interference edge. Plain C, but not shown to be the original's wording.
     * natural: UiSE_TimeVoice(timer);
     * Measured 12-24: the natural call has the target's instructions, the
     * reload of the timer included; only the saved registers are permuted
     * (`this` in r26 and the list in r31 where the target has `this` in r31 and
     * the list in r30). The decrement spelled other ways, inline accessors
     * for the timer and other declaration orders of number/time/id/input
     * leave `this` last.
     * Counted 12-24 (tools/helpers/coalesced_degree.py, docs/thread_tips.md
     * "Saved registers handed out by cost"): `this` has 11 machine neighbours,
     * 6 long-lived ones (number, input, id, time and the two list copies)
     * and 11 merged copies in the natural form, 28 in all, one below the 29
     * free registers, so it is pushed before the four locals and coloured
     * after them. The volatile reload adds a twelfth merged copy (the
     * loaded timer, merged into r3) and `this` is coloured first. What is
     * missing is therefore one merged copy that meets `this`, anywhere in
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
     * do not. `UiSE_TimeVoice(--timer)` also gives every register, but
     * passes the value on without the reload (5 lines). No effect: the scene
     * as clEzNamCam2 with its holders, `n * 60` and `n * 2` for time and id,
     * helpers for the end test, and other wordings of clEzNamCamCount's
     * constructor.
     * 12-28: one local for the timer that is assigned elsewhere too (the
     * review branch, the loop's test, the decrement, the end test, a
     * starting value; number, time or id reused): 45 lines each, as the
     * natural call.
     * Later 12-28: 1,800 generated forms (a helper per digit, number * 60 and
     * number * 2 for time and id, for / while / do loops, the holders with
     * operator-> or get(), helpers for the end test and the review branch):
     * 40 at best, with `timer == number * 60`.
     * 12-28 22:45Z: 487 forms with helpers that copy a parameter into a local
     * (placing a digit, the decrement, the call, the end test): 45. The digit
     * loop as a function of its own is called, not expanded.
     * 12-29: 90 forms with helpers taking members, locals and the scene by
     * reference (digit placement, countdown, end test): 45 at best. */
    int voiceTime = 0;
    voiceTime += timer;
    UiSE_TimeVoice(voiceTime);
    bool finish = false;
    if (capture->ready && timer <= g_namCamSkipTime && input->IsPressed(INPUT_ITEM))
        finish = true;
    if (timer <= 0) finish = true;
    if (finish) {
        state = clEzNamCam2::STATE_FLASH;
        fade->Set(255, 0, 8);
        color = 0xFFFFFF00;
        UiSE_NamCamDone();
        list->KillAll();
    }
}

/* The two sprite requests are written out member by member: with them the
 * function has 31 statements, one more than automatic inlining takes, so
 * clEzNamCam2::Draw calls it as the target does (docs/thread_tips.md, the 30
 * statement rule). */
void clEzNamCam2::DrawPrompt() {
    ResCtrl rc;
    if (camera == 1) {
        rc.Clear();
        int english = isEnglishVersion();
        int resource = RES_NAMCAM_ALIGN_FACE_E;
        if (!english) resource = RES_NAMCAM_ALIGN_FACE;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = kNamCamConfirm[0].x;
        rc.y = kNamCamConfirm[0].y;
        rc.z = 1.0f;
        rc.DrawOnce(1);
    }
    if (camera == 0) {
        rc.Clear();
        int english = isEnglishVersion();
        int resource = RES_NAMCAM_UNAVAILABLE_E;
        if (!english) resource = RES_NAMCAM_UNAVAILABLE;
        rc.resId = resource;
        rc.flag = 1;
        rc.x = 320.0f;
        rc.y = 160.0f;
        rc.z = 1.0f;
        rc.DrawOnce(1);
    } else if (timer <= g_namCamSkipTime) {
        TextRenderer::GetInstance()->Draw(text + 1, 1);
        TextRenderer::GetInstance()->Draw(text + 2, 1);
    }
}

/* The name-camera photo step: fade in, countdown, flash, review (ends on a
 * press or after g_namCamReviewTime), wait for the linked cabinets, keep the
 * photo, fade out. Until the flash the latest camera picture is loaded each frame. */
void clEzNamCam2::Update() {
    NamCamImage *image;
    void *pixels;
    NamCamSession *capture;
    NamCamBuffers *source;
    void *sourcePixels;
    NamCamBuffers *buffer;
    if (done) return;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    clButtonLamp *sync;
    switch (state) {
    case clEzNamCam2::STATE_FADE_IN:
        sync = clButtonLamp::GetInstance();
        sync->mode[0] = 1;
        fade->Step();
        if (fade->Done()) state = clEzNamCam2::STATE_COUNTDOWN;
        break;
    case clEzNamCam2::STATE_COUNTDOWN:
        TickCountdown();
        break;
    case clEzNamCam2::STATE_FLASH:
        sync = clButtonLamp::GetInstance();
        sync->mode[0] = 4;
        fade->Step();
        if (fade->Done()) {
            timer = g_namCamReviewTime;
            state = clEzNamCam2::STATE_REVIEW;
            this->color = 0;
        }
        break;
    case clEzNamCam2::STATE_REVIEW:
        sync = clButtonLamp::GetInstance();
        sync->mode[0] = 0;
        if (timer > 0) --timer;
        if (input->IsPressed(INPUT_ITEM | INPUT_CANCEL | INPUT_ACCEL) || timer <= 0) {
            SetSyncTarget(FLOW_NAMCAM + 1); /* the photo step's second wait */
            state = clEzNamCam2::STATE_SYNC;
        }
        break;
    case clEzNamCam2::STATE_SYNC:
        if (IsSyncReached()) state = clEzNamCam2::STATE_COPY;
        break;
    case clEzNamCam2::STATE_COPY:
        CopyCapture();
        fade->Set(0, 255, 22);
        state = clEzNamCam2::STATE_FADE_OUT;
        break;
    case clEzNamCam2::STATE_FADE_OUT:
        fade->Step();
        if (fade->Done()) state = clEzNamCam2::STATE_FINISH;
        break;
    case clEzNamCam2::STATE_FINISH:
        done = 1;
        state = -1;
        break;
    }
    NamCamDrawBorders();
    DrawLabels();
    DrawPrompt();
    if (state >= clEzNamCam2::STATE_FADE_IN && state <= clEzNamCam2::STATE_FLASH) {
        /* The casts here and at `buffer` keep these two locals apart from get()'s
         * own temporaries; without them the registers differ. */
        capture = (NamCamSession *)this->capture.get();
        static int loadDelay = 0; /* frames to wait before the next capture is loaded */
        if (loadDelay > 0) --loadDelay;
        if (loadDelay <= 0) {
            char *handle;
            unsigned char descriptor[12];
            if (NamCam_PollImage(&handle, 0) == 1) {
                if (NamCam_LoadImage(handle, capture->pixels, descriptor) == 1) {
                    source = capture->buffers.get();
                    sourcePixels = capture->pixels;
                    memcpy(source->descriptor, descriptor, 12);
                    memcpy(source->pixels, sourcePixels, source->size);
                    buffer = (NamCamBuffers *)capture->buffers.get();
                    image = capture->image.get();
                    pixels = buffer->pixels;
                    unsigned short *size = (unsigned short *)buffer->descriptor;
                    DCFlushRange(pixels, GXGetTexBufferSize(size[2], size[3], GX_TF_RGBA8, GX_FALSE, 0));
                    GXInitTexObj(&image->texture, pixels, size[2], size[3],
                        GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
                    GXInitTexObjLOD(&image->texture, GX_NEAR, GX_NEAR,
                        0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                    image->ready = 1;
                }
                capture->ready = 1;
            }
            loadDelay = 0;
        }
    }
    list->Update();
    ResCtrl overlay;
    unsigned int color = this->color | (unsigned char)fade->Value();
    overlay.Clear();
    overlay.FillScreen();
    overlay.SetColor(color);
    overlay.DrawOnce(7);
}

void clEzNamCam2::Draw() {
    if (!done) {
        SpriteHandle_DrawSingleLayer(0);
        if (camera == 1) capture->image->Draw();
        SpriteHandle_DrawAllLayersThunk2();
    }
}

NamCamImage::NamCamImage() : ready(0),
    display((NamCamByte *)new GXStateSaver), scratch(new NamCamByte) {}

NamCamBuffers::NamCamBuffers() : size(0x4B000), pixels(0) {
    pixels = new char[size];
}

NamCamSession::NamCamSession() : image(new NamCamImage), buffers(new NamCamBuffers),
    ready(0), pixels(new char[0x4B000]) { NamCam_Init(); }

clNamcamMenuInterface::clNamcamMenuInterface(int whichPlayer) : capture(new NamCamSession),
    player(whichPlayer), fade(new clIntCounter), color(0) {
    if (!CameraAvailable_Get()) timer = g_namCamMenuTimeShort;
    else if (CameraOff_Get() == 1) timer = g_namCamMenuTimeShort;
    else timer = g_namCamMenuTime;
    fade->Set(255, 0, 22);
}

/* ASSUMED: the photo position debug scene. Nothing in the game creates it, so
 * the linker drops its code and tables, and what it leaves in the unit's data
 * is the evidence: the class name and its base in the type records, the text
 * positions of its constructor, the four format strings, and the first run of
 * the constants (640, 480, 320, 240, 1.0, 160, 144, 0.0, the int conversion,
 * 0.75, the blank name, 1.25), which stand in the order of these functions
 * ahead of the ones that only clEzNamCam2 reads. It is an earlier form of
 * clEzNamCam2 without the countdown and the capture. The bodies are ours. */
class clEzNamCamDebug : public clNamcamMenuInterface {
public:
    TextManager *text;
    clEzNamCamDebug(int player);
    virtual ~clEzNamCamDebug() { ::delete[] text; }
    virtual void Destroy() { delete this; }
    virtual void Update();
    virtual void Draw();
};

clEzNamCamDebug::clEzNamCamDebug(int player) : clNamcamMenuInterface(player) {
    static const float kPos[4][2] = {
        {160.0f, 400.0f}, {170.0f, 420.0f}, {200.0f, 400.0f}, {207.5f, 420.0f},
    };
    const float (*pos)[2] = isEnglishVersion() ? &kPos[2] : &kPos[0];
    text = new TextManager[3];
    text->SetTexture("　");
    text[1].SetScale(1.25f, 1.25f);
    text[1].SetPos(pos[0][0], pos[0][1]);
    text[2].SetScale(1.25f, 1.25f);
    text[2].SetPos(pos[1][0], pos[1][1]);
}

/* The player's camera icon and four setting lines, all at row 0 so they
 * print over each other; "PHOTO SCALE" shows the frame scale too
 * (original_bugs.md). */
void clEzNamCamDebug::Draw() {
    ResCtrl rc;
    rc.resId = kNamCamIcons[player][0];
    rc.Show(320.0f, 144.0f);
    rc.SetScale(0.75f);
    rc.DrawOnce(1);
    OverlayText(0, 0, 0, "PHOTO SCALE = %7.3f％", g_namCamFrameScale);
    OverlayText(0, 0, 0, "PHOTO POS X = %d", g_namCamPhotoPosX);
    OverlayText(0, 0, 0, "PHOTO POS Y = %d", g_namCamPhotoPosY);
    OverlayText(0, 0, 0, "FRAME SCALE = %7.3f％", g_namCamFrameScale);
}

/* The camera setting screen: the borders, the "unavailable" picture and
 * the face label, then an empty sprite (no resource set after Clear) at
 * the photo position. */
void clEzNamCamDebug::Update() {
    NamCamDrawBorders();
    ResCtrl rc;
    rc.resId = RES_NAMCAM_UNAVAILABLE;
    rc.Show(320.0f, 160.0f);
    rc.DrawOnce(1);
    rc.Clear();
    rc.resId = RES_NAMCAM_FACE_LABEL;
    rc.Show(320.0f, 144.0f, 0.0f);
    rc.DrawOnce(1);
    rc.Clear();
    rc.Show(g_namCamPhotoPosX, g_namCamPhotoPosY);
    rc.DrawOnce(1);
}
