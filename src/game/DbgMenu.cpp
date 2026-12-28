/* Debug menu and test scenes (0x800CE4C4..0x800D2BEC): clHidaka, the menu
 * that lists g_dbgSceneEntries, and the test scenes clHidaka_test00..13 it
 * starts. The compiler emits every class's vtable and RTTI. */

#include "game/clItemBoxManager.h"
#include "game/AnimState.h"
#include <dolphin/gx/GXEnum.h>
#include "game/PreviewModel.h"
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/InputButtons.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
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
#include "game/types/clHidaka_base.h"
#include "game/types/clCSSceneAttract.h"
#include "game/types/DbgMenuEntry.h"
#include "game/types/clJobRunner.h"
#include "game/types/DbgPaletteSet.h"
#include "game/types/Sprite.h"
#include "game/types/ResCtrl.h"
#include "game/types/ScrollEntry.h"
#include "game/types/JointTable.h"
#include "game/types/Vec.h"
#include "game/types/DbgParticle.h"
#include "game/types/WGPipe.h"
#include "game/types/ItemShowcase.h"
#include "game/types/TEXHeader.h"
#include "game/types/clCamera.h"
#include "game/types/KartModelFiles.h"
#include "game/types/CourseEnvironment.h"
#include "game/InputMgr.h"
#include "game/Profiler.h"
#include "game/BootDispatcher.h"
#include "game/clDrawManager.h"
#include "game/types/clDrawManager.h"
#include "game/SceneDrawList.h"
#include "sound/SoundChannels.h"
#include "game/DrawEffectPoolFns.h"
#include "game/texPalette.h"
#include "game/CardReward.h"
#include "game/types/stCSItemData.h"
#include "game/CourseTables.h"
#include "game/ItemShowcase.h"
#include "game/types/AnimEntry.h"
#include "dolphin/gx/GXPixel.h"
#include "dolphin/gx/GXCull.h"
#include "dolphin/gx/GXTransform.h"
#include "game/types/mtx_fns.h"
#include "dolphin/gx/GXTev.h"
#include "dolphin/gx/GXLighting.h"
#include "dolphin/gx/GXGeometry.h"
#include "game/types/teSingleton.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/types/HSD_JObj.h"
typedef clInputInterface InputPlayer;

/* The debug scenes derive from clHidaka_base (all inline, in its own header:
 * with -sym on its members go to that file's .text after this one's). */

class clHidaka : public clJobRunner {
public:
    virtual int Update();
    virtual void Draw();
    virtual ~clHidaka();
    int sel;
    clHidaka_base *scene; /* the debug scene picked from g_dbgSceneEntries, while it runs */
    clHidaka() { sel = 8; scene = 0; }
};

struct ResNode {
    signed char type;
    unsigned char pad[3];
    void *data;
};

