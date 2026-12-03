#ifndef GAME_NAMCAMFLOW_PRIVATE_H
#define GAME_NAMCAMFLOW_PRIVATE_H
#include "game/types/PlayerData.h"
#include "game/types/size_t.h"
#define FLOWSCENE_NO_COUNTERS /* game/NamCamCounters.h below */
#include "game/FlowScene.h"
#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTaskInterface.h"
#include "game/types/clYTaskManager.h"
extern "C" const float lbl_806DA59C, lbl_806DA5C4, lbl_806DA5C8;
extern "C" void PreloadResource(int);

/* Private views of the camera capture flow, inferred from target accesses. */
extern "C" void MemoryManager_Free(void *);
extern "C" void NamCam_End();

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
    char texture[0x20];
    NamCamImage();
    ~NamCamImage() {}
};
struct NamCamBuffers {
    int size;
    void *pixels;
    char descriptor[0xC];
    NamCamBuffers();
    ~NamCamBuffers() {
        if (pixels) { MemoryManager_Free(pixels); pixels = 0; }
    }
};
struct NamCamCapture {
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
    void *pixels;
    NamCamCapture();
    ~NamCamCapture() { NamCam_End(); MemoryManager_Free(pixels); }
};
struct NamCamCaptureHolder {
    NamCamCapture *p;
    NamCamCaptureHolder(NamCamCapture *q) : p(q) {}
    ~NamCamCaptureHolder() throw() { delete p; }
};

#include "game/NamCamCounters.h"

/* Plain access view of clEzNamCam2 for the helper functions. */
struct NamCamFlow {
    void *vptr;
    unsigned char finished;
    char pad05[3];
    NamCamCapture *capture;
    int player;
    clIntCounter *fade;
    int color;
    int timer;
    unsigned char camera;
    char pad1D[3];
    int state;
    clYTaskManager<clMnTaskInterface> *list;
    TextManager *text;
};

struct NamCamScaleHolder {
    clFloatCounter *p;
    NamCamScaleHolder(clFloatCounter *q) : p(q) {}
    ~NamCamScaleHolder() throw() { delete p; }
};

#include "game/NamCamCountTask.h"
/* The scene list the camera scene owns (keyed in the popup unit; its
 * destructor __dt__15clMnTaskManagerFv is defined here, in NamCamFlow_mntask.inc). */
class clMnTaskManager : public clYTaskManager<clMnTaskInterface> {
public:
    clMnTaskManager() {}
    virtual void Update();
    virtual void Draw();
    virtual ~clMnTaskManager();
};

struct NamCamListHolder {
    clMnTaskManager *p;
    NamCamListHolder(clMnTaskManager *q) : p(q) {}
    ~NamCamListHolder() throw() { delete p; }
};

/* The camera scenes' base: capture, fade and the countdown timer. */
class clNamcamMenuInterface : public clSceneInterface {
public:
    NamCamCaptureHolder capture;
    int player;
    VHolder<clIntCounter> fade;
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
    int state;
    NamCamListHolder list;
    NamCamText *text;
    clEzNamCam2(int player, int mode);
    virtual ~clEzNamCam2();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
};

extern "C" {
void SpriteHandle_DrawSingleLayer(int);
void SpriteHandle_DrawAllLayersThunk2();
void NamCamImage_Draw(NamCamImage *);
void ResCtrl_Clear(ResCtrl *);
void SpriteHandle_DrawOnce(ResCtrl *, int);
void *TextRenderer_GetInstance();
void TextRenderer_Draw(void *, TextManager *, int);
extern const float NamCamFlow_rodata_803BE434[];
extern const float lbl_806DA588, lbl_806DA590, lbl_806DA594;
extern const float lbl_806DA5C8, lbl_806DA5D8, lbl_806DA5DC;
extern const int lbl_806DA854;
int GetDisplayBufferIndex();
void *SyncSlot_GetRecv();
extern int g_localPcbRole;
extern const float lbl_806DA598, lbl_806DA5A8;
extern const float lbl_806DA578[2];
struct NamCamLayout {
    char pad000[0x4E4];
    float labels[4];
    int playerLabels[6][2];
    int icons[11][4];
    int modeLabels[11][2];
};
extern const NamCamLayout NamCamFlow_rodata_803BDF20;
struct NamCamPlayerInput {
    virtual void key0();
    virtual void key1();
    virtual void key2();
    virtual void key3();
    virtual void key4();
    virtual void key5();
    virtual unsigned char Pressed(int mask);
};
void *GetInputManager();
NamCamPlayerInput *InputMgr_GetPlayer(void *, int);
void UiSE_TimeVoice(int);
void fn_801FE1D8();
void *__dynamic_cast(void *, int, const void *, const void *, int);
extern const float lbl_806DA5CC, lbl_806DA5D0, lbl_806DA5D4;
extern const int lbl_806DA858;
void ReleaseResource(int);
void fn_801F8E54();
extern const int NamCamFlow_rodata_803BE4F4[][2], NamCamFlow_rodata_803BE444[][4];
void *FUN_8003b120(unsigned long);
void NamCam_Init();
unsigned char GetVBlankFlag();
unsigned char VBlankValue_Get();
void SetSyncTarget(int);
unsigned char Sci2Card_GetByteFlag1224();
void TexMgr_SetTextureW(TextManager *, const void *, ...);
void TexMgr_SetScale(TextManager *, float, float);
extern PlayerData g_playerData;
extern const char lbl_806DA5AC[1];
extern const float lbl_806DA570[2], lbl_806DA5B0;
extern const int lbl_806DA850, lbl_806DA84C;
extern const char *lbl_806DA94C[], *lbl_806DA9EC[];
extern const float lbl_803BE54C[4], lbl_803BE55C[4];
}
#endif
