/* Debug menu and test scenes (0x800CE4C4..0x800D2BEC): clHidaka, the menu
 * that lists g_dbgSceneEntries, and the test scenes clHidaka_test00..13 it
 * starts. The compiler emits every class's vtable and RTTI. */

#include "game/SpriteAnimIds.h"
#include "game/clItemBoxManager.h"
#include "game/DegToRad.h"
#include "game/PreviewModel.h"
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/InputButtons.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/Debug.h"
#include "game/types/operator_new.h"
#include "game/SpriteHandle.h"
#include "game/ItemObjectManager.h"
#include "game/clNormal3D.h"
#include "game/MathLib.h"
#include "game/misc3d/Draw2D.h"
#include "game/ItemModelTables.h"
#include "game/types/clCSModel.h"
#include "game/types/clInputInterface.h"
#include "game/types/clHidaka_base.h"
#include "game/types/clCSSceneAttract.h"
#include "game/types/DbgMenuEntry.h"
#include "game/clJobRunner.h"
#include "game/types/DbgPaletteSet.h"
#include "game/types/ResCtrl.h"
#include "game/types/Vec.h"
#include "game/types/DbgParticle.h"
#include "game/types/ItemShowcase.h"
#include "game/texPalette.h"
#include "game/types/clCamera.h"
#include "game/types/KartModelFiles.h"
#include "game/CourseEnvironment.h"
#include "game/InputMgr.h"
#include "game/Profiler.h"
#include "game/BootDispatcher.h"
#include "game/clDrawManager.h"
#include "game/SceneDrawList.h"
#include "sound/SoundChannels.h"
#include "game/DrawEffectPoolFns.h"
#include "game/CardReward.h"
#include "game/types/stCSItemData.h"
#include "game/CourseTables.h"
#include "game/types/AnimEntry.h"
#include "dolphin/gx/GXPixel.h"
#include "dolphin/gx/GXCull.h"
#include "dolphin/gx/GXTransform.h"
#include <dolphin/mtx.h>
#include "dolphin/gx/GXTev.h"
#include "dolphin/gx/GXLighting.h"
#include "dolphin/gx/GXGeometry.h"
#include "dolphin/gx/GXVert.h"
#include "game/types/teSingleton.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/types/HSD_JObj.h"
#include "game/DrawManagerFrame.h"
#include "game/ItemPoseInline.h"
#include "game/AngleTurnInline.h"
#include "game/SafeDelete.h"
#include <dolphin/gx/GXEnum.h>
#include "game/TlutNames.h"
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

/* A page of the attract test (clHidaka_test08): its name in the list, the
 * AttractPage and which cut, logo or demo of it. */
struct AttractTestPage {
    char name[0x10];
    int page;
    int part;
};

/* A sprite of the title test (clHidaka_test11). */
struct TitleTestSprite {
    int id;
    float x;
    float y;
    float rotation;
};

extern "C" {

/* The test scenes' tables, in the order they are laid out. */
/* The head of the unit's .sdata (0x806CF320..0x806CF330). */
extern "C" {
int g_sprViewerStopCount = 13;
float g_dbgParticleResScale[2] = { 0.0f, 1.0f };
int g_titleTestSpriteCount = 6;
}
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
int g_sprViewerStops[13] = {
    5305, 144, 239, 333, 423, 7885, 9189, 1014,
    5047, 5049, 1267, 7052, 5041
};

/* key frames 0 and 29, then loop (-2) */
int g_dbgParticleResKeys[3] = {
    0, 29, -2
};
AnimEntry g_dbgParticleResTree[4] = {
    { ANIMTRACK_KEYS, &g_dbgParticleResKeys },
    { ANIMTRACK_SCALE_X, &g_dbgParticleResScale },
    { ANIMTRACK_SCALE_Y, &g_dbgParticleResScale },
    { ANIMTRACK_END, 0 }
};
TitleTestSprite g_titleTestSprites[6] = {
    { 2621, 63.899994f, 239.5f, 0.0f },
    { 2622, 383.9f, 239.5f, 0.0f },
    { 2623, 147.9f, 239.5f, 0.0f },
    { 2649, 304.25f, 236.85f, 0.0f },
    { 2650, 582.4f, 236.85f, 0.0f },
    { 2650, 419.9f, 421.5f, DEG_TO_RAD(-90.0f) }
};
extern DbgMenuEntry g_dbgSceneEntries[];
extern int g_dbgSceneCount;
int g_dbgNextTlut;
int g_sprViewerResId;
float g_titleTestOffsetY;
signed char g_titleTestOffsetInit;

/* Defined below. */
extern void DbgScene_PreloadResourceTree(AnimEntry *tree);
/* defined at the end of this file */
extern Particle g_dbgParticles[500];
extern char g_dbgParticleUsed[500];
extern PaletteSet g_dbgAkabeiPalette[4];
extern PaletteSet g_dbgJoutyuuPalette[4];
}

/* Not from dolphin/gx/GXTexture.h: PaletteSet keeps its texture and TLUT
 * objects as byte arrays (LoadPaletteSet steps byte offsets), so these take
 * void * and int, not GXTexObj * / GXTlutObj * and the enums. */