extern "C" {
struct InputManager;
class clDrawManager;

/* The test scenes' tables, in the order they are laid out. */
/* The head of the unit's .sdata (0x806CF320..0x806CF330). */
extern "C" {
int g_sprMng2TestResStopCount = 13;
float g_dbgParticleResScale[2] = { 0.0f, 1.0f };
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
/* key frames 0 and 29, then loop (-2) */
int g_dbgParticleResKeys[3] = {
    0, 29, -2
};
AnimEntry g_dbgParticleResTree[4] = {
    { ANIMTRACK_KEYS, { 0, 0, 0 }, &g_dbgParticleResKeys },
    { ANIMTRACK_SCALE_X, { 0, 0, 0 }, &g_dbgParticleResScale },
    { ANIMTRACK_SCALE_Y, { 0, 0, 0 }, &g_dbgParticleResScale },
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
int g_dbgNextPaletteColor;
int g_dbgSprMng2TestResId;
float g_scrollListY;
signed char g_scrollListInit;
}

extern "C" {
extern void DbgScene_DrawTexturedQuad(PaletteSet *set, ResCtrl *r, int idx);
extern void DbgScene_PreloadResourceTree(ResNode *tree);
/* defined at the end of this file */
extern Particle g_dbgParticles[500];
extern char g_dbgParticleUsed[500];
extern PaletteSet g_dbgAkabeiPalette[4];
extern PaletteSet g_dbgJoutyuuPalette[4];
}

/* The vertex writes below go to the FIFO by hand: GXPosition2f32 and the
 * other GXVert.h inlines in their place change the code (12-27, lane 1). */
#define GXFIFO (*(volatile WGPipe *)0xCC008000)

/* Not from dolphin/gx/GXTexture.h: PaletteSet keeps its texture and TLUT
 * objects as byte arrays (LOAD_PALETTE_SET steps byte offsets), so these take
 * void * and int, not GXTexObj * / GXTlutObj * and the enums. */
extern "C" {
extern void GXLoadTexObj(void *obj, int id);
extern void GXLoadTlut(void *obj, int id);
}

class clHidaka_test02;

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


class clHidaka_test00 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test00();
    clHidaka_test00() {
        g_dbgSprMng2TestResId = RES_TIMEUP_LOGO;
        PreloadResource(RES_TIMEUP_LOGO);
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
    Vec pos;
    Vec target;
    float yaw;
    float pitch;
    float dist;
    enum Mode { MODE_MOVE_ALL, MODE_MOVE_TARGET, MODE_MOVE_START, MODE_MOVE_END, MODE_TEST };
    int mode; /* the viewer mode the overlay names (Draw) */
    int savedMode;
    Vec saved;
    float t;
    Vec a;
    Vec b;
    Vec c;
    CourseEnvironment *env;
    clCamera *scene;
    clNormal3D *obj;
public:
    clHidaka_test02() {
        DrawManager_GetOrCreate();
        SpriteHandle_ResetAll();
        SceneLights_Init();
        ClRomTable_ClearPaths();
        ItemObjectManager_Init();
        VfxSlotMgr_Init();
        state = 0;
        inited = 0;
        sel = 0;
        cup = CUP_MR;
        lr = 0;
        rev = 0;
        variant = 0;
        env = 0;
        scene = 0;
        obj = 0;
    }
    int TurnYawPitch();
    int Zoom(int changed);
};

inline void PaletteSet::NextColor() {
    int i = g_dbgNextPaletteColor;
    color = g_dbgPaletteColors[i];
    g_dbgNextPaletteColor = i + 1;
    if (g_dbgNextPaletteColor >= 16) {
        g_dbgNextPaletteColor = 0;
    }
}

#define LOAD_PALETTE_SET(set, name)                                                                          \
    TEXLoadPalette_Retry(&set.pal, name);                                                                    \
    if (set.pal != 0) {                                                                                      \
        int i, rgbOffset, ciOffset;                                                                          \
        set.count = set.pal->numDescriptors;                                                                 \
        set.rgb = new unsigned char[set.count << 5];                                                         \
        set.ci = new unsigned char[set.count * 0xC];                                                         \
        for (i = 0, ciOffset = 0, rgbOffset = 0; i < set.count; ciOffset += 0xC, rgbOffset += 0x20, i++) {   \
            if (TEXGetPaletteEntry(set.pal, i)->clut != 0) {                                                 \
                set.NextColor();                                                                             \
                TEXBindPaletteEntry_CI(set.pal, (GXTexObj *)(set.rgb + rgbOffset),                           \
                                       (GXTlutObj *)(set.ci + ciOffset), set.color, i);                      \
            } else {                                                                                         \
                TEXBindPaletteEntry_RGB(set.pal, (GXTexObj *)(set.rgb + rgbOffset), i);                      \
            }                                                                                                \
        }                                                                                                    \
    }

class clHidaka_test03 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test03();
public:
    clHidaka_test03() {
        LOAD_PALETTE_SET(g_dbgAkabeiPalette[0], "tpl2_JP_at_sp_c10_akabei_a.tpl")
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
        LOAD_PALETTE_SET(g_dbgJoutyuuPalette[0], "tpl2_sp_joutyuu.tpl")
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
        r.Clear();
        r.resId = RES_SEL_SPARKLE;
        r.Show(320.0f, 240.0f, 1.0f);
        r.CreateHandle(0);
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
        sprite->SetPos(x, y);
    }
public:
    clHidaka_test09() {
        for (int k = 0; k < 4; k++) s[k] = 0;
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

static inline void SetupRaceDefaults() {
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
            stCSItemData *v;
            PreviewModel_InitLists();
            v = Item_GetDisplayXform(item);
            model = new clCSModel(ItemRes_LookupByKey_Thunk(item), 1);
            model->SetScreenScale(0.0f, 1.0f);
            model->SetScreenPos(114.0f, 358.0f);
            model->SetPos(0.02f * v->pos.x, 0.02f * v->pos.y, 0.02f * v->pos.z);
            model->SetRotation(0.017453292f * v->rot.x, 0.017453292f * v->rot.y, 0.017453292f * v->rot.z);
            {
                float s = 0.02f * v->scale;
                model->SetScale(s, s, s);
            }
            PreloadResource(RES_AWARD_PRIZE_WREATH);
        }
        if (flags & 2) {
            PreloadResource(RES_AWARD_PRIZE_WREATH);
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
    clCSSceneAttract *view; /* the attract part chosen: a movie cut, a logo or a demo */
    int sel;
    clHidaka_test08() { view = 0; sel = 0x1C; }
};

class clHidaka_test13 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test13();
    ItemShowcase *obj;
    clHidaka_test13() {
        SetupRaceDefaults();
        obj = new ItemShowcase(0x12C);
    }
};

/* ASSUMED: a scene the linker dropped whole. Its name is all that is left, in
 * .rodata between clHidaka_base's and clHidaka_test13's, which is where a class
 * defined behind clHidaka_test13 writes it (docs/matching_rules.md, 2026-12-27
 * 20:10Z: class names with no class in the binary). It has the virtuals every
 * scene has; their bodies are not known and left empty. */
class clHidaka_test99 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test99();
};

/* The 2D state of SpriteHandle_Begin2D (640x480 orthographic, no depth
 * test) for the scenes that draw quads by hand. */
static inline void DbgScene_Setup2D() {
    float proj[4][4];
    float view[3][4];
    Vec eye;
    Vec up;
    Vec at;
    float d;

    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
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
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

inline void Particle::ResetParticle(AnimEntry *anim) {
    x = 0.0f;
    y = 0.0f;
    id = -1;
    type = 0;
    done = 0;
    this->anim.Reset(anim);
}

/* Takes a free g_dbgParticles entry playing anim; returns its handle
 * (index + 1) or 0. */
static inline int Particle_Spawn(AnimEntry *anim) {
    Particle *e;
    int i;

    if (anim == 0) {
        return 0;
    }
    for (i = 0; i < 500; i++) {
        if (!g_dbgParticleUsed[i]) {
            e = &g_dbgParticles[i];
            e->ResetParticle(anim);
            e->handle = 0;
            g_dbgParticleUsed[i] = 1;
            return i + 1;
        }
    }
    return 0;
}

static inline void Particle_SetPos(int h, float x, float y) {
    if (h != 0) {
        g_dbgParticles[h - 1].x = x;
        g_dbgParticles[h - 1].y = y;
    }
}

static inline void Particle_SetState(int h, char state) {
    if (h != 0) {
        g_dbgParticleUsed[h - 1] = state;
    }
}

/* Steps every particle's animation, makes its sprite handle once it has a
 * resource id and frees the ones in state 2 whose animation ended. */
static inline void Particle_UpdatePool() {
    int i;
    for (i = 0; i < 500; i++) {
        char *state = &g_dbgParticleUsed[i];
        Particle *e = &g_dbgParticles[i];
        if (*state) {
            e->done = e->anim.Step();
            if (e->handle == 0 && e->id != -1) {
                ResCtrl r;
                r.Clear();
                r.resId = e->id;
                e->handle = (int)r.CreateHandle(e->type);
            }
            if (*state == 2 && e->done) {
                SpriteHandle_Destroy(e->handle);
                e->ResetParticle(0);
                e->handle = 0;
                *state = 0;
            }
        }
    }
}

static inline void ResetParticlePool() {
    int i;
    for (i = 0; i < 500; i++) {
        g_dbgParticles[i].ResetParticle(0);
        g_dbgParticles[i].handle = 0;
        g_dbgParticleUsed[i] = 0;
    }
}

static inline void Vtx(float *p, float *t) {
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

static inline void OrbitOffset(Vec *v, clHidaka_test02 *self, float d) {
    Vec3_Set(v, 0.0f, 0.0f, d);
    Vec2_RotateX(v, v, self->pitch);
    Vec2_RotateY(v, v, self->yaw);
}

/* Turns the Map Viewer camera by the held yaw and pitch amounts (degrees
 * per frame); returns whether it moved. */
inline int clHidaka_test02::TurnYawPitch() {
    int changed = 0;

    if (0.1f < yawP || 0.1f < yawN) {
        yaw = Angle_Wrap(0.017453289f * yawP + yaw);
        yaw = Angle_Wrap(yaw - 0.017453289f * yawN);
        changed = 1;
    }
    if (0.1f < pitchP || 0.1f < pitchN) {
        pitch = Angle_Wrap(0.017453289f * pitchP + pitch);
        pitch = Angle_Wrap(pitch - 0.017453289f * pitchN);
        changed = 1;
    }
    return changed;
}

inline int clHidaka_test02::Zoom(int changed) {
    if (0.1f < zoomP || 0.1f < zoomN) {
        dist = 3.0f * zoomP + dist;
        dist = dist - 3.0f * zoomN;
        changed = 1;
    }
    return changed;
}

static inline void QuadVtx(float x, float y, float u, float v) {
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

Particle::Particle() : anim(0) {
    ResetParticle(0);
    handle = 0;
}

/* Preload what a resource script names. A script is an array of tagged
 * records ending with type 0xD: type 0 counts the ids of a list ending with
 * -1 or -2, type 1 preloads that many ids, type 0xC runs a nested script. */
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
            while (((int *)node->data)[count] != -1 && ((int *)node->data)[count] != -2) {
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

/* "00:Spr Viewer": steps through the sprite resource ids (with button 4 / 2,
 * to the next or previous g_sprMng2TestResStops entry) and shows the
 * current one in the middle of the screen. */
unsigned char clHidaka_test00::Update() {
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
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
            } else if (g_sprMng2TestResStops[i] <= g_dbgSprMng2TestResId &&
                       g_dbgSprMng2TestResId < g_sprMng2TestResStops[i + 1]) {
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
    r.Clear();
    r.resId = g_dbgSprMng2TestResId;
    r.Show(320.0f, 240.0f, 1.0f);
    r.DrawOnce(1);
    return 0;
}

void clHidaka_test00::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test00::~clHidaka_test00() {
    SpriteHandle_ResetAll();
}

/* "01:SprMng2 Test": shows the prize and laurel sprites side by side. */
unsigned char clHidaka_test01::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1) {
        return 1;
    }
    ResCtrl r;
    r.Clear();
    r.resId = RES_CP_DEMO_PRIZE;
    r.Show(150.0f, 240.0f, 1.0f);
    r.DrawOnce(0);
    r.Clear();
    r.resId = RES_RESULT_LAUREL;
    r.Show(300.0f, 240.0f, 1.0f);
    r.DrawOnce(0);
    return 0;
}

void clHidaka_test01::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test01::~clHidaka_test01() {
    SpriteHandle_ResetAll();
}

/* 02:Map Viewer: state 0 picks a stage, state 1 shows it with a free camera. */
unsigned char clHidaka_test02::Update() {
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

/* Read pad 0 into this frame's button flags (quit, next, save, inc/dec,
 * pitch, zoom) and stick values. */
void clHidaka_test02::PollInput() {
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
    pad = GetInputManager()->GetPlayer(0);
    x = pad->GetSteering();
    y = pad->GetBrake();
    z = pad->GetAccelerator();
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

/* The [select] page: `next` steps through the stage, type (short/long),
 * direction and time-of-day rows, inc/dec change the row; `quit` goes on to
 * the viewer. */
void clHidaka_test02::SelectStage() {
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
    case CUP_TEST:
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

/* The viewer. The first call loads the chosen course (environment, camera at
 * the start position, a test model, the item boxes). `next` cycles the modes:
 * move all, move the target, move the start (a) or end (b) of a camera path;
 * `save` flies the camera between a and b in 120 frames and comes back. `quit`
 * frees it all and returns to the [select] page. */
void clHidaka_test02::UpdateCamera() {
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
        this->obj = new clNormal3D(g_itemDescriptorTable[ITEMMODEL_IT_S_00_POWER_ESA].model, 1);
        this->mode = MODE_MOVE_ALL;
        Vec3_Copy(&this->c, &this->target);
        Vec3_Copy(&this->a, &this->pos);
        Vec3_Copy(&this->b, &this->pos);
        clItemBoxManager_GetOrCreate(GetCourseItemBoxes());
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
        int changed = TurnYawPitch();
        if (0.1f < this->zoomP || 0.1f < this->zoomN) {
            Vec v;
            OrbitOffset(&v, this, 3.0f * this->zoomP);
            Vec3_Add_DestFirst(&this->pos, &this->pos, &v);
            OrbitOffset(&v, this, -3.0f * this->zoomN);
            Vec3_Add_DestFirst(&this->pos, &this->pos, &v);
            changed = 1;
        }
        if (changed) {
            Vec v;
            OrbitOffset(&v, this, this->dist);
            Vec3_Add_DestFirst(&this->target, &this->pos, &v);
            Vec3_Copy(&this->c, &this->target);
            Vec3_Copy(&this->a, &this->pos);
            Vec3_Copy(&this->b, &this->pos);
        }
        break;
    }
    case MODE_MOVE_TARGET: {
        int changed = Zoom(TurnYawPitch());
        if (changed) {
            Vec v;
            OrbitOffset(&v, this, this->dist);
            Vec3_Add_DestFirst(&this->target, &this->pos, &v);
            Vec3_Copy(&this->c, &this->target);
        }
        break;
    }
    case MODE_MOVE_START:
    case MODE_MOVE_END: {
        int changed = Zoom(TurnYawPitch());
        if (changed) {
            Vec v;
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
        Vec3_Lerp(&this->pos, this->b, this->a, this->t);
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
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_SERVICE)) {
        DebugPrintf("\t%f, %f, %f, %f\n\n", this->c.x, this->c.z, this->a.x, this->a.z);
    }
    this->scene->SetEyePosition(&this->pos);
    this->scene->SetInterest(&this->target);
    SetCourseScene3D(this->scene);
    teSingleton<clItemBoxManager>::GetInstance()->Update();
    this->env->UpdateAndCullZones_Timed();
    if (this->quit) {
        teSingleton<clItemBoxManager>::DeleteInstance();
        delete this->env;
        this->env = 0;
        delete this->scene;
        this->scene = 0;
        delete this->obj;
        this->obj = 0;
        this->state = 0;
        this->inited = 0;
    }
}

/* Draws the Map Viewer's course with the item boxes and the target marker. */
void clHidaka_test02::Draw() {
    if (scene != 0 && env != 0 && scene->Ready()) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        scene->DebugFlush();
        env->RenderObjects_Timed();
        env->RenderSubsystemPass2_Timed();
        teSingleton<clItemBoxManager>::GetInstance()->Draw();
        obj->SetJObjFlagsAll(JOBJ_RBILLBOARD);
        obj->SetJObjPositionVec(&target);
        obj->SetJObjScaleXYZ(1.0f, 1.0f, 1.0f);
        obj->DriveAnimMatrix();
        obj->Exec();
        obj->SetColorRGBA(0, 1.0f, 1.0f, 1.0f, 1.0f);
        obj->RenderJObjTree(7);
        clDrawMan_EndFrame_NoOp(teSingleton<clDrawManager>::GetInstance());
        teSingleton<clDrawManager>::GetInstance()->Dispatch();
        scene->Render();
    }
}

/* Frees the course and every manager the Map Viewer started. */
clHidaka_test02::~clHidaka_test02() {
    if (env != 0) {
        delete env;
    }
    if (scene != 0) {
        delete scene;
    }
    if (obj != 0) {
        delete obj;
    }
    teSingleton<clItemBoxManager>::DeleteInstance();
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneLights_Reset();
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test03::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1;
}

/* "03:TPL Test": a white screen and textured quads drawn straight
 * from palettes. */
void clHidaka_test03::Draw() {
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
        r.Clear();
        r.mode = RESCTRL_TEV_COLOR;
        r.flag = 0;
        r.x = 0.0f;
        r.y = 0.0f;
        r.z = 1.0f;
        r.SetSize(640.0f, 480.0f);
        for (int k = 0; k < 4; k++) {
            r.colors[k] = -1;
        }
        r.DrawOnce(0);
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
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_APREV, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    set = &g_dbgAkabeiPalette[0];
    e0 = TEXGetPaletteEntry(set->pal, 0);
    e1 = TEXGetPaletteEntry(g_dbgAkabeiPalette[0].pal, 1);
    GXLoadTexObj(g_dbgAkabeiPalette[0].rgb, GX_TEXMAP0);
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

clHidaka_test03::~clHidaka_test03() {}

clHidaka_test04::clHidaka_test04() {
    ResetParticlePool();
    DbgScene_PreloadResourceTree((ResNode *)g_dbgParticleResTree);
}

unsigned char clHidaka_test04::Update() {
    int h;

    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1) {
        return 1;
    }
    h = Particle_Spawn(g_dbgParticleResTree);
    Particle_SetPos(h, Rand_RangeFloat(0.0f, 640.0f), Rand_RangeFloat(0.0f, 480.0f));
    Particle_SetState(h, 2);
    Particle_UpdatePool();
    return 0;
}

void clHidaka_test04::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test04::~clHidaka_test04() {
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test05::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1;
}

void clHidaka_test05::Draw() {
    DbgScene_Setup2D();
    ResCtrl r;
    r.Clear();
    r.Show(0.0f, 0.0f, 1.0f);
    DbgScene_DrawTexturedQuad(&g_dbgJoutyuuPalette[0], &r, 0);
}

clHidaka_test05::~clHidaka_test05() {}

unsigned char clHidaka_test06::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1) {
        return 1;
    }
    OverlayText(1, 0, 1, "fwp:%d", 0xF8);
    return 0;
}

void clHidaka_test06::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test06::~clHidaka_test06() {}

unsigned char clHidaka_test07::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1;
}

void clHidaka_test07::Draw() {
    DbgScene_Setup2D();
    obj->SetColorRGBA(0, 1.0f, 1.0f, 1.0f, 1.0f);
    obj->SetJObjPositionXYZ(100.0f, 100.0f, 0.0f);
    obj->SetJObjScaleXYZ(1.0f, 1.0f, 1.0f);
    obj->Exec();
    obj->DriveAnimMatrix();
    obj->RenderJObjTree(7);
}

clHidaka_test07::~clHidaka_test07() {}

/* "08:Atr Test": picks one of the attract pages (the movie cuts, the logos,
 * the NAM-CAM pages, the play demos, how to play) and plays it with
 * clCSSceneAttract. */
unsigned char clHidaka_test08::Update() {
    InputPlayer *pad = GetInputManager()->GetPlayer(0);

    if (pad->IsPressed(0x400) == 1) {
        return 1;
    }
    if (!view) {
        JointTable t = { { { "movie old", 0, 0 },     { "movie all", 1, -1 },   { "movie cut0", 1, 0 },
                           { "movie cut1", 1, 1 },    { "movie cut2", 1, 2 },   { "movie cut3", 1, 3 },
                           { "movie cut4", 1, 4 },    { "movie cut5", 1, 5 },   { "movie cut6", 1, 6 },
                           { "movie cut7", 1, 7 },    { "movie cut8", 1, 8 },   { "movie cut9", 1, 9 },
                           { "movie cut10", 1, 10 },  { "movie cut11", 1, 11 }, { "movie cut12", 1, 12 },
                           { "movie cut13", 1, 13 },  { "movie cut14", 1, 14 }, { "movie cut15", 1, 15 },
                           { "movie cut16", 1, 16 },  { "movie cut17", 1, 17 }, { "movie cut18", 1, 18 },
                           { "movie cut19", 1, 19 },  { "movie cut20", 1, 20 }, { "logo nintendo", 2, 0 },
                           { "logo bng1", 2, 1 },     { "logo namco", 2, 2 },   { "logo bng2", 2, 3 },
                           { "namcam old", 3, 0 },    { "namcam new", 4, 0 },   { "play 07 short", 5, 0 },
                           { "play 08 short", 5, 1 }, { "play 07 long", 5, 2 }, { "play 08 long", 5, 3 },
                           { "how to play", 6, 0 } } };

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
            view = new clCSSceneAttract(t.e[sel].a, (void *)t.e[sel].b);
        }
    } else if (view->UpdatePage()) {
        delete view;
        view = 0;
    }
    return 0;
}

