#ifndef GAME_NAMCAMFLOW_PRIVATE_H
#define GAME_NAMCAMFLOW_PRIVATE_H
#include "game/types/size_t.h"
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
    ~NamCamByteHolder();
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
        ~ImageOwner();
    } image;
    struct BufferOwner {
        NamCamBuffers *p;
        BufferOwner(NamCamBuffers *q) : p(q) {}
        ~BufferOwner();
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
    ~NamCamCaptureHolder() throw();
};

/* The counters (FlowFaderI / FlowFaderF of game/FlowScene.h) under their
 * real names. Every unit that constructs one emits weak tables for all
 * three; mwld keeps the earlier copies (fn_801F0CBC.cpp, HitMessageOverlay.cpp)
 * and zero-fills these, the nine zero words at 0x804E529C. */
class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short a;
    short b;
    clCounterInterface() : a(0), b(0) {}
    void Step() {
        b++;
        short lim = a;
        if (b >= lim) {
            b = lim;
        }
    }
    bool Done() { return b >= a; }
};
class clFloatCounter : public clCounterInterface {
public:
    float x;
    float y;
    float z;
    clFloatCounter(float v) : x(v), y(v), z(v) {}
    virtual ~clFloatCounter() {}
    float Value();                       /* fn_8020A6CC */
    void Set(float from, float to, short dur); /* fn_8020A734 */
};
class clIntCounter : public clCounterInterface {
public:
    int x;
    int y;
    int z;
    clIntCounter() : x(0), y(0), z(0) {}
    virtual ~clIntCounter() {}
    int Value();                         /* fn_8020A788 */
    void Set(int from, int to, short dur); /* fn_8020A7CC */
};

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
    ~NamCamScaleHolder() throw();
};

/* The countdown digit task ("3", "2", "1"). */
class clEzNamCamCount : public clMnTaskInterface {
public:
    VHolder<clIntCounter> fade;
    NamCamScaleHolder scale;
    int timer;
    float x, y;
    int resource;
    int layer;
    clEzNamCamCount(int id, int res) : clMnTaskInterface(id), fade(new clIntCounter),
        scale(new clFloatCounter(lbl_806DA59C)), timer(0),
        x(lbl_806DA59C), y(lbl_806DA59C), resource(res), layer(7) {
        if (res < 0 || res > 5) resource = 0;
        PreloadResource(resource + 0x68C);
        fade.p->Set(0, 255, 15);
        scale.p->Set(lbl_806DA5C4, lbl_806DA5C8, 15);
    }
    virtual ~clEzNamCamCount();
    virtual void Finish() { delete this; }
    virtual void Update();
    virtual void Draw();
};

/* The scene list the camera scene owns (keyed in the popup unit; its
 * destructor's weak copy fn_801F4BA0 is this unit's). */
class clMnTaskManager : public clYTaskManager<clMnTaskInterface> {
public:
    clMnTaskManager() {}
    virtual void Update();
    virtual void Draw();
    virtual ~clMnTaskManager();
};

struct NamCamListHolder {
    clYTaskManager<clMnTaskInterface> *p;
    NamCamListHolder(clYTaskManager<clMnTaskInterface> *q) : p(q) {}
    ~NamCamListHolder() throw();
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
void fn_8011F994(int);
void fn_8011FAB8();
void fn_801F43F8(NamCamImage *);
void fn_80121E10(ResCtrl *);
void fn_8011FAFC(ResCtrl *, int);
void *fn_801F8E58();
void fn_801F8A34(void *, TextManager *, int);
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
void fn_801FE1FC(int);
void fn_801FE1D8();
void *fn_80271340(void *, int, const void *, const void *, int);
extern const float lbl_806DA5CC, lbl_806DA5D0, lbl_806DA5D4;
extern const int lbl_806DA858;
void fn_80120A08(int);
void fn_801F8E54();
extern const int NamCamFlow_rodata_803BE4F4[][2], NamCamFlow_rodata_803BE444[][4];
void *FUN_8003b120(unsigned long);
void NamCam_Init();
unsigned char GetVBlankFlag();
unsigned char VBlankValue_Get();
void SetSyncTarget(int);
unsigned char Sci2Card_GetByteFlag1224();
void fn_801F9014(TextManager *, const void *, ...);
void fn_801F93D0(TextManager *, float, float);
extern const char g_playerData[];
extern const char lbl_806DA5AC[1];
extern const float lbl_806DA570[2], lbl_806DA5B0;
extern const int lbl_806DA850, lbl_806DA84C;
extern const char *lbl_806DA94C[], *lbl_806DA9EC[];
extern const float lbl_803BE54C[4], lbl_803BE55C[4];
}
#endif
