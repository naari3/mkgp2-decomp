/* Debug menu and test scenes (0x800CE4C4..0x800D2BEC).
 * clHidaka and clHidaka_test01..13 own compiler-emitted vtables and RTTI.
 * The unconverted test00 scene keeps its existing external table. */

#include "game/AnimState.h"
#include <dolphin/gx/GXEnum.h>
#include "game/KartPreview.h"
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/InputButtons.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/MemoryManager_Alloc.h"
#include "game/Scene3D.h"
#include "game/SpriteHandle.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"
#include "game/MathLib.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/size_t.h"
#include "game/ItemModelTables.h"
#include "game/types/clNormal3D.h"
#include "game/types/clCSModel.h"
#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

#include "game/types/clHidaka_base.h"

/* The debug scenes derive from clHidaka_base (all inline, in its own header:
 * with -sym on its members go to that file's .text after this one's). */
typedef clHidaka_base DbgScene;

class DbgModel {
public:
    virtual ~DbgModel();
};

#include "game/types/DbgMenuEntry.h"

typedef struct SceneObj {
    void *vt;
    struct clNormal3D *obj;
} SceneObj;


#include "game/types/clJobRunner.h"
class clHidaka : public clJobRunner {
public:
    virtual int Update();
    virtual void Draw();
    virtual ~clHidaka();
    int sel;
    DbgScene *scene; /* the debug scene picked from g_dbgSceneEntries, while it runs */
    clHidaka() { sel = 8; scene = 0; }
};
typedef clHidaka DbgMenu;

#include "game/types/TEXPalette.h"
typedef struct PaletteSet {
    TEXPalette *pal;
    int count;
    unsigned char *rgb;
    unsigned char *ci;
    int color;
    void NextColor();
} PaletteSet;


typedef struct ResNode {
    signed char type;
    unsigned char pad[3];
    void *data;
} ResNode;

typedef struct SceneHdr {
    void *vt;
} SceneHdr;

typedef struct SceneWords {
    void *vt;
    int w4;
    int w8;
    int wC;
    int w10;
} SceneWords;

typedef struct SceneF2 {
    void *vt;
    float x;
    float y;
} SceneF2;

#include "game/types/Sprite.h"

typedef struct SceneTpl {
    void *vt;
    int w4;
    int w8;
    unsigned char padC[0x24];
    int w30;
    int w34;
    int w38;
    int w3C;
    int w40;
    unsigned char pad44[0x60];
    int wA4;
    int wA8;
    int wAC;
} SceneTpl;

typedef struct SceneItem {
    void *vt;
    int item;
    DbgModel *model;
    int flags;
} SceneItem;

#include "game/types/ResCtrl.h"

#include "game/types/ScrollEntry.h"

typedef struct ScaleVec {
    float a[3];
    float b[3];
    float c;
} ScaleVec;

extern "C" {
struct InputManager;
#include "game/InputMgr.h"
#include "game/Profiler.h"
#include "game/BootDispatcher.h"
/* kept local: with game/clDrawManager.h in place of the local copies this unit does not build */
extern void DrawManager_GetOrCreate(void); /* game/clDrawManager.h declares it with other types than this unit uses */
#include "game/SceneDrawList.h"
#include "sound/SoundChannels.h"
#include "game/DrawEffectPoolFns.h"
#include "game/texPalette.h"
#include "game/CardReward.h"
/* kept local: with game/CourseTables.h in place of the local copies this unit does not build */
extern ScaleVec *Item_GetDisplayXform(int item); /* game/CourseTables.h declares it with other types than this unit uses */
#include "game/ItemShowcase.h"

#include "game/types/AnimEntry.h"
/* The test scenes' tables, in the order they are laid out. */
/* The head of the unit's .sdata (0x806CF320..0x806CF330). */
extern "C" {
int g_sprMng2TestResStopCount = 13;
float data_8041A4F8_data_806CF324[2] = { 0.0f, 1.0f };
int g_scrollListCount = 6;
}
int g_dbgPaletteColors[16] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, 10, 11, 12, 13, 14, 15
};
void *g_dbgLoadedTlut[16] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};
int g_sprMng2TestResStops[13] = {
    5305, 144, 239, 333, 423, 7885, 9189, 1014,
    5047, 5049, 1267, 7052, 5041
};
/* element type read off the values (all small integers), not from code */
int data_8041A4F8_data_8041C894[3] = {
    0, 29, -2
};
AnimEntry g_dbgParticleResTree[4] = {
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &data_8041A4F8_data_8041C894 },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &data_8041A4F8_data_806CF324 },
    { ANIMTRACK_END, { 0, 0, 0 }, 0 }
};
ScrollEntry g_scrollListEntries[6] = {
    { 2621, 63.899994f, 239.5f, 0.0f },
    { 2622, 383.9f, 239.5f, 0.0f },
    { 2623, 147.9f, 239.5f, 0.0f },
    { 2649, 304.25f, 236.85f, 0.0f },
    { 2650, 582.4f, 236.85f, 0.0f },
    { 2650, 419.9f, 421.5f, -1.570796f }
};
extern DbgMenuEntry g_dbgSceneEntries[];
extern int g_dbgSceneCount;
extern void *__vt__13clHidaka_base[]; /* clHidaka_base's vtable by its link name */
int g_dbgNextPaletteColor;
int g_dbgSprMng2TestResId;
float g_scrollListY;
signed char g_scrollListInit;
/* no source unit defines these two yet (.bss 0x8063825C) */
extern PaletteSet g_dbgAkabeiPalette;
extern PaletteSet g_dbgJoutyuuPalette;
}

#include "game/types/JointTable.h"

typedef struct SceneJoint {
    void *vt;
    DbgModel *view;
    int sel;
} SceneJoint;

#include "game/types/Vec3.h"

#include "game/types/DbgParticle.h"

extern "C" {
extern void ModelView_Draw(DbgModel *p); /* clCSSceneAccolade.cpp's; no header declares it */
extern unsigned char ModelView_UpdateDone(DbgModel *view);
/* the GX headers take enums; this unit passes ints */
extern void GXSetZCompLoc(int a);
extern void GXSetZMode(int a, int b, int c);
extern void GXSetCullMode(int a); /* dolphin/gx/GXCull.h declares it with other types than this unit uses */
#include "dolphin/gx/GXTransform.h"
/* dolphin/mtx.h clashes with this unit's own Vec */
extern void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);
extern void GXSetScissor(int x, int y, int w, int h);
/* dolphin/mtx.h clashes with this unit's own Vec */
extern void C_MTXLookAt(float m[3][4], Vec3 *eye, Vec3 *up, Vec3 *at);
extern void GXSetAlphaCompare(int a, int b, int c, int d, int e);
extern void GXSetChanCtrl(int a, int b, int c, int d, int e, int f, int g);
extern void DbgScene_DrawTexturedQuad(PaletteSet *set, ResCtrl *r, int idx);
extern void DbgScene_PreloadResourceTree(ResNode *tree);
extern Particle g_dbgParticles[500];
extern char g_dbgParticleUsed[500];
}

#include "game/types/WGPipe.h"
#include "game/types/ItemShowcase.h"

#define GXFIFO (*(volatile WGPipe *)0xCC008000)