void clHidaka_test08::Draw() {
    if (view != 0) {
        view->DrawPage();
    }
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test08::~clHidaka_test08() {
    if (view != 0) {
        delete view;
    }
}

/* "09:Flash": plays the four sprite animations. */
unsigned char clHidaka_test09::Update() {
    int i;

    if (GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1) {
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

void clHidaka_test09::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test09::~clHidaka_test09() {
    int i;
    for (i = 0; i < 4; i++) {
        if (s[i] != 0) {
            delete s[i];
        }
    }
}

unsigned char clHidaka_test10::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(0x400) == 1;
}

void clHidaka_test10::Draw() {}

clHidaka_test10::~clHidaka_test10() {}

/* "11:Ttl Test": the title animation, with the g_scrollListEntries sprites
 * while button 1 is held. */
unsigned char clHidaka_test11::Update() {
    InputPlayer *pad;
    int i;

    if (!g_scrollListInit) {
        g_scrollListInit = 1;
        g_scrollListY = -0.2f;
    }
    pad = GetInputManager()->GetPlayer(0);
    if (pad->IsPressed(0x400) == 1) {
        return 1;
    }
    if (pad->IsHeld(1) == 1) {
        for (i = 0; i < g_scrollListCount; i++) {
            ResCtrl r;
            r.Clear();
            r.resId = g_scrollListEntries[i].id;
            r.Show(g_scrollListEntries[i].x, g_scrollListY + g_scrollListEntries[i].y, 1.0f);
            r.rotation = g_scrollListEntries[i].w;
            r.DrawOnce(7);
        }
    }
    SprSlot_ClearAll();
    s[0]->AdvanceAnim(0.0165f);
    s[0]->Draw();
    return 0;
}

void clHidaka_test11::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test11::~clHidaka_test11() {}

/* "12:Prz Test": the prize wreath with the prize model (flags bit 0) or an
 * item icon (bit 1). */
unsigned char clHidaka_test12::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(1) == 1) {
        return 1;
    }
    if (flags & 1) {
        Draw2D_SpriteAlpha(0, 113.0f, 374.0f, 1.0f, RES_AWARD_PRIZE_WREATH, 0);
        model->SetAlpha(1.0f);
        PreviewModel_Queue(model, 7);
    }
    if (flags & 2) {
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, RES_AWARD_PRIZE_WREATH, 0);
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, Item_GetIconSprite(item, 0), 0);
    }
    return 0;
}

