/* TextManager's out-of-line constructor (TextManager::TextManager) is not emitted here. */
#define TEXTMANAGER_EXTERN_CTOR
/*
 * 0x8014D540..0x80157940: clCSSceneAttract, the attract (demo loop) scene,
 * and the pages it steps through: clCSPartsTitle, Ranking, Namco, Nintendo,
 * Sales, Explain (with clCSPartsKart), Namcam, and the keyed Namcam2, Rogo2,
 * Sales2. Real classes: the unit emits their base lists, vtables, RTTI and
 * names. -inline deferred -rostr, so the functions are in reverse address
 * order and the class actions run at the end of the file. clCSPartsExplain,
 * clCSPartsSales and their Create functions are inline: they are generated
 * behind clCSSceneAttract(int, void *), last statement first, and that puts
 * every exception table in the original order.
 *
 * The pages are keyless (their virtuals are defined `inline`, except
 * clCSPartsTitle::Update), so their members are generated in their class
 * actions, last referenced first, as in the target, and inside a class in
 * the order the class body declares them: Release, destructor, Update,
 * IsDone, Draw (the table keeps the base's slot order). -sym on gives every
 * header its own part of .text, which places clTaskInterface's members and
 * the list helpers behind the unit's own functions (docs/thread_tips.md,
 * "clCSSceneAttract: the text order comes out by itself").
 * The member bodies still read the object through their old view structs
 * where that is what matches (a view variable, not a macro); clCSPartsSales,
 * clCSPartsExplain and clCSPartsSales2 had to use their real members.
 * Notes: docs/notes/rtti_classes.md, "clCSSceneAttract".
 */
#include "game/clstream/ClStream.h"
#include "game/DrawManagerFrame.h"
#include "game/types/clItemBoxManager.h"
#include "game/clItemBoxManager.h"
#include "game/StrPcbDevice.h"
#include "game/GameIds.h"
#include "game/misc3d/Backup_Region.h"
#include "game/HomingMarker.h"
#include "game/clFlow.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/sprite/Sprite.h"
#include "game/clsound/ClSound.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/bitfields.h"
#include "game/types/size_t.h"
#include <list>
#include "game/singleton.h"
#include "game/types/DrawEffect.h"
#include "game/types/HSD_JObj.h"
#include "game/types/VoiceClip.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/ItemModelTables.h"

/* sdata symbols referenced from asm */
/*
 * 0x8014E0C4..0x80157940: scene objects (kart/driver demo scene, menu
 * panels and their list helpers).
 */

#include "game/types/ResCtrl.h"

/* The animated-camera 3D scenes (SceneCache_AcquireACamera, the sales
 * reels); defined below with clCamera. */
class clACamera;

#include "game/types/Vec.h"

#include <dolphin/gx/GXVert.h>

#define GXFIFO GXWGFifo

/* One step of the attract loop (g_attractStatusEntries): kind picks the
 * part (the switch in clCSSceneAttract::Update), arg its parameter;
 * showCredits draws the coin/credit banner during the step. */
struct AttractStep {
    unsigned int kind;
    unsigned int arg;
    unsigned char showCredits;
};

struct LNode;
#include "game/types/LIter.h"
#include "game/types/List.h"
/* Iterator passed and returned by value (copy ctor: hidden pointer ABI). */
struct ListPos {
    ListNode *n;
    ListPos(ListNode *p) : n(p) {}
    ListPos(const ListPos &p) : n(p.n) {}
};

#include "game/types/ListHead.h"

#include "game/types/G2DSprite.h"
#include "game/types/TPLHolder.h"
#include "game/types/VObj.h"
#include "game/types/clDrawManager.h"
#include "game/singleton/DrawManager.h"

#include "game/SpriteGroupCreate.h"
extern "C" {
#include "game/MemoryManager_Alloc.h"
#include "game/BootDispatcher.h"
#include "game/DrawEffectPoolFns.h"
#include "game/clDrawManager.h"
#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/types/mtx_fns.h"
#include "game/PreloadEffectResources.h"
#include "game/PreloadItemResources.h"
#include "game/clNormal3D.h"
#include "game/clRom.h"
#include "sound/SoundChannels.h"
#include "game/TornadoEffect.h"
#include "game/KartItemRender.h"
#include "game/types/clScreenEffect.h"
#include "game/SpriteHandle.h"
void *SceneCache_AcquireModel(class SprScene *set, int id);
void *SceneCache_AcquireACamera(class SprScene *set, int id);
#include "triforce/amsys.h"
int isEnglishVersion(void);
#include "game/clGame.h"
#include "game/CreditMgr.h"
#include "sysdolphin/baselib/state.h"
#include "game/PCBCheck.h"
extern unsigned char Sci2Card_GetReceiptTestFlag(void);
extern unsigned char CardRwAvailable_Get(void);
#include "game/Backup.h"
extern unsigned char CardRwOff_Get(void);
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
#include <dolphin/gx/GXCull.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXLighting.h>
#include <dolphin/gx/GXManage.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTev.h>
#include <dolphin/gx/GXTexture.h>
#include <dolphin/gx/GXTransform.h>
unsigned char CameraAvailable_Get(void);
#include "game/NamCam.h"
#include "game/Rumble.h"
#include "game/texPalette.h"
class clRankLog;
#include "game/RankLog.h"
unsigned char CameraOff_Get(void);
#include "game/singleton/RankLog.h"
extern unsigned char g_attractKind13Seen;
extern const float g_attractFadeFrames;
class clCSSceneAttract;
clCSSceneAttract *g_attractScene;
#include "game/types/BackupData.h"
#include "game/Profiler.h"
extern const char *g_attractKindNames[];
#include "game/CardCreate_Page.h"
extern unsigned char PcbSync_AllKartsInValidSelectState(void);
#include "game/TextRenderer_Draw.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/SceneDrawList.h"
#include "game/DrawEffectPool.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/LObjList.h"
#include "game/TransparentDraw.h"
#include "sysdolphin/baselib/tobj.h"
#include "game/Scene3D.h"
#include "game/ItemEffectBus.h"
#include "game/MathLib.h"
#include "game/shadow.h"
#ifdef __MWERKS__
void VfxSlotMgr_Update(struct Vec eye, struct Vec target);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md.
 * The call is rewritten by a macro; the callers pass named locals. */
extern void VfxSlotMgr_Update(struct Vec *, struct Vec *);
#define VfxSlotMgr_Update(eye, target) VfxSlotMgr_Update(&(eye), &(target))
#endif
#include "sysdolphin/baselib/debug.h"
#include "game/KartPreview.h"
struct clRom;
#include "game/clGameMain.h"
#include "game/CourseTables.h"
#include "game/clTPLLoad.h"
/* G2DSprite's constructor, called by name: SprDraw below stands for the class without its destructor */
void G2DNodeDesc_ctor(void *d);
#include "sysdolphin/baselib/jobj.h"
#include "game/CoinSystem.h"
#include "game/types/clCSModel.h"

struct PairPos {
    float x;
    float y;
};

struct VObjPair {
    clCSModel *a;           /* the two models of the pair */
    clCSModel *b;
    unsigned char started;
    char pad9[3];
    int mode;
    float t;
    unsigned char on[5];
    char pad19[3];
    PairPos pos[5];
    PairPos scale[5];
    float vel[5];
    unsigned char aOn;
    char pad81[3];
    PairPos aPos;
    PairPos aScale;
    float aVel;
    VObjPair();
    void Update();
    void Draw() {
        if (mode == 1) {
            int k;
            for (k = 0; k < 5; k++) {
                if (on[k] && pos[k].x > 0.0f) {
                    b->SetScreenPos(pos[k].x, pos[k].y);
                    b->SetScale(scale[k].x, scale[k].y, scale[k].x);
                    b->Draw();
                }
            }
            if (aOn) {
                a->SetScreenPos(aPos.x, aPos.y);
                a->SetScale(aScale.x, aScale.y, aScale.x);
                a->Draw();
            }
        }
    }
    ~VObjPair() {
        delete a;
        delete b;
    }
};

class CourseFx : public VObj {
public:
    virtual ~CourseFx();
    virtual void vC();
    virtual void Draw();
};

struct CourseSprKey {
    float time;
    float x, y, sx, sy, rot, r, g, b, a;
};

struct CourseSprTrack {
    CourseSprKey *keys;
    int id;
    int flags;
};

struct CourseItemEvent {
    float time;
    int kart;
    int item;
    unsigned char set;
};


#include "game/types/HsdObj.h"

/* clCSPartsSales2's camera reels are clACamera (Begin/End are Ready/Render).
 * Typed as clACamera, the unit emits clACamera's inline destructor ahead of
 * clMenuInputSingleton_Dtor instead of after it, so this view stays. */
class RaceCam : public VObj {
public:
    virtual ~RaceCam();
    virtual unsigned char Begin();
    virtual void End();
};

struct RaceUV {
    float u;
    float v;
};

struct CourseModeInfo {
    int time;
    int id;
    unsigned char env;
    unsigned char transparent;
    char padA[2];
    int tintUntil;          /* the tornado trails are tinted (0x20) before this frame */
    int clearColor;         /* row of the background clear colour table kClearColors */
    const char *name;
};

/* One attract-screen sprite: texture file index, then its rectangle on
 * that texture in pixels. G2DSprite::SetRect takes the four floats from &x. */
struct SprEntry {
    unsigned int key;
    float x;
    float y;
    float w;
    float h;
};

/* One step of the attract script, run when the scene index (mode) and its
 * frame counter (timer) reach scene and frame; the table is sorted by both. */
struct AttractScriptEntry {
    int scene;
    int frame;
    int type;               /* the action: see the switch in Update */
    int arg;
    const char *joint;
};

class clCSPartsSales2;

void clCSSceneAttract_DebugPrint(void);
void *clCSSceneAttract_Create(void);
extern "C" void RaceScene_LoadModeModel(clCSPartsSales2 *self, int mode);
void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h);

}

struct TextPanelIds {
    int id[4];
};

#include "src/game/clCSSceneAttract_rodata.inc"

/* .sdata 0x806CF828: the two joints clCSPartsExplain hides. */
extern "C" const char *g_dkDemoJointNames[2] = {
    lbl_80364BA8, sdata_806CF750_rodata_80364BC4,
};

/* .data 0x8048F178..0x8048FDB0 */

static const char *g_attractSpriteFiles[12] = {
    lbl_803643DC, lbl_803643F0, lbl_80364404, lbl_80364418, lbl_8036442C, lbl_80364440, lbl_80364454, lbl_80364468, lbl_8036447C, lbl_80364490, lbl_803644A8, lbl_803644BC,
};

static const char *g_opDemoJointNames[6] = {
    lbl_80364B28, lbl_80364B3C, lbl_80364B50, lbl_80364B64, lbl_80364B78, lbl_80364B90,
};

static AttractScriptEntry g_attractScriptJp[51] = {
    {1, 0, 2, 0, 0},
    {4, 0, 8, 0, 0},
    {4, 0x78, 0, 0, 0},
    {6, 0, 0, 1, 0},
    {7, 0, 0, 2, 0},
    {7, 0x3C, 0, 3, 0},
    {7, 0x78, 0, 4, 0},
    {7, 0xB4, 0, 5, 0},
    {8, 0, 0, 6, 0},
    {8, 0x1E, 0, 7, 0},
    {8, 0x3C, 0, 8, 0},
    {8, 0x5A, 0, 9, 0},
    {8, 0x78, 0, 0xA, 0},
    {8, 0x96, 0, 0xB, 0},
    {8, 0xB4, 0, 0xC, 0},
    {9, 0, 0, 0xD, 0},
    {0xA, 0, 1, 0xC, 0},
    {0xB, 0, 0, 0xE, 0},
    {0xC, 0x5A, 0, 0xF, 0},
    {0xD, 0, 0, 0x10, 0},
    {0xF, 0, 0, 0x11, 0},
    {0x10, 0, 0, 0x12, 0},
    {0x10, 0, 7, 0, 0},
    {0x10, 0, 4, 0, 0},
    {0x10, 0, 5, 0, 0},
    {0x10, 0x1E, 5, 3, 0},
    {0x10, 0x3C, 5, 6, 0},
    {0x11, 0, 0, 0x13, 0},
    {0x11, 0, 7, 0, 0},
    {0x11, 0, 5, 8, 0},
    {0x11, 0x1E, 5, 0xA, 0},
    {0x11, 0x3C, 5, 2, 0},
    {0x11, 0x5A, 5, 1, 0},
    {0x11, 0x78, 5, 5, 0},
    {0x12, 0, 3, 0x279, 0},
    {0x12, 0, 0, 0x14, 0},
    {0x12, 0, 5, 0xC, 0},
    {0x12, 0x1E, 5, 0xB, 0},
    {0x12, 0x3C, 3, 0x27A, 0},
    {0x12, 0x3C, 0, 0x15, 0},
    {0x12, 0x78, 3, 0x27B, 0},
    {0x12, 0x78, 0, 0x16, 0},
    {0x13, 0, 3, 0x27C, 0},
    {0x13, 0x64, 3, 0x27D, 0},
    {0x13, 0xDC, 1, 0xF, 0},
    {0x14, 0, 6, 0, 0},
    {0x14, 0, 4, 0, 0},
    {0x14, 0, 8, 0x17, 0},
    {0x14, 0, 1, 0xE, 0},
    {0x14, 0x1E, 3, 0x27E, 0},
    {0x14, 0x78, 0, 0x17, 0},
};

static AttractScriptEntry g_attractScriptExport[51] = {
    {1, 0, 2, 0, 0},
    {4, 0, 8, 0x18, 0},
    {4, 0x78, 0, 0x18, 0},
    {6, 0, 0, 0x19, 0},
    {7, 0, 0, 0x1A, 0},
    {7, 0x3C, 0, 0x1B, 0},
    {7, 0x78, 0, 0x1C, 0},
    {7, 0xB4, 0, 0x1D, 0},
    {8, 0, 0, 0x1E, 0},
    {8, 0x1E, 0, 0x1F, 0},
    {8, 0x3C, 0, 0x20, 0},
    {8, 0x5A, 0, 0x21, 0},
    {8, 0x78, 0, 0x22, 0},
    {8, 0x96, 0, 0x23, 0},
    {8, 0xB4, 0, 0x24, 0},
    {9, 0, 0, 0x25, 0},
    {0xA, 0, 1, 0xC, 0},
    {0xB, 0, 0, 0x26, 0},
    {0xC, 0x5A, 0, 0x27, 0},
    {0xD, 0, 0, 0x28, 0},
    {0xF, 0, 0, 0x29, 0},
    {0x10, 0, 0, 0x2A, 0},
    {0x10, 0, 7, 0, 0},
    {0x10, 0, 4, 0, 0},
    {0x10, 0, 5, 0, 0},
    {0x10, 0x1E, 5, 3, 0},
    {0x10, 0x3C, 5, 6, 0},
    {0x11, 0, 0, 0x2B, 0},
    {0x11, 0, 7, 0, 0},
    {0x11, 0, 5, 8, 0},
    {0x11, 0x1E, 5, 0xA, 0},
    {0x11, 0x3C, 5, 2, 0},
    {0x11, 0x5A, 5, 1, 0},
    {0x11, 0x78, 5, 5, 0},
    {0x12, 0, 3, 0x279, 0},
    {0x12, 0, 0, 0x2C, 0},
    {0x12, 0, 5, 0xC, 0},
    {0x12, 0x1E, 5, 0xB, 0},
    {0x12, 0x3C, 3, 0x27A, 0},
    {0x12, 0x3C, 0, 0x2D, 0},
    {0x12, 0x78, 3, 0x27B, 0},
    {0x12, 0x78, 0, 0x2E, 0},
    {0x13, 0, 3, 0x27C, 0},
    {0x13, 0x64, 3, 0x27D, 0},
    {0x13, 0xDC, 1, 0xF, 0},
    {0x14, 0, 6, 0, 0},
    {0x14, 0, 4, 0, 0},
    {0x14, 0, 8, 0x2F, 0},
    {0x14, 0, 1, 0xE, 0},
    {0x14, 0x1E, 3, 0x27E, 0},
    {0x14, 0x78, 0, 0x2F, 0},
};