#include "game/types/TEXHeader.h"

extern "C" {
extern void GXSetBlendMode(int a, int b, int c, int d); /* GX enums in dolphin/gx; this unit passes ints */
extern void GXSetNumTexGens(int n); /* dolphin/gx/GXGeometry.h declares it with other types than this unit uses */
extern void GXSetTexCoordGen2(int a, int b, int c, int d, int e, int f); /* dolphin/gx/GXGeometry.h declares it with other types than this unit uses */
extern void GXSetNumChans(int n); /* dolphin/gx/GXLighting.h declares it with other types than this unit uses */
extern void GXSetNumTevStages(int n); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevOrder(int a, int b, int c, int d); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevOp(int a, int b); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevColorIn(int a, int b, int c, int d, int e); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevColorOp(int a, int b, int c, int d, int e, int f); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevAlphaIn(int a, int b, int c, int d, int e); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXSetTevAlphaOp(int a, int b, int c, int d, int e, int f); /* dolphin/gx/GXTev.h declares it with other types than this unit uses */
extern void GXClearVtxDesc(void); /* dolphin/gx/GXGeometry.h declares it with other types than this unit uses */
extern void GXSetVtxDesc(int a, int b); /* dolphin/gx/GXGeometry.h declares it with other types than this unit uses */
extern void GXSetVtxAttrFmt(int a, int b, int c, int d, int e); /* dolphin/gx/GXGeometry.h declares it with other types than this unit uses */
/* kept local: with dolphin/gx/GXTexture.h in place of the local copies this unit does not build */
extern void GXLoadTexObj(void *obj, int id); /* dolphin/gx/GXTexture.h declares it with other types than this unit uses */
extern void GXLoadTlut(void *obj, int id); /* dolphin/gx/GXTexture.h declares it with other types than this unit uses */
extern void GXBegin(int prim, int fmt, int n);
}

#include "game/types/clCamera.h"

class InputAxes {
public:
    virtual void v8();
    virtual void vC();
    virtual float StickX();
    virtual void v14();
    virtual float StickZ();
    virtual float StickY();
};

class clHidaka_test02;

#include "game/types/KartModelFiles.h"

extern "C" {
/* Joints of the test course. The ten names open the unit's .rodata and no
 * code reads them, so whatever held them was written when the file was
 * parsed and dropped afterwards. CourseEnvironment.cpp's zone object lists
 * name the same ten joints in the same order and also open that unit's
 * .rodata with them, so both files got them from one header.
 * ASSUMED: a static list nothing uses here, until that header exists. */
static const char *s_testCourseJointNames[10] = {
    "test_course_ph_pos_a_joint",
    "test_course_ph_pos_b_joint",
    "test_course_ph_pos_c_joint",
    "test_course_p_flower_joint",
    "test_course_kinopio_byebye_joint",
    "test_course_kinopio_jump_joint",
    "test_course_kinopio_sit_joint",
    "test_course_f_ship_joint",
    "test_course_start_gate_joint",
    "test_course_coconut_joint",
};
extern DbgModel *g_itemBoxManager;
extern DbgModel *g_drawManager;
#include "game/ClRomTable_PurgeAll.h"
/* kept local: with game/clDrawManager.h in place of the local copies this unit does not build */
extern void clDrawMan_Buckets_Reset(DbgModel *m); /* game/clDrawManager.h declares it with other types than this unit uses */
extern void clDrawMan_EndFrame_NoOp(DbgModel *m); /* game/clDrawManager.h declares it with other types than this unit uses */
extern void clDrawMan_Buckets_Dispatch(DbgModel *m); /* game/clDrawManager.h declares it with other types than this unit uses */
/* kept local: with game/clItemBoxManager.h in place of the local copies this unit does not build */
extern void clItemBoxManager_Draw(DbgModel *m); /* game/clItemBoxManager.h declares it with other types than this unit uses */
extern void clItemBoxManager_Update(DbgModel *m); /* game/clItemBoxManager.h declares it with other types than this unit uses */
extern void clItemBoxManager_GetOrCreate(void *table); /* game/clItemBoxManager.h declares it with other types than this unit uses */
}


extern "C" {
}

static inline void SceneBase_Init(void *p)
{
    ((SceneHdr *)p)->vt = __vt__13clHidaka_base;
}

#define Pad0() InputMgr_GetPlayer(GetInputManager(), 0)
static inline InputPlayer *Pad0_unused(void)
{
    return InputMgr_GetPlayer(GetInputManager(), 0);
}

#include "game/types/operator_new.h"

class MenuJointView {
    char opaque[0x44];
public:
    MenuJointView(int, int);
};
#include "game/types/CourseEnvironment.h"

class clHidaka_test00 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test00();
    clHidaka_test00() {
        g_dbgSprMng2TestResId = 0x2AFA;
        PreloadResource(0x2AFA);
    }
};

class clHidaka_test01 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test01();
    float x;
    float y;
public:
    clHidaka_test01() {
        x = 320.0f;
        y = 240.0f;
        Frame_SetClearColor(0xFF, 0xFF, 0xFF, 0);
        Frame_SetClearColor(0x64, 0x64, 0x64, 0);
    }
};

class clHidaka_test02 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test02();
    void PollInput();
    void SelectStage();
    void UpdateCamera();
    int state;
    int inited;
    unsigned char quit;
    unsigned char next;
    unsigned char save;
    unsigned char inc;
    unsigned char dec;      /* inc / dec: steer pressed with the stick on X; */
    unsigned char pitchInc; /* the pitch and zoom pairs: with it on Y or Z */
    unsigned char pitchDec;
    unsigned char zoomInc;
    unsigned char zoomDec;
    unsigned char pad15[3];
    float yawP;
    float yawN;
    float pitchP;
    float pitchN;
    float zoomP;
    float zoomN;
    int sel;
    int cup;
    int lr;
    int rev;
    int variant;
    Vec3 pos;
    Vec3 target;
    float yaw;
    float pitch;
    float dist;
    enum Mode { MODE_MOVE_ALL, MODE_MOVE_TARGET, MODE_MOVE_START, MODE_MOVE_END, MODE_TEST };
    int mode; /* the viewer mode the overlay names (Draw) */
    int savedMode;
    Vec3 saved;
    float t;
    Vec3 a;
    Vec3 b;
    Vec3 c;
    CourseEnvironment *env;
    clCamera *scene;
    clNormal3D *obj;
public:
    clHidaka_test02() {
        DrawManager_GetOrCreate();
        SpriteHandle_ResetAll();
        DMAChannelManager_Init();
        SoundChannels_ClearAll();
        ItemObjectManager_Init();
        CourseObjectManager_Init();
        state = 0;
        inited = 0;
        sel = 0;
        cup = 1;
        lr = 0;
        rev = 0;
        variant = 0;
        env = 0;
        scene = 0;
        obj = 0;
    }
};

inline void PaletteSet::NextColor(void)
{
    int i = g_dbgNextPaletteColor;
    color = g_dbgPaletteColors[i];
    g_dbgNextPaletteColor = i + 1;
    if (g_dbgNextPaletteColor >= 16) {
        g_dbgNextPaletteColor = 0;
    }
}