void clHidaka_test12::Draw() {
    if (flags & 1) {
        SpriteHandle_DrawAllLayersThunk2();
        PreviewModel_RenderLayer(7);
    }
    if (flags & 2) {
        SpriteHandle_DrawAllLayersThunk2();
    }
}

clHidaka_test12::~clHidaka_test12() {
    if (flags & 1) {
        delete model;
        PreviewModel_FreeLists();
        ReleaseResource(RES_AWARD_PRIZE_WREATH);
    }
    if (flags & 2) {
        ReleaseResource(RES_AWARD_PRIZE_WREATH);
        ReleaseResource(Item_GetIconSprite(item, 0));
    }
}

unsigned char clHidaka_test13::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(1) == 1) {
        return 1;
    }
    /* tested as the int Update returns */
    if (obj != 0 && obj->Update()) {
        delete obj;
        obj = 0;
    }
    return 0;
}

void clHidaka_test13::Draw() {
    if (obj != 0) {
        obj->Draw();
    }
}

clHidaka_test13::~clHidaka_test13() {
    if (obj != 0) {
        delete obj;
        obj = 0;
    }
}

unsigned char clHidaka_test99::Update() {
    return 0;
}

void clHidaka_test99::Draw() {}

clHidaka_test99::~clHidaka_test99() {}

