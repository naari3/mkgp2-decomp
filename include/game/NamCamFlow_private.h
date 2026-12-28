#ifndef GAME_NAMCAMFLOW_PRIVATE_H
#define GAME_NAMCAMFLOW_PRIVATE_H
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#include "game/FlowScene.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
#include <dolphin/gx/GXStruct.h>
extern "C" const float lbl_806DA59C; /* 0.0f */
extern "C" const float lbl_806DA5C4; /* 0.25f */
extern "C" const float lbl_806DA5C8; /* 1.1f */
extern "C" unsigned char PreloadResource(int id);

/* Private views of the camera capture flow, inferred from target accesses. */
#include "game/types/operator_new.h"
extern "C" int NamCam_End(void);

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

#include "game/NamCamCountTask.h"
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
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_DrawAllLayersThunk2();
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, TextManager *, int);
extern const float lbl_806DA588; /* 320.0f */
extern const float lbl_806DA590; /* 1.0f */
extern const float lbl_806DA594; /* 160.0f */
extern const float lbl_806DA5C8; /* 1.1f */
extern const float lbl_806DA5D8; /* 0.85f */
extern const float lbl_806DA5DC; /* 1.5f */
extern const int g_namCamSkipTime;
int GetDisplayBufferIndex(void);
struct PcbSyncSnapshot;
struct PcbSyncSnapshot *SyncSlot_GetRecv(void);
#include "game/clGame.h"
extern const float lbl_806DA598; /* 144.0f */
extern const float lbl_806DA5A8; /* 0.75f */
extern const float lbl_806DA578[2]; /* {139, 150} */
#include "game/types/clInputInterface.h"
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
void UiSE_TimeVoice(int);
void UiSE_NamCamDone();
extern const float lbl_806DA5CC; /* 108.0f */
extern const float lbl_806DA5D0; /* 180.0f */
extern const float lbl_806DA5D4; /* 532.0f */
extern const int g_namCamReviewTime;
int ReleaseResource(int id);
void CardName_ReleaseTexture();
int NamCam_Init(void);
unsigned char CameraAvailable_Get();
unsigned char CameraOff_Get();
void SetSyncTarget(int);
unsigned char Sci2Card_IsCardInReader();
extern const char kNamCamBlankName[4]; /* "\x81\x40", a full-width space in Shift-JIS: the name shown without a card */
extern const float lbl_806DA570[2]; /* {100, 98} */
extern const float lbl_806DA5B0; /* 1.25f */
extern const int g_namCamMenuTimeShort, g_namCamMenuTime;
extern const char *const g_namCamHintJp[], *const g_namCamHintEn[]; /* clMnPopupText.cpp */
}
#endif