#define LOAD_PALETTE_SET(set, name)                                                           \
    TEXLoadPalette_Retry(&set.pal, name);                                                         \
    if (set.pal != 0) {                                                                       \
        int i, rgbOffset, ciOffset;                                                           \
        set.count = set.pal->numDescriptors;                                                  \
        set.rgb = (unsigned char *)AllocArray(set.count << 5);                              \
        set.ci = (unsigned char *)AllocArray(set.count * 0xC);                              \
        for (i = 0, ciOffset = 0, rgbOffset = 0; i < set.count;                               \
             ciOffset += 0xC, rgbOffset += 0x20, i++) {                                       \
            if (TEXGetPaletteEntry(set.pal, i)->clut != 0) {                                    \
                set.NextColor();                                                              \
                TEXBindPaletteEntry_CI(set.pal, set.rgb + rgbOffset, set.ci + ciOffset,       \
                                       set.color, i);                                         \
            } else {                                                                          \
                TEXBindPaletteEntry_RGB(set.pal, set.rgb + rgbOffset, i);                     \
            }                                                                                 \
        }                                                                                     \
    }

class clHidaka_test03 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test03();
public:
    clHidaka_test03() {
        LOAD_PALETTE_SET(g_dbgAkabeiPalette, "tpl2_JP_at_sp_c10_akabei_a.tpl")
    }
};

class clHidaka_test04 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test04();
public:
    clHidaka_test04();
};

class clHidaka_test05 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test05();
public:
    clHidaka_test05() {
        LOAD_PALETTE_SET(g_dbgJoutyuuPalette, "tpl2_sp_joutyuu.tpl")
        Frame_SetClearColor(0, 0x80, 0, 0);
    }
};

class clHidaka_test06 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test06();
public:
    clHidaka_test06() {
        ResCtrl r;
        ResCtrl_Clear(&r);
        r.resId = 0x868;
        r.flag = 1;
        r.x = 320.0f;
        r.y = 240.0f;
        r.z = 1.0f;
        SpriteHandle_CreateDefault(&r, 0);
    }
};

class clHidaka_test07 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test07();
    clNormal3D *obj;
public:
    clHidaka_test07() {
        obj = new clNormal3D("it_w_04_effect.dat", 1);
    }
};

class clHidaka_test09 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test09();
    Sprite *s[4];
    void SetSpritePosition(int i, float x, float y) {
        Sprite *sprite = s[i];
        sprite->x = x;
        sprite->y = y;
    }
public:
    clHidaka_test09() {
        s[0] = 0;
        s[1] = 0;
        s[2] = 0;
        s[3] = 0;
        s[0] = new Sprite(0x13D, 1, 0);
        SetSpritePosition(0, 320.0f, 240.0f);
        s[1] = new Sprite(0x10B, 1, 0);
        SetSpritePosition(1, 320.0f, 240.0f);
    }
};

class clHidaka_test11 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test11();
    Sprite *s[1];
public:
    clHidaka_test11() {
        s[0] = new Sprite(0x138, 1, 0);
        s[0]->layer = 0;
        s[0]->SeekEnd();
    }
};

static inline void SetupRaceDefaults(void)
{
    SetTimerModeEnabled(1);
    g_gameMode = GAMEMODE_GP;
    g_ccClass = CCCLASS_50;
    g_cupId = CUP_MR;
    g_longRoundFlag = 0;
    SetReverseRoundFlag(0);
    g_courseVariantIdx = 0;
    g_roundIndex = 0;
    CardReward_Pick(1, 0);
}

class clHidaka_test12 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test12();
    int item;
    clCSModel *model;
    int flags;
public:
    clHidaka_test12() {
        flags = 3;
        SetupRaceDefaults();
        item = CardReward_GetItem();
        if (flags & 1) {
            ScaleVec *v;
            PreviewModel_InitLists();
            v = Item_GetDisplayXform(item);
            model = new clCSModel(ItemRes_LookupByKey_Thunk(item), 1);
            model->SetScreenScale(0.0f, 1.0f);
            model->SetScreenPos(114.0f, 358.0f);
            model->SetPos(0.02f * v->a[0], 0.02f * v->a[1], 0.02f * v->a[2]);
            model->SetRotation(0.017453292f * v->b[0], 0.017453292f * v->b[1], 0.017453292f * v->b[2]);
            {
                float s = 0.02f * v->c;
                model->SetScale(s, s, s);
            }
            PreloadResource(0x14E2);
        }
        if (flags & 2) {
            PreloadResource(0x14E2);
            PreloadResource(Item_GetIconSprite(item, 0));
        }
    }
};

class clHidaka_test10 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test10();
    clHidaka_test10() {  }
};

class clHidaka_test08 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test08();
    DbgModel *view;
    int sel;
    clHidaka_test08() { view = 0; sel = 0x1C; }
};

class clHidaka_test13 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test13();
    void *obj;
    clHidaka_test13() {
        SetupRaceDefaults();
        obj = new ItemShowcase(0x12C);
    }
};