extern "C" clHidaka_base *clHidaka_test13_Create()
{
    return new clHidaka_test13;
}

extern "C" clHidaka_base *clHidaka_test12_Create()
{
    return new clHidaka_test12;
}

extern "C" clHidaka_base *clHidaka_test11_Create()
{
    return new clHidaka_test11;
}

extern "C" clHidaka_base *clHidaka_test10_Create()
{
    return new clHidaka_test10;
}

extern "C" clHidaka_base *clHidaka_test09_Create()
{
    return new clHidaka_test09;
}

extern "C" clHidaka_base *clHidaka_test08_Create()
{
    return new clHidaka_test08;
}

extern "C" clHidaka_base *clHidaka_test07_Create()
{
    return new clHidaka_test07;
}

extern "C" clHidaka_base *clHidaka_test06_Create()
{
    return new clHidaka_test06;
}

extern "C" clHidaka_base *clHidaka_test05_Create()
{
    return new clHidaka_test05;
}

extern "C" clHidaka_base *clHidaka_test04_Create()
{
    return new clHidaka_test04;
}

extern "C" clHidaka_base *clHidaka_test03_Create()
{
    return new clHidaka_test03;
}

extern "C" clHidaka_base *clHidaka_test02_Create()
{
    return new clHidaka_test02;
}