static AttractScriptEntry g_attractScriptNoCard[46] = {
    {1, 0, 2, 0, 0},
    {4, 0, 8, 0x18, 0},
    {4, 0x78, 0, 0x18, 0},
    {6, 0, 0, 0x19, 0},
    {7, 0, 0, 0x1A, 0},
    {7, 0x3C, 0, 0x1B, 0},
    {7, 0x78, 0, 0x1C, 0},
    {7, 0xB4, 0, 0x1D, 0},
    {8, 0, 0, 0x1E, 0},
    {8, 0x1E, 0, 0x1F, 0},
    {8, 0x3C, 0, 0x20, 0},
    {8, 0x5A, 0, 0x21, 0},
    {8, 0x78, 0, 0x22, 0},
    {8, 0x96, 0, 0x23, 0},
    {8, 0xB4, 0, 0x24, 0},
    {9, 0, 0, 0x25, 0},
    {0xA, 0, 1, 0xC, 0},
    {0xB, 0, 0, 0x26, 0},
    {0xC, 0x5A, 0, 0x27, 0},
    {0xD, 0, 0, 0x28, 0},
    {0x10, 0, 4, 0, 0},
    {0x10, 0, 5, 0, 0},
    {0x10, 0x1E, 5, 3, 0},
    {0x10, 0x3C, 5, 6, 0},
    {0x11, 0, 5, 8, 0},
    {0x11, 0x1E, 5, 0xA, 0},
    {0x11, 0x3C, 5, 2, 0},
    {0x11, 0x5A, 5, 1, 0},
    {0x11, 0x78, 5, 5, 0},
    {0x12, 0, 3, 0x279, 0},
    {0x12, 0, 0, 0x2C, 0},
    {0x12, 0, 5, 0xC, 0},
    {0x12, 0x1E, 5, 0xB, 0},
    {0x12, 0x3C, 3, 0x27A, 0},
    {0x12, 0x3C, 0, 0x2D, 0},
    {0x12, 0x78, 3, 0x27B, 0},
    {0x12, 0x78, 0, 0x2E, 0},
    {0x13, 0, 3, 0x27C, 0},
    {0x13, 0x64, 3, 0x27D, 0},
    {0x13, 0xDC, 1, 0xF, 0},
    {0x14, 0, 6, 0, 0},
    {0x14, 0, 4, 0, 0},
    {0x14, 0, 8, 0x2F, 0},
    {0x14, 0, 1, 0xE, 0},
    {0x14, 0x1E, 3, 0x27E, 0},
    {0x14, 0x78, 0, 0x2F, 0},
};

extern const char *g_attractKindNames[15] = {
    lbl_80367438, "NAMCO", "SALES", "EXPLAIN", "RANKING", "TITLE", "TITLE_C", "NAMCAM", lbl_80367444, lbl_80367454, lbl_80367464, lbl_80367470, lbl_8036747C, "NAMCAM2", 0,
};

/* ---- formerly SceneFactory_8014D540.cpp ---- */

/* sdata symbols referenced from asm */
/*
 * 0x8014D540..0x8014DD5C: scene factory and its object.
 */

#include "game/types/ListNode.h"
#include "game/types/ListIter.h"
#include "game/types/List.h"
/* TOP-END */

extern "C" {
#include "game/clCSPartsPlayDemo.h"

}

#define CLSCENEINTERFACE_WEAK_TABLE
#include "game/types/clSceneInterface.h"

#include "game/types/clCSSceneAttract.h"

#include "game/types/NamCamCapture.h"

struct clCSPartsNamcam : clCSSceneAttract::clTaskInterface {
    virtual void Release();
    virtual ~clCSPartsNamcam();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    int state;
    float t;
    float scroll;
    NamCamCapture *cam;
    float alpha;
    int japanese;
    unsigned char noCam;

    clCSPartsNamcam() {
        state = 0;
        t = 0.0f;
        scroll = 0.0f;
        alpha = 0.0f;
        japanese = isEnglishVersion();
        noCam = 0;
        cam = 0;
        if (CameraOff_Get()) {
            noCam = 1;
        }
        if (noCam == 0) {
            cam = new NamCamCapture;
            cam->Start();
        }
    }
};

#include "game/types/TornadoEffect.h"

struct SceneCacheEntry {
    unsigned int key;  /* id | type << 29 */
    int refCount;
    void *obj;
};

/* A sprite texture file, shared by reference count; key indexes
 * g_attractSpriteFiles. */
struct SprCacheVal {
    unsigned int key;
    int ref;
    void *res;
};

/* A G2DSprite's storage (0x94 bytes). G2DSprite's destructor is out of line
 * in this tree, and the list's erase calls nothing, so this view keeps it
 * out; the copy is G2DSprite's assignment. */
struct SprDraw {
    char pad0[0x2C];
    int f2C;            /* G2DDrawDesc::drawMode */
    char pad30[0x94 - 0x30];
    SprDraw() {}
    SprDraw(const SprDraw &o) { *(G2DSprite *)this = *(const G2DSprite *)&o; }
};

/* One queued sprite draw: its texture holder and sprite. */
struct SprInst {
    void *res;
    SprDraw d;
    SprInst(void *r) {
        G2DNodeDesc_ctor(&d);
        res = r;
    }
    ~SprInst();
};

class SprRes {
public:
    void *p;
    SprRes(char *name);
};

static inline void *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key);


extern "C" void TPLHolder_dtor(void *obj, int flag);
extern "C" void G2D_Begin(int mode);
extern "C" void G2D_End(void);

/* The attract parts' resources: scene objects and sprite textures cached
 * by key, and two layers of sprite draws queued for the frame. */
class SprScene {
public:
    std::list<SceneCacheEntry> scenes;
    std::list<SprCacheVal> cache;
    std::list<SprInst> layers[2];

    ~SprScene();
    void Draw(unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a);
    void Preload(unsigned int i) {
        if (i < 80) {
            SprCache_Get(&cache, g_attractSprites[i].key);
        }
    }
    void FlushLayer(unsigned int layer) {
        if (layer < 2 && layers[layer].size() != 0) {
            std::list<SprInst>::iterator e;
            std::list<SprInst>::iterator n;
            G2D_Begin(0);
            e = layers[layer].end();
            for (n = layers[layer].begin(); n != e; ++n) {
                ((TPLHolder *)n->res)->DrawAtZ((G2DSprite *)&n->d, -1.0f);
            }
            G2D_End();
            layers[layer].clear();
        }
    }
    /* Frees the textures no sprite asked for since the last call. */
    void ReleaseUnused() {
        if (cache.size() != 0) {
            std::list<SprCacheVal>::iterator n = cache.begin();
            std::list<SprCacheVal>::iterator e = cache.end();
            while (n != e) {
                if ((*n).ref > 0) {
                    (*n).ref = 0;
                } else {
                    if ((*n).res != 0) {
                        TPLHolder_dtor((*n).res, 1);
                    }
                    n = cache.erase(n);
                    continue;
                }
                ++n;
            }
        }
    }
    void ClearLayers() {
        for (int i = 0; i < 2; i++) {
            layers[i].clear();
        }
    }
    void FreeSprites() {
        while (cache.size() != 0) {
            SprCacheVal &v = *cache.begin();
            if (v.res != 0) {
                /* fakematch (call): the holder goes through its destructor's
                 * C name. natural: delete v.res; (12-27, lane 2: one more
                 * function of the unit differs). */
                TPLHolder_dtor(v.res, 1);
            }
            cache.erase(cache.begin());
        }
    }
    void FreeScenes();
    void FlushAll() {
        unsigned int i;
        for (i = 0; i < 2; i++) {
            FlushLayer(i);
        }
    }
};

static inline void *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key) {
    if (key >= 12) {
        return 0;
    }
    if (cache->size() != 0) {
        for (std::list<SprCacheVal>::iterator n = cache->begin(); n != cache->end(); ++n) {
            SprCacheVal &v = *n;
            if (v.key == key) {
                v.ref++;
                return v.res;
            }
        }
    }
    {
        SprCacheVal v;
        v.key = key;
        v.ref = 1;
        v.res = new SprRes((char *)g_attractSpriteFiles[key]);
        cache->push_back(v);
        return v.res;
    }
}

#include "game/types/clNormal3D.h"

#include "game/types/clItemBoxResponder.h"

class clCSPartsKart : public clItemBoxResponder {
public:
    virtual ~clCSPartsKart();
    virtual int Respond(float *x, float *y, float *z);
    KartDriver *robj;
    TornadoEffect *effect;
    float mtx[3][4];
    float pos[3];

    clCSPartsKart(int id, int slot) : clItemBoxResponder(pos) {
        PSMTXIdentity(mtx);
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        robj = new KartDriver;
        robj->InitFull(0, id, mtx, slot, 0, 0);
        effect = new TornadoEffect(0, robj, 0.0f, 0.0f, id, 1, 0.0f);
    }
};

class DemoCam {
public:
    char data[0x30];
    DemoCam(void *kart);
};


class clCSPartsExplain : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsExplain();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    int state;
    float t;
    float alpha;
    int mode;
    clNormal3D *stage;
    clACamera *cam;
    LObjList *lobjs;
    clNormal3D *scene;
    unsigned char active;
    char pad25[3];
    int phase;
    float phaseT;
    float blink;
    clCSPartsKart *objs[2];
    HSD_JObj *jobjs[2];
    unsigned char hidden[2];
    char pad46[2];
    DemoCam *marker;
    SprScene *cache;

    clCSPartsExplain();
};

extern "C" void *SceneCache_Acquire(SprScene *set, unsigned int id, unsigned int type);

/* ---- formerly SceneCache_AcquireNormal.c ---- */

/* ---- formerly SceneCache_Acquire.cpp ---- */
/*
 * 0x8014DD80..0x8014E004: scene cache lookup / create.
 *
 * Returns the cached scene object for (id, type), bumping its reference
 * count, or creates it (normal model, 3D scene, animated-camera 3D scene or
 * scene model, named by the id's archive path) and appends it to the cache.
 */

void *operator new(size_t);


/* clACamera: the 3D scene that plays its camera animation. */
#include "game/types/clACamera.h"

#include "game/types/LObjList.h"


/* ---- formerly SceneCache_AcquireModel.c / SceneCache_AcquireACamera.c ---- */

/* TOP-END */


/* ---- Scene_8014E0C4 ---- */

#include "game/types/clLensFlare.h"

#include "game/types/ConfettiField.h"

#define TEXTMANAGER_EXTERN_DTOR
#include "game/types/TextManager.h"

class clCSPartsSales : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsSales();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    int variant;
    int state;
    float t;
    float alpha;
    clNormal3D *stage;
    clACamera *cam;
    LObjList *lobjs;
    clNormal3D *scene;
    CourseSprTrack *tracks;
    unsigned char bgmOn;
    unsigned char active;
    char pad2A[2];
    unsigned int keyIdx;
    float keyT;
    KartDriver *drivers[6];
    TornadoEffect *effects[6];
    float mtx[6][3][4];
    HSD_JObj *jobjs[6];
    unsigned char hidden[6];
    char pad1A2[2];
    int color;
    CourseFx *flare;
    ConfettiField *confetti;
    unsigned char confettiOn;
    char pad1B1[3];
    VObjPair *pair;
    SprScene *list;
    TextManager *arr;

    clCSPartsSales(int a);
};

#include "game/types/Sprite.h"

#include "game/types/NamCamTexture.h"

class clCSPartsNintendo : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsNintendo();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    clCSPartsNintendo() {
        state = 0;
        t = 0.0f;
        palette = 0;
        if (isEnglishVersion() == 1) {
            TEXLoadPalette_Retry(&palette, (char *)"e_at_sp_nintendo.tpl");
        } else {
            TEXLoadPalette_Retry(&palette, (char *)"at_sp_nintendo_j.tpl");
        }
        TEXBindPaletteEntry_RGB(palette, &texObj, 0);
        if ((int)g_currentSceneState != 5) {
            SetSyncTarget(4);
        }
        Frame_SetClearColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    int state;
    float t;
    unsigned char alpha;
    char padD[3];
    TEXPalette *palette;
    GXTexObj texObj;
    NamCamTexture tex;
};

class clCSPartsNamco : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsNamco();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    clCSPartsNamco() {
        state = 0;
        t = 0.0f;
        palette = 0;
        if (isEnglishVersion() == 1) {
            TEXLoadPalette_Retry(&palette, (char *)"e_at_sp_namco.tpl");
        } else {
            TEXLoadPalette_Retry(&palette, (char *)"at_sp_namco.tpl");
        }
        TEXBindPaletteEntry_RGB(palette, &texObj, 0);
    }
    int state;
    float t;
    unsigned char alpha;
    char padD[3];
    TEXPalette *palette;
    GXTexObj texObj;
    NamCamTexture tex;
};

class clCSPartsRanking : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsRanking();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    clCSPartsRanking() {
        state = 0;
        t = 0.0f;
        started = 0;
        alpha = 0.0f;
        cup = g_cupId;
        DrawManager_GetOrCreate();
    }
    int state;
    float t;
    float alpha;
    unsigned char started;
    int cup;
};

class clCSPartsTitle : public clCSSceneAttract::clTaskInterface {
public:
    virtual void Release();
    virtual ~clCSPartsTitle();
    virtual void Update();
    virtual unsigned char IsDone();
    virtual void Draw();
    clCSPartsTitle(int arg, unsigned char flag) {
        lang = Backup_GetRegion();
        state = 0;
        alpha = 0.0f;
        f10 = flag;
        timer = 0;
        duration = arg;
        on = 0;
        coinsNeeded = CreditMgr_GetCoinsNeeded(0);
        if (lang == 0) {
            sprite = new Sprite(0x138, 1, 0);
        } else {
            sprite = new Sprite(0x107, 1, 0);
        }
        if (sprite != 0) {
            sprite->layer = 1;
            SpriteAnim_SeekEnd(sprite);
        }
        Update();
    }
    int lang;
    int state;
    float alpha;
    unsigned char f10;
    int timer;
    int duration;
    unsigned char on;
    int coinsNeeded;
    Sprite *sprite;
};

class clCSPartsNamcam2 : public clCSSceneAttract::clTaskInterface {
public:
    virtual ~clCSPartsNamcam2();
    virtual void Release();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsDone();
    clCSPartsNamcam2();
    int state;
    float t;
    float scroll;
    NamCamCapture *cam;
    float alpha;
    int mode;
    unsigned char logo;
    Sprite *banner;
    Sprite *ticker;     /* the scrolling text line (region-specific sprite) */
    float width;        /* the ticker's length in pixels */
};

class clCSPartsRogo2 : public clCSSceneAttract::clTaskInterface {
public:
    virtual ~clCSPartsRogo2();
    virtual void Release();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsDone();
    clCSPartsRogo2(int which, int state);
    unsigned char done;
    Sprite *sprite;
    TextManager *text;
    int state;
    int timer;
    float alpha;
};