static inline void DbgScene_Setup2D(void)
{
    float proj[4][4];
    float view[3][4];
    Vec3 eye;
    Vec3 up;
    Vec3 at;
    float d;

    GXSetZCompLoc(0);
    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetCullMode(GX_CULL_BACK);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    C_MTXOrtho(proj, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetScissor(0, 0, 0x280, 0x1E0);
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    d = up.y * up.x;
    eye.x = 320.0f - d;
    eye.y = 240.0f - d;
    eye.z = -300.0f;
    at.x = eye.x;
    at.y = eye.y;
    at.z = up.x;
    C_MTXLookAt(view, &eye, &up, &at);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_OR, GX_GREATER, 0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
}

static inline void Particle_Reset(Particle *e, void *anim)
{
    e->x = 0.0f;
    e->y = 0.0f;
    e->id = -1;
    e->type = 0;
    e->done = 0;
    AnimState_Reset(&e->anim, anim);
}

static inline int Particle_Spawn(void *anim)
{
    Particle *e;
    int i;

    if (anim == 0) {
        return 0;
    }
    for (i = 0; i < 500; i++) {
        if (!g_dbgParticleUsed[i]) {
            e = &g_dbgParticles[i];
            Particle_Reset(e, anim);
            e->handle = 0;
            g_dbgParticleUsed[i] = 1;
            return i + 1;
        }
    }
    return 0;
}

static inline void Particle_SetPos(int h, float x, float y)
{
    if (h != 0) {
        g_dbgParticles[h - 1].x = x;
        g_dbgParticles[h - 1].y = y;
    }
}

static inline void Particle_SetState(int h, char state)
{
    if (h != 0) {
        g_dbgParticleUsed[h - 1] = state;
    }
}

static inline void Particle_UpdatePool(void)
{
    int i;
    for (i = 0; i < 500; i++) {
        char *state = &g_dbgParticleUsed[i];
        Particle *e = &g_dbgParticles[i];
        if (*state) {
            e->done = AnimState_Step(&e->anim);
            if (e->handle == 0 && e->id != -1) {
                ResCtrl r;
                ResCtrl_Clear(&r);
                r.resId = e->id;
                e->handle = (int)SpriteHandle_CreateDefault(&r, e->type);
            }
            if (*state == 2 && e->done) {
                SpriteHandle_Destroy(e->handle);
                Particle_Reset(e, 0);
                e->handle = 0;
                *state = 0;
            }
        }
    }
}

static inline void ResetParticlePool(void)
{
    int i;
    for (i = 0; i < 500; i++) {
        Particle_Reset(&g_dbgParticles[i], 0);
        g_dbgParticles[i].handle = 0;
        g_dbgParticleUsed[i] = 0;
    }
}

static inline void Vtx(float *p, float *t)
{
    GXFIFO.f32 = p[0];
    GXFIFO.f32 = p[1];
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.f32 = t[0];
    GXFIFO.f32 = t[1];
    GXFIFO.f32 = t[0];
    GXFIFO.f32 = t[1];
}

static inline DbgModel *DrawMan(void)
{
    DbgModel *m = g_drawManager;
    return m == 0 ? 0 : m;
}

static inline DbgModel *ItemBoxMan(void)
{
    DbgModel *m = g_itemBoxManager;
    return m == 0 ? 0 : m;
}

static inline void OrbitOffset(Vec3 *v, clHidaka_test02 *self, float d)
{
    GetSpawnPosition(v, 0.0f, 0.0f, d);
    Vec2_RotateX(v, v, self->pitch);
    Vec2_RotateY(v, v, self->yaw);
}

static inline int TurnYawPitch(clHidaka_test02 *self)
{
    int changed = 0;

    if (0.1f < self->yawP || 0.1f < self->yawN) {
        self->yaw = BuildOrientationFromYaw(0.017453289f * self->yawP + self->yaw);
        self->yaw = BuildOrientationFromYaw(self->yaw - 0.017453289f * self->yawN);
        changed = 1;
    }
    if (0.1f < self->pitchP || 0.1f < self->pitchN) {
        self->pitch = BuildOrientationFromYaw(0.017453289f * self->pitchP + self->pitch);
        self->pitch = BuildOrientationFromYaw(self->pitch - 0.017453289f * self->pitchN);
        changed = 1;
    }
    return changed;
}

static inline int Zoom(clHidaka_test02 *self, int changed)
{
    if (0.1f < self->zoomP || 0.1f < self->zoomN) {
        self->dist = 3.0f * self->zoomP + self->dist;
        self->dist = self->dist - 3.0f * self->zoomN;
        changed = 1;
    }
    return changed;
}

static inline void LerpPos(clHidaka_test02 *self, Vec3 b, Vec3 a)
{
    Vec3_Lerp(&self->pos, &b, &a, self->t);
}

/* Resource scripts are arrays of fixed-size tagged records. Keep the current
 * record separate from its byte offset while following nested scripts.
 * The alternate ID view preserves the independent -2 sentinel read.
 * NonMatching: mwcc still strength-reduces the byte offset to a pointer IV,
 * and omits the target's third induction value in each sentinel loop. */
struct ResIdAlt { int id; };

static inline void QuadVtx(float x, float y, float u, float v)
{
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.u8 = 0xFF;
    GXFIFO.f32 = u;
    GXFIFO.f32 = v;
}

extern "C" {
int g_dbgSceneCount = 14;

}

// Deferred ordinary definitions, in reverse target order.
extern "C" void DbgScene_DrawTexturedQuad(PaletteSet *set, ResCtrl *r, int idx)
{
    TEXDescriptor *e;
    float x;
    float y;
    float w;
    float h;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    e = TEXGetPaletteEntry(set->pal, idx);
    if (e->clut != 0) {
        int k;
        for (k = 0; k < 16; k++) {
            if (set->color == g_dbgPaletteColors[k]) {
                break;
            }
        }
        if (g_dbgLoadedTlut[k] != set->ci) {
            GXLoadTlut(set->ci + idx * 0xC, set->color);
            g_dbgLoadedTlut[k] = set->ci;
        }
        GXLoadTexObj(set->rgb + idx * 0x20, GX_TEXMAP0);
    } else {
        GXLoadTexObj(set->rgb + idx * 0x20, GX_TEXMAP0);
    }
    w = e->tex->width;
    h = e->tex->height;
    x = r->x;
    y = r->y;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        float zero = 0.0f;
        float one = 1.0f;
        QuadVtx(x, y, zero, zero);
        QuadVtx(x + w, y, one, zero);
        QuadVtx(x + w, y + h, one, one);
        QuadVtx(x, y + h, zero, one);
    }
}

Particle::Particle() : anim(0)
{
    Particle_Reset(this, 0);
    handle = 0;
}

extern "C" void DbgScene_PreloadResourceTree(ResNode *tree)
{
    int j;
    unsigned int offset;
    ResNode *node;
    signed char count;

    offset = 0;
    count = 1;
    for (node = &tree[0]; node->type != 0xD;
         node = &tree[++offset]) {
        switch (node->type) {
        case 0: {
            count = 0;
            while (((int *)node->data)[count] != -1 && ((ResIdAlt *)node->data)[count].id != -2) {
                count++;
            }
            break;
        }
        case 1: {
            for (j = 0; j < count; j++) {
                PreloadResource(((int *)node->data)[j]);
            }
            break;
        }
        case 0xC:
            DbgScene_PreloadResourceTree((ResNode *)node->data);
            break;
        }
    }
}

unsigned char clHidaka_test00::Update()
{
    InputPlayer *pad = Pad0();
    int prev;

    if (pad->IsPressed(0x400) == 1) {
        return 1;
    }
    prev = g_dbgSprMng2TestResId;
    if (pad->IsPressed(INPUT_STEER_PLUS) || (pad->IsHeld(INPUT_STEER_PLUS) && pad->IsHeld(1))) {
        if (++g_dbgSprMng2TestResId >= 0x2B00) {
            g_dbgSprMng2TestResId = 0;
        }
    } else if (pad->IsPressed(INPUT_STEER_MINUS) || (pad->IsHeld(INPUT_STEER_MINUS) && pad->IsHeld(1))) {
        if (--g_dbgSprMng2TestResId <= -1) {
            g_dbgSprMng2TestResId = 0x2AFF;
        }
    } else if (pad->IsPressed(4) || pad->IsPressed(2)) {
        int i;

        for (i = 0; i < g_sprMng2TestResStopCount; i++) {
            if (i == g_sprMng2TestResStopCount - 1) {
                if (g_sprMng2TestResStops[i] <= g_dbgSprMng2TestResId) {
                    break;
                }
            } else if (g_sprMng2TestResStops[i] <= g_dbgSprMng2TestResId && g_dbgSprMng2TestResId < g_sprMng2TestResStops[i + 1]) {
                break;
            }
        }
        if (pad->IsPressed(4)) {
            i++;
        } else {
            i--;
        }
        if (i <= -1) {
            i = g_sprMng2TestResStopCount - 1;
        }
        if (g_sprMng2TestResStopCount <= i) {
            i = 0;
        }
        g_dbgSprMng2TestResId = g_sprMng2TestResStops[i];
    }
    OverlayText(2, 0, 0, "id:%d", g_dbgSprMng2TestResId);
    if (prev != g_dbgSprMng2TestResId) {
        ReleaseResource(prev);
    }
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.resId = g_dbgSprMng2TestResId;
    r.flag = 1;
    r.x = 320.0f;
    r.y = 240.0f;
    r.z = 1.0f;
    SpriteHandle_DrawOnce(&r, 1);
    return 0;
}