extern "C" clHidaka_base *clHidaka_test01_Create()
{
    return new clHidaka_test01;
}

extern "C" clHidaka_base *clHidaka_test00_Create()
{
    return new clHidaka_test00;
}

extern "C" clJobRunner *clHidaka_Create()
{
    return new clHidaka;
}

/* The debug menu: buttons 0x40 / 0x80 move the cursor back / forward over
 * g_dbgSceneEntries, button 1 starts that scene, 0x400 leaves; while a scene
 * runs it is updated until it returns 1. */
int clHidaka::Update() {
    if (scene == 0) {
        InputPlayer *pad = GetInputManager()->GetPlayer(0);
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

void clHidaka::Draw() {
    if (scene != 0) {
        scene->Draw();
    }
}

clHidaka::~clHidaka() {
    if (scene != 0) {
        delete scene;
    }
}

/* The debug menu's scene list: constructor and label of each row (row NN
 * creates clHidaka_testNN). */
DbgMenuEntry g_dbgSceneEntries[14] = {
    { clHidaka_test00_Create, "00:Spr Viewer" },
    { clHidaka_test01_Create, "01:SprMng2 Test" },
    { clHidaka_test02_Create, "02:Map Viewer" },
    { clHidaka_test03_Create, "03:TPL Test" },
    { clHidaka_test04_Create, "04:Anm Test" },
    { clHidaka_test05_Create, "05:TPL Test2" },
    { clHidaka_test06_Create, "06:SprMng2 Test" },
    { clHidaka_test07_Create, "07:ScrEff Test" },
    { clHidaka_test08_Create, "08:Atr Test" },
    { clHidaka_test09_Create, "09:Flash" },
    { clHidaka_test10_Create, "10:---" },
    { clHidaka_test11_Create, "11:Ttl Test" },
    { clHidaka_test12_Create, "12:Prz Test" },
    { clHidaka_test13_Create, "13:Prx Test2" }
};

extern "C" {
/* Built by this file's static initializer (Particle has a constructor and no
 * destructor). */
Particle g_dbgParticles[500];
char g_dbgParticleUsed[500];
/* 0x50 bytes each, of which the code uses the first element (0x14 bytes);
 * the count of four is ASSUMED from the size */
PaletteSet g_dbgAkabeiPalette[4];
PaletteSet g_dbgJoutyuuPalette[4];
}