typedef void (*JObjHideFn)(void *, void *, int);

static inline void RaceDrawLogo(float alpha) {
    if (alpha <= 0.0f) {
        return;
    }
    {
        ResCtrl c;
        float h, w;
        w = kLogoSize[0];
        h = kLogoSize[1];
        c.mode = 2;
        c.SetSize(w, h);
        c.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
        c.Show(0.5f * w + 99.0f, 0.5f * h + 309.0f, 1.0f);
        SpriteHandle_DrawOnce(&c, 6);
    }
}

struct CourseCamAnim {
    void *vt;
    struct HSD_CObj *cobj;
    char pad8[0x3084 - 0x8];
    unsigned char reset;
    float speed;
    float frame;
};


#include "game/JObjInline.h"

static inline void CamAnim_SetFrame(CourseCamAnim *c, float f) {
    if (c->frame < 0.0f || f < 0.0f) {
        return;
    }
    c->reset = 1;
    c->frame = f;
}

static inline void CamAnim_Tick(CourseCamAnim *c) {
    if (-1.0f != c->speed) {
        if (c->reset) {
            c->reset = 0;
        } else {
            c->frame += c->speed;
        }
        HSD_CObjReqAnim(c->cobj, c->frame);
        HSD_CObjAnim(c->cobj);
    }
}

#include "game/types/CourseEnvironment.h"

#include "game/types/clShadow.h"
#include "game/BootDispatcher.h"

class clCSPartsSales2 : public clCSSceneAttract::clTaskInterface {
public:
    virtual ~clCSPartsSales2();
    virtual void Release();
    virtual void Update();
    virtual void Draw();
    virtual unsigned char IsDone();
    clCSPartsSales2(unsigned char card, int mode);
    int started;
    int mode;
    int timer;
    unsigned char done;
    unsigned char cardOn;
    char pad12[2];
    int cardSlot;
    int scriptIdx;
    CourseEnvironment *env;
    clShadow *camera;
    HsdObj *lights;
    RaceCam *objs[21];
    LObjList *lists[21];
    clNormal3D *models[21];
    KartDriver *drivers[11];
    TornadoEffect *effects[11];
    float mtx[11][3][4];
    unsigned char active[11];
    char pad397;
    RaceUV uv[11];
    void *sprites[48];
    int spriteOn[48];
    unsigned int stream;
    clCSModel *coin;
    AttractScriptEntry *script;
    int scriptCount;
};

static inline void LoadCam_(clCSPartsSales2 *self, int mode, const char *path) {
    /* objs[mode], through a pointer moved by mode words */
    clCSPartsSales2 *slot = (clCSPartsSales2 *)((char *)self + mode * 4);
    if (slot->objs[0] == 0) {
        slot->objs[0] = (RaceCam *)new clACamera(path);
        if (slot->objs[0] != 0) {
            ((clACamera *)slot->objs[0])->Start(0.0f, 1.0f);
        }
        if (slot->objs[0] != 0) {
            ((clACamera *)slot->objs[0])->Tick(-1.0f);
        }
    }
}

#include "game/types/TaEntry.h"

static inline void TaDrawTitle(void *db, TaEntry *e, float x, float y) {
    if (db != 0) {
        const char *name = get_title_name((clRankLog *)db, e->title, e->titleCount, e->chara, 0);
        if (name != 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1Scaled(0, x, y, 0.9f, 1.0f, name);
            } else {
                Draw2D_TextF1Scaled(0, x, y, 0.8f, 1.0f, name);
            }
        }
    }
}



inline VObjPair::VObjPair() {
    int k;
    a = new clCSModel((void *)"cream_l.dat", 0);
    b = new clCSModel((void *)"eff_plate_cream_s.dat", 0);
    started = 0;
    mode = 0;
    t = 0.0f;
    for (k = 0; k < 5; k++) {
        on[k] = 1;
        pos[k].x = ((const PairPos *)kPairPositions)[k].x;
        pos[k].y = ((const PairPos *)kPairPositions)[k].y;
        vel[k] = 0.0f;
    }
    aOn = 1;
    aPos.x = kPairPos.x;
    aPos.y = kPairPos.y;
    aVel = 0.0f;
}

inline void VObjPair::Update() {
    if (!started) {
        started = 1;
    } else {
        t += 1.0f;
    }
    if (mode == 1) {
        int i;
        for (i = 0; i < 5; i++) {
            if (on[i]) {
                if (t < kPairStartTimes[i]) {
                    scale[i].x = 0.0f;
                    scale[i].y = 0.0f;
                } else if (t < kPairStartTimes[i] + 10.0f) {
                    float s = 0.03f * Saturate_Double((t - kPairStartTimes[i]) / 3.0f, 0.0f, 1.0f);
                    scale[i].x = s;
                    scale[i].y = s;
                } else {
                    vel[i] += 0.8f;
                    pos[i].y += vel[i];
                }
                if (pos[i].y > 500.0f) {
                    on[i] = 0;
                }
            }
        }
        if (aOn) {
            if (t < 10.0f) {
                float s = 0.055f * Saturate_Double(t / 3.0f, 0.0f, 1.0f);
                aScale.x = s;
                aScale.y = s;
            } else {
                aVel += 0.5f;
                aPos.y += aVel;
                aScale.y += 0.001f;
            }
            if (aPos.y > 500.0f) {
                aOn = 0;
            }
        }
    }
}

static inline float (*JObjGetMtxPtr(HSD_JObj *j))[4] {
    HSD_JObjSetupMatrix(j);
    return j->mtx;
}


static inline void CourseScene_UpdateJoints(clCSPartsSales *self) {
    int i;
    for (i = 0; i < 6; i++) {
        self->jobjs[i] = ResolveJointByName(self->scene, ((char **)g_opDemoJointNames)[i]);
        if (self->jobjs[i] != 0) {
            PSMTXCopy(JObjGetMtxPtr(self->jobjs[i]), self->mtx[i]);
            if (self->hidden[i]) {
                TornadoEffect_ResumeTireEffect(self->effects[i], 0.0f);
                self->hidden[i] = 0;
            }
        } else if (!self->hidden[i]) {
            self->mtx[i][1][3] = -800.0f;
            TornadoEffect_SuppressTireEffect(self->effects[i]);
            self->hidden[i] = 1;
        }
    }
}


static inline void VObjD_SetMtx(clCSPartsKart *o, const float (*m)[4]) {
    PSMTXCopy(m, o->mtx);
    o->pos[0] = o->mtx[0][3];
    o->pos[1] = o->mtx[1][3];
    o->pos[2] = o->mtx[2][3];
}

#define SPR ((SprScene *)this->cache)

/* An unscaled, unrotated, untinted layer-0 sprite of clCSPartsExplain. */
#define COURSE_DRAW(id, flags, x, y, a) \
    this->cache->Draw(0, id, flags, x, y, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, a)

extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsExplain_Create(void);
extern "C" clNormal3D *SceneCache_AcquireNormal(SprScene *set, int id);
extern "C" void *SceneCache_AcquireModel(SprScene *set, int id);
extern "C" void *SceneCache_AcquireACamera(SprScene *set, int id);
extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int a);
extern "C" void clCSSceneAttract_DebugPrint(void);
extern "C" void *clCSSceneAttract_Create(void);
extern "C" void RaceScene_ReleasePart(clCSPartsSales2 *self, int part, int arg);
extern "C" void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h);

inline SprInst::~SprInst() {}