void clHidaka_test00::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test00::~clHidaka_test00()
{
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test01::Update()
{
    if (Pad0()->IsPressed(0x400) == 1) {
        return 1;
    }
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.resId = 0xBFF;
    r.flag = 1;
    r.x = 150.0f;
    r.y = 240.0f;
    r.z = 1.0f;
    SpriteHandle_DrawOnce(&r, 0);
    ResCtrl_Clear(&r);
    r.resId = 0x1E91;
    r.flag = 1;
    r.x = 300.0f;
    r.y = 240.0f;
    r.z = 1.0f;
    SpriteHandle_DrawOnce(&r, 0);
    return 0;
}

void clHidaka_test01::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test01::~clHidaka_test01()
{
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test02::Update()
{
    PollInput();
    switch (state) {
    case 0:
        SelectStage();
        break;
    case 1:
        UpdateCamera();
        break;
    }
    return 0;
}

void clHidaka_test02::PollInput()
{
    InputPlayer *pad;
    float x;
    float y;
    float z;
    float neg;
    float pos;
    unsigned char hasNeg;
    unsigned char hasPos;
    unsigned char useY;
    unsigned char useZ;
    float vn;
    float vp;

    this->quit = 0;
    this->next = 0;
    this->save = 0;
    this->inc = 0;
    this->dec = 0;
    this->pitchInc = 0;
    this->pitchDec = 0;
    this->zoomInc = 0;
    this->zoomDec = 0;
    this->yawP = 0.0f;
    this->yawN = 0.0f;
    this->pitchP = 0.0f;
    this->pitchN = 0.0f;
    this->zoomP = 0.0f;
    this->zoomN = 0.0f;
    pad = Pad0();
    x = ((InputAxes *)pad)->StickX();
    y = ((InputAxes *)pad)->StickY();
    z = ((InputAxes *)pad)->StickZ();
    neg = 0.0f;
    if (x < neg) {
        neg = FAbs_FloatAsDouble(x);
    }
    pos = 0.0f;
    if (0.0f < x) {
        pos = FAbs_FloatAsDouble(x);
    }
    hasNeg = 0;
    hasPos = 0;
    useY = 0;
    useZ = 0;
    if (0.2f < neg) {
        hasNeg = 1;
    }
    if (0.2f < pos) {
        hasPos = 1;
    }
    if (0.2f < y) {
        useY = 1;
    }
    if (0.2f < z) {
        useZ = 1;
    }
    vn = 0.0f;
    vp = vn;
    if (hasNeg) {
        vn = 1.25f * (neg - 0.2f);
    }
    if (hasPos) {
        vp = 1.25f * (pos - 0.2f);
    }
    if (useZ) {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            this->zoomInc = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            this->zoomDec = 1;
        }
        this->zoomP = vn;
        this->zoomN = vp;
    } else if (useY) {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            this->pitchInc = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            this->pitchDec = 1;
        }
        this->pitchP = vn;
        this->pitchN = vp;
    } else {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            this->inc = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            this->dec = 1;
        }
        this->yawP = vn;
        this->yawN = vp;
    }
    if (pad->IsPressed(0x2000) == 1) {
        if (pad->IsHeld(INPUT_ACCEL) == 1 && pad->IsHeld(INPUT_BRAKE) == 1) {
            this->save = 1;
        } else {
            this->next = 1;
        }
    }
    if (pad->IsPressed(0x400) == 1) {
        this->quit = 1;
    }
}

void clHidaka_test02::SelectStage()
{
    int row;

    if (this->next) {
        this->sel = (this->sel + 1) % 4;
    }
    if (this->inc) {
        switch (this->sel) {
        case 0:
            this->cup = (this->cup + 8) % 9;
            break;
        case 1:
            this->lr = (this->lr + 1) % 2;
            break;
        case 2:
            this->rev = (this->rev + 1) % 2;
            break;
        case 3:
            this->variant = (this->variant + 3) % 4;
            break;
        }
    } else if (this->dec) {
        switch (this->sel) {
        case 0:
            this->cup = (this->cup + 10) % 9;
            break;
        case 1:
            this->lr = (this->lr + 3) % 2;
            break;
        case 2:
            this->rev = (this->rev + 3) % 2;
            break;
        case 3:
            this->variant = (this->variant + 5) % 4;
            break;
        }
    }
    row = 0;
    OverlayText(2, 0, row++, "[select]");
    OverlayText(2, 0, this->sel + 1, ">>");
    switch (this->cup) {
    case 0:
        OverlayText(2, 2, row++, "stage:TEST");
        break;
    case CUP_MR:
        OverlayText(2, 2, row++, "stage:MR_HIGHWAY");
        break;
    case CUP_DK:
        OverlayText(2, 2, row++, "stage:DK_JUNGLE");
        break;
    case CUP_WC:
        OverlayText(2, 2, row++, "stage:WC_DCITY");
        break;
    case CUP_PC:
        OverlayText(2, 2, row++, "stage:PC_LAND");
        break;
    case CUP_KP:
        OverlayText(2, 2, row++, "stage:KP_CASTLE");
        break;
    case CUP_RB:
        OverlayText(2, 2, row++, "stage:RB_ROAD");
        break;
    case CUP_YI:
        OverlayText(2, 2, row++, "stage:YI_LAND");
        break;
    case CUP_DN:
        OverlayText(2, 2, row++, "stage:DN_STADIUM");
        break;
    }
    switch (this->lr) {
    case 0:
        OverlayText(2, 2, row++, "type:SHORT");
        break;
    case 1:
        OverlayText(2, 2, row++, "type:LONG");
        break;
    }
    switch (this->rev) {
    case 0:
        OverlayText(2, 2, row++, "direction:STRAIGHT");
        break;
    case 1:
        OverlayText(2, 2, row++, "direction:REVERSE");
        break;
    }
    switch (this->variant) {
    case 0:
        OverlayText(2, 2, row, "timezone:DAYTIME");
        break;
    case 1:
        OverlayText(2, 2, row, "timezone:EVENING");
        break;
    case 2:
        OverlayText(2, 2, row, "timezone:NIGHT");
        break;
    case 3:
        OverlayText(2, 2, row, "timezone:MIDNIGHT");
        break;
    }
    if (this->quit) {
        this->state = 1;
        this->inited = 0;
    }
}