extern "C" {
extern void GXLoadTexObj(void *obj, int id);
extern void GXLoadTlut(void *obj, int id);
}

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
        g_sprViewerResId = RES_TIMEUP_LOGO;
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

/* clHidaka_test02::state */
enum MapViewState { MAPVIEW_SELECT, MAPVIEW_SHOW };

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
    unsigned char cancel;
    unsigned char next;       /* the item button */
    unsigned char test;       /* the item button with both pedals down */
    unsigned char left;       /* steered left / right without a pedal; */
    unsigned char right;
    unsigned char pitchLeft;  /* with the brake held; */
    unsigned char pitchRight;
    unsigned char zoomLeft;   /* with the accelerator held */
    unsigned char zoomRight;
    unsigned char pad15[3];
    float yawP;     /* how far (0 to 1) the wheel is turned to the left / right, */
    float yawN;     /* for the same three cases */
    float pitchP;
    float pitchN;
    float zoomP;
    float zoomN;
    int sel;
    int cup;
    int longRound;
    int reverse;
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
    float flight;
    Vec startPos;
    Vec endPos;
    Vec targetPos;
    clMap *map;
    clCamera *camera;
    clNormal3D *marker;
public:
    clHidaka_test02() {
        DrawManager_GetOrCreate();
        SpriteHandle_ResetAll();
        SceneLights_Init();
        ClRomTable_ClearPaths();
        ItemObjectManager_Init();
        DrawEffectPool_Init();
        state = 0;
        inited = 0;
        sel = 0;
        cup = CUP_MR;
        longRound = 0;
        reverse = 0;
        variant = 0;
        map = 0;
        camera = 0;
        marker = 0;
    }
    int TurnYawPitch();
    int Zoom(int changed);
};

inline void PaletteSet::NextTlut() {
    int i = g_dbgNextTlut;
    tlut = kTlutNames[i];
    g_dbgNextTlut = i + 1;
    if (g_dbgNextTlut >= 16) {
        g_dbgNextTlut = 0;
    }
}

/* Loads a palette file and makes a texture object for each entry: CI
 * entries take the next of the 16 TLUT names in kTlutNames, the
 * rest are RGB. */
static void LoadPaletteSet(PaletteSet &set, const char *name) {
    TEXLoadPalette_Retry(&set.pal, name);
    if (set.pal != 0) {
        int i, rgbOffset, ciOffset;
        set.count = set.pal->numDescriptors;
        set.texObjs = new unsigned char[set.count << 5];
        set.tlutObjs = new unsigned char[set.count * 0xC];
        for (i = 0, ciOffset = 0, rgbOffset = 0; i < set.count; ciOffset += 0xC, rgbOffset += 0x20, i++) {
            if (TEXGetPaletteEntry(set.pal, i)->clut != 0) {
                set.NextTlut();
                TEXBindPaletteEntry_CI(set.pal, (GXTexObj *)(set.texObjs + rgbOffset),
                                       (GXTlutObj *)(set.tlutObjs + ciOffset), set.tlut, i);
            } else {
                TEXBindPaletteEntry_RGB(set.pal, (GXTexObj *)(set.texObjs + rgbOffset), i);
            }
        }
    }
}

class clHidaka_test03 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test03();
public:
    clHidaka_test03() {
        LoadPaletteSet(g_dbgAkabeiPalette[0], "tpl2_JP_at_sp_c10_akabei_a.tpl");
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
        LoadPaletteSet(g_dbgJoutyuuPalette[0], "tpl2_sp_joutyuu.tpl");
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
        r.Show(320.0f, 240.0f);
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
        s[i]->SetPos(x, y);
    }
public:
    clHidaka_test09() {
        for (int k = 0; k < 4; k++) s[k] = 0;
        s[0] = new Sprite(SPR_JP_AT_NAMCAM_MSG);
        SetSpritePosition(0, 320.0f, 240.0f);
        s[1] = new Sprite(SPR_E_AT_NAMCAM_MSG);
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
        s[0] = new Sprite(SPR_JP_AT_ANIM_C27_TITLE);
        s[0]->layer = 0;
        s[0]->SeekEnd();
    }
};

