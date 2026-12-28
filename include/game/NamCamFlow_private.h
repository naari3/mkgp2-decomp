#ifndef GAME_NAMCAMFLOW_PRIVATE_H
#define GAME_NAMCAMFLOW_PRIVATE_H
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include <dolphin/gx/GXStruct.h>
extern "C" const float lbl_806DA59C, lbl_806DA5C4, lbl_806DA5C8;
extern "C" unsigned char PreloadResource(int id);

/* Private views of the camera capture flow, inferred from target accesses. */
#include "game/types/operator_new.h"
extern "C" int NamCam_End(void);

/* The owners of this header are not std::auto_ptr. Under -sym on the inline
 * functions of each header get a .text of their own, ordered by the first one
 * generated, and the target has all these destructors together, in this order,
 * behind Draw; as std::auto_ptr they move into <memory>'s .text, which the
 * destructor of `fade` opens earlier (tried 2026-12-28, also with <memory>
 * included last). NamCamByteHolder owns both the GX state and a byte nothing
 * uses: the target calls one destructor for the two. */
struct NamCamByteHolder {
    unsigned char *p;
    NamCamByteHolder(unsigned char *q) : p(q) {}
    ~NamCamByteHolder() { if (p) delete p; }
};
struct NamCamImage {
    unsigned char ready;
    char pad01[3];
    NamCamByteHolder display;
    NamCamByteHolder scratch;
    GXTexObj texture;
    NamCamImage();
    ~NamCamImage() {}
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
    /* These two ordinary owning wrappers intentionally have no throw spec. */
    struct ImageOwner {
        NamCamImage *p;
        ImageOwner(NamCamImage *q) : p(q) {}
        ~ImageOwner() { delete p; }
    } image;
    struct BufferOwner {
        NamCamBuffers *p;
        BufferOwner(NamCamBuffers *q) : p(q) {}
        ~BufferOwner() { delete p; }
    } buffers;
    unsigned char ready;
    char pad09[3];
    char *pixels;
    NamCamSession();
    ~NamCamSession() { NamCam_End(); delete[] pixels; }
};
struct NamCamSessionHolder {
    NamCamSession *p;
    NamCamSessionHolder(NamCamSession *q) : p(q) {}
    ~NamCamSessionHolder() throw() { delete p; }
};


/* Plain access view of clEzNamCam2 for the helper functions. */
struct NamCamFlow {
    void *vptr;
    unsigned char finished;
    char pad05[3];
    NamCamSession *capture;
    int player;
    clIntCounter *fade;
    int color;
    int timer;
    unsigned char camera;
    char pad1D[3];
    int state;
    clMnTaskManager *list;
    TextManager *text;
};

struct NamCamScaleHolder {
    clFloatCounter *p;
    NamCamScaleHolder(clFloatCounter *q) : p(q) {}
    ~NamCamScaleHolder() throw() { delete p; }
};

#include "game/NamCamCountTask.h"
/* The scene list the camera scene owns (its destructor is defined here, in
 * NamCamFlow_mntask.inc). */
#include "game/types/clMnTaskManager.h"

struct NamCamListHolder {
    clMnTaskManager *p;
    NamCamListHolder(clMnTaskManager *q) : p(q) {}
    ~NamCamListHolder() throw() { delete p; }
};

/* The camera scenes' base: capture, fade and the countdown timer. */
class clNamcamMenuInterface : public clSceneInterface {
public:
    NamCamSessionHolder capture;
    int player;
    std::auto_ptr<clIntCounter> fade;
    int color;
    int timer;
    unsigned char camera;
    char pad1D[3];
    clNamcamMenuInterface(int player);
    virtual ~clNamcamMenuInterface();
};
/* Text arrays use the UI allocator's untimed array cleanup. */
struct NamCamText : TextManager {
    static void *operator new[](size_t);
    static void operator delete[](void *) throw();
    NamCamText();
    ~NamCamText();
};
/* The photo-taking scene. */
class clEzNamCam2 : public clNamcamMenuInterface {
public:
    /* state: Update's steps (clEzNamCam2, the helpers' view, has it too) */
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
    NamCamListHolder list;
    NamCamText *text;
    clEzNamCam2(int player, int mode);
    virtual ~clEzNamCam2();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void DrawLabels();
    void TickCountdown();
    void DrawPrompt();
};

extern "C" {
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_DrawAllLayersThunk2();
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, TextManager *, int);
extern const float lbl_806DA588, lbl_806DA590, lbl_806DA594;
extern const float lbl_806DA5C8, lbl_806DA5D8, lbl_806DA5DC;
extern const int g_namCamSkipTime;
int GetDisplayBufferIndex(void);
struct PcbSyncSnapshot;
struct PcbSyncSnapshot *SyncSlot_GetRecv(void);
#include "game/clGame.h"
extern const float lbl_806DA598, lbl_806DA5A8;
extern const float lbl_806DA578[2];
struct NamCamLayout {
    char pad000[0x4E4];
    float labels[4];
    int playerLabels[6][2];
    int icons[11][4];
    int modeLabels[11][2];
};
#include "game/types/clInputInterface.h"
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
void UiSE_TimeVoice(int);
void UiSE_NamCamDone();
extern const float lbl_806DA5CC, lbl_806DA5D0, lbl_806DA5D4;
extern const int g_namCamReviewTime;
int ReleaseResource(int id);
void CardName_ReleaseTexture();
int NamCam_Init(void);
unsigned char CameraAvailable_Get();
unsigned char CameraOff_Get();
void SetSyncTarget(int);
unsigned char Sci2Card_IsCardInReader();
extern const char lbl_806DA5AC[1];
extern const float lbl_806DA570[2], lbl_806DA5B0;
extern const int g_namCamMenuTimeShort, g_namCamMenuTime;
extern const char *const g_namCamHintJp[], *const g_namCamHintEn[]; /* clMnPopupText.cpp */
}
#endif