void clHidaka_test02::UpdateCamera()
{
    int row;

    if (this->inited == 0) {
        g_cupId = this->cup;
        g_longRoundFlag = this->lr;
        SetReverseRoundFlag(this->rev);
        g_courseVariantIdx = this->variant;
        this->env = new CourseEnvironment;
        this->scene = new clCamera(GetKartModelNameEntry(0, -1)->full);
        GetStartPosition(0, &this->pos.x, &this->pos.y, &this->pos.z);
        this->pos.y += 20.0f;
        this->yaw = 0.017453289f * GetCourseStartYaw();
        this->pitch = 0.0f;
        this->dist = 100.0f;
        OrbitOffset(&this->target, this, this->dist);
        Vec3_Add_DestFirst(&this->target, &this->pos, &this->target);
        this->obj = new clNormal3D(g_itemDescriptorTable[14].model, 1);
        this->mode = MODE_MOVE_ALL;
        Vec3_Copy(&this->c, &this->target);
        Vec3_Copy(&this->a, &this->pos);
        Vec3_Copy(&this->b, &this->pos);
        clItemBoxManager_GetOrCreate(GetCourseBgmEntry());
        this->inited = 1;
    }
    if (this->next) {
        this->mode = (this->mode + 1) % 4;
        if (this->mode == MODE_MOVE_START) {
            Vec3_Copy(&this->pos, &this->a);
        }
        if (this->mode == MODE_MOVE_END) {
            Vec3_Copy(&this->pos, &this->b);
        }
        this->yaw = Vec3_HorizontalYawTo(&this->pos, &this->target);
        this->pitch = Vec3_PitchTo(&this->pos, &this->target);
        this->dist = Vec3_DistanceSqrt(&this->pos, &this->target);
    }
    switch (this->mode) {
    case MODE_MOVE_ALL: {
        int changed = TurnYawPitch(this);
        if (0.1f < this->zoomP || 0.1f < this->zoomN) {
            Vec3 v;
            OrbitOffset(&v, this, 3.0f * this->zoomP);
            Vec3_Add_DestFirst(&this->pos, &this->pos, &v);
            OrbitOffset(&v, this, (-3.0f) * this->zoomN);
            Vec3_Add_DestFirst(&this->pos, &this->pos, &v);
            changed = 1;
        }
        if (changed) {
            Vec3 v;
            OrbitOffset(&v, this, this->dist);
            Vec3_Add_DestFirst(&this->target, &this->pos, &v);
            Vec3_Copy(&this->c, &this->target);
            Vec3_Copy(&this->a, &this->pos);
            Vec3_Copy(&this->b, &this->pos);
        }
        break;
    }
    case MODE_MOVE_TARGET: {
        int changed = Zoom(this, TurnYawPitch(this));
        if (changed) {
            Vec3 v;
            OrbitOffset(&v, this, this->dist);
            Vec3_Add_DestFirst(&this->target, &this->pos, &v);
            Vec3_Copy(&this->c, &this->target);
        }
        break;
    }
    case MODE_MOVE_START:
    case MODE_MOVE_END: {
        int changed = Zoom(this, TurnYawPitch(this));
        if (changed) {
            Vec3 v;
            OrbitOffset(&v, this, this->dist);
            Vec3_Subtract_DestFirst(&this->pos, &this->target, &v);
            if (this->mode == MODE_MOVE_START) {
                Vec3_Copy(&this->a, &this->pos);
            } else {
                Vec3_Copy(&this->b, &this->pos);
            }
        }
        break;
    }
    case MODE_TEST: {
        LerpPos(this, this->b, this->a);
        this->t += 0.008333334f;
        if (1.0f < this->t) {
            this->mode = this->savedMode;
            Vec3_Copy(&this->pos, &this->saved);
        }
        break;
    }
    }
    if (this->mode != MODE_TEST && this->save) {
        this->savedMode = this->mode;
        Vec3_Copy(&this->saved, &this->pos);
        this->mode = MODE_TEST;
        this->t = 0.0f;
    }
    row = 0;
    OverlayText(2, 0, row++, "[viewer]");
    switch (this->mode) {
    case MODE_MOVE_ALL:
        OverlayText(2, 0, row++, "move all");
        break;
    case MODE_MOVE_TARGET:
        OverlayText(2, 0, row++, "move target_pos");
        break;
    case MODE_MOVE_START:
        OverlayText(2, 0, row++, "move start_pos");
        break;
    case MODE_MOVE_END:
        OverlayText(2, 0, row++, "move end_pos");
        break;
    case MODE_TEST:
        OverlayText(2, 0, row++, "test");
        break;
    }
    row++;
    OverlayText(2, 0, row++, "target:%f, %f, %f", this->c.x, this->c.y, this->c.z);
    OverlayText(2, 0, row++, " start:%f, %f, %f", this->a.x, this->a.y, this->a.z);
    OverlayText(2, 0, row, "   end:%f, %f, %f", this->b.x, this->b.y, this->b.z);
    if (Pad0()->IsPressed(0x800)) {
        DebugPrintf("\t%f, %f, %f, %f\n\n", this->c.x, this->c.z, this->a.x, this->a.z);
    }
    CObj_LoadIntoGX(this->scene, &this->pos);
    CObj_ApplyViewport(this->scene, &this->target);
    SetCourseScene3D(this->scene);
    clItemBoxManager_Update(ItemBoxMan());
    this->env->UpdateAndCullZones_Timed();
    if (this->quit) {
        delete g_itemBoxManager;
        g_itemBoxManager = 0;
        delete this->env;
        this->env = 0;
        delete this->scene;
        this->scene = 0;
        Object_DtorWithGXSync(this->obj, 1);
        this->obj = 0;
        this->state = 0;
        this->inited = 0;
    }
}