inline void clCSPartsNamcam::Draw() {
    SpriteHandle_DrawSingleLayer(0);
    if (cam != 0) {
        FlashFadeOverlay_Draw(cam, 145.0f, 20.0f, 465.0f, 260.0f, (float)g_backupData.namCamOffsetX, (float)g_backupData.namCamOffsetY);
    }
    SpriteHandle_DrawSingleLayer(1);
    if (alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
}
inline unsigned char clCSPartsNamcam::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsNamcam::Update() {
    float x;
    float y1;
    float y2;
    float u;
    float fade;
    NamCamCapture *cam;
    unsigned int info[3]; /* THPDecGetInfo writes a 12-byte descriptor. */
    void *handle;

    if (state == STATE_DONE) {
        return;
    }
    if (scroll <= 149.0f) {
        x = 317.0f - 438.0f * (scroll / 149.0f);
    } else {
        x = 758.0f - 438.0f * ((scroll - 150.0f) / 149.0f);
    }
    u = scroll / 299.0f;
    y1 = 758.0f - 879.0f * u;
    y2 = 876.0f - 1120.0f * u;
    if (japanese == 1) {
        Draw2D_Sprite(0, 320.0f, 240.0f, 0x72, 0);
        Draw2D_Sprite(0, x, 95.0f, 0x71, 1);
        Draw2D_Sprite(0, y1, 288.0f, 0x71, 1);
        Draw2D_SpriteRotated(0, y2, 411.0f, -1.570796f, 0x70, 0);
    } else {
        Draw2D_Sprite(0, 320.0f, 240.0f, 0x9, 0);
        Draw2D_Sprite(0, x, 95.0f, 0x8, 1);
        Draw2D_Sprite(0, y1, 288.0f, 0x8, 1);
        Draw2D_SpriteRotated(0, y2, 411.0f, -1.570796f, 0x7, 0);
    }
    Draw2D_SpriteScaled(1, 320.0f, 144.0f, 0.75f, 0.75f, 0x55C, 0);
    if (noCam) {
        Draw2D_Sprite(1, 320.0f, 160.0f, 0x50D, 0);
    }
    cam = this->cam;
    if (cam != 0 && CameraAvailable_Get() && cam->active) {
        if (NamCam_PollImage(&handle, 0) == 1) {
            NamCam_LoadImage(handle, cam->tex, info);
            cam->ready = 1;
        }
    }
    scroll += 1.0f;
    if (scroll >= 300.0f) {
        scroll = 0.0f;
    }
    fade = g_attractFadeFrames;
    switch (state) {
    case 0:
        t += 1.0f;
        if (t < fade) {
            alpha = Saturate_Double(1.0f - t / fade, 0.0f, 1.0f);
        } else {
            alpha = 0.0f;
        }
        if (t >= 600.0f) {
            SetSyncTarget(5);
            state = 1;
            t = 0.0f;
        }
        break;
    case 1:
        alpha = 0.0f;
        if (PcbSync_AllKartsInValidSelectState()) {
            state = 2;
            t = 0.0f;
        }
        break;
    case 2:
        t += 1.0f;
        alpha = Saturate_Double(t / fade, 0.0f, 1.0f);
        if (t >= fade) {
            state = STATE_DONE;
        }
        break;
    }
}
inline clCSPartsNamcam::~clCSPartsNamcam() {
    if (cam != 0) {
        cam->Stop();
        delete cam;
    }
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}
inline void clCSPartsNamcam::Release() {
    delete this;
}
inline void clCSPartsExplain::Draw() {
    if (this->active && this->cam != 0) {
    if (this->cam->Ready()) {
        int j;
        LObjList_ApplyForCObj(this->lobjs);
        this->cam->DebugFlush();
        clDrawMan_Buckets_Reset(DrawManager_Get());
        Object_RenderJObjTree(this->stage, 7);
        for (j = 0; j < 2; j++) {
            if (this->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(this->jobjs[j], 0x10);
                KartItem_DispatchEffectRenderByState(this->objs[j]->effect);
                HSD_JObjDispAll(this->jobjs[j], 0, 7, 0);
                KartItem_EndRenderOverride(this->objs[j]->effect);
                TornadoEffect_SubmitRender(this->objs[j]->effect);
                HSD_JObjSetFlagsAll(this->jobjs[j], 0x10);
            }
        }
        Object_RenderJObjTree(this->scene, 7);
        Scene_DrawItemsAndFlush();
        if (this->t < 300.0f) {
            clItemBoxManager_Draw(SINGLETON_INSTANCE(g_itemBoxManager));
        }
        if (this->t >= 600.0f) {
            CoinRows_DrawTimed();
        }
        if (this->t >= 300.0f && this->t < 600.0f) {
            ((HomingMarker *)this->marker)->Draw();
        }
        this->cam->Render();
    }
    this->cache->FlushAll();
    if (this->alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * this->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
    }
}
inline unsigned char clCSPartsExplain::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsExplain::Update() {
    int i;
    unsigned int n;
    HSD_JObj *jobj;
    float t;
    float fade;
    float s;

    if (this->state == STATE_DONE) {
        return;
    }
    if (!this->active) {
        this->active = 1;
    }
    if (this->t < 300.0f) {
        this->phase = 10;
        this->phaseT = this->t;
    } else if (this->t < 600.0f) {
        this->phase = 11;
        this->phaseT = this->t - 300.0f;
    } else {
        this->phase = 12;
        this->phaseT = this->t - 600.0f;
        if (this->phaseT >= 300.0f) {
            this->phaseT = 299.0f;
        }
    }
    this->cam = (clACamera *)SceneCache_AcquireACamera(this->cache, this->phase);
    this->lobjs = (LObjList *)SceneCache_AcquireModel(this->cache, this->phase);
    this->scene = SceneCache_AcquireNormal(this->cache, this->phase);

    if (this->cam != 0) {
        CamAnim_SetFrame((CourseCamAnim *)this->cam, this->phaseT);
        CamAnim_Tick((CourseCamAnim *)this->cam);
    }
    if (this->scene != 0) {
        this->scene->SetAnimFrame(this->phaseT);
        clNormal3D_Exec(this->scene);
    }
    SetCourseScene3D(this->cam);

    for (i = 0; i < 2; i++) {
        ItemEffectBus_SnapshotAndFullReset(this->objs[i]->robj->itemBus);
        this->jobjs[i] = ResolveJointByName(this->scene, (char *)g_dkDemoJointNames[i]);
        jobj = this->jobjs[i];
        if (jobj != 0) {
            HSD_JObjSetupMatrix(jobj);
            VObjD_SetMtx(this->objs[i], jobj->mtx);
            if (this->hidden[i]) {
                TornadoEffect_ResumeTireEffect(this->objs[i]->effect, 0.0f);
                TornadoEffect_ResetTireStrength(this->objs[i]->effect, 0.0f, 1.0f);
                this->hidden[i] = 0;
            }
        } else if (!this->hidden[i]) {
            float m[3][4];
            PSMTXTrans(m, 0.0f, -800.0f, 0.0f);
            VObjD_SetMtx(this->objs[i], m);
            TornadoEffect_SuppressTireEffect(this->objs[i]->effect);
            this->hidden[i] = 1;
        }
        RenderObj_ItemStateMachine_Timed(this->objs[i]->robj, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(this->objs[i]->effect, 0);
        ItemEffectBus_TickTornadoCooldown(this->objs[i]->robj->itemBus);
    }

    t = this->t;
    if (t >= 300.0f && t < 600.0f) {
        if (300.0f == t) {
            ((HomingMarker *)this->marker)->SetTarget(this->objs[1]->robj);
            ((HomingMarker *)this->marker)->Start();
        }
        if (550.0f == this->t) {
            ((HomingMarker *)this->marker)->Stop();
        }
        ((HomingMarker *)this->marker)->Update();
    }

    t = this->t;
    if (t >= 70.0f && t < 230.0f) {
        if (t < 100.0f) {
            fade = (t - 70.0f) / 30.0f;
        } else if (t >= 200.0f) {
            fade = 1.0f - (t - 200.0f) / 30.0f;
        } else {
            fade = 1.0f;
        }
        s = LUT_Sin12Bit(4.5f * (t - 70.0f));
        if (s < 0.0f) {
            s = -s;
        }
        if (this->mode == 1) {
            COURSE_DRAW(0x46, 0, 169.5f, 121.5f, fade);
            COURSE_DRAW(0x47, 0, 208.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 240.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 272.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 304.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 336.0f, 129.5f, fade);
            COURSE_DRAW(0x48, 0, 372.0f, 129.5f, fade);
            COURSE_DRAW(0x44, 0, 272.0f, 132.0f, fade);
            COURSE_DRAW(0x49, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(0x4A, 1, 313.0f, 239.0f, fade * s);
        } else {
            COURSE_DRAW(0x1C, 0, 169.5f, 121.5f, fade);
            COURSE_DRAW(0x1D, 0, 208.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 240.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 272.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 304.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 336.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 368.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 400.0f, 129.5f, fade);
            COURSE_DRAW(0x1E, 0, 436.0f, 129.5f, fade);
            COURSE_DRAW(0x1A, 0, 310.0f, 132.0f, fade);
            COURSE_DRAW(0x1F, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(0x20, 1, 313.0f, 239.0f, fade * s);
        }
    }

    t = this->t;
    if (t >= 370.0f && t < 530.0f) {
        if (t < 400.0f) {
            fade = (t - 370.0f) / 30.0f;
        } else if (t >= 500.0f) {
            fade = 1.0f - (t - 500.0f) / 30.0f;
        } else {
            fade = 1.0f;
        }
        n = (unsigned int)(t - 370.0f) % 9;
        if (n >= 5) {
            n = 9 - n;
        }
        if (this->mode == 1) {
            COURSE_DRAW(0x46, 0, 169.5f, 111.5f, fade);
            COURSE_DRAW(0x47, 0, 208.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 240.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 272.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 304.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 336.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 368.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 400.0f, 119.5f, fade);
            COURSE_DRAW(0x47, 0, 432.0f, 119.5f, fade);
            COURSE_DRAW(0x48, 0, 468.0f, 119.5f, fade);
            COURSE_DRAW(0x45, 0, 364.0f, 122.0f, fade);
            COURSE_DRAW(n + 0x3E, 0, 213.0f, 121.0f, fade);
        } else {
            COURSE_DRAW(0x1C, 0, 169.5f, 111.5f, fade);
            COURSE_DRAW(0x1D, 0, 208.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 240.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 272.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 304.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 336.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 368.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 400.0f, 119.5f, fade);
            COURSE_DRAW(0x1D, 0, 432.0f, 119.5f, fade);
            COURSE_DRAW(0x1E, 0, 468.0f, 119.5f, fade);
            COURSE_DRAW(0x1B, 0, 364.0f, 122.0f, fade);
            COURSE_DRAW(n + 0x14, 0, 213.0f, 121.0f, fade);
        }
    }

    t = this->t;
    if (t >= 670.0f && t < 830.0f) {
        if (t < 700.0f) {
            fade = (t - 670.0f) / 30.0f;
        } else if (t >= 800.0f) {
            fade = 1.0f - (t - 800.0f) / 30.0f;
        } else {
            fade = 1.0f;
        }
        s = LUT_Sin12Bit(4.5f * (t - 670.0f));
        if (s < 0.0f) {
            s = -s;
        }
        if (this->mode == 1) {
            COURSE_DRAW(0x46, 0, 209.5f, 121.5f, fade);
            COURSE_DRAW(0x47, 0, 248.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 280.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 312.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 344.0f, 129.5f, fade);
            COURSE_DRAW(0x47, 0, 376.0f, 129.5f, fade);
            COURSE_DRAW(0x48, 0, 412.0f, 129.5f, fade);
            COURSE_DRAW(0x43, 0, 312.5f, 132.0f, fade);
            COURSE_DRAW(0x49, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(0x4A, 1, 313.0f, 239.0f, fade * s);
        } else {
            COURSE_DRAW(0x1C, 0, 209.5f, 121.5f, fade);
            COURSE_DRAW(0x1D, 0, 248.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 280.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 312.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 344.0f, 129.5f, fade);
            COURSE_DRAW(0x1D, 0, 376.0f, 129.5f, fade);
            COURSE_DRAW(0x1E, 0, 412.0f, 129.5f, fade);
            COURSE_DRAW(0x19, 0, 313.0f, 132.0f, fade);
            COURSE_DRAW(0x1F, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(0x20, 1, 313.0f, 239.0f, fade * s);
        }
    }

    if (this->mode == 1) {
        COURSE_DRAW(0x4B, 0, 506.0f, 400.0f, 1.0f);
        if (this->blink >= 30.0f) {
            COURSE_DRAW(0x4C, 0, 532.0f, 401.0f, 1.0f);
        }
    } else if (this->blink < 30.0f) {
        COURSE_DRAW(0x21, 0, 533.5f, 400.0f, 1.0f);
    } else {
        COURSE_DRAW(0x22, 0, 533.5f, 400.0f, 1.0f);
    }
    if ((this->blink += 1.0f) >= 60.0f) {
        this->blink = 0.0f;
    }

    if (this->t < 300.0f) {
        clItemBoxManager_Update(SINGLETON_INSTANCE(g_itemBoxManager));
    }
    if (this->t >= 600.0f) {
        CoinSystem_TimedUpdate();
    }
    {
        Vec eye;
        Vec target;
        this->cam->GetEyePosition(&eye);
        this->cam->GetInterest(&target);
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
    }
    GXDrawDone();
    this->cache->ReleaseUnused();
    {
        const float fadeLen = g_attractFadeFrames;
        if (this->t < fadeLen) {
            this->alpha = Saturate_Double(1.0f - this->t / fadeLen, 0.0f, 1.0f);
        } else if (this->t > 900.0f - fadeLen) {
            this->alpha = Saturate_Double((this->t - (900.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
        } else {
            this->alpha = 0.0f;
        }
    }
    this->t += 1.0f;
    if (this->t >= 900.0f) {
        this->state = STATE_DONE;
    }
}
inline clCSPartsExplain::~clCSPartsExplain() {
    int i;
    SetCourseScene3D(0);
    __dt__12HomingMarkerFv(this->marker, 1);
    for (i = 0; i < 2; i++) {
        delete this->objs[i];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    if (this->stage != 0) {
        Object_DtorWithGXSync(this->stage, 1);
    }
    delete this->cache;
    delete g_itemBoxManager;
    g_itemBoxManager = 0;
    CoinSystem_Shutdown();
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
inline void clCSPartsExplain::Release() {
    delete this;
}
inline int clCSPartsKart::Respond(float *a, float *b, float *c) {
    *a = mtx[0][2];
    *b = mtx[1][2];
    *c = mtx[2][2];
    return 1;
}
inline clCSPartsKart::~clCSPartsKart() {
    delete effect;
    delete robj;
}
inline void clCSPartsSales::Draw() {
    if (this->active && this->cam->Ready()) {
        int j;
        LObjList_ApplyForCObj(this->lobjs);
        this->cam->DebugFlush();
        clDrawMan_Buckets_Reset(DrawManager_Get());
        Object_RenderJObjTree(this->stage, 7);
        for (j = 0; j < 6; j++) {
            if (this->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(this->jobjs[j], 0x10);
                KartItem_DispatchEffectRenderByState(this->effects[j]);
                HSD_JObjDispAll(this->jobjs[j], 0, 7, 0);
                KartItem_EndRenderOverride(this->effects[j]);
                TornadoEffect_SubmitRender(this->effects[j]);
                HSD_JObjSetFlagsAll(this->jobjs[j], 0x10);
            }
        }
        Object_RenderJObjTree(this->scene, 7);
        Scene_DrawItemsAndFlush();
        if (this->flare != 0) {
            this->flare->Draw();
        }
        this->cam->Render();
    }
    if (this->confettiOn) {
        this->confetti->Draw();
    }
    SpriteHandle_DrawSingleLayer(0);
    this->list->FlushAll();
    if (this->pair != 0) {
        this->pair->Draw();
    }
    if (this->alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * this->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
}
inline unsigned char clCSPartsSales::IsDone() {
    return state == STATE_DONE;
}
/* push_back, written out: list<SprInst>::push_back is only instantiated
 * after Draw is compiled, too late to be expanded in it. */
static inline void SprList_PushBack(std::list<SprInst> *l, SprInst *h) {
    l->insert(l->end(), *h);
}

inline void SprScene::Draw(unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a) {
    float hw;
    float hh;
    void *res;
    SprEntry *e;

    if (layer >= 2) {
        return;
    }
    if (id >= 80) {
        return;
    }
    hw = sx * (0.5f * g_attractSprites[id].w);
    hh = sy * (0.5f * g_attractSprites[id].h);
    if (rot != 0.0f) {
        float s = LookupSin(rot);
        float c = LookupCos(rot);
        float t = hw;
        if (s < 0.0f) {
            s = -s;
        }
        if (c < 0.0f) {
            c = -c;
        }
        hw = hw * c + hh * s;
        hh = t * s + hh * c;
    }
    /* original code tests x + hw twice (probable typo for y + hh); the target compares it twice */
    if (x - hw > 640.0f || x + hw < 0.0f || y - hh > 480.0f || x + hw < 0.0f) {
        return;
    }
    e = (SprEntry *)&g_attractSprites[id];
    res = SprCache_Get(&cache, e->key);
    if (res == 0) {
        return;
    }
    SprInst inst(res);
    ((TPLHolder *)res)->InitSprite((G2DSprite *)&inst.d);
    ((TPLHolder *)inst.res)->SelectTexture((G2DSprite *)&inst.d, 0);
    ((G2DSprite *)&inst.d)->SetRect((G2DRect *)&e->x, 0, 0);
    ((G2DSprite *)&inst.d)->SetPos(x, y, 1.0f);
    ((G2DSprite *)&inst.d)->SetScale(sx, sy);
    ((G2DSprite *)&inst.d)->SetAngle(rot);
    ((G2DSprite *)&inst.d)->SetRGBA((int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b), (int)(255.0f * a));
    if (flags & 1) {
        ((G2DSprite *)&inst.d)->SetBlend(4, 1);
    }
    if (flags & 2) {
        inst.d.f2C = 1;
    }
    SprList_PushBack(&layers[layer], &inst);
}
inline void clCSPartsSales::Update() {
    int i;
    unsigned int n;

    if (this->state == STATE_DONE) {
        return;
    }
    if (!this->bgmOn) {
        if (ClSound_PlayBgmStream(BGM_DEMO, 0)) {
            this->bgmOn = 1;
        }
    }
    if (!this->active) {
        this->active = 1;
        this->keyIdx = 0;
        this->keyT = 0.0f;
    } else {
        this->keyT += 1.0f;
    }
    if (this->keyT >= g_salesCameraKeys[this->keyIdx].time) {
        if (this->keyIdx == 9) {
            this->keyT = g_salesCameraKeys[this->keyIdx].time - 1.0f;
        } else {
            this->keyIdx++;
            this->keyT = 0.0f;
        }
    }
    this->cam = (clACamera *)SceneCache_AcquireACamera(this->list, g_salesCameraKeys[this->keyIdx].id);
    this->lobjs = (LObjList *)SceneCache_AcquireModel(this->list, g_salesCameraKeys[this->keyIdx].id);
    this->scene = SceneCache_AcquireNormal(this->list, g_salesCameraKeys[this->keyIdx].id);
    if (this->cam != 0) {
        CamAnim_SetFrame((CourseCamAnim *)this->cam, this->keyT);
        CamAnim_Tick((CourseCamAnim *)this->cam);
    }
    if (this->scene != 0) {
        this->scene->SetAnimFrame(this->keyT);
        clNormal3D_Exec(this->scene);
    }
    SetCourseScene3D(this->cam);
    CourseScene_UpdateJoints(this);
    for (n = 0; n < 6; n++) {
        ItemEffectBus_SnapshotAndFullReset(this->drivers[n]->itemBus);
    }
    for (i = 0;; i++) {
        if (kDemoItemEvents[i].time < 0.0f) {
            break;
        }
            if (this->t == kDemoItemEvents[i].time) {
                if (kDemoItemEvents[i].set) {
                    ItemEffectBus_ApplyItemEventSet(this->drivers[kDemoItemEvents[i].kart]->itemBus, kDemoItemEvents[i].item, 1);
                    TornadoEffect_SetSecondaryItemVisual(this->effects[kDemoItemEvents[i].kart], kDemoItemEvents[i].item, 1);
                    if (kDemoItemEvents[i].item == 50) {
                        this->drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 0.20943947f;
                    }
                } else {
                    ItemEffectBus_ApplyItemEventClear(this->drivers[kDemoItemEvents[i].kart]->itemBus, kDemoItemEvents[i].item);
                    TornadoEffect_ClearItemVisual(this->effects[kDemoItemEvents[i].kart], kDemoItemEvents[i].item);
                    if (kDemoItemEvents[i].item == 50) {
                        this->drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 0.0f;
                    }
                }
            }
    }
    if (1080.0f == this->t) {
        TornadoEffect_SuppressTireEffect(this->effects[2]);
        TornadoEffect_SuppressTireEffect(this->effects[4]);
        TornadoEffect_SuppressTireEffect(this->effects[5]);
    }
    if (1234.0f == this->t) {
        TornadoEffect_ResumeTireEffect(this->effects[2], 1.0f);
    }
    if (1243.0f == this->t) {
        TornadoEffect_ResumeTireEffect(this->effects[5], 1.0f);
    }
    if (1270.0f == this->t) {
        TornadoEffect_ResumeTireEffect(this->effects[4], 1.0f);
    }
    if (1560.0f == this->t) {
        this->color = 16;
        TornadoEffect_ResetTireStrength(this->effects[3], 1.0f, 1.0f);
        TornadoEffect_ResetTireStrength(this->effects[0], 1.0f, 1.0f);
    }
    for (i = 0; i < 6; i++) {
        RenderObj_ItemStateMachine_Timed(this->drivers[i], 0, 0.0f, 0.0f);
        TornadoEffect_Tick(this->effects[i], 0);
        if (this->jobjs[i] != 0) {
            TornadoEffect_SetTerrainTypes(this->effects[i], this->color, this->color);
        } else {
            TornadoEffect_SetTerrainTypes(this->effects[i], 0, 0);
        }
    }
    for (n = 0; n < 6; n++) {
        ItemEffectBus_TickTornadoCooldown(this->drivers[n]->itemBus);
    }
    for (i = 0; this->tracks[i].keys != 0; i++) {
        CourseSprKey *k = this->tracks[i].keys;
        if (!(this->t < k[0].time)) {
            int id = this->tracks[i].id;
            int flags = this->tracks[i].flags;
            int j;
            for (j = 1;; j++) {
                if (k[j].time < 0.0f) {
                    break;
                }
                if (!(this->t > k[j].time)) {
                    CourseSprKey *b = &k[j];
                    CourseSprKey *a = b - 1;
                    float f = (this->t - a->time) / (b->time - a->time);
                    this->list->Draw(0, id, flags,
                                f * (b->x - a->x) + a->x, f * (b->y - a->y) + a->y,
                                f * (b->sx - a->sx) + a->sx, f * (b->sy - a->sy) + a->sy,
                                f * (b->rot - a->rot) + a->rot, f * (b->r - a->r) + a->r,
                                f * (b->g - a->g) + a->g, f * (b->b - a->b) + a->b,
                                f * (b->a - a->a) + a->a);
                    break;
                }
            }
        }
    }
    if (this->flare != 0) {
        this->flare->vC();
    }
    if (this->t >= 440.0f && this->t <= 539.0f) {
        this->confettiOn = 1;
    } else {
        this->confettiOn = 0;
    }
    if (this->confettiOn) {
        this->confetti->Update();
    }
    if (this->t >= 1710.0f) {
        if (this->pair == 0) {
            this->pair = new VObjPair;
        }
        if (this->pair != 0) {
            if (this->pair->mode == 0) {
                this->pair->mode = 1;
            }
            this->pair->Update();
        }
    }
    if (this->t >= 1715.0f) {
        float a = Saturate_Double((this->t - 1715.0f) / 5.0f, 0.0f, 1.0f);
        switch (this->variant) {
        case 1:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x55, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x56, 0);
            break;
        case 2:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x3A9, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x3AA, 0);
            break;
        default:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x9C6, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x9C8, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 130.0f, 1.0f, 1.0f, 1.0f, a, 0x582, 0);
            break;
        }
        TexMgr_SetPos(this->arr, 280.0f, 16.0f);
        TexMgr_SetScale(this->arr, 1.0f, 1.0f);
        TextRenderer_Draw(TextRenderer_GetInstance(), this->arr, 0);
        TexMgr_SetPos(&this->arr[1], 280.0f, 32.0f);
        TexMgr_SetScale(&this->arr[1], 1.0f, 1.0f);
        TextRenderer_Draw(TextRenderer_GetInstance(), &this->arr[1], 0);
    }
    {
        Vec eye;
        Vec target;
        this->cam->GetEyePosition(&eye);
        this->cam->GetInterest(&target);
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
    }
    GXDrawDone();
    this->list->ReleaseUnused();
    this->t += 1.0f;
    {
        const float fadeLen = g_attractFadeFrames;
        if (this->t > 2100.0f - fadeLen) {
            this->alpha = Saturate_Double((this->t - (2100.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
        } else {
            this->alpha = 0.0f;
        }
    }
    if (this->t >= 2100.0f) {
        this->state = STATE_DONE;
    }
}
inline void SprScene::FreeScenes() {
    while (scenes.size() != 0) {
        SceneCacheEntry &n = *scenes.begin();
        void *obj = n.obj;
        if (obj != 0) {
            switch (n.key >> 29) {
            case 0:
                Object_DtorWithGXSync(obj, 1);
                break;
            case 1:
                delete (VObj *)obj;
                break;
            case 2:
                delete (VObj *)obj;
                break;
            case 3:
                delete (LObjList *)obj;
                break;
            default:
                MemoryManager_TimedFree(obj);
                break;
            }
        }
        scenes.erase(scenes.begin());
    }
}
inline SprScene::~SprScene() {
    ClearLayers();
    FreeSprites();
    FreeScenes();
}
inline clCSPartsSales::~clCSPartsSales() {
    int i;
    SetCourseScene3D(0);
    if (clStream_IsPlaying(BGM_DEMO)) {
        clStream_stop(BGM_DEMO);
    }
    for (i = 0; i < 6; i++) {
        delete this->effects[i];
        delete this->drivers[i];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    if (this->stage != 0) {
        Object_DtorWithGXSync(this->stage, 1);
    }
    if (this->flare != 0) {
        delete this->flare;
    }
    if (this->confetti != 0) {
        delete this->confetti;
    }
    if (this->pair != 0) {
        delete this->pair;
    }
    delete this->list;
    delete[] this->arr;
    this->arr = 0;
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
inline void clCSPartsSales::Release() {
    delete this;
}
/* The menu input singleton (clMenuInput.cpp). The unit sees it with its
 * inline destructors and emits weak tables for it, which the linker drops
 * (zero-filled in place, as in the target). Where they sit is the order the
 * class is first referenced in the generated code: after clCSPartsSales and
 * before clCSPartsNintendo, so from clCSSceneAttract::Draw. The two deletes
 * in the constructors go through VObj and must not reference it first; the
 * reference in Draw has no code (fakematch, see docs/notes/rtti_classes.md). */
#include "game/types/clMenuInput.h"
extern VObj *g_pInputState;
static inline void DropMenuInput(int drop) {
    if (drop) {
        delete (clMenuInput *)g_pInputState;
    }
}
inline void clCSPartsNintendo::Draw() {
    float proj[4][4];
    float view[3][4];

    NamCamTexture_ctor(&tex);
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = kNintendoCamEye;
    Vec up = kNintendoCamUp;
    Vec target = kNintendoCamTarget;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_DECAL);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXColor color = kNintendoLogoColor;
    color.a = alpha;
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        float left = 117.0f;
        float top = 154.0f;
        float right = 493.0f;
        float bottom = 258.0f;
        float u0 = 0.0f;
        float u1 = 1.0f;
        GXPosition2f32(left, top);
        GXTexCoord2f32(u0, u0);
        GXPosition2f32(right, top);
        GXTexCoord2f32(u1, u0);
        GXPosition2f32(right, bottom);
        GXTexCoord2f32(u1, u1);
        GXPosition2f32(left, bottom);
        GXTexCoord2f32(u0, u1);
    }
    NamCamTexture_Restore(&tex);
}
inline unsigned char clCSPartsNintendo::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsNintendo::Update() {
    if (state != STATE_DONE) {
        if (t < 30.0f) {
            alpha = 255.0f * Saturate_Double(t / 30.0f, 0.0f, 1.0f);
        } else if (t >= 90.0f) {
            alpha = 255.0f * (1.0f - Saturate_Double((t - 90.0f) / 28.0f, 0.0f, 1.0f));
        } else {
            alpha = 0xFF;
        }
        t += 1.0f;
        if (t >= 120.0f) {
            state = STATE_DONE;
        }
    }
}
inline clCSPartsNintendo::~clCSPartsNintendo() {
    if (palette != 0) {
        TEXReleasePalette(&palette);
    }
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}
inline void clCSPartsNintendo::Release() {
    delete this;
}
inline void clCSPartsNamco::Draw() {
    float proj[4][4];
    float view[3][4];

    NamCamTexture_ctor(&tex);
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = kNamcoCamEye;
    Vec up = kNamcoCamUp;
    Vec target = kNamcoCamTarget;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_DECAL);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXColor color = kNamcoLogoColor;
    color.a = alpha;
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    {
        float left = 117.0f;
        float top = 154.0f;
        float right = 493.0f;
        float bottom = 258.0f;
        float u0 = 0.0f;
        float u1 = 1.0f;
        GXPosition2f32(left, top);
        GXTexCoord2f32(u0, u0);
        GXPosition2f32(right, top);
        GXTexCoord2f32(u1, u0);
        GXPosition2f32(right, bottom);
        GXTexCoord2f32(u1, u1);
        GXPosition2f32(left, bottom);
        GXTexCoord2f32(u0, u1);
    }
    NamCamTexture_ctor(&tex);
}
inline unsigned char clCSPartsNamco::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsNamco::Update() {
    if (state != STATE_DONE) {
        if (t < 30.0f) {
            alpha = 255.0f * Saturate_Double(t / 30.0f, 0.0f, 1.0f);
        } else if (t >= 90.0f) {
            alpha = 255.0f * (1.0f - Saturate_Double((t - 90.0f) / 28.0f, 0.0f, 1.0f));
        } else {
            alpha = 0xFF;
        }
        t += 1.0f;
        if (t >= 120.0f) {
            state = STATE_DONE;
        }
    }
}
inline clCSPartsNamco::~clCSPartsNamco() {
    if (palette != 0) {
        TEXReleasePalette(&palette);
    }
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    Frame_SetClearColor(0, 0, 0, 0xFF);
}
inline void clCSPartsNamco::Release() {
    delete this;
}
inline void clCSPartsRanking::Draw() {
    if (started) {
        SpriteHandle_DrawSingleLayer(0);
        if (alpha > 0.0f) {
            DrawColoredQuad(0, 0, 0, (int)(255.0f * alpha), 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
}
inline unsigned char clCSPartsRanking::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsRanking::Update() {
    float fade;
    float now;
    int i;
    const char *name;
    void *db; /* the title tracker; as a clRankLog * the target's extra copy (mr r30,r0) after the null check goes away */
    int course;
    float slideL;
    float slideR;
    float sx;
    int idL;
    int idR;
    float time;
    TaEntry *e;
    if (state == STATE_DONE) {
        return;
    }
    course = cup - 1;
    db = SINGLETON_INSTANCE(g_rankLog);
    slideL = 0.0f;
    slideR = slideL;
    if (t < 30.0f) {
        slideL = -640.0f + 640.0f * (t / 30.0f);
        slideR = 640.0f - 640.0f * (t / 30.0f);
    }
    idL = -1;
    idR = -1;
    switch (cup) {
    case 1:
        sx = 244.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    case 2:
        sx = 244.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    case 3:
        sx = 276.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    case 4:
        sx = 256.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    case 5:
        sx = 260.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    case 6:
        sx = 296.0f;
        idL = 0x1D62;
        idR = 0x1D62;
        break;
    }
    Draw2D_Sprite(0, 256.0f, 240.0f, idL, 0);
    Draw2D_Sprite(0, 576.0f, 240.0f, idR, 0);
    Draw2D_Sprite(0, 320.0f, 45.0f, 0x865, 0);
    Draw2D_Sprite(0, 110.0f + slideL, 60.0f, course + 0x76C, 0);
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "TIME ATTACK　RANKING");
    } else {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "タイムアタック　ランキング");
    }
    Draw2D_Sprite(0, 320.0f + slideL, 137.0f, 0x76A, 0);
    Draw2D_Sprite(0, 144.0f + slideL, 127.0f, course * 2 + 0x750, 0);
    Draw2D_Sprite(0, slideL + sx, 127.0f, 0x769, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 157.0f, 0x75C, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 214.0f, 0x75D, 0);
    Draw2D_Sprite(0, 320.0f + slideL, 317.0f, 0x76A, 0);
    Draw2D_Sprite(0, 144.0f + slideL, 307.0f, course * 2 + 0x751, 0);
    Draw2D_Sprite(0, slideL + sx, 307.0f, 0x769, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 337.0f, 0x75C, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 394.0f, 0x75D, 0);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 0, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 0, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 180.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 177.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 180.0f, Time_GetClockDigit(i, time) + 0x778, 0);
    }
    if (db != 0) {
        name = get_title_name((clRankLog *)db, e->title, e->titleCount, e->chara, 0);
        if (name != 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1Scaled(0, 422.0f + slideR, 184.0f, 0.9f, 1.0f, name);
            } else {
                Draw2D_TextF1Scaled(0, 422.0f + slideR, 184.0f, 0.8f, 1.0f, name);
            }
        }
    }

    Draw2D_WTextF1(0, 68.0f + slideR, 236.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 233.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 236.0f, Time_GetClockDigit(i, time) + 0x778, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 240.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 360.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 357.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 360.0f, Time_GetClockDigit(i, time) + 0x778, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 364.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 1);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 1);
    Draw2D_WTextF1(0, 68.0f + slideR, 416.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 412.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 416.0f, Time_GetClockDigit(i, time) + 0x778, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 420.0f);

    if (!started) {
        started = 1;
    }
    fade = g_attractFadeFrames;
    now = t;
    if (now < fade) {
        alpha = Saturate_Double(1.0f - now / fade, 0.0f, 1.0f);
    } else if (now > 300.0f - fade) {
        alpha = Saturate_Double((now - (300.0f - fade)) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
    if ((t += 1.0f) >= 300.0f) {
        state = STATE_DONE;
    }
}
inline clCSPartsRanking::~clCSPartsRanking() {
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}
inline void clCSPartsRanking::Release() {
    delete this;
}
inline void clCSPartsTitle::Draw() {
    if (on) {
        if (sprite != 0) {
            sprite->Draw();
        }
        if (lang != 0) {
            ResCtrl c;
            float w, h;
            w = kLogoSize[0];
            h = kLogoSize[1];
            c.mode = 2;
            c.SetSize(w, h);
            c.SetColor(0xFFFFFFFF);
            c.Show(0.5f * w + 98.0f, 0.5f * h + 309.0f, 1.0f);
            SpriteHandle_DrawOnce(&c, 6);
        }
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, 1.0f, 0x2AFD, 0);
        SpriteHandle_DrawAllLayersThunk2();
        SprSlot_ClearAll();
        SpriteHandle_DrawSingleLayer(0);
        if (alpha > 0.0f) {
            DrawColoredQuad(0, 0, 0, (int)(255.0f * alpha), 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
}
inline unsigned char clCSPartsTitle::IsDone() {
    return state == STATE_DONE;
}
inline clCSPartsTitle::~clCSPartsTitle() {
    if (sprite != 0) {
        delete sprite;
    }
    SpriteHandle_ResetAll();
}
inline void clCSPartsTitle::Release() {
    delete this;
}
extern "C" void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h) {
    float proj[4][4];
    float view[3][4];

    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = kTitleCamEye;
    Vec up = kTitleCamUp;
    Vec target = kTitleCamTarget;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, 0, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_NONE);
    GXColor color = {0, 0, 0, 0};
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition2f32(x, y);
    GXPosition2f32(x + w, y);
    GXPosition2f32(x + w, y + h);
    GXPosition2f32(x, y + h);
}
clCSPartsSales2::clCSPartsSales2(unsigned char card, int mode) {
    char *scripts;
    int i;

    DrawManager_GetOrCreate();
    SpriteHandle_ResetAll();
    SceneDrawList_Init();
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    switch (Backup_GetRegion()) {
    case 1:
        if (IsCardValid() == 1) {
            script = g_attractScriptExport;
            scriptCount = 0x33;
        } else {
            script = g_attractScriptNoCard;
            scriptCount = 0x2E;
        }
        break;
    case 2:
        script = g_attractScriptNoCard;
        scriptCount = 0x2E;
        break;
    default:
        script = g_attractScriptJp;
        scriptCount = 0x33;
        break;
    }
    if (mode < -1) {
        mode = -1;
    }
    if (mode > 20) {
        mode = 20;
    }
    timer = -1;
    done = 0;
    if (mode < 0) {
        started = 0;
        this->mode = 0;
    } else {
        started = 1;
        this->mode = mode;
    }
    scriptIdx = 0;
    this->cardOn = card;
    cardSlot = -1;
    env = 0;
    camera = 0;
    lights = 0;
    for (i = 0; i < 21; i++) {
        objs[i] = 0;
    }
    for (i = 0; i < 21; i++) {
        lists[i] = 0;
    }
    for (i = 0; i < 21; i++) {
        models[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        drivers[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        effects[i] = 0;
    }
    for (i = 0; i < 48; i++) {
        sprites[i] = 0;
    }
    for (i = 0; i < 48; i++) {
        spriteOn[i] = 0;
    }
    g_cupId = CUP_DN;
    g_longRoundFlag = 1;
    g_courseVariantIdx = 0;
    env = new CourseEnvironment;
    lights = (HsdObj *)HSD_LObjLoadDesc(GetCourseLightDesc());
    camera = new clShadow(1000.0f, 0.1f, 0x200, 0x200, (HSD_LObj *)lights);
    Frame_SetHook(0, camera);
    g_raceCamera = camera;
    for (i = 0; i < 11; i++) {
        drivers[i] = 0;
        effects[i] = 0;
        active[i] = 0;
        PSMTXIdentity(mtx[i]);
        uv[i].u = 0.0f;
        uv[i].v = 0.0f;
        if (g_salesKarts[i].enabled) {
            drivers[i] = new KartDriver;
            if (drivers[i] != 0) {
                KartDriver_Init(drivers[i], 0, g_salesKarts[i].character, mtx[i], i, 0, 0);
            }
            effects[i] = new TornadoEffect(0, drivers[i], 0.0f, 0.0f, g_salesKarts[i].character, 1, 0.0f);
            TornadoEffect_ResetTireStrength(effects[i], 0.0f, 1.0f);
            if (i == 0) {
                g_playerRenderObj = drivers[i];
            }
        }
    }
    for (i = 0; i < 48; i++) {
        sprites[i] = 0;
        spriteOn[i] = 0;
    }
    for (i = 0; i < 21; i++) {
        objs[i] = 0;
        lists[i] = 0;
        models[i] = 0;
    }
    RaceScene_LoadModeModel(this, this->mode);
    enum { ToonSmoke = 149, ToonSmokeS = 150 };
    FileLoader_Open(g_effectModelTable[ToonSmoke].archive);
    FileLoader_Open(g_effectModelTable[ToonSmokeS].archive);
    for (i = 0; i < scriptCount; i++) {
        AttractScriptEntry *e = &script[i];
        int type = e->type;
        if (type == 4 || (unsigned int)(type - 5) <= 2 || type == 8) {
            if (e->scene < this->mode) {
                RaceScene_ReleasePart(this, type, e->arg);
            }
        }
    }
    stream = -1;
    coin = 0;
    PreviewModel_InitLists();
}
void clCSPartsSales2::Update() {
    int i;
    Vec scissor;

    if (!this->done) {
        this->timer++;
    }
    if (g_salesPages[this->mode].time <= this->timer) {
        if (this->started == 0) {
            int next = this->mode + 1;
            if (next < 21) {
                this->mode = next;
                if (this->mode == 1) {
                    SetSyncTarget(3);
                }
                this->timer = 0;
                if (this->coin != 0) {
                    delete this->coin;
                }
                this->coin = 0;
                {
                    int k = this->mode - 1;
                    if (this->objs[k] != 0) {
                        delete this->objs[k];
                    }
                    if (this->lists[k] != 0) {
                        delete this->lists[k];
                    }
                    if (this->models[k] != 0) {
                        Object_DtorWithGXSync(this->models[k], 1);
                    }
                    this->objs[k] = 0;
                    this->lists[k] = 0;
                    this->models[k] = 0;
                }
            } else {
                this->done = 1;
            }
        } else {
            this->done = 1;
        }
    }
    {
        int st = PcbSyncTable_Ptr()[0x18];
        if (this->mode == 1 && (int)g_currentSceneState == 3) {
            if (g_pcbSyncReady && st == 2) {
                SetSyncTarget(4);
            } else if (st == 1) {
                SetSyncTarget(4);
            } else {
                return;
            }
        }
    }
    {
        int k = g_salesPages[this->mode].clearColor * 3;
        Frame_SetClearColor(kClearColors[k], kClearColors[k + 1], kClearColors[k + 2], 0);
    }
    {
        int next = this->mode + 1;
        if (next < 21 && g_salesPages[this->mode].time - 15 <= this->timer) {
            RaceScene_LoadModeModel(this, next);
        }
    }
    if (g_salesPages[this->mode].id != -1) {
        if (this->objs[this->mode] != 0) {
            CamAnim_SetFrame((CourseCamAnim *)this->objs[this->mode], (float)this->timer);
            CamAnim_Tick((CourseCamAnim *)this->objs[this->mode]);
        }
        if (this->models[this->mode] != 0) {
            this->models[this->mode]->SetAnimFrame((float)this->timer);
            clNormal3D_Exec(this->models[this->mode]);
        }
        SetCourseScene3D((clCamera *)this->objs[this->mode]);
        if (this->objs[this->mode] != 0 && this->camera != 0) {
            ((clCamera *)this->objs[this->mode])->GetInterest(&scissor);
            this->camera->SetViewport(scissor.x, scissor.y, scissor.z, 0.0f, 1.0f, 0.0f);
        }
    }
    while (this->scriptIdx < this->scriptCount) {
        if (this->script[this->scriptIdx].scene < this->mode) {
            this->scriptIdx++;
            continue;
        }
        if (this->mode < this->script[this->scriptIdx].scene) {
            break;
        }
        if (this->script[this->scriptIdx].frame < this->timer) {
            this->scriptIdx++;
            continue;
        }
        if (this->timer < this->script[this->scriptIdx].frame) {
            break;
        }
        switch (this->script[this->scriptIdx].type) {
        case 0: {
            int j;
            int idx = this->script[this->scriptIdx].arg;
            for (j = 0; j < 48; j++) {
                if (this->sprites[j] != 0 && j != idx) {
                    Sprite_Destroy((Sprite *)this->sprites[j], 1);
                    this->sprites[j] = 0;
                    this->spriteOn[j] = 3;
                }
            }
            if (this->sprites[idx] == 0) {
                if (g_salesSpriteIds[idx] != -1) {
                    this->sprites[idx] = new Sprite(g_salesSpriteIds[idx], 1, 0);
                    this->spriteOn[idx] = 1;
                }
            }
            if (this->spriteOn[idx] == 1) {
                this->spriteOn[idx] = 2;
            }
            break;
        }
        case 1: {
            void *eff = DrawEffect_SpawnByType((unsigned char)this->script[this->scriptIdx].arg);
            if (eff != 0) {
                Vec pos = *(const Vec *)&kSales2ZeroPos;
                if (this->script[this->scriptIdx].joint != 0 && this->models[this->mode] != 0) {
                    HSD_JObj *jobj = ResolveJointByName(this->models[this->mode], (char *)this->script[this->scriptIdx].joint);
                    if (jobj != 0) {
                        HSD_JObjSetupMatrix(jobj);
                        Mtx44_GetTranslation_RowMajor(&pos, jobj->mtx);
                        Vec3_Copy(&((DrawEffect *)eff)->pos, &pos);
                    }
                }
                g_drawEffectTypeCallbacks[this->script[this->scriptIdx].arg]((DrawEffect *)eff);
            }
            break;
        }
        case 2:
            if (this->cardOn) {
                if (this->cardSlot != -1) {
                    if (clStream_IsPlaying(this->cardSlot)) {
                        clStream_stop(this->cardSlot);
                    }
                    this->cardSlot = -1;
                }
                if (ClSound_PlayBgmStream(this->script[this->scriptIdx].arg, 0)) {
                    clStream_setVolume(this->script[this->scriptIdx].arg, 100);
                    this->cardSlot = this->script[this->scriptIdx].arg;
                }
            }
            break;
        case 3:
            if (this->cardOn) {
                if (this->stream != -1) {
                    ClStream_Stop(this->stream);
                    this->stream = -1;
                }
                this->stream = ClStream_PlayMono((const char *)VoiceClip_Get(this->script[this->scriptIdx].arg)->path, 0, 0);
                if (this->stream != -1) {
                    ClStream_SetVolume(this->stream, (g_backupData.streamVolume & 0x7F) * 2);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            RaceScene_ReleasePart(this, this->script[this->scriptIdx].type, this->script[this->scriptIdx].arg);
            break;
        }
        this->scriptIdx++;
    }
    if (this->stream != -1 && !ClStream_IsActive(this->stream)) {
        ClStream_Stop(this->stream);
        this->stream = -1;
    }
    for (i = 0; i < 11; i++) {
        if (this->drivers[i] != 0) {
            ItemEffectBus_SnapshotAndFullReset(this->drivers[i]->itemBus);
        }
    }
    {
        Vec from;
        Vec to;
        for (i = 0; i < 11; i++) {
            if (this->drivers[i] != 0) {
                HSD_JObj *jobj = 0;
                if (this->models[this->mode] != 0) {
                    jobj = ResolveJointByName(this->models[this->mode], (char *)g_salesKarts[i].joint);
                }
                if (jobj != 0) {
                    float yaw0;
                    float yaw1;
                    float dist;
                    int col;
                    Mtx44_GetTranslation_RowMajor(&from, this->mtx[i]);
                    yaw0 = Mtx44_GetYawOfPosZ_Padded(this->mtx[i]);
                    HSD_JObjSetupMatrix(jobj);
                    PSMTXCopy(jobj->mtx, this->mtx[i]);
                    Mtx44_GetTranslation_RowMajor(&to, this->mtx[i]);
                    yaw1 = Mtx44_GetYawOfPosZ_Padded(this->mtx[i]);
                    dist = Vec3_DistanceSqrt(&from, &to);
                    RenderObj_ItemStateMachine_Timed(this->drivers[i], 0, BuildOrientationFromYaw(yaw1 - yaw0) / 0.017453289f / 90.0f, dist);
                    col = 0;
                    if (this->timer < g_salesPages[this->mode].tintUntil) {
                        col = 0x20;
                    }
                    TornadoEffect_SetTireStrengthAndRate(this->effects[i], 0.0f, 1.0f);
                    TornadoEffect_SetFullTireStrength(this->effects[i], 0);
                    TornadoEffect_SetTerrainTypes(this->effects[i], col, col);
                    TornadoEffect_Tick(this->effects[i], 0);
                    if (this->drivers[i]->chara == CHARA_BLINKY) {
                        this->drivers[i]->SetTirePitchAndPropeller(-Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetJointByIdx(this->drivers[i], 0)));
                    }
                    this->active[i] = 1;
                } else {
                    this->active[i] = 0;
                    TornadoEffect_SetTerrainTypes(this->effects[i], 0, 0);
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (this->drivers[i] != 0) {
            ItemEffectBus_TickTornadoCooldown(this->drivers[i]->itemBus);
        }
    }
    if (this->objs[this->mode] != 0 && this->env != 0) {
        this->env->UpdateAndCullZones_Timed();
    }
    {
        Vec eye = *(const Vec *)&kSales2CamEye;
        Vec target = *(const Vec *)&kSales2CamTarget;
        if (this->objs[this->mode] != 0) {
            ((clCamera *)this->objs[this->mode])->GetEyePosition(&eye);
            ((clCamera *)this->objs[this->mode])->GetInterest(&target);
        }
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
        SprSlot_ClearAll();
    }
    for (i = 0; i < 48; i++) {
        if (this->sprites[i] != 0 && this->spriteOn[i] == 2 && !((Sprite *)this->sprites[i])->AdvanceAnim(0.0165f) && this->mode != 20) {
            Sprite_Destroy((Sprite *)this->sprites[i], 1);
            this->sprites[i] = 0;
            this->spriteOn[i] = 3;
        }
    }
    if (this->coin != 0) {
        float x = 320.0f;
        float y = 240.0f;
        float s = 100.0f;
        float rot = 0.0f;
        if (this->mode == 16) {
            int t = this->timer;
            if (t >= 0 && t <= 40) {
                rot = 0.6283184f * (float)t;
            } else if (t >= 40 && t <= 58) {
                rot = 0.34906578f * ((float)t - 40.0f);
            }
            x = 320.0f;
            if (t >= 0 && t <= 20) {
                y = -19.9f * (float)t + 586.0f;
            } else if (t >= 20) {
                y = 188.0f;
            }
        } else if (this->mode == 17) {
            int t = this->timer;
            if (t >= 0 && t <= 20) {
                x = -13.3f * (float)t + x;
                y = 6.4f * (float)t + 188.0f;
                s = -3.25f * (float)t + s;
            } else if (t >= 20) {
                x = 54.0f;
                y = 316.0f;
                s = 35.0f;
            }
        }
        s *= 0.01f;
        this->coin->SetScreenPos(x, y);
        this->coin->SetPos(0.0f, -0.16f, 0.0f);
        this->coin->SetRotation(0.0f, rot, 0.0f);
        {
            float k = 0.02f;
            this->coin->SetScale(s * k, s * k, s * k);
        }
        this->coin->SetAlpha(1.0f);
        this->coin->Exec();
        PreviewModel_Queue(this->coin, 7);
    }
}
void clCSPartsSales2::Draw() {
    int i;
    if (this->objs[this->mode] != 0) {
        SetCourseScene3D((clCamera *)this->objs[this->mode]);
        if (this->objs[this->mode]->Begin()) {
            unsigned char wave;
            clDrawMan_Buckets_Reset(DrawManager_Get());
            LObjList_ApplyForCObj(this->lists[this->mode]);
            if (g_salesPages[this->mode].transparent) {
                TransparentDraw_SortAndDispatch();
            }
            ((clACamera *)this->objs[this->mode])->DebugFlush();
            if (this->env != 0 && g_salesPages[this->mode].env) {
                this->env->RenderObjects_Timed();
                this->env->RenderSubsystemPass2_Timed();
            }
            wave = 0;
            if (this->mode == 0x11) {
                wave = 1;
            }
            if (this->mode == 0x13) {
                wave = 1;
            }
            for (i = 0; i < 11; i++) {
                if (wave == 1) {
                    this->uv[i].u += 0.05f;
                    this->uv[i].v += 0.05f;
                    while (1.0f < this->uv[i].u) {
                        this->uv[i].u -= 1.0f;
                    }
                    while (1.0f < this->uv[i].v) {
                        this->uv[i].v -= 1.0f;
                    }
                }
                if (this->drivers[i] != 0 && this->active[i]) {
                    KartItem_FlushRenderIfReady(this->effects[i]);
                    KartDriver_RenderTimed(this->drivers[i], 2, 1);
                    KartItem_FlushPendingRender(this->effects[i]);
                    KartItem_DispatchEffectRenderByState(this->effects[i]);
                    KartDriver_RenderTimed(this->drivers[i], 3, 1);
                    KartItem_EndRenderOverride(this->effects[i]);
                    if (wave == 1) {
                        HSD_TObjSetReflectionOffset(this->uv[i].u, this->uv[i].v);
                    }
                    KartItem_DispatchEffectRenderByState(this->effects[i]);
                    KartDriver_RenderTimed(this->drivers[i], 4, 1);
                    KartItem_EndRenderOverride(this->effects[i]);
                    if (wave == 1) {
                        HSD_TObjClearReflectionOffset();
                    }
                    TornadoEffect_SubmitRender(this->effects[i]);
                }
            }
            if (this->mode < 0x14 || this->timer < 0xB4) {
                Object_RenderJObjTree(this->models[this->mode], 7);
            }
            Scene_DrawItemsAndFlush();
            this->objs[this->mode]->End();
            HSD_LObjDeleteCurrentAll(0);
        }
    }
    for (i = 0; i < 48; i++) {
        if (this->sprites[i] != 0 && this->spriteOn[i] == 2) {
            ((Sprite *)this->sprites[i])->Draw();
        }
    }
    if (isEnglishVersion() == 1) {
        if (this->mode == 4) {
            if (this->timer >= 0xD2) {
                float a;
                float t = (float)this->timer - 210.0f;
                if (t <= 7.0f) {
                    a = 0.7f * (t / 7.0f);
                } else {
                    a = 0.3f * ((t - 7.0f) / 7.0f) + 0.7f;
                }
                if (a > 1.0f) {
                    a = 1.0f;
                }
                RaceDrawLogo(a);
            }
        } else if (this->mode == 0x14) {
            if (this->timer >= 0x78) {
                float a;
                float t = (float)this->timer - 120.0f;
                if (t <= 5.0f) {
                    a = 0.7f * (t / 5.0f);
                } else {
                    a = 0.3f * ((t - 5.0f) / 5.0f) + 0.7f;
                }
                if (a > 1.0f) {
                    a = 1.0f;
                }
                RaceDrawLogo(a);
            }
        }
    }
    if (this->mode == 0x14 && this->timer >= 0xAA) {
        float a;
        float t = (float)this->timer - 170.0f;
        if (t <= 3.0f) {
            a = 0.7f * (t / 3.0f);
        } else {
            a = 0.3f * ((t - 3.0f) / 3.0f) + 0.7f;
        }
        if (a >= 1.0f) {
            a = 1.0f;
        }
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, a, 0x2AFD, 0);
    }
    SpriteHandle_DrawSingleLayer(0);
    SpriteHandle_DrawSingleLayer(4);
    PreviewModel_RenderLayer(7);
    SpriteHandle_DrawSingleLayer(6);
}
void clCSPartsSales2::Release() {
    delete this;
}
clCSPartsSales2::~clCSPartsSales2() {
    int i;
    if (this->coin != 0) {
        delete this->coin;
    }
    PreviewModel_FreeLists();
    if (this->cardOn && this->cardSlot != -1 && clStream_IsPlaying(this->cardSlot)) {
        clStream_stop(this->cardSlot);
    }
    if (this->env != 0) {
        delete this->env;
    }
    g_raceCamera = 0;
    Frame_SetHook(0, 0);
    if (this->camera != 0) {
        delete this->camera;
    }
    if (this->lights != 0) {
        ObjUnref(this->lights);
    }
    for (i = 0; i < 21; i++) {
        if (this->objs[i] != 0) {
            delete this->objs[i];
        }
        if (this->lists[i] != 0) {
            delete this->lists[i];
        }
        if (this->models[i] != 0) {
            Object_DtorWithGXSync(this->models[i], 1);
        }
    }
    for (i = 0; i < 11; i++) {
        if (this->drivers[i] != 0) {
            delete this->drivers[i];
        }
        if (this->effects[i] != 0) {
            delete this->effects[i];
        }
    }
    for (i = 0; i < 48; i++) {
        if (this->sprites[i] != 0) {
            Sprite_Destroy((Sprite *)this->sprites[i], 1);
        }
    }
    SetCourseScene3D(0);
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete g_drawManager;
    g_drawManager = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
unsigned char clCSPartsSales2::IsDone() {
    return done;
}
extern "C" void RaceScene_ReleasePart(clCSPartsSales2 *self, int part, int arg) {
    int i;

    switch (part) {
    case 4:
        for (i = 0; i < 11; i++) {
            if (self->drivers[i] != 0) {
                delete self->drivers[i];
            }
            if (self->effects[i] != 0) {
                delete self->effects[i];
            }
            self->drivers[i] = 0;
            self->effects[i] = 0;
            self->active[i] = 0;
            PSMTXIdentity(self->mtx[i]);
            g_playerRenderObj = 0;
        }
        break;
    case 5: {
        const RaceKartDescR *k = g_salesKarts;
        for (i = 0; i < 11; i++) {
            if (arg == (int)k[i].character) {
                self->drivers[i] = new KartDriver;
                if (self->drivers[i] != 0) {
                    KartDriver_Init(self->drivers[i], 0, k[i].character, self->mtx[i], i, 0, 2);
                }
                self->effects[i] = new TornadoEffect(0, self->drivers[i], 0.0f, 0.0f, k[i].character, 1, 0.0f);
                TornadoEffect_ResetTireStrength(self->effects[i], 0.0f, 1.0f);
                if (i == 0) {
                    g_playerRenderObj = self->drivers[i];
                }
            }
        }
        break;
    }
    case 6:
        if (self->env != 0) {
            delete self->env;
        }
        self->env = 0;
        g_raceCamera = 0;
        Frame_SetHook(0, 0);
        if (self->camera != 0) {
            delete self->camera;
        }
        if (self->lights != 0) {
            ObjUnref(self->lights);
        }
        self->camera = 0;
        self->lights = 0;
        break;
    case 7:
        self->coin = new clCSModel((void *)"mario_coin.dat", 0);
        self->coin->SetScreenScale(0.0f, 1.0f);
        self->coin->SetAlpha(0.0f);
        break;
    case 8:
        if (self->sprites[arg] == 0) {
            if (g_salesSpriteIds[arg] != -1) {
                self->sprites[arg] = new Sprite(g_salesSpriteIds[arg], 1, 0);
                self->spriteOn[arg] = 1;
            }
        }
        break;
    }
}
extern "C" void RaceScene_LoadModeModel(clCSPartsSales2 *self, int mode) {
    const char *path;

    if (g_salesPages[mode].id == -1) {
        return;
    }
    path = g_attractModelFiles[g_salesPages[mode].id];
    LoadCam_(self, mode, path);
    if (self->lists[mode] == 0) {
        self->lists[mode] = new LObjList(path, 1);
    }
    if (self->models[mode] == 0) {
        self->models[mode] = new clNormal3D(path, 0);
        if (self->models[mode] != 0) {
            clNormal3D_SetAnimLoop(self->models[mode], 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if (self->models[mode] != 0) {
            clNormal3D_Exec(self->models[mode]);
        }
        if (g_salesPages[mode].id == 0x15) {
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_01_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_02_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_03_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_04_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_05_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_06_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_07_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_08_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_09_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_10_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_11_joint"), 0x10);
            ((JObjHideFn)JObj_Hide)(self->models[mode], ResolveJointByName(self->models[mode], (char *)"chara_pop_12_joint"), 0x10);
        }
    }
}
clCSPartsRogo2::clCSPartsRogo2(int which, int st) {
    TextPanelIds ids = TextPanelSpriteIds();
    AmInfo *info;

    SpriteHandle_ResetAll();
    done = 0;
    sprite = 0;
    sprite = new Sprite(ids.id[which], 1, 0);
    if (sprite != 0) {
        sprite->layer = 7;
    }
    if (sprite == 0) {
        done = 1;
    }
    Frame_SetClearColor(0xFF, 0xFF, 0xFF, 0);
    text = new TextManager[2];
    text[0].font = 0;
    text[1].font = 0;
    info = AmSys_GetInfo();
    TexMgr_SetTexture(&text[0], "MAIN  BD ID %s", info->serial);
    TexMgr_SetTexture(&text[1], "MEDIA BD ID %s", info->mbSerial);
    state = st;
    timer = 0;
    switch (st) {
    case 0:
        alpha = 0.0f;
        break;
    case 1:
        alpha = 1.0f;
        break;
    case 2:
        alpha = 1.0f;
        break;
    }
}
void clCSPartsRogo2::Update() {
    SprSlot_ClearAll();
    if (sprite != 0) {
        if (!sprite->AdvanceAnim(0.0165f)) {
            delete sprite;
            sprite = 0;
            done = 1;
        }
    }
    timer++;
    switch (state) {
    case 0:
        alpha += 0.016666668f;
        if (1.0f < alpha) {
            alpha = 1.0f;
        }
        break;
    case 1:
        break;
    case 2:
        if (timer > 180) {
            alpha = alpha - 0.016666668f;
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
        }
        break;
    }
}
void clCSPartsRogo2::Draw() {
    float a;
    if (sprite != 0) {
        sprite->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (0.0f < (a = alpha)) {
        unsigned int col;
        void *r;
        TexMgr_SetPos(&text[0], 153.0f, 416.0f);
        TexMgr_SetScale(&text[0], 1.0f, 1.0f);
        col = 0xFFFFFF00 | ((int)(255.0f * a) & 0xFF);
        text[0].color = col;
        r = TextRenderer_GetInstance();
        TextRenderer_Draw(r, &text[0], 0);
        TexMgr_SetPos(&text[1], 153.0f, 442.0f);
        TexMgr_SetScale(&text[1], 1.0f, 1.0f);
        text[1].color = col;
        r = TextRenderer_GetInstance();
        TextRenderer_Draw(r, &text[1], 0);
    }
    SpriteHandle_DrawSingleLayer(0);
}
void clCSPartsRogo2::Release() {
    delete this;
}
clCSPartsRogo2::~clCSPartsRogo2() {
    if (sprite != 0) {
        delete sprite;
    }
    delete[] text;
    text = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    Frame_SetClearColor(0, 0, 0, 0);
}
unsigned char clCSPartsRogo2::IsDone() {
    return done;
}
clCSPartsNamcam2::clCSPartsNamcam2() {
    state = 0;
    t = 0.0f;
    scroll = 0.0f;
    alpha = 1.0f;
    mode = isEnglishVersion();
    if (!CameraOff_Get()) {
        NamCamCapture *c;
        logo = 0;
        cam = new NamCamCapture;
        c = cam;
        c->Start();
    } else {
        logo = 1;
        cam = 0;
    }
    banner = new Sprite(0x1AE, 1, 0);
    if (banner != 0) {
        banner->SetPos(320.0f, 137.0f);
    }
    if (Backup_GetRegion() == 0) {
        ticker = new Sprite(0x13D, 1, 0);
        width = 450.0f;
    } else {
        ticker = new Sprite(0x10B, 1, 0);
        width = 790.0f;
    }
}
void clCSPartsNamcam2::Update() {
    float fade;
    NamCamCapture *cam;
    char info[0xC];
    void *handle;

    if (state == STATE_DONE) {
        return;
    }
    Draw2D_Sprite(0, 320.0f, 240.0f, 0x1499, 0);
    Draw2D_Sprite(5, 97.0f, 284.0f, 0x149B, 0);
    Draw2D_Sprite(5, 544.0f, 284.0f, 0x149C, 0);
    if (logo) {
        Draw2D_Sprite(6, 320.0f, 160.0f, 0x50D, 0);
    }
    SprSlot_ClearAll();
    if (banner != 0) {
        banner->AdvanceAnim(0.0165f);
    }
    if (banner != 0) {
        banner->Draw();
    }
    if (ticker != 0) {
        scroll += 4.0f;
        if (640.0f + width < scroll) {
            scroll = 0.0f;
        }
        {
            float ofs = 0.0f;
            float left = 640.0f + width - scroll - width;
            ticker->SetPos(left + ofs, 409.0f);
            ticker->rot = ofs;
        }
        ticker->AdvanceAnim(0.0165f);
        ticker->Draw();
    }
    cam = this->cam;
    if (cam != 0 && CameraAvailable_Get() && cam->active) {
        if (NamCam_PollImage(&handle, 0) == 1) {
            NamCam_LoadImage(handle, cam->tex, info);
            cam->ready = 1;
        }
    }
    fade = g_attractFadeFrames;
    switch (state) {
    case 0:
        t += 1.0f;
        if (t < fade) {
            alpha = Saturate_Double(1.0f - t / fade, 0.0f, 1.0f);
        } else {
            alpha = 0.0f;
        }
        if (t >= 600.0f) {
            SetSyncTarget(5);
            state = 1;
            t = 0.0f;
        }
        break;
    case 1:
        alpha = 0.0f;
        if (PcbSync_AllKartsInValidSelectState()) {
            state = 2;
            t = 0.0f;
        }
        break;
    case 2:
        t += 1.0f;
        alpha = Saturate_Double(t / fade, 0.0f, 1.0f);
        if (t >= fade) {
            state = STATE_DONE;
        }
        break;
    }
    if (0.0f < alpha) {
        ResCtrl c;
        ResCtrl_Clear(&c);
        c.mode = 2;
        c.Show(320.0f, 240.0f, 1.0f);
        c.SetSize(640.0f, 480.0f);
        c.SetColor((unsigned char)(255.0f * alpha));
        SpriteHandle_DrawOnce(&c, 7);
    }
}
/* Fakematch: the target pool holds 320, 100, 1000, 640, 480, 90, 16 between
 * the constants of clCSPartsNamcam2::Draw and Update (codegen runs last
 * function first), so a function the linker dropped stood here. Its body is
 * unknown; this one only places the constants in that order. */
extern "C" void clCSPartsNamcam2_DroppedFunc(float *o) {
    o[0] = 320.0f;
    o[1] = 100.0f;
    o[2] = 1000.0f;
    o[3] = 640.0f;
    o[4] = 480.0f;
    o[5] = 90.0f;
    o[6] = 16.0f;
}
void clCSPartsNamcam2::Draw() {
    SpriteHandle_DrawSingleLayer(0);
    if (cam != 0) {
        FlashFadeOverlay_Draw(cam, 99.0f, 3.0f, 539.0f, 285.0f, (float)g_backupData.namCamOffsetX, (float)g_backupData.namCamOffsetY);
    }
    SpriteHandle_DrawSingleLayer(4);
    SpriteHandle_DrawSingleLayer(5);
    SpriteHandle_DrawSingleLayer(6);
}
void clCSPartsNamcam2::Release() {
    delete this;
}
clCSPartsNamcam2::~clCSPartsNamcam2() {
    if (cam != 0) {
        cam->Stop();
        delete cam;
    }
    if (banner != 0) {
        delete banner;
    }
    if (ticker != 0) {
        delete ticker;
    }
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}
unsigned char clCSPartsNamcam2::IsDone() {
    return state == STATE_DONE;
}
extern "C" void *clCSSceneAttract_Create(void) {
    return new clCSSceneAttract;
}
extern "C" void clCSSceneAttract_DebugPrint(void) {
    if (g_attractScene != 0) {
        OverlayText(1, 1, 2, "LoopCount : %d", g_attractScene->loopCount);
        OverlayText(1, 1, 3, "TaskIndex : %d", g_attractScene->index);
        OverlayText(1, 1, 4, "   TaskID : %d", g_attractScene->kind);
        OverlayText(1, 1, 5, " TaskName : %s", g_attractKindNames[g_attractScene->kind]);
    }
}
void clCSSceneAttract::Destroy() {
    delete this;
}
clCSSceneAttract::clCSSceneAttract() {
    loopCount = 0;
    scene = 0;
    index = 0;
    kind = 0;
    firstLoop = 1;
    bannerT = 0.0f;
    bannerPhase = 0;
    coinsNeeded = CreditMgr_GetCoinsNeeded(0);
    creditChanged = 0;
    f38 = 0;
    if (g_backupData.region == 2) {
        rumble = 0;
    } else {
        rumble = 1;
    }
    rumble = 0;
    course = 0;
    demoIndex = 0;
    rogoShown = 0;
    if (g_gameOverReturned == 0) {
        rogoShown = 1;
        index = 1;
    }
    g_gameOverReturned = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    if (StrPcb_GetInstance() != 0) {
        StrPcb_ResetCommands_Zero(StrPcb_GetInstance(), 1);
        StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
    }
    if (SINGLETON_INSTANCE(g_pInputState) != 0) {
        delete g_pInputState;
        g_pInputState = 0;
    }
    InitRumbleController(1);
    SetRumbleOutput(0, rumble);
    if ((int)g_currentSceneState != 5) {
        SetSyncTarget(4);
    }
    SetLocalPcbRole(0);
    g_playConfirmed = 0;
    SetResourceLoadingFlag(0);
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(0) <= 0;
    CreditMgr_SetActiveSlot(0);
    g_attractScene = this;
    ClSound_SetAttractMode(1);
    FlowCoinDisplay_Show(0);
    PreloadResource(0x1553);
    PreloadResource(0x1554);
}
clCSSceneAttract::~clCSSceneAttract() {
    ReleaseResource(0x1553);
    ReleaseResource(0x1554);
    if (scene != 0) {
        GXDrawDone();
        scene->Release();
        scene = 0;
    }
    FlowCoinDisplay_Show(0);
    CreditMgr_SetActiveSlot(0);
    g_attractScene = 0;
    ClSound_SetAttractMode(0);
    Frame_SetClearColor(0, 0, 0, 0xFF);
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
void clCSPartsTitle::Update() {
    float fade;
    int prev;
    int start;

    if (state == STATE_DONE) {
        return;
    }
    if (!on) {
        on = 1;
    }
    if (sprite != 0) {
        sprite->AdvanceAnim(0.0165f);
    }
    prev = coinsNeeded;
    coinsNeeded = CreditMgr_GetCoinsNeeded(0);
    if (coinsNeeded != prev) {
        timer = 0;
    }
    timer++;
    fade = g_attractFadeFrames;
    if (alpha && timer < (int)fade) {
        alpha = Saturate_Double(1.0f - timer / fade, 0.0f, 1.0f);
    }
    start = duration - (int)fade;
    if (timer > start) {
        alpha = Saturate_Double((timer - start) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
    if (timer >= duration) {
        state = STATE_DONE;
    }
}
void clCSSceneAttract::Update() {
    int prev = coinsNeeded;
    coinsNeeded = CreditMgr_GetCoinsNeeded(0);
    if (coinsNeeded != prev) {
        const AttractStep *e;
        creditChanged = 1;
        e = g_attractStatusEntries;
        if (e[index].kind != 6) {
            int i = 0;
            while (1) {
                if (e->kind >= 15) {
                    break;
                }
                if (e->kind == 6) {
                    if (scene != 0) {
                        GXDrawDone();
                        scene->Release();
                        scene = 0;
                    }
                    index = i;
                    break;
                }
                e++;
                i++;
            }
        }
    }
    if (scene != 0 && scene->IsDone()) {
        GXDrawDone();
        scene->Release();
        scene = 0;
        if (StrPcb_GetInstance() != 0) {
            StrPcb_ResetCommands_Zero(StrPcb_GetInstance(), 1);
            StrPcb_ResetCommands_NeutralDefault(StrPcb_GetInstance());
        }
        do {
            index++;
            if (g_attractStatusEntries[index].kind == 13) {
                if (g_attractKind13Seen == 1) {
                    index = index + 1;
                }
                g_attractKind13Seen = 1;
            }
            if (g_attractStatusEntries[index].kind >= 15) {
                index = 1;
                firstLoop = 0;
                clRankLog *db = SINGLETON_INSTANCE(g_rankLog);
                if (db != 0) {
                    TitleTracker_OnAttract_Stub(db);
                }
            }
        } while (g_attractStatusEntries[index].kind == 6);
    }
    if (scene == 0) {
        const AttractStep *table = g_attractStatusEntries;
        kind = table[index].kind;
        switch (kind) {
        case 0:
            loopCount++;
            ServiceMode_UpdateScheduleGate();
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNintendo;
            break;
        case 1:
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNamco;
            break;
        case 2:
            if (firstLoop) {
                scene = clCSPartsSales_Create(0);
            } else {
                scene = clCSPartsSales_Create(1);
            }
            break;
        case 3:
            scene = clCSPartsExplain_Create();
            break;
        case 4:
            if (table[index].arg == 1 && course != 0 && course != 3) {
                if (course > 3) {
                    course = 0;
                } else {
                    course = 3;
                }
            }
            SetCourseParams(course + 1, 0, 0, 0);
            scene = new clCSPartsRanking;
            if (++course >= 6) {
                course = 0;
            }
            break;
        case 5: {
            int arg = table[index].arg;
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsTitle(arg, 1);
            Draw();
            break;
        }
        case 6: {
            int arg = table[index].arg;
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsTitle(arg, 0);
            break;
        }
        case 7:
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNamcam;
            break;
        case 8:
            scene = (clTaskInterface *)clCSPartsPlayDemo_Create(demoIndex);
            if (++demoIndex >= 4) {
                demoIndex = 0;
            }
            break;
        case 9:
            if (firstLoop) {
                Frame_PostDrawOverlay();
                Frame_UpdatePerFrameState();
                scene = new clCSPartsSales2(0, -1);
            } else {
                Frame_PostDrawOverlay();
                Frame_UpdatePerFrameState();
                scene = new clCSPartsSales2(1, -1);
            }
            break;
        case 10:
            loopCount++;
            ServiceMode_UpdateScheduleGate();
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            if (rogoShown) {
                scene = new clCSPartsRogo2(0, 0);
            } else {
                scene = new clCSPartsRogo2(0, 1);
            }
            rogoShown = 1;
            break;
        case 11:
            scene = new clCSPartsRogo2(1, 0);
            break;
        case 12:
            scene = new clCSPartsRogo2(2, 2);
            break;
        case 13:
            scene = new clCSPartsRogo2(3, 1);
            break;
        case 14:
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNamcam2;
            break;
        }
    }
    if (scene != 0) {
        scene->Update();
        FlowCoinDisplay_Show(0);
    }
    SetRumbleOutput(0, rumble);
    RumbleUpdate();
}
void clCSSceneAttract::Draw() {
    DropMenuInput(0);
    if (!done) {
        if (scene != 0) {
            scene->Draw();
        }
        ServiceMode_UpdateScheduleGate();
        if (Backup_IsCardRwAvailable() && IsCardValid() == 1) {
            if (!CardRwAvailable_Get() || CardRwOff_Get()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, 0x1553, 0);
            } else if (Sci2Card_GetReceiptTestFlag()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, 0x1554, 0);
            } else {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 0.0f, 0x1554, 0);
            }
        }
        SpriteHandle_DrawSingleLayer(0);
        if (g_attractStatusEntries[index].showCredits) {
            float s = LUT_Sin12Bit(Saturate_Double(1.5f * bannerT, 0.0f, 180.0f));
            int n = PcbSync_CountJoinedPcbsAdvancedKarts();
            CreditMgr_DrawCoinCreditBanner(0, 0xFFFFFF00 | ((unsigned int)(255.0f * s) & 0xFF), n);
            if ((bannerT += 1.0f) >= 120.0f) {
                bannerT = 0.0f;
                bannerPhase = (bannerPhase + 1) & 1;
            }
        } else {
            bannerT = 0.0f;
            bannerPhase = 0;
        }
        SpriteHandle_DrawSingleLayer(6);
        HSD_StateInvalidate(-1);
    }
}
inline clCSPartsSales::clCSPartsSales(int a)
{
    unsigned int j;
    int i;
    AmInfo *info;

    SpriteHandle_ResetAll();
    DrawManager_GetOrCreate();
    variant = Backup_GetRegion();
    state = 0;
    t = 240.0f;
    alpha = 0.0f;
    bgmOn = 0;
    active = 0;
    keyIdx = 0;
    keyT = 0.0f;
    cam = 0;
    lobjs = 0;
    scene = 0;
    tracks = 0;
    stage = 0;
    flare = 0;
    confetti = 0;
    pair = 0;
    if ((unsigned char)a == 0) {
        bgmOn = 1;
    }
    if (isEnglishVersion() == 1) {
        if (Backup_IsCardRwAvailable() == 1) {
            tracks = (CourseSprTrack *)kSprTracksJpCard;
        } else {
            tracks = (CourseSprTrack *)kSprTracksJpNoCard;
        }
    } else {
        if (Backup_IsCardRwAvailable() == 1) {
            tracks = (CourseSprTrack *)kSprTracksEnCard;
        } else {
            tracks = (CourseSprTrack *)kSprTracksEnNoCard;
        }
    }
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    g_kartStartSlot = -1;
    for (i = 0; i < 6; i++) {
        PSMTXIdentity(mtx[i]);
        drivers[i] = new KartDriver;
        KartDriver_Init(drivers[i], 0, g_opDemoCharacters[i], mtx[i], i, 0, 0);
        effects[i] = new TornadoEffect(0, drivers[i], 0.0f, 0.0f, g_opDemoCharacters[i], 1, 0.0f);
        jobjs[i] = 0;
        TornadoEffect_SuppressTireEffect(effects[i]);
        hidden[i] = 1;
    }
    color = 1;
    stage = new clNormal3D("MR_highway_DEMO_A.dat", 0);
    flare = (CourseFx *)new clLensFlare("halation.dat", ResolveJointByName(stage, (char *)"MR_highway_sun_joint"), 1.0f, 1.0f);
    stage->ReleaseAnimResource();
    confettiOn = 0;
    confetti = new ConfettiField;
    confetti->spawnInterval = 3;
    confetti->size = 0.22f;
    confetti->spinSpeed = 0.05235988f;
    confetti->swaySpeed = 0.05f;
    confetti->fallSpeed = 0.15f;
    pair = new VObjPair;
    arr = new TextManager[2];
    arr[0].font = 0;
    arr[1].font = 0;
    info = AmSys_GetInfo();
    TexMgr_SetTexture(&arr[0], "MAIN  BD ID %s", info->serial);
    TexMgr_SetTexture(&arr[1], "MEDIA BD ID %s", info->mbSerial);
    list = new SprScene;
    SetResourceLoadingFlag(1);
    for (j = 0; j < 10; j++) {
        clNormal3D *o;
        SceneCache_AcquireACamera(list, g_salesCameraKeys[j].id);
        SceneCache_AcquireModel(list, g_salesCameraKeys[j].id);
        if ((o = SceneCache_AcquireNormal(list, g_salesCameraKeys[j].id)) != 0) {
            clNormal3D_SetAnimLoop(o, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
    }
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadItemResources(0x32);
    PreloadItemResources(0x39);
    PreloadItemResources(8);
}
extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int a) {
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new clCSPartsSales(a);
}
extern "C" inline void *SceneCache_AcquireACamera(SprScene *set, int id) {
    return SceneCache_Acquire(set, id, 2);
}
extern "C" inline void *SceneCache_AcquireModel(SprScene *set, int id) {
    return SceneCache_Acquire(set, id, 3);
}
extern "C" inline void *SceneCache_Acquire(SprScene *set, unsigned int id, unsigned int type)
{
    SceneCacheEntry entry;
    unsigned int key;

    if (id >= 29 || type >= 4) {
        return 0;
    }

    key = id | (type << 29);
    if (set->scenes.size() != 0) {
        for (std::list<SceneCacheEntry>::iterator node = set->scenes.begin(); node != set->scenes.end(); ++node) {
            SceneCacheEntry &e = *node;
            if (e.key == key) {
                e.refCount++;
                return e.obj;
            }
        }
    }

    entry.key = key;
    entry.refCount = 1;
    switch (type) {
    case 0:
        entry.obj = new clNormal3D(g_attractModelFiles[id], 0);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case 1:
        entry.obj = new clCamera(g_attractModelFiles[id]);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case 2: {
        clACamera *scene = new clACamera(g_attractModelFiles[id]);
        entry.obj = scene;
        if (scene == 0) {
            return 0;
        }
        scene->Start(0.0f, 1.0f);
        break;
    }
    case 3:
        entry.obj = new LObjList(g_attractModelFiles[id], 1);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    default:
        return 0;
    }

    set->scenes.push_back(entry);
    return entry.obj;
}
extern "C" inline clNormal3D *SceneCache_AcquireNormal(SprScene *set, int id) {
    return (clNormal3D *)SceneCache_Acquire(set, id, 0);
}
inline clCSPartsExplain::clCSPartsExplain()
{
    int i;

    DrawManager_GetOrCreate();
    active = 1;
    state = 0;
    t = 0.0f;
    alpha = 0.0f;
    mode = isEnglishVersion();
    phase = 0;
    phaseT = 0.0f;
    blink = 0.0f;
    stage = new clNormal3D("dk_demo_map.dat", 0);
    cam = 0;
    lobjs = 0;
    scene = 0;
    clItemBoxManager_GetOrCreate((void *)kDemoCoinTable);
    CoinSystem_Init((CoinSpawn *)kDemoCoinTable, 2);
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    g_kartStartSlot = -1;
    for (i = 0; i < 2; i++) {
        objs[i] = new clCSPartsKart(kDemoKartCharas[i], i);
        TornadoEffect_SetTerrainTypes(objs[i]->effect, 0x20, 0x20);
        TornadoEffect_ResetTireStrength(objs[i]->effect, 0.0f, 1.0f);
        hidden[i] = 0;
        jobjs[i] = 0;
    }
    marker = new DemoCam(objs[0]->robj);
    cache = new SprScene;
    SetResourceLoadingFlag(1);
    SceneCache_AcquireACamera(cache, 10);
    SceneCache_AcquireACamera(cache, 11);
    SceneCache_AcquireACamera(cache, 12);
    SceneCache_AcquireModel(cache, 10);
    SceneCache_AcquireModel(cache, 11);
    SceneCache_AcquireModel(cache, 12);
    {
        clNormal3D *o;
        if ((o = SceneCache_AcquireNormal(cache, 10)) != 0) {
            clNormal3D_SetAnimLoop(o, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if ((o = SceneCache_AcquireNormal(cache, 11)) != 0) {
            clNormal3D_SetAnimLoop(o, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if ((o = SceneCache_AcquireNormal(cache, 12)) != 0) {
            clNormal3D_SetAnimLoop(o, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
    }
    PreloadEffectResources(2);
    PreloadEffectResources(9);
    if (mode == 1) {
        for (i = 0x3E; i <= 0x4C; i++) {
            cache->Preload(i);
        }
    } else {
        for (i = 0x14; i <= 0x22; i++) {
            cache->Preload(i);
        }
    }
}
extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsExplain_Create(void)
{
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new clCSPartsExplain;
}
clCSSceneAttract::clCSSceneAttract(int mode, void *arg)
{
    g_attractScene = this;
    loopCount = 0;
    scene = 0;
    index = 0;
    kind = 0;
    firstLoop = 1;
    bannerT = 0.0f;
    bannerPhase = 0;
    coinsNeeded = CreditMgr_GetCoinsNeeded(0);
    creditChanged = 0;
    f38 = 0;
    course = 0;
    demoIndex = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    if (SINGLETON_INSTANCE(g_pInputState) != 0) {
        delete g_pInputState;
        g_pInputState = 0;
    }
    SetSyncTarget(4);
    SetLocalPcbRole(0);
    g_playConfirmed = 0;
    SetResourceLoadingFlag(0);
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(0) <= 0;
    CreditMgr_SetActiveSlot(0);
    ClSound_SetAttractMode(1);
    switch (mode) {
    case 0:
        scene = clCSPartsSales_Create(1);
        break;
    case 1:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsSales2(1, (int)arg);
        break;
    case 2:
        scene = new clCSPartsRogo2((int)arg, 2);
        break;
    case 3:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsNamcam;
        break;
    case 4:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsNamcam2;
        break;
    case 5:
        scene = (clTaskInterface *)clCSPartsPlayDemo_Create((int)arg);
        break;
    case 6:
        scene = clCSPartsExplain_Create();
        break;
    }
}

/* fakematch (assumed function): a function the linker dropped stood behind
 * the constructor. The image has clTaskInterface's members in the order Draw,
 * IsDone, Update, destructor, Release, in front of <list>'s: under -sym on a
 * header's functions take their place when the first of them is generated, and
 * the calls of a function ask for its callees from the last to the first. So
 * something generated before the scene lists' constructors calls Update,
 * IsDone and Draw in that order. The name and the rest of the body are not
 * known. */
void clCSSceneAttract_DroppedFunc(clCSSceneAttract::clTaskInterface *task) {
    task->Update();
    if (!task->IsDone()) {
        task->Draw();
    }
}

/* The scenes' fade length in frames; clCSScenePlayDemo reads it too.
 * Defined last: the functions above must not see its value, or they fold
 * it into a literal of their own. */
extern "C" const float g_attractFadeFrames = 30.0f;