static void SetupRaceDefaults() {
    SetTimerModeEnabled(1);
    g_gameMode = GAMEMODE_GP;
    g_ccClass = CCCLASS_50;
    g_cupId = CUP_MR;
    g_longRoundFlag = 0;
    SetReverseRoundFlag(0);
    g_courseVariantIdx = 0;
    g_roundIndex = ROUND_INDEX_FIRST;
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
            PreviewModel_InitLists();
            stCSItemData *v = Item_GetDisplayXform(item);
            Item_ShowModel(model, item, v, 114.0f, 358.0f, 0.02f);
            PreloadResource(RES_AWARD_PRIZE_WREATH);
        }
        if (flags & 2) {
            PreloadResource(RES_AWARD_PRIZE_WREATH);
            PreloadResource(Item_GetIconSprite(item));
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
 * .rodata between clHidaka_base's and clHidaka_test13's, which is where a
 * class defined behind clHidaka_test13 writes it (docs/matching_rules.md:
 * class names with no class in the binary). It has the virtuals every scene
 * has; their bodies are not known and left empty. */
class clHidaka_test99 : public clHidaka_base {
public:
    virtual unsigned char Update();
    virtual void Draw();
    virtual ~clHidaka_test99();
};

/* The 2D state of SpriteHandle_Begin2D (640x480 orthographic, no depth
 * test) for the scenes that draw quads by hand. */
static void DbgScene_Setup2D() {
    float proj[4][4];
    float view[3][4];
    Vec eye;
    Vec up;
    Vec at;

    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    C_MTXOrtho(proj, 240.0f, -240.0f, -320.0f, 320.0f, 100.0f, 1000.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    GXSetScissor(0, 0, 640, 480);
    up.x = 0.0f;
    up.y = -1.0f;
    up.z = 0.0f;
    float d = up.y * up.x;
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
    layer = 0;
    done = 0;
    this->anim.Reset(anim);
}

/* Takes a free g_dbgParticles entry playing anim; returns its handle
 * (index + 1) or 0. */
static int Particle_Spawn(AnimEntry *anim) {
    Particle *e;

    if (anim == 0) {
        return 0;
    }
    for (int i = 0; i < 500; i++) {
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

static void Particle_SetPos(int handle, float x, float y) {
    if (handle != 0) {
        g_dbgParticles[handle - 1].x = x;
        g_dbgParticles[handle - 1].y = y;
    }
}

static void Particle_SetState(int handle, char state) {
    if (handle != 0) {
        g_dbgParticleUsed[handle - 1] = state;
    }
}

/* Steps every particle's animation, makes its sprite handle once it has a
 * resource id and frees the ones in state 2 whose animation ended. */
static void Particle_UpdatePool() {
    for (int i = 0; i < 500; i++) {
        char *state = &g_dbgParticleUsed[i];
        Particle *e = &g_dbgParticles[i];
        if (*state) {
            e->done = e->anim.Step();
            if (e->handle == 0 && e->id != -1) {
                ResCtrl r;
                r.Clear();
                r.resId = e->id;
                e->handle = (int)r.CreateHandle(e->layer);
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

static void ResetParticlePool() {
    for (int i = 0; i < 500; i++) {
        g_dbgParticles[i].ResetParticle(0);
        g_dbgParticles[i].handle = 0;
        g_dbgParticleUsed[i] = 0;
    }
}

static void Vtx(float *pos, float *uv) {
    GXParam1f32(pos[0]);
    GXParam1f32(pos[1]);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord1f32(uv[0]);
    GXTexCoord1f32(uv[1]);
    GXTexCoord1f32(uv[0]);
    GXTexCoord1f32(uv[1]);
}

static void OrbitOffset(Vec *v, clHidaka_test02 *self, float distance) {
    Vec3_Set(v, 0.0f, 0.0f, distance);
    Vec2_RotateX(v, v, self->pitch);
    Vec2_RotateY(v, v, self->yaw);
}

/* Turns the Map Viewer camera by the held yaw and pitch amounts; returns
 * whether it moved. */
inline int clHidaka_test02::TurnYawPitch() {
    int changed = 0;

    if (0.1f < yawP || 0.1f < yawN) {
        Angle_TurnBy(yaw, yawP);
        Angle_TurnBackBy(yaw, yawN);
        changed = 1;
    }
    if (0.1f < pitchP || 0.1f < pitchN) {
        Angle_TurnBy(pitch, pitchP);
        Angle_TurnBackBy(pitch, pitchN);
        changed = 1;
    }
    return changed;
}

inline int clHidaka_test02::Zoom(int changed) {
    if (0.1f < zoomP || 0.1f < zoomN) {
        dist += 3.0f * zoomP;
        dist -= 3.0f * zoomN;
        changed = 1;
    }
    return changed;
}

static void QuadVtx(float x, float y, float u, float v) {
    GXPosition2f32(x, y);
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF);
    GXTexCoord2f32(u, v);
}

extern "C" {
int g_dbgSceneCount = 14;

}

// Deferred ordinary definitions, in reverse target order.
void PaletteSet::DrawTexturedQuad(ResCtrl *r, int idx) {
    float x;
    float y;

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
    TEXDescriptor *e = TEXGetPaletteEntry(pal, idx);
    if (e->clut != 0) {
        int k;
        for (k = 0; k < 16; k++) {
            if (tlut == kTlutNames[k]) {
                break;
            }
        }
        if (g_dbgLoadedTlut[k] != tlutObjs) {
            GXLoadTlut(tlutObjs + idx * 0xC, tlut);
            g_dbgLoadedTlut[k] = tlutObjs;
        }
        GXLoadTexObj(texObjs + idx * 0x20, GX_TEXMAP0);
    } else {
        GXLoadTexObj(texObjs + idx * 0x20, GX_TEXMAP0);
    }
    float w = e->tex->width;
    float h = e->tex->height;
    x = r->x;
    y = r->y;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    float zero = 0.0f;
    float one = 1.0f;
    QuadVtx(x, y, zero, zero);
    QuadVtx(x + w, y, one, zero);
    QuadVtx(x + w, y + h, one, one);
    QuadVtx(x, y + h, zero, one);
}

Particle::Particle() : anim(0) {
    ResetParticle(0);
    handle = 0;
}

/* Preloads the sprites an AnimState description shows: the CURRENT track's
 * resource ids, one for each key of the KEYS track before it, also in the
 * descriptions its VALUE4 tracks point to. */
void DbgScene_PreloadResourceTree(AnimEntry *tree)
{
    int j;

    unsigned int offset = 0;
    signed char count = 1;
    for (AnimEntry *node = &tree[0]; node->type != ANIMTRACK_END;
         node = &tree[++offset]) {
        switch (node->type) {
        case ANIMTRACK_KEYS: {
            count = 0;
            while (node->ints[count] != -1 && node->ints[count] != -2) {
                count++;
            }
            break;
        }
        case ANIMTRACK_CURRENT: {
            for (j = 0; j < count; j++) {
                PreloadResource(node->ints[j]);
            }
            break;
        }
        case ANIMTRACK_VALUE4:
            DbgScene_PreloadResourceTree((AnimEntry *)node->data);
            break;
        }
    }
}

/* "00:Spr Viewer": steps through the sprite resource ids (with INPUT_BUTTON3
 * or INPUT_BUTTON2, to the next or previous g_sprViewerStops entry) and shows the
 * current one in the middle of the screen. */
unsigned char clHidaka_test00::Update() {
    InputPlayer *pad = GetInputManager()->GetPlayer(0);

    if (pad->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    int prev = g_sprViewerResId;
    if (pad->IsPressed(INPUT_STEER_PLUS) || (pad->IsHeld(INPUT_STEER_PLUS) && pad->IsHeld(INPUT_DECIDE))) {
        if (++g_sprViewerResId >= RES_NAMCAM_PHOTO_0) {
            g_sprViewerResId = 0;
        }
    } else if (pad->IsPressed(INPUT_STEER_MINUS) || (pad->IsHeld(INPUT_STEER_MINUS) && pad->IsHeld(INPUT_DECIDE))) {
        if (--g_sprViewerResId <= -1) {
            g_sprViewerResId = 0x2AFF;
        }
    } else if (pad->IsPressed(INPUT_BUTTON3) || pad->IsPressed(INPUT_BUTTON2)) {
        int i;

        for (i = 0; i < g_sprViewerStopCount; i++) {
            if (i == g_sprViewerStopCount - 1) {
                if (g_sprViewerStops[i] <= g_sprViewerResId) {
                    break;
                }
            } else if (g_sprViewerStops[i] <= g_sprViewerResId &&
                       g_sprViewerResId < g_sprViewerStops[i + 1]) {
                break;
            }
        }
        if (pad->IsPressed(INPUT_BUTTON3)) {
            i++;
        } else {
            i--;
        }
        if (i <= -1) {
            i = g_sprViewerStopCount - 1;
        }
        if (g_sprViewerStopCount <= i) {
            i = 0;
        }
        g_sprViewerResId = g_sprViewerStops[i];
    }
    OverlayText(2, 0, 0, "id:%d", g_sprViewerResId);
    if (prev != g_sprViewerResId) {
        ReleaseResource(prev);
    }
    ResCtrl r;
    r.Clear();
    r.resId = g_sprViewerResId;
    r.Show(320.0f, 240.0f);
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
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    ResCtrl r;
    r.Clear();
    r.resId = RES_CP_DEMO_PRIZE;
    r.Show(150.0f, 240.0f);
    r.DrawOnce(0);
    r.Clear();
    r.resId = RES_RESULT_LAUREL;
    r.Show(300.0f, 240.0f);
    r.DrawOnce(0);
    return 0;
}

void clHidaka_test01::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test01::~clHidaka_test01() {
    SpriteHandle_ResetAll();
}

/* 02:Map Viewer: pick a stage, then see it with a free camera. */
unsigned char clHidaka_test02::Update() {
    PollInput();
    switch (state) {
    case MAPVIEW_SELECT:
        SelectStage();
        break;
    case MAPVIEW_SHOW:
        UpdateCamera();
        break;
    }
    return 0;
}

/* Reads pad 0 into this frame's presses (cancel, next, test, left/right) and
 * how far the wheel is turned. */
void clHidaka_test02::PollInput() {
    cancel = 0;
    next = 0;
    test = 0;
    left = 0;
    right = 0;
    pitchLeft = 0;
    pitchRight = 0;
    zoomLeft = 0;
    zoomRight = 0;
    yawP = 0.0f;
    yawN = 0.0f;
    pitchP = 0.0f;
    pitchN = 0.0f;
    zoomP = 0.0f;
    zoomN = 0.0f;
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    float x = pad->GetSteering();
    float y = pad->GetBrake();
    float z = pad->GetAccelerator();
    float neg = 0.0f;
    if (x < neg) {
        neg = Math_FAbs(x);
    }
    float pos = 0.0f;
    if (0.0f < x) {
        pos = Math_FAbs(x);
    }
    unsigned char hasNeg = 0;
    unsigned char hasPos = 0;
    unsigned char useY = 0;
    unsigned char useZ = 0;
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
    float vn = 0.0f;
    float vp = vn;
    if (hasNeg) {
        vn = 1.25f * (neg - 0.2f);
    }
    if (hasPos) {
        vp = 1.25f * (pos - 0.2f);
    }
    if (useZ) {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            zoomLeft = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            zoomRight = 1;
        }
        zoomP = vn;
        zoomN = vp;
    } else if (useY) {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            pitchLeft = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            pitchRight = 1;
        }
        pitchP = vn;
        pitchN = vp;
    } else {
        if (pad->IsPressed(INPUT_STEER_MINUS) == 1) {
            left = 1;
        }
        if (pad->IsPressed(INPUT_STEER_PLUS) == 1) {
            right = 1;
        }
        yawP = vn;
        yawN = vp;
    }
    if (pad->IsPressed(INPUT_ITEM) == 1) {
        if (pad->IsHeld(INPUT_ACCEL) == 1 && pad->IsHeld(INPUT_BRAKE) == 1) {
            test = 1;
        } else {
            next = 1;
        }
    }
    if (pad->IsPressed(INPUT_CANCEL) == 1) {
        cancel = 1;
    }
}

/* The [select] page: next steps through the stage, type (short/long),
 * direction and time-of-day rows, left/right change the row; cancel goes on
 * to the viewer. */
void clHidaka_test02::SelectStage() {
    if (next) {
        sel = (sel + 1) % 4;
    }
    if (left) {
        switch (sel) {
        case 0:
            cup = (cup + 8) % 9;
            break;
        case 1:
            longRound = (longRound + 1) % 2;
            break;
        case 2:
            reverse = (reverse + 1) % 2;
            break;
        case 3:
            variant = (variant + 3) % 4;
            break;
        }
    } else if (right) {
        switch (sel) {
        case 0:
            cup = (cup + 10) % 9;
            break;
        case 1:
            longRound = (longRound + 3) % 2;
            break;
        case 2:
            reverse = (reverse + 3) % 2;
            break;
        case 3:
            variant = (variant + 5) % 4;
            break;
        }
    }
    int row = 0;
    OverlayText(2, 0, row++, "[select]");
    OverlayText(2, 0, sel + 1, ">>");
    switch (cup) {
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
    switch (longRound) {
    case 0:
        OverlayText(2, 2, row++, "type:SHORT");
        break;
    case 1:
        OverlayText(2, 2, row++, "type:LONG");
        break;
    }
    switch (reverse) {
    case 0:
        OverlayText(2, 2, row++, "direction:STRAIGHT");
        break;
    case 1:
        OverlayText(2, 2, row++, "direction:REVERSE");
        break;
    }
    switch (variant) {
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
    if (cancel) {
        state = MAPVIEW_SHOW;
        inited = 0;
    }
}

/* The viewer. The first call loads the chosen course (environment, camera at
 * the start position, the target marker, the item boxes). next cycles the modes:
 * move all, move the target, move the start or end of a camera path; test
 * flies the camera from start to end in 120 frames and comes back. cancel
 * frees it all and returns to the [select] page. */
void clHidaka_test02::UpdateCamera() {
    if (inited == 0) {
        g_cupId = cup;
        g_longRoundFlag = longRound;
        SetReverseRoundFlag(reverse);
        g_courseVariantIdx = variant;
        map = new clMap;
        camera = new clCamera(GetKartModelNameEntry(0)->full);
        GetStartPosition(0, &pos.x, &pos.y, &pos.z);
        pos.y += 20.0f;
        yaw = DEG_TO_RAD(GetCourseStartYaw());
        pitch = 0.0f;
        dist = 100.0f;
        OrbitOffset(&target, this, dist);
        Vec3_Add_DestFirst(&target, &pos, &target);
        marker = new clNormal3D(g_itemDescriptorTable[ITEMMODEL_IT_S_00_POWER_ESA].model, 1);
        mode = MODE_MOVE_ALL;
        Vec3_Copy(&targetPos, &target);
        Vec3_Copy(&startPos, &pos);
        Vec3_Copy(&endPos, &pos);
        clItemBoxManager_GetOrCreate(GetCourseItemBoxes());
        inited = 1;
    }
    if (next) {
        mode = (mode + 1) % 4;
        if (mode == MODE_MOVE_START) {
            Vec3_Copy(&pos, &startPos);
        }
        if (mode == MODE_MOVE_END) {
            Vec3_Copy(&pos, &endPos);
        }
        yaw = Vec3_HorizontalYawTo(&pos, &target);
        pitch = Vec3_PitchTo(&pos, &target);
        dist = Vec3_Distance(&pos, &target);
    }
    switch (mode) {
    case MODE_MOVE_ALL: {
        int changed = TurnYawPitch();
        if (0.1f < zoomP || 0.1f < zoomN) {
            Vec v;
            OrbitOffset(&v, this, 3.0f * zoomP);
            Vec3_Add_DestFirst(&pos, &pos, &v);
            OrbitOffset(&v, this, -3.0f * zoomN);
            Vec3_Add_DestFirst(&pos, &pos, &v);
            changed = 1;
        }
        if (changed) {
            Vec v;
            OrbitOffset(&v, this, dist);
            Vec3_Add_DestFirst(&target, &pos, &v);
            Vec3_Copy(&targetPos, &target);
            Vec3_Copy(&startPos, &pos);
            Vec3_Copy(&endPos, &pos);
        }
        break;
    }
    case MODE_MOVE_TARGET: {
        int changed = Zoom(TurnYawPitch());
        if (changed) {
            Vec v;
            OrbitOffset(&v, this, dist);
            Vec3_Add_DestFirst(&target, &pos, &v);
            Vec3_Copy(&targetPos, &target);
        }
        break;
    }
    case MODE_MOVE_START:
    case MODE_MOVE_END: {
        int changed = Zoom(TurnYawPitch());
        if (changed) {
            Vec v;
            OrbitOffset(&v, this, dist);
            Vec3_Subtract_DestFirst(&pos, &target, &v);
            if (mode == MODE_MOVE_START) {
                Vec3_Copy(&startPos, &pos);
            } else {
                Vec3_Copy(&endPos, &pos);
            }
        }
        break;
    }
    case MODE_TEST: {
        Vec3_Lerp(&pos, endPos, startPos, flight);
        flight += 1.0f / 120.0f;
        if (1.0f < flight) {
            mode = savedMode;
            Vec3_Copy(&pos, &saved);
        }
        break;
    }
    }
    if (mode != MODE_TEST && test) {
        savedMode = mode;
        Vec3_Copy(&saved, &pos);
        mode = MODE_TEST;
        flight = 0.0f;
    }
    int row = 0;
    OverlayText(2, 0, row++, "[viewer]");
    switch (mode) {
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
    OverlayText(2, 0, row++, "target:%f, %f, %f", targetPos.x, targetPos.y, targetPos.z);
    OverlayText(2, 0, row++, " start:%f, %f, %f", startPos.x, startPos.y, startPos.z);
    OverlayText(2, 0, row, "   end:%f, %f, %f", endPos.x, endPos.y, endPos.z);
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_SERVICE)) {
        DebugPrintf("\t%f, %f, %f, %f\n\n", targetPos.x, targetPos.z, startPos.x, startPos.z);
    }
    camera->SetEyePosition(&pos);
    camera->SetInterest(&target);
    SetCourseScene3D(camera);
    teSingleton<clItemBoxManager>::GetInstance()->Update();
    map->UpdateAndCullZones_Timed();
    if (cancel) {
        teSingleton<clItemBoxManager>::DeleteInstance();
        delete map;
        map = 0;
        delete camera;
        camera = 0;
        delete marker;
        marker = 0;
        state = 0;
        inited = 0;
    }
}

/* Draws the Map Viewer's course with the item boxes and the target marker. */
void clHidaka_test02::Draw() {
    if (camera != 0 && map != 0 && camera->Ready()) {
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        camera->DebugFlush();
        map->RenderObjects_Timed();
        map->RenderSubsystemPass2_Timed();
        teSingleton<clItemBoxManager>::GetInstance()->Draw();
        marker->SetJObjFlagsAll(JOBJ_RBILLBOARD);
        marker->SetJObjPositionVec(&target);
        marker->SetJObjScaleXYZ(1.0f, 1.0f, 1.0f);
        marker->DriveAnimMatrix();
        marker->Exec();
        marker->SetColorRGBA(0, 1.0f, 1.0f, 1.0f, 1.0f);
        marker->RenderJObjTree(7);
        DrawManager_FlushFrame();
        camera->Render();
    }
}

/* Frees the course and every manager the Map Viewer started. */
clHidaka_test02::~clHidaka_test02() {
    if (map != 0) {
        delete map;
    }
    if (camera != 0) {
        delete camera;
    }
    if (marker != 0) {
        delete marker;
    }
    teSingleton<clItemBoxManager>::DeleteInstance();
    ItemObjectManager_Reset();
    DrawEffectPool_Shutdown();
    ClRomTable_PurgeAll();
    SceneLights_Reset();
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
}

unsigned char clHidaka_test03::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1;
}

/* "03:TPL Test": a white screen and textured quads drawn straight
 * from palettes. */
void clHidaka_test03::Draw() {
    float pos[4][2];
    float uv[4][2];

    {
        ResCtrl r;
        r.Clear();
        r.mode = RESCTRL_TEV_COLOR;
        r.centered = 0;
        r.SetPos(0.0f, 0.0f, 1.0f);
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
    PaletteSet *set = &g_dbgAkabeiPalette[0];
    TEXDescriptor *e0 = TEXGetPaletteEntry(set->pal, 0);
    TEXDescriptor *e1 = TEXGetPaletteEntry(g_dbgAkabeiPalette[0].pal, 1);
    GXLoadTexObj(g_dbgAkabeiPalette[0].texObjs, GX_TEXMAP0);
    if (e0->clut != 0) {
        GXLoadTlut(set->tlutObjs, 0);
    }
    GXLoadTexObj(set->texObjs + 0x20, GX_TEXMAP1);
    if (e1->clut != 0) {
        GXLoadTlut(set->tlutObjs + 0xC, 1);
    }
    float hw = e0->tex->width / 2.0f;
    float hh = e0->tex->height / 2.0f;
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
    for (int i = 0; i < 4; i++) {
        Vtx(pos[i], uv[i]);
    }
}

clHidaka_test03::~clHidaka_test03() {}

clHidaka_test04::clHidaka_test04() {
    ResetParticlePool();
    DbgScene_PreloadResourceTree(g_dbgParticleResTree);
}

/* Puts particle anywhere on the 640x480 screen. MWCC works out call
 * arguments from the last to the first: y is drawn before x. */
static inline void PlaceAtRandom(int particle) {
    float y = Rand_RangeFloat(0.0f, 480.0f);
    Particle_SetPos(particle, Rand_RangeFloat(0.0f, 640.0f), y);
}

/* "04:Anm Test": starts a particle at a random place each frame. The
 * description g_dbgParticleResTree has no resource ids, so none of them gets a
 * sprite and the screen stays empty. */
unsigned char clHidaka_test04::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    int h = Particle_Spawn(g_dbgParticleResTree);
    PlaceAtRandom(h);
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

/* "05:TPL Test2": one palette entry as a textured quad, on green. */
unsigned char clHidaka_test05::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1;
}

void clHidaka_test05::Draw() {
    DbgScene_Setup2D();
    ResCtrl r;
    r.Clear();
    r.Show(0.0f, 0.0f);
    g_dbgJoutyuuPalette[0].DrawTexturedQuad(&r, 0);
}

clHidaka_test05::~clHidaka_test05() {}

/* "06:SprMng2 Test": one sprite kept by a handle the constructor makes. */
unsigned char clHidaka_test06::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    OverlayText(1, 0, 1, "fwp:%d", 0xF8);
    return 0;
}

void clHidaka_test06::Draw() {
    SpriteHandle_DrawAllLayersThunk2();
}

clHidaka_test06::~clHidaka_test06() {}

/* "07:ScrEff Test": a model drawn in the 2D view of the screen. */
unsigned char clHidaka_test07::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1;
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

    if (pad->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    if (!view) {
        AttractTestPage t[0x22] = { { "movie old", ATTRACTPAGE_SALES, 0 }, { "movie all", ATTRACTPAGE_SALES2, -1 },
                           { "movie cut0", ATTRACTPAGE_SALES2, 0 },
                           { "movie cut1", ATTRACTPAGE_SALES2, 1 },
                           { "movie cut2", ATTRACTPAGE_SALES2, 2 },
                           { "movie cut3", ATTRACTPAGE_SALES2, 3 },
                           { "movie cut4", ATTRACTPAGE_SALES2, 4 },
                           { "movie cut5", ATTRACTPAGE_SALES2, 5 },
                           { "movie cut6", ATTRACTPAGE_SALES2, 6 },
                           { "movie cut7", ATTRACTPAGE_SALES2, 7 },
                           { "movie cut8", ATTRACTPAGE_SALES2, 8 },
                           { "movie cut9", ATTRACTPAGE_SALES2, 9 },
                           { "movie cut10", ATTRACTPAGE_SALES2, 10 },
                           { "movie cut11", ATTRACTPAGE_SALES2, 11 },
                           { "movie cut12", ATTRACTPAGE_SALES2, 12 },
                           { "movie cut13", ATTRACTPAGE_SALES2, 13 },
                           { "movie cut14", ATTRACTPAGE_SALES2, 14 },
                           { "movie cut15", ATTRACTPAGE_SALES2, 15 },
                           { "movie cut16", ATTRACTPAGE_SALES2, 16 },
                           { "movie cut17", ATTRACTPAGE_SALES2, 17 },
                           { "movie cut18", ATTRACTPAGE_SALES2, 18 },
                           { "movie cut19", ATTRACTPAGE_SALES2, 19 },
                           { "movie cut20", ATTRACTPAGE_SALES2, 20 },
                           { "logo nintendo", ATTRACTPAGE_LOGO, 0 }, { "logo bng1", ATTRACTPAGE_LOGO, 1 },
                           { "logo namco", ATTRACTPAGE_LOGO, 2 }, { "logo bng2", ATTRACTPAGE_LOGO, 3 },
                           { "namcam old", ATTRACTPAGE_NAMCAM, 0 },
                           { "namcam new", ATTRACTPAGE_NAMCAM2, 0 },
                           { "play 07 short", ATTRACTPAGE_PLAYDEMO, 0 },
                           { "play 08 short", ATTRACTPAGE_PLAYDEMO, 1 },
                           { "play 07 long", ATTRACTPAGE_PLAYDEMO, 2 },
                           { "play 08 long", ATTRACTPAGE_PLAYDEMO, 3 },
                           { "how to play", ATTRACTPAGE_EXPLAIN, 0 } };

        if (pad->IsPressed(INPUT_BUTTON2)) {
            sel++;
        }
        if (pad->IsPressed(INPUT_BUTTON3)) {
            sel--;
        }
        if (pad->IsPressed(INPUT_DOWN)) {
            sel++;
        }
        sel = (sel + 0x22) % 0x22;
        OverlayText(2, 0, 0, "%s", t[sel].name);
        if (pad->IsPressed(INPUT_DECIDE)) {
            view = new clCSSceneAttract(t[sel].page, t[sel].part);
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
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    SprSlot_ClearAll();
    for (int i = 0; i < 4; i++) {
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
    for (int i = 0; i < 4; i++) {
        if (s[i] != 0) {
            delete s[i];
        }
    }
}

unsigned char clHidaka_test10::Update() {
    return GetInputManager()->GetPlayer(0)->IsPressed(INPUT_CANCEL) == 1;
}

void clHidaka_test10::Draw() {}

clHidaka_test10::~clHidaka_test10() {}

/* "11:Ttl Test": the title animation, with the g_titleTestSprites sprites
 * while INPUT_DECIDE is held. */
unsigned char clHidaka_test11::Update() {
    if (!g_titleTestOffsetInit) {
        g_titleTestOffsetInit = 1;
        g_titleTestOffsetY = -0.2f;
    }
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    if (pad->IsPressed(INPUT_CANCEL) == 1) {
        return 1;
    }
    if (pad->IsHeld(INPUT_DECIDE) == 1) {
        for (int i = 0; i < g_titleTestSpriteCount; i++) {
            ResCtrl r;
            r.Clear();
            r.resId = g_titleTestSprites[i].id;
            r.Show(g_titleTestSprites[i].x, g_titleTestOffsetY + g_titleTestSprites[i].y);
            r.rotation = g_titleTestSprites[i].rotation;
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
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_DECIDE) == 1) {
        return 1;
    }
    if (flags & 1) {
        Draw2D_SpriteAlpha(0, 113.0f, 374.0f, 1.0f, RES_AWARD_PRIZE_WREATH);
        model->SetAlpha(1.0f);
        PreviewModel_Queue(model, 7);
    }
    if (flags & 2) {
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, RES_AWARD_PRIZE_WREATH);
        Draw2D_SpriteAlpha(0, 413.0f, 374.0f, 1.0f, Item_GetIconSprite(item));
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
        ReleaseResource(Item_GetIconSprite(item));
    }
}

/* "13:Prx Test2": the item get screen's showcase of the prize, until it ends. */
unsigned char clHidaka_test13::Update() {
    if (GetInputManager()->GetPlayer(0)->IsPressed(INPUT_DECIDE) == 1) {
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
    SAFE_DELETE(obj);
}

unsigned char clHidaka_test99::Update() {
    return 0;
}

void clHidaka_test99::Draw() {}

clHidaka_test99::~clHidaka_test99() {}

clHidaka_base *clHidaka_test13_Create()
{
    return new clHidaka_test13;
}

clHidaka_base *clHidaka_test12_Create()
{
    return new clHidaka_test12;
}

clHidaka_base *clHidaka_test11_Create()
{
    return new clHidaka_test11;
}

clHidaka_base *clHidaka_test10_Create()
{
    return new clHidaka_test10;
}

clHidaka_base *clHidaka_test09_Create()
{
    return new clHidaka_test09;
}

clHidaka_base *clHidaka_test08_Create()
{
    return new clHidaka_test08;
}

clHidaka_base *clHidaka_test07_Create()
{
    return new clHidaka_test07;
}

clHidaka_base *clHidaka_test06_Create()
{
    return new clHidaka_test06;
}

clHidaka_base *clHidaka_test05_Create()
{
    return new clHidaka_test05;
}

clHidaka_base *clHidaka_test04_Create()
{
    return new clHidaka_test04;
}

clHidaka_base *clHidaka_test03_Create()
{
    return new clHidaka_test03;
}

clHidaka_base *clHidaka_test02_Create()
{
    return new clHidaka_test02;
}

clHidaka_base *clHidaka_test01_Create()
{
    return new clHidaka_test01;
}

clHidaka_base *clHidaka_test00_Create()
{
    return new clHidaka_test00;
}

clJobRunner *clHidaka_Create()
{
    return new clHidaka;
}

/* The debug menu: INPUT_UP and INPUT_DOWN move the cursor back and forward
 * over g_dbgSceneEntries, INPUT_DECIDE starts that scene, INPUT_CANCEL
 * leaves (FLOWJUMP_MENU); while a scene runs it is updated until it returns
 * anything but 0. */
int clHidaka::Update() {
    if (scene == 0) {
        InputPlayer *pad = GetInputManager()->GetPlayer(0);

        if (pad->IsPressed(INPUT_CANCEL) == 1) {
            return FLOWJUMP_MENU;
        }
        if (pad->IsPressed(INPUT_UP) == 1) {
            sel = (sel + g_dbgSceneCount - 1) % g_dbgSceneCount;
        }
        if (pad->IsPressed(INPUT_DOWN) == 1) {
            sel = (sel + g_dbgSceneCount + 1) % g_dbgSceneCount;
        }
        if (pad->IsPressed(INPUT_DECIDE) == 1) {
            scene = g_dbgSceneEntries[sel].ctor();
        }
        OverlayText(2, 0, sel, "->");
        for (int i = 0; i < g_dbgSceneCount; i++) {
            OverlayText(2, 2, i, "%s", g_dbgSceneEntries[i].name);
        }
    } else if (scene->Update()) {
        delete scene;
        scene = 0;
        Frame_SetClearColor(0, 0, 0, 0);
    }
    return FLOWJUMP_STAY;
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