void clHidaka_test02::Draw()
{
    if (scene != 0 && env != 0 && scene->Ready()) {
        clDrawMan_Buckets_Reset(DrawMan());
        scene->DebugFlush();
        env->RenderObjects_Timed();
        env->RenderSubsystemPass2_Timed();
        clItemBoxManager_Draw(ItemBoxMan());
        obj->SetJObjFlagsAll(0x800);
        Object_SetJObjPositionVec(obj, &target);
        Object_SetJObjScaleXYZ(obj, 1.0f, 1.0f, 1.0f);
        Object_DriveAnimMatrix(obj);
        clNormal3D_Exec(obj);
        Object_SetColorRGBA(obj, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        Object_RenderJObjTree(obj, 7);
        clDrawMan_EndFrame_NoOp(DrawMan());
        clDrawMan_Buckets_Dispatch(DrawMan());
        scene->Render();
    }
}

clHidaka_test02::~clHidaka_test02()
{
    if (env != 0) {
        delete env;
    }
    if (scene != 0) {
        delete scene;
    }
    if (obj != 0) {
        Object_DtorWithGXSync(obj, 1);
    }
    delete g_itemBoxManager;
    g_itemBoxManager = 0;
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test03::Update()
{
    return Pad0()->IsPressed(0x400) == 1;
}

void clHidaka_test03::Draw()
{
    float pos[4][2];
    float uv[4][2];
    TEXDescriptor *e0;
    TEXDescriptor *e1;
    float hw;
    float hh;
    int i;
    PaletteSet *set;

    {
        ResCtrl r;
        ResCtrl_Clear(&r);
        r.mode = 2;
        r.flag = 0;
        r.x = 0.0f;
        r.y = 0.0f;
        r.z = 1.0f;
        r.width = 640.0f;
        r.height = 480.0f;
        r.colors[0] = -1;
        r.colors[1] = -1;
        r.colors[2] = -1;
        r.colors[3] = -1;
        SpriteHandle_DrawOnce(&r, 0);
        SpriteHandle_DrawAllLayersThunk2();
    }
    DbgScene_Setup2D();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTexGens(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    set = &g_dbgAkabeiPalette;
    e0 = TEXGetPaletteEntry(set->pal, 0);
    e1 = TEXGetPaletteEntry(g_dbgAkabeiPalette.pal, 1);
    GXLoadTexObj(g_dbgAkabeiPalette.rgb, GX_TEXMAP0);
    if (e0->clut != 0) {
        GXLoadTlut(set->ci, 0);
    }
    GXLoadTexObj(set->rgb + 0x20, GX_TEXMAP1);
    if (e1->clut != 0) {
        GXLoadTlut(set->ci + 0xC, 1);
    }
    hw = e0->tex->width / 2.0f;
    hh = e0->tex->height / 2.0f;
    pos[0][0] = 320.0f - hw;
    pos[0][1] = 240.0f - hh;
    pos[1][0] = 320.0f + hw;
    pos[1][1] = 240.0f - hh;
    pos[2][0] = 320.0f + hw;
    pos[2][1] = 240.0f + hh;
    pos[3][0] = 320.0f - hw;
    pos[3][1] = 240.0f + hh;
    uv[0][0] = 0.0f;
    uv[0][1] = 0.0f;
    uv[1][0] = 1.0f;
    uv[1][1] = 0.0f;
    uv[2][0] = 1.0f;
    uv[2][1] = 1.0f;
    uv[3][0] = 0.0f;
    uv[3][1] = 1.0f;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        Vtx(pos[i], uv[i]);
    }
}

clHidaka_test03::~clHidaka_test03()
{

}

clHidaka_test04::clHidaka_test04()
{
    ResetParticlePool();
    DbgScene_PreloadResourceTree((ResNode *)g_dbgParticleResTree);
}

unsigned char clHidaka_test04::Update()
{
    int h;

    if (Pad0()->IsPressed(0x400) == 1) {
        return 1;
    }
    h = Particle_Spawn(g_dbgParticleResTree);
    Particle_SetPos(h, Rand_RangeFloat(0.0f, 640.0f), Rand_RangeFloat(0.0f, 480.0f));
    Particle_SetState(h, 2);
    Particle_UpdatePool();
    return 0;
}

void clHidaka_test04::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test04::~clHidaka_test04()
{
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test05::Update()
{
    return Pad0()->IsPressed(0x400) == 1;
}

void clHidaka_test05::Draw()
{
    DbgScene_Setup2D();
    ResCtrl r;
    ResCtrl_Clear(&r);
    r.flag = 1;
    r.x = 0.0f;
    r.y = 0.0f;
    r.z = 1.0f;
    DbgScene_DrawTexturedQuad(&g_dbgJoutyuuPalette, &r, 0);
}

clHidaka_test05::~clHidaka_test05()
{

}

unsigned char clHidaka_test06::Update()
{
    if (Pad0()->IsPressed(0x400) == 1) {
        return 1;
    }
    OverlayText(1, 0, 1, "fwp:%d", 0xF8);
    return 0;
}

void clHidaka_test06::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test06::~clHidaka_test06()
{

}

unsigned char clHidaka_test07::Update()
{
    return Pad0()->IsPressed(0x400) == 1;
}

void clHidaka_test07::Draw()
{
    DbgScene_Setup2D();
    Object_SetColorRGBA(obj, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    Object_SetJObjPositionXYZ(obj, 100.0f, 100.0f, 0.0f);
    Object_SetJObjScaleXYZ(obj, 1.0f, 1.0f, 1.0f);
    clNormal3D_Exec(obj);
    Object_DriveAnimMatrix(obj);
    Object_RenderJObjTree(obj, 7);
}

clHidaka_test07::~clHidaka_test07()
{

}

unsigned char clHidaka_test08::Update()
{
    InputPlayer *pad = Pad0();

    if (pad->IsPressed(0x400) == 1) {
        return 1;
    }
    if (!view) {
        JointTable t = { { { "movie old", 0, 0 }, { "movie all", 1, -1 }, { "movie cut0", 1, 0 }, { "movie cut1", 1, 1 }, { "movie cut2", 1, 2 }, { "movie cut3", 1, 3 }, { "movie cut4", 1, 4 }, { "movie cut5", 1, 5 }, { "movie cut6", 1, 6 }, { "movie cut7", 1, 7 }, { "movie cut8", 1, 8 }, { "movie cut9", 1, 9 }, { "movie cut10", 1, 10 }, { "movie cut11", 1, 11 }, { "movie cut12", 1, 12 }, { "movie cut13", 1, 13 }, { "movie cut14", 1, 14 }, { "movie cut15", 1, 15 }, { "movie cut16", 1, 16 }, { "movie cut17", 1, 17 }, { "movie cut18", 1, 18 }, { "movie cut19", 1, 19 }, { "movie cut20", 1, 20 }, { "logo nintendo", 2, 0 }, { "logo bng1", 2, 1 }, { "logo namco", 2, 2 }, { "logo bng2", 2, 3 }, { "namcam old", 3, 0 }, { "namcam new", 4, 0 }, { "play 07 short", 5, 0 }, { "play 08 short", 5, 1 }, { "play 07 long", 5, 2 }, { "play 08 long", 5, 3 }, { "how to play", 6, 0 } } };

        if (pad->IsPressed(2)) {
            sel++;
        }
        if (pad->IsPressed(4)) {
            sel--;
        }
        if (pad->IsPressed(0x80)) {
            sel++;
        }
        sel = (sel + 0x22) % 0x22;
        OverlayText(2, 0, 0, "%s", t.e[sel].name);
        if (pad->IsPressed(1)) {
            view = (DbgModel *)new MenuJointView(t.e[sel].a, t.e[sel].b);
        }
    } else if (ModelView_UpdateDone(view)) {
        delete view;
        view = 0;
    }
    return 0;
}

void clHidaka_test08::Draw()
{
    if (view != 0) {
        ModelView_Draw(view);
    }
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test08::~clHidaka_test08()
{
    if (view != 0) {
        delete view;
    }
}

unsigned char clHidaka_test09::Update()
{
    int i;

    if (Pad0()->IsPressed(0x400) == 1) {
        return 1;
    }
    SprSlot_ClearAll();
    for (i = 0; i < 4; i++) {
        if (s[i] != 0) {
            s[i]->AdvanceAnim(0.0165f);
            s[i]->Draw();
        }
    }
    return 0;
}

void clHidaka_test09::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test09::~clHidaka_test09()
{
    int i;
    for (i = 0; i < 4; i++) {
        if (s[i] != 0) {
            Sprite_Destroy(s[i], 1);
        }
    }
}

unsigned char clHidaka_test10::Update()
{
    return Pad0()->IsPressed(0x400) == 1;
}

void clHidaka_test10::Draw()
{
}

clHidaka_test10::~clHidaka_test10()
{

}

unsigned char clHidaka_test11::Update()
{
    InputPlayer *pad;
    int i;

    if (!g_scrollListInit) {
        g_scrollListInit = 1;
        g_scrollListY = -0.2f;
    }
    pad = Pad0();
    if (pad->IsPressed(0x400) == 1) {
        return 1;
    }
    if (pad->IsHeld(1) == 1) {
        for (i = 0; i < g_scrollListCount; i++) {
            ResCtrl r;
            ResCtrl_Clear(&r);
            r.resId = g_scrollListEntries[i].id;
            r.flag = 1;
            r.x = g_scrollListEntries[i].x;
            r.y = g_scrollListY + g_scrollListEntries[i].y;
            r.z = 1.0f;
            r.rotation = g_scrollListEntries[i].w;
            SpriteHandle_DrawOnce(&r, 7);
        }
    }
    SprSlot_ClearAll();
    s[0]->AdvanceAnim(0.0165f);
    s[0]->Draw();
    return 0;
}

void clHidaka_test11::Draw()
{
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test11::~clHidaka_test11()
{

}

unsigned char clHidaka_test12::Update()
{
    if (Pad0()->IsPressed(1) == 1) {
        return 1;
    }
    if (flags & 1) {
        Draw2D_SpriteAlpha(0, 113.0f, 374.0f, 1.0f, 0x14E2, 0);
        model->SetAlpha(1.0f);
        PreviewModel_Queue(model, 7);
    }
    if (flags & 2) {
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, 0x14E2, 0);
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, Item_GetIconSprite(item, 0), 0);
    }
    return 0;
}

void clHidaka_test12::Draw()
{
    if (flags & 1) {
        SpriteHandle_DrawAllLayersThunk2();
        PreviewModel_RenderLayer(7);
    }
    if (flags & 2) {
        SpriteHandle_DrawAllLayersThunk2();
    }
}

clHidaka_test12::~clHidaka_test12()
{
    if (flags & 1) {
        delete model;
        PreviewModel_FreeLists();
        ReleaseResource(0x14E2);
    }
    if (flags & 2) {
        ReleaseResource(0x14E2);
        ReleaseResource(Item_GetIconSprite(item, 0));
    }
}

unsigned char clHidaka_test13::Update()
{
    if (Pad0()->IsPressed(1) == 1) {
        return 1;
    }
    if (obj != 0 && ItemShowcase_Update(obj)) {
        ItemShowcase_dtor(obj, 1);
        obj = 0;
    }
    return 0;
}

void clHidaka_test13::Draw()
{
    if (obj != 0) {
        ItemShowcase_Draw(obj);
    }
}

clHidaka_test13::~clHidaka_test13()
{
    if (obj != 0) {
        ItemShowcase_dtor(obj, 1);
        obj = 0;
    }
}

extern "C" SceneObj *TestMenuRaceStart_Ctor(void)
{
    return (SceneObj *)new clHidaka_test13;
}

extern "C" SceneItem *DbgScene13_PrxTest2_Ctor(void)
{
    return (SceneItem *)new clHidaka_test12;
}

extern "C" clHidaka_test11 *DbgScene12_PrzTest_Ctor(void)
{
    return new clHidaka_test11;
}

extern "C" SceneHdr *DbgScene11_Empty_Ctor(void)
{
    return (SceneHdr *)new clHidaka_test10;
}

extern "C" clHidaka_test09 *DbgScene10_TtlTest_Ctor(void)
{
    return new clHidaka_test09;
}

extern "C" SceneWords *DbgScene09_Flash_Ctor(void)
{
    return (SceneWords *)new clHidaka_test08;
}

extern "C" SceneObj *DbgScene08_AtrTest_Ctor(void)
{
    return (SceneObj *)new clHidaka_test07;
}

extern "C" SceneHdr *DbgScene07_ScrEffTest_Ctor(void)
{
    return (SceneHdr *)new clHidaka_test06;
}

extern "C" SceneHdr *DbgScene06_SprMng2Test_Ctor(void)
{
    return (SceneHdr *)new clHidaka_test05;
}

extern "C" DbgScene *DbgScene05_TplTest2_Ctor(void)
{
    return new clHidaka_test04;
}

extern "C" SceneHdr *DbgScene04_AnmTest_Ctor(void)
{
    return (SceneHdr *)new clHidaka_test03;
}

extern "C" SceneTpl *DbgScene03_TplTest_Ctor(void)
{
    return (SceneTpl *)new clHidaka_test02;
}

extern "C" SceneF2 *DbgScene02_MapViewer_Ctor(void)
{
    return (SceneF2 *)new clHidaka_test01;
}

extern "C" SceneHdr *DbgScene01_SprMng2Test_Ctor(void)
{
    return (SceneHdr *)new clHidaka_test00;
}

extern "C" SceneWords *DbgScene00_SpriteViewer_Ctor(void)
{
    return (SceneWords *)new clHidaka;
}

int clHidaka::Update()
{
    if (scene == 0) {
        InputPlayer *pad = Pad0();
        int i;

        if (pad->IsPressed(0x400) == 1) {
            return -4;
        }
        if (pad->IsPressed(0x40) == 1) {
            sel = (sel + g_dbgSceneCount - 1) % g_dbgSceneCount;
        }
        if (pad->IsPressed(0x80) == 1) {
            sel = (sel + g_dbgSceneCount + 1) % g_dbgSceneCount;
        }
        if (pad->IsPressed(1) == 1) {
            scene = g_dbgSceneEntries[sel].ctor();
        }
        OverlayText(2, 0, sel, "->");
        for (i = 0; i < g_dbgSceneCount; i++) {
            OverlayText(2, 2, i, "%s", g_dbgSceneEntries[i].name);
        }
    } else if (scene->Update()) {
        delete scene;
        scene = 0;
        Frame_SetClearColor(0, 0, 0, 0);
    }
    return -2;
}

void clHidaka::Draw()
{
    if (scene != 0) {
        scene->Draw();
    }
}

clHidaka::~clHidaka()
{
    if (scene != 0) delete scene;
}

/* The debug menu's scene list: constructor and label of each row. The
 * labels are numbered from 00 and the constructors' names from 01, so each
 * constructor is named after the next row's scene (names from before the
 * list was read; not renamed here). */
DbgMenuEntry g_dbgSceneEntries[14] = {
    { (DbgSceneCtor)DbgScene01_SprMng2Test_Ctor, "00:Spr Viewer" },
    { (DbgSceneCtor)DbgScene02_MapViewer_Ctor, "01:SprMng2 Test" },
    { (DbgSceneCtor)DbgScene03_TplTest_Ctor, "02:Map Viewer" },
    { (DbgSceneCtor)DbgScene04_AnmTest_Ctor, "03:TPL Test" },
    { (DbgSceneCtor)DbgScene05_TplTest2_Ctor, "04:Anm Test" },
    { (DbgSceneCtor)DbgScene06_SprMng2Test_Ctor, "05:TPL Test2" },
    { (DbgSceneCtor)DbgScene07_ScrEffTest_Ctor, "06:SprMng2 Test" },
    { (DbgSceneCtor)DbgScene08_AtrTest_Ctor, "07:ScrEff Test" },
    { (DbgSceneCtor)DbgScene09_Flash_Ctor, "08:Atr Test" },
    { (DbgSceneCtor)DbgScene10_TtlTest_Ctor, "09:Flash" },
    { (DbgSceneCtor)DbgScene11_Empty_Ctor, "10:---" },
    { (DbgSceneCtor)DbgScene12_PrzTest_Ctor, "11:Ttl Test" },
    { (DbgSceneCtor)DbgScene13_PrxTest2_Ctor, "12:Prz Test" },
    { (DbgSceneCtor)TestMenuRaceStart_Ctor, "13:Prx Test2" }
};
