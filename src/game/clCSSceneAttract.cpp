/*
 * 0x8014D4B8..0x80157F1C (from 0x80157940 the <list> code the compiler
 * generates for the scene cache): clCSSceneAttract, the attract (demo loop) scene,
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
#include "game/Clamp.h"
#include "game/TerrainFlags.h"
#include "game/clstream/ClStream.h"
#include "game/G2DLoad.h"
#include "game/DrawManagerFrame.h"
#include "game/clItemBoxManager.h"
#include "game/types/clItemBoxManager.h"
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

/*
 * 0x8014E0C4..0x80157940: scene objects (kart/driver demo scene, menu
 * panels and their list helpers).
 */

#include "game/types/ResCtrl.h"

/* The animated-camera 3D scenes (SprScene::AcquireACamera, the sales
 * reels); defined below with clCamera. */
class clACamera;

#include "game/types/Vec.h"

#include <dolphin/gx/GXVert.h>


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
#include "game/types/clDrawManager.h"
#include "game/types/teSingleton.h"
class clDrawManager;

#include "game/SpriteGroupCreate.h"
extern "C" {
#include "game/types/operator_new.h"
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
#include "game/types/clScreenEffect.h"
#include "game/SpriteHandle.h"
#include "triforce/amsys.h"
#include "game/clGame.h"
#include "game/CreditMgr.h"
#include "sysdolphin/baselib/state.h"
#include "game/PCBCheck.h"
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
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
#include "game/NamCam.h"
#include "game/Rumble.h"
#include "game/texPalette.h"
class clRankLog;
#include "game/RankLog.h"
class clRankLog;
extern const float g_attractFadeFrames;
class clCSSceneAttract;
clCSSceneAttract *g_attractScene;
#include "game/types/BackupData.h"
#include "game/Profiler.h"
#include "game/CardCreate_Page.h"
#include "game/TextRenderer_Draw.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/SceneDrawList.h"
#include "game/DrawEffectPool.h"
#include "sysdolphin/baselib/lobj.h"
#include "game/LObjList.h"
#include "game/TransparentDraw.h"
#include "sysdolphin/baselib/tobj.h"
#include "game/Scene3D.h"
#include "game/MathLib.h"
#include "game/shadow.h"
#include "game/DrawEffectPoolFns.h"
#include "sysdolphin/baselib/debug.h"
#include "game/PreviewModel.h"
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

struct CourseSprKey {
    float time;
    float x, y, sx, sy, rot, r, g, b, a;
};

/* A sprite's path in the attract course demo; its keys end at time -1. */
struct CourseSprTrack {
    const CourseSprKey *keys;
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
struct clSceneInterface;
struct clSceneInterface *clCSSceneAttract_Create(void);
extern "C" void clCSPartsSales2_LoadModeModel(clCSPartsSales2 *self, int mode);
void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h);

}

struct TextPanelIds {
    int id[4];
};

#include "game/types/SpawnRow.h"
struct DemoPhase {
    float time;
    unsigned int id;
};
struct RaceKartDescR {
    unsigned int character;
    const void *joint;
    unsigned char enabled;
    unsigned char f9;
};
/* The tables of three shared headers, which nothing reads. */
#include "game/types/NamCamCapture.h"
#include "game/speed_curves.h"
#include "game/shared_param_table.h"
extern "C" {
#include "game/unused_zero.h"
/* The attract demo's model, camera and light files, by cut. */
extern const char *const g_attractModelFiles[29] = {
    "s01.dat",
    "s02.dat",
    "s03.dat",
    "s04.dat",
    "s05.dat",
    "s06.dat",
    "s07.dat",
    "s08.dat",
    "s09.dat",
    "s10.dat",
    "dk_01.dat",
    "dk_02.dat",
    "dk_03.dat",
    "AT_demo_cut1.dat",
    "AT_demo_cut2.dat",
    "AT_demo_cut3.dat",
    "AT_demo_cut4.dat",
    "AT_demo_cut5.dat",
    "AT_demo_cut6.dat",
    "AT_demo_cut7.dat",
    "AT_demo_cut8.dat",
    "AT_demo_cut10.dat",
    "AT_demo_cut11.dat",
    "AT_demo_cut13.dat",
    "AT_demo_cut14.dat",
    "AT_demo_cut15_1.dat",
    "AT_demo_cut15_2.dat",
    "AT_demo_cut16.dat",
    "AT_demo_cut17.dat",
};
static const char *g_attractSpriteFiles[12] = {
    "at_sp_sales01.tpl", "at_sp_sales05.tpl", "at_sp_sales06.tpl", "at_sp_tech01.tpl", "at_sp_namcam.tpl", "e_at_sp_sales01.tpl", "e_at_sp_sales02.tpl", "e_at_sp_item.tpl", "e_at_sp_comment.tpl", "e_at_sp_comment2.tpl", "e_at_sp_tech01.tpl", "e_at_sp_namcam.tpl",
};
static const SprEntry g_attractSprites[80] = {
    {0x0, 0.0f, 0.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 96.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 288.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 384.0f, 512.0f, 96.0f},
    {0x0, 0.0f, 192.0f, 96.0f, 96.0f},
    {0x0, 96.0f, 192.0f, 1.6e+02f, 96.0f},
    {0x0, 256.0f, 192.0f, 96.0f, 96.0f},
    {0x0, 352.0f, 192.0f, 1.6e+02f, 96.0f},
    {0x1, 0.0f, 0.0f, 334.0f, 142.0f},
    {0x1, 0.0f, 309.0f, 267.0f, 151.0f},
    {0x1, 0.0f, 142.0f, 267.0f, 167.0f},
    {0x1, 351.0f, 0.0f, 137.0f, 252.0f},
    {0x2, 0.0f, 0.0f, 512.0f, 64.0f},
    {0x2, 0.0f, 64.0f, 512.0f, 143.0f},
    {0x2, 0.0f, 215.0f, 372.0f, 73.0f},
    {0x2, 0.0f, 297.0f, 362.0f, 84.0f},
    {0x2, 512.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 676.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 840.0f, 64.0f, 163.0f, 246.0f},
    {0x2, 2.0f, 388.0f, 574.0f, 56.0f},
    {0x3, 0.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 70.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 140.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 210.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 280.0f, 0.0f, 7e+01f, 54.0f},
    {0x3, 350.0f, 0.0f, 1.6e+02f, 54.0f},
    {0x3, 0.0f, 64.0f, 236.0f, 54.0f},
    {0x3, 244.0f, 64.0f, 216.0f, 54.0f},
    {0x3, 0.0f, 120.0f, 45.0f, 97.0f},
    {0x3, 60.0f, 136.0f, 32.0f, 81.0f},
    {0x3, 101.0f, 136.0f, 4e+01f, 81.0f},
    {0x3, 160.5f, 120.0f, 85.0f, 85.0f},
    {0x3, 468.0f, 68.0f, 4e+01f, 4e+01f},
    {0x3, 262.0f, 121.0f, 213.0f, 48.0f},
    {0x3, 262.0f, 172.0f, 213.0f, 48.0f},
    {0x4, 650.0f, 38.0f, 41.0f, 474.0f},
    {0x4, 650.0f, 0.0f, 2.4e+02f, 32.0f},
    {0x4, 0.0f, 0.0f, 6.4e+02f, 4.8e+02f},
    {0x5, 0.0f, 0.0f, 512.0f, 128.0f},
    {0x5, 0.0f, 128.0f, 512.0f, 128.0f},
    {0x5, 0.0f, 256.0f, 176.0f, 128.0f},
    {0x5, 207.0f, 256.0f, 161.0f, 128.0f},
    {0x5, 0.0f, 384.0f, 244.0f, 128.0f},
    {0x6, 0.0f, 0.0f, 512.0f, 128.0f},
    {0x6, 0.0f, 128.0f, 512.0f, 128.0f},
    {0x6, 0.0f, 256.0f, 176.0f, 128.0f},
    {0x6, 207.0f, 256.0f, 161.0f, 128.0f},
    {0x6, 0.0f, 384.0f, 244.0f, 128.0f},
    {0x9, 0.0f, 0.0f, 512.0f, 64.0f},
    {0x7, 0.0f, 343.0f, 328.0f, 139.0f},
    {0x7, 0.0f, 181.0f, 263.0f, 149.0f},
    {0x7, 0.0f, 0.0f, 262.0f, 165.0f},
    {0x7, 285.0f, 0.0f, 135.0f, 264.0f},
    {0x8, 0.0f, 0.0f, 165.0f, 64.0f},
    {0x8, 167.0f, 0.0f, 128.0f, 64.0f},
    {0x8, 299.0f, 0.0f, 97.0f, 64.0f},
    {0x8, 399.0f, 0.0f, 112.0f, 64.0f},
    {0x8, 0.0f, 64.0f, 71.0f, 64.0f},
    {0x8, 76.0f, 64.0f, 177.0f, 64.0f},
    {0x8, 256.0f, 64.0f, 217.0f, 64.0f},
    {0x8, 0.0f, 128.0f, 275.0f, 64.0f},
    {0x8, 0.0f, 192.0f, 293.0f, 64.0f},
    {0xA, 0.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 70.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 140.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 210.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 280.0f, 0.0f, 7e+01f, 54.0f},
    {0xA, 0.0f, 64.0f, 187.0f, 54.0f},
    {0xA, 352.0f, 0.0f, 1.6e+02f, 54.0f},
    {0xA, 244.0f, 64.0f, 216.0f, 54.0f},
    {0xA, 0.0f, 120.0f, 45.0f, 97.0f},
    {0xA, 60.0f, 136.0f, 32.0f, 81.0f},
    {0xA, 101.0f, 136.0f, 4e+01f, 81.0f},
    {0xA, 160.0f, 120.0f, 85.0f, 85.0f},
    {0xA, 468.0f, 68.0f, 4e+01f, 4e+01f},
    {0xA, 244.0f, 206.0f, 268.0f, 48.0f},
    {0xA, 296.0f, 131.0f, 215.0f, 3e+01f},
    {0xB, 896.0f, 0.0f, 64.0f, 512.0f},
    {0xB, 650.0f, 0.0f, 2.4e+02f, 32.0f},
    {0xB, 0.0f, 0.0f, 6.4e+02f, 4.8e+02f},
};
static const unsigned int g_opDemoCharacters[6] = {
    0x00000000, 0x00000003, 0x00000004, 0x00000002, 0x0000000A, 0x00000008,
};
static const char *g_opDemoJointNames[6] = {
    "op_demo_mario_joint", "op_demo_peach_joint", "op_demo_koopa_joint", "op_demo_wario_joint", "op_demo_monster_joint", "op_demo_pacman_joint",
};
/* .sdata 0x806CF828: the two joints clCSPartsExplain hides. */
const char *g_dkDemoJointNames[2] = {
    "DK_demo_donkey_null_joint", "DK_demo_mario_null_joint",
};
static const CourseItemEvent kDemoItemEvents[7] = {
    {695.0f, 2, 50, 1}, {719.0f, 2, 50, 0}, {750.0f, 3, 57, 1}, {779.0f, 3, 57, 0},
    {800.0f, 4, 8, 1}, {839.0f, 4, 8, 0}, {-1.0f, -1, -1, 0},
};
/* The key frames of the sprite tracks below, one list per sprite. */
static const CourseSprKey kSprKeys1[3] = {
    {240.0f, 1152.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {438.0f, -1086.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys2[3] = {
    {240.0f, 2176.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {438.0f, -62.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys3[5] = {
    {440.0f, 118.0f, 240.0f, 2.2f, 2.2f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {444.0f, 125.2f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 208.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {508.0f, -80.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys4[5] = {
    {440.0f, 540.0f, 240.0f, 2.2f, 2.2f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {444.0f, 532.1f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 445.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {508.0f, 770.0f, 240.0f, 1.9f, 1.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys5[5] = {
    {440.0f, 142.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {460.0f, 142.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 142.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {505.0f, -90.0f, 78.0f, 0.9f, 0.9f, -0.9075712f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys6[5] = {
    {450.0f, 294.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {470.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {505.0f, 308.0f, -82.0f, 0.9f, 0.9f, -0.36651915f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys7[5] = {
    {460.0f, 476.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {480.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {505.0f, 702.0f, -1.0f, 0.9f, 0.9f, 1.2740903f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys8[5] = {
    {540.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {569.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {629.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {659.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys9[5] = {
    {540.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {569.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {629.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {659.0f, 320.0f, 120.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys10[5] = {
    {660.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {668.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {670.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {719.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys11[5] = {
    {660.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {668.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {670.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {682.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys12[5] = {
    {720.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {728.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {730.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {779.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys13[5] = {
    {720.0f, -146.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {728.0f, 91.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {730.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {742.0f, 150.0f, 380.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys14[5] = {
    {780.0f, -180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {788.0f, 108.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {790.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {839.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys15[5] = {
    {780.0f, -180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {788.0f, 108.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {790.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {802.0f, 180.0f, 83.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys16[5] = {
    {840.0f, -180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {848.0f, 108.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {850.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {899.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys17[5] = {
    {840.0f, -180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.0f},
    {848.0f, 108.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {850.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 1.0f},
    {862.0f, 180.0f, 83.0f, 1.0f, 1.0f, -1.5707964f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys18[5] = {
    {900.0f, 320.0f, 126.0f, 1.3f, 1.3f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {915.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1070.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1079.0f, 320.0f, 126.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys19[6] = {
    {973.0f, 151.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {983.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {988.0f, 151.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {993.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1079.0f, 151.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys20[6] = {
    {978.0f, 297.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {988.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {993.0f, 297.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {998.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1079.0f, 297.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys21[6] = {
    {983.0f, 409.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {993.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {998.0f, 409.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1003.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1079.0f, 409.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys22[6] = {
    {988.0f, 513.0f, -34.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {998.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1003.0f, 513.0f, 150.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1008.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1079.0f, 513.0f, 160.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys23[4] = {
    {1080.0f, 317.0f, 244.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1110.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1379.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys24[5] = {
    {1109.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1110.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1140.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1170.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys25[3] = {
    {1080.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1379.0f, 317.0f, 244.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys26[3] = {
    {1080.0f, 320.0f, 76.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1379.0f, 320.0f, 76.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys27[12] = {
    {1158.0f, 734.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1163.0f, 504.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1171.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1176.0f, 136.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1181.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1235.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1240.0f, 136.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1245.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1320.0f, 136.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1328.0f, 152.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1340.0f, -414.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys28[12] = {
    {1179.0f, 866.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1184.0f, 630.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1192.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1197.0f, 252.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1202.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1235.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1240.0f, 252.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1245.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1320.0f, 252.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1328.0f, 268.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1340.0f, -298.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys29[12] = {
    {1199.0f, 916.0f, 240.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1204.0f, 732.0f, 286.0f, 2.5f, 2.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1212.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1217.0f, 438.0f, 360.0f, 1.0f, 1.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1222.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1235.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1240.0f, 438.0f, 360.0f, 1.0f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1245.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1320.0f, 438.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1328.0f, 454.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1340.0f, -112.0f, 360.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys30[5] = {
    {1380.0f, -292.0f, 212.0f, 1.8f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1390.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1529.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1539.0f, 800.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys31[4] = {
    {1400.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1404.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1415.0f, 238.0f, 338.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys32[5] = {
    {1389.0f, 966.0f, 284.0f, 1.8f, 1.8f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1399.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1529.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1539.0f, -180.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys33[4] = {
    {1400.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {1404.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1415.0f, 398.0f, 396.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
/* The sales sprite tracks. The Jp tables use sprites 0..0x25, which are cut
 * from the at_sp_* textures; the En tables use 0x26 and up, from the
 * e_at_sp_* ones. isEnglishVersion() picks the En pair. */
static const CourseSprTrack kSprTracksJpCard[27] = {
    {kSprKeys1, 0x00000000, 0x00000000},
    {kSprKeys1, 0x00000002, 0x00000001},
    {kSprKeys2, 0x00000001, 0x00000000},
    {kSprKeys2, 0x00000003, 0x00000001},
    {kSprKeys3, 0x00000004, 0x00000000},
    {kSprKeys3, 0x00000006, 0x00000001},
    {kSprKeys4, 0x00000005, 0x00000000},
    {kSprKeys4, 0x00000007, 0x00000001},
    {kSprKeys8, 0x0000000C, 0x00000000},
    {kSprKeys10, 0x0000000A, 0x00000000},
    {kSprKeys11, 0x0000000A, 0x00000003},
    {kSprKeys12, 0x00000009, 0x00000000},
    {kSprKeys13, 0x00000009, 0x00000003},
    {kSprKeys14, 0x00000008, 0x00000000},
    {kSprKeys15, 0x00000008, 0x00000003},
    {kSprKeys16, 0x0000000B, 0x00000000},
    {kSprKeys17, 0x0000000B, 0x00000003},
    {kSprKeys18, 0x0000000D, 0x00000000},
    {kSprKeys25, 0x00000010, 0x00000000},
    {kSprKeys26, 0x00000013, 0x00000000},
    {kSprKeys23, 0x00000011, 0x00000000},
    {kSprKeys24, 0x00000012, 0x00000001},
    {kSprKeys30, 0x0000000E, 0x00000000},
    {kSprKeys31, 0x0000000E, 0x00000003},
    {kSprKeys32, 0x0000000F, 0x00000000},
    {kSprKeys33, 0x0000000F, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const CourseSprTrack kSprTracksJpNoCard[18] = {
    {kSprKeys1, 0x00000000, 0x00000000},
    {kSprKeys1, 0x00000002, 0x00000001},
    {kSprKeys2, 0x00000001, 0x00000000},
    {kSprKeys2, 0x00000003, 0x00000001},
    {kSprKeys3, 0x00000004, 0x00000000},
    {kSprKeys3, 0x00000006, 0x00000001},
    {kSprKeys4, 0x00000005, 0x00000000},
    {kSprKeys4, 0x00000007, 0x00000001},
    {kSprKeys8, 0x0000000C, 0x00000000},
    {kSprKeys10, 0x0000000A, 0x00000000},
    {kSprKeys11, 0x0000000A, 0x00000003},
    {kSprKeys12, 0x00000009, 0x00000000},
    {kSprKeys13, 0x00000009, 0x00000003},
    {kSprKeys14, 0x00000008, 0x00000000},
    {kSprKeys15, 0x00000008, 0x00000003},
    {kSprKeys16, 0x0000000B, 0x00000000},
    {kSprKeys17, 0x0000000B, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const CourseSprTrack kSprTracksEnCard[31] = {
    {kSprKeys1, 0x00000026, 0x00000000},
    {kSprKeys1, 0x0000002B, 0x00000001},
    {kSprKeys2, 0x00000027, 0x00000000},
    {kSprKeys2, 0x0000002C, 0x00000001},
    {kSprKeys5, 0x00000028, 0x00000000},
    {kSprKeys5, 0x0000002D, 0x00000001},
    {kSprKeys6, 0x00000029, 0x00000000},
    {kSprKeys6, 0x0000002E, 0x00000001},
    {kSprKeys7, 0x0000002A, 0x00000000},
    {kSprKeys7, 0x0000002F, 0x00000001},
    {kSprKeys9, 0x00000030, 0x00000000},
    {kSprKeys10, 0x00000033, 0x00000000},
    {kSprKeys11, 0x00000033, 0x00000003},
    {kSprKeys12, 0x00000032, 0x00000000},
    {kSprKeys13, 0x00000032, 0x00000003},
    {kSprKeys14, 0x00000031, 0x00000000},
    {kSprKeys15, 0x00000031, 0x00000003},
    {kSprKeys16, 0x00000034, 0x00000000},
    {kSprKeys17, 0x00000034, 0x00000003},
    {kSprKeys19, 0x00000035, 0x00000000},
    {kSprKeys20, 0x00000036, 0x00000000},
    {kSprKeys21, 0x00000037, 0x00000000},
    {kSprKeys22, 0x00000038, 0x00000000},
    {kSprKeys27, 0x00000039, 0x00000000},
    {kSprKeys28, 0x0000003A, 0x00000000},
    {kSprKeys29, 0x0000003B, 0x00000000},
    {kSprKeys30, 0x0000003C, 0x00000000},
    {kSprKeys31, 0x0000003C, 0x00000003},
    {kSprKeys32, 0x0000003D, 0x00000000},
    {kSprKeys33, 0x0000003D, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
static const CourseSprTrack kSprTracksEnNoCard[30] = {
    {kSprKeys1, 0x00000026, 0x00000000},
    {kSprKeys1, 0x0000002B, 0x00000001},
    {kSprKeys2, 0x00000027, 0x00000000},
    {kSprKeys2, 0x0000002C, 0x00000001},
    {kSprKeys5, 0x00000028, 0x00000000},
    {kSprKeys5, 0x0000002D, 0x00000001},
    {kSprKeys6, 0x00000029, 0x00000000},
    {kSprKeys6, 0x0000002E, 0x00000001},
    {kSprKeys7, 0x0000002A, 0x00000000},
    {kSprKeys7, 0x0000002F, 0x00000001},
    {kSprKeys10, 0x00000033, 0x00000000},
    {kSprKeys11, 0x00000033, 0x00000003},
    {kSprKeys12, 0x00000032, 0x00000000},
    {kSprKeys13, 0x00000032, 0x00000003},
    {kSprKeys14, 0x00000031, 0x00000000},
    {kSprKeys15, 0x00000031, 0x00000003},
    {kSprKeys16, 0x00000034, 0x00000000},
    {kSprKeys17, 0x00000034, 0x00000003},
    {kSprKeys19, 0x00000035, 0x00000000},
    {kSprKeys20, 0x00000036, 0x00000000},
    {kSprKeys21, 0x00000037, 0x00000000},
    {kSprKeys22, 0x00000038, 0x00000000},
    {kSprKeys27, 0x00000039, 0x00000000},
    {kSprKeys28, 0x0000003A, 0x00000000},
    {kSprKeys29, 0x0000003B, 0x00000000},
    {kSprKeys30, 0x0000003C, 0x00000000},
    {kSprKeys31, 0x0000003C, 0x00000003},
    {kSprKeys32, 0x0000003D, 0x00000000},
    {kSprKeys33, 0x0000003D, 0x00000003},
    {0, 0x00000000, 0x00000000},
};
/* The coins of the attract demo race (CoinSystem_Init; flags 2 ends it). */
static const SpawnRow kDemoCoinTable[10] = {
    {-64.2272f, 0.0f, -1.5167f, 0},
    {-48.475f, 0.0f, -16.8692f, 0},
    {-32.245f, 0.0f, -1.5167f, 0},
    {-15.5375f, 0.0f, -16.8692f, 0},
    {0.2148f, 0.0f, -1.5167f, 0},
    {16.4447f, 0.0f, -16.8692f, 0},
    {34.5963f, 0.0f, -1.5167f, 0},
    {50.3486f, 0.0f, -16.8692f, 0},
    {66.5785f, 0.0f, -1.5167f, 0},
    {0.0f, 0.0f, 0.0f, 2},
};
}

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


#include "game/types/ListNode.h"
#include "game/types/ListIter.h"

extern "C" {
#include "game/clCSPartsPlayDemo.h"

}

#include "game/types/clSceneInterface.h"

#include "game/types/clCSSceneAttract.h"

#include "game/types/NamCamCapture.h"

/* The NamCam page: the live camera picture (NamCamCapture), unless the
 * camera is switched off in the settings. */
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

#include "game/types/KartVisual.h"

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
    TPLHolder *res;
};

/* A G2DSprite's storage (0x94 bytes). G2DSprite's destructor is out of line
 * in this tree, and the list's erase calls nothing, so this view keeps it
 * out; the copy is G2DSprite's assignment. */
struct SprDraw {
    char pad0[0x2C];
    int drawMode;       /* G2DSprite::drawMode */
    char pad30[0x94 - 0x30];
    SprDraw() {}
    SprDraw(const SprDraw &o) { *(G2DSprite *)this = *(const G2DSprite *)&o; }
};

/* One queued sprite draw: its texture holder and sprite. */
struct SprInst {
    TPLHolder *res;
    SprDraw d;
    SprInst(TPLHolder *r) {
        G2DNodeDesc_ctor(&d);
        res = r;
    }
    ~SprInst();
};

static inline TPLHolder *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key);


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
                n->res->DrawAtZ((G2DSprite *)&n->d, -1.0f);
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
                        delete (*n).res;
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
                delete v.res;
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

public:
    clACamera *AcquireACamera(int id);
    LObjList *AcquireLights(int id);
    void *Acquire(unsigned int id, unsigned int type);
    clNormal3D *AcquireModel(int id);
};

static inline TPLHolder *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key) {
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
        v.res = new TPLHolder(g_attractSpriteFiles[key]);
        cache->push_back(v);
        return v.res;
    }
}

#include "game/types/clNormal3D.h"

#include "game/types/clItemBoxResponder.h"

/* One demo kart of the explain page: a KartDriver with its tornado effect,
 * which answers item boxes with its position. */
class clCSPartsKart : public clItemBoxResponder {
public:
    virtual ~clCSPartsKart();
    virtual int Respond(float *x, float *y, float *z);
    KartDriver *robj;
    KartVisual *effect;
    float mtx[3][4];
    float pos[3];

    clCSPartsKart(int id, int slot) : clItemBoxResponder(pos) {
        PSMTXIdentity(mtx);
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        robj = new KartDriver;
        robj->InitFull(0, id, mtx, slot, 0, 0);
        effect = new KartVisual(0, robj, 0.0f, 0.0f, id, 1, 0.0f);
    }
};

#include "game/types/HomingMarker.h"

/* The explain page: two karts on a course model under an animated camera,
 * the first locking on to the second with a homing marker. */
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
    HomingMarker *marker; /* objs[0]'s lock-on marker, aimed at objs[1] */
    SprScene *cache;

    clCSPartsExplain();
};


/* clACamera: the 3D scene that plays its camera animation. */
#include "game/types/clACamera.h"

#include "game/types/LObjList.h"

#include "game/types/clLensFlare.h"

#include "game/types/ConfettiField.h"

#include "game/types/TextManager.h"

/* The course demo page: six karts on the course under keyed camera
 * animations, with sprite tracks (CourseSprTrack), a lens flare and
 * confetti. */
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
    const CourseSprTrack *tracks;
    unsigned char bgmOn;
    unsigned char active;
    char pad2A[2];
    unsigned int keyIdx;
    float keyT;
    KartDriver *drivers[6];
    KartVisual *effects[6];
    float mtx[6][3][4];
    HSD_JObj *jobjs[6];
    unsigned char hidden[6];
    char pad1A2[2];
    int color;
    clLensFlare *flare;
    ConfettiField *confetti;
    unsigned char confettiOn;
    char pad1B1[3];
    VObjPair *pair;
    SprScene *list;
    TextManager *arr;

    clCSPartsSales(int noBgm); /* 0 on the attract loop's first pass: start the BGM */
};

#include "game/types/Sprite.h"

#include "game/types/GXStateSaver.h"

/* The Nintendo logo page (at_sp_nintendo_j.tpl, e_at_sp_nintendo.tpl in
 * English), on white. */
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
            TEXLoadPalette_Retry(&palette, "e_at_sp_nintendo.tpl");
        } else {
            TEXLoadPalette_Retry(&palette, "at_sp_nintendo_j.tpl");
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
    GXStateSaver tex;
};

/* The Namco logo page (at_sp_namco.tpl, e_at_sp_namco.tpl in English). */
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
            TEXLoadPalette_Retry(&palette, "e_at_sp_namco.tpl");
        } else {
            TEXLoadPalette_Retry(&palette, "at_sp_namco.tpl");
        }
        TEXBindPaletteEntry_RGB(palette, &texObj, 0);
    }
    int state;
    float t;
    unsigned char alpha;
    char padD[3];
    TEXPalette *palette;
    GXTexObj texObj;
    GXStateSaver tex;
};

/* The ranking page of one cup (the scene steps through the six). */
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

/* The title page: the title sprite for the region, shown for `duration`
 * frames with a fade at each end. */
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
        unused10 = flag;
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
            sprite->SeekEnd();
        }
        Update();
    }
    int lang;
    int state;
    float alpha;
    unsigned char unused10; /* 1 when the scene draws the page at once (step 5), 0 for step 6; nothing reads it */
    int timer;
    int duration;
    unsigned char on;
    int coinsNeeded;
    Sprite *sprite;
};

/* The keyed NamCam page: the camera picture with a banner and a
 * scrolling ticker. */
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

/* the characters of the two demo karts */
static const int kDemoKartCharas[2] = {6, 0};
/* the logo quad's width and height */
static const float kLogoSize[2] = {269.0f, 16.0f};

static inline void RaceDrawLogo(float alpha) {
    if (alpha <= 0.0f) {
        return;
    }
    {
        ResCtrl c;
        float h, w;
        w = kLogoSize[0];
        h = kLogoSize[1];
        c.mode = RESCTRL_TEV_COLOR;
        c.SetSize(w, h);
        c.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
        c.Show(0.5f * w + 99.0f, 0.5f * h + 309.0f, 1.0f);
        c.DrawOnce(6);
    }
}

#include "game/JObjInline.h"

/* clACamera has no setter for its frame; Tick(-1.0f) then shows it as is. */
static inline void CamAnim_SetFrame(clACamera *c, float f) {
    if (c->frame < 0.0f || f < 0.0f) {
        return;
    }
    c->restart = 1;
    c->frame = f;
}

#include "game/types/CourseEnvironment.h"

#include "game/types/clShadow.h"

/* The keyed demo: up to 21 scenes (camera, lights and model each) played
 * in turn, with karts, sprites and a coin, driven by an AttractScriptEntry
 * script. */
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
    clACamera *objs[21];
    LObjList *lists[21];
    clNormal3D *models[21];
    KartDriver *drivers[11];
    KartVisual *effects[11];
    float mtx[11][3][4];
    unsigned char active[11];
    char pad397;
    RaceUV uv[11];
    Sprite *sprites[48];
    int spriteOn[48];
    unsigned int stream;
    clCSModel *coin;
    AttractScriptEntry *script;
    int scriptCount;
};

static inline void LoadCam_(clCSPartsSales2 *self, int mode, const char *path) {
    /* objs[mode], through a pointer moved by mode words; indexing
     * self->objs[mode] directly addresses it differently (tried) */
    clCSPartsSales2 *slot = (clCSPartsSales2 *)((char *)self + mode * 4);
    if (slot->objs[0] == 0) {
        slot->objs[0] = new clACamera(path);
        if (slot->objs[0] != 0) {
            slot->objs[0]->Start(0.0f, 1.0f);
        }
        if (slot->objs[0] != 0) {
            slot->objs[0]->Tick(-1.0f);
        }
    }
}

#include "game/types/TaEntry.h"

static inline void TaDrawTitle(void *db, TaEntry *e, float x, float y) {
    if (db != 0) {
        const char *name = ((clRankLog *)db)->GetTitleName(e->title, e->titleCount, e->chara, 0);
        if (name != 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1Scaled(0, x, y, 0.9f, 1.0f, name);
            } else {
                Draw2D_TextF1Scaled(0, x, y, 0.8f, 1.0f, name);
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
        self->jobjs[i] = self->scene->ResolveJointByName(g_opDemoJointNames[i]);
        if (self->jobjs[i] != 0) {
            PSMTXCopy(JObjGetMtxPtr(self->jobjs[i]), self->mtx[i]);
            if (self->hidden[i]) {
                self->effects[i]->ResumeTireEffect(0.0f);
                self->hidden[i] = 0;
            }
        } else if (!self->hidden[i]) {
            self->mtx[i][1][3] = -800.0f;
            self->effects[i]->SuppressTireEffect();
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


/* An unscaled, unrotated, untinted layer-0 sprite of clCSPartsExplain. */
#define COURSE_DRAW(id, flags, x, y, a) \
    this->cache->Draw(0, id, flags, x, y, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, a)

extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsExplain_Create(void);
extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int noBgm);
extern "C" void clCSPartsSales2_ApplyScriptPart(clCSPartsSales2 *self, int part, int arg);

inline SprInst::~SprInst() {}

inline void clCSPartsNamcam::Draw() {
    SpriteHandle_DrawSingleLayer(0);
    if (cam != 0) {
        cam->Draw(145.0f, 20.0f, 465.0f, 260.0f, (float)g_backupData.panel.namCamOffsetX, (float)g_backupData.panel.namCamOffsetY);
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
    char *handle;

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
    Draw2D_SpriteScaled(1, 320.0f, 144.0f, 0.75f, 0.75f, RES_NAMCAM_GUIDE_MARIO, 0);
    if (noCam) {
        Draw2D_Sprite(1, 320.0f, 160.0f, RES_NAMCAM_CAMERA_UNAVAILABLE, 0);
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
            alpha = Saturate<float>(1.0f - t / fade, 0.0f, 1.0f);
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
        alpha = Saturate<float>(t / fade, 0.0f, 1.0f);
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
/* The item boxes are read with the macro here: the unit has no earlier use of
 * teSingleton<clItemBoxManager>::GetInstance(), so it would stay a call. */
inline void clCSPartsExplain::Draw() {
    if (this->active && this->cam != 0) {
    if (this->cam->Ready()) {
        int j;
        this->lobjs->ApplyForCObj();
        this->cam->DebugFlush();
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        this->stage->RenderJObjTree(7);
        for (j = 0; j < 2; j++) {
            if (this->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(this->jobjs[j], 0x10);
                this->objs[j]->effect->DispatchEffectRenderByState();
                HSD_JObjDispAll(this->jobjs[j], 0, 7, 0);
                this->objs[j]->effect->EndRenderOverride();
                this->objs[j]->effect->SubmitRender();
                HSD_JObjSetFlagsAll(this->jobjs[j], 0x10);
            }
        }
        this->scene->RenderJObjTree(7);
        Scene_DrawItemsAndFlush();
        if (this->t < 300.0f) {
            SINGLETON_INSTANCE(teSingleton<clItemBoxManager>::ms_instance)->Draw();
        }
        if (this->t >= 600.0f) {
            CoinRows_DrawTimed();
        }
        if (this->t >= 300.0f && this->t < 600.0f) {
            this->marker->Draw();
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
    this->cam = this->cache->AcquireACamera(this->phase);
    this->lobjs = this->cache->AcquireLights(this->phase);
    this->scene = this->cache->AcquireModel(this->phase);

    if (this->cam != 0) {
        CamAnim_SetFrame(this->cam, this->phaseT);
        this->cam->Tick(-1.0f);
    }
    if (this->scene != 0) {
        this->scene->SetAnimFrame(this->phaseT);
        this->scene->Exec();
    }
    SetCourseScene3D(this->cam);

    for (i = 0; i < 2; i++) {
        this->objs[i]->robj->itemBus->SnapshotAndFullReset();
        this->jobjs[i] = this->scene->ResolveJointByName(g_dkDemoJointNames[i]);
        jobj = this->jobjs[i];
        if (jobj != 0) {
            HSD_JObjSetupMatrix(jobj);
            VObjD_SetMtx(this->objs[i], jobj->mtx);
            if (this->hidden[i]) {
                this->objs[i]->effect->ResumeTireEffect(0.0f);
                this->objs[i]->effect->ResetTireStrength(0.0f, 1.0f);
                this->hidden[i] = 0;
            }
        } else if (!this->hidden[i]) {
            float m[3][4];
            PSMTXTrans(m, 0.0f, -800.0f, 0.0f);
            VObjD_SetMtx(this->objs[i], m);
            this->objs[i]->effect->SuppressTireEffect();
            this->hidden[i] = 1;
        }
        this->objs[i]->robj->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        this->objs[i]->effect->Tick(0);
        this->objs[i]->robj->itemBus->TickStruckFrames();
    }

    t = this->t;
    if (t >= 300.0f && t < 600.0f) {
        if (300.0f == t) {
            this->marker->SetTarget(this->objs[1]->robj);
            this->marker->Start();
        }
        if (550.0f == this->t) {
            this->marker->Stop();
        }
        this->marker->Update();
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
        SINGLETON_INSTANCE(teSingleton<clItemBoxManager>::ms_instance)->Update();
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
            this->alpha = Saturate<float>(1.0f - this->t / fadeLen, 0.0f, 1.0f);
        } else if (this->t > 900.0f - fadeLen) {
            this->alpha = Saturate<float>((this->t - (900.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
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
    delete this->marker;
    for (i = 0; i < 2; i++) {
        delete this->objs[i];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    if (this->stage != 0) {
        delete this->stage;
    }
    delete this->cache;
    delete teSingleton<clItemBoxManager>::ms_instance;
    teSingleton<clItemBoxManager>::ms_instance = 0;
    CoinSystem_Shutdown();
    delete teSingleton<clDrawManager>::ms_instance;
    teSingleton<clDrawManager>::ms_instance = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
inline void clCSPartsExplain::Release() {
    delete this;
}
inline int clCSPartsKart::Respond(float *x, float *y, float *z) {
    *x = mtx[0][2];
    *y = mtx[1][2];
    *z = mtx[2][2];
    return 1;
}
inline clCSPartsKart::~clCSPartsKart() {
    delete effect;
    delete robj;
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
    Vec eye = { 0.0f, 0.0f, 1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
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
/* The menu input singleton (CardCreate_Page.cpp keeps it). The unit sees it with its
 * inline destructors and emits weak tables for it, which the linker drops
 * (zero-filled in place, as in the target); the delete in the constructors
 * asks for them. */
#include "game/types/clMenuInput.h"
inline void clCSPartsNintendo::Draw() {
    float proj[4][4];
    float view[3][4];

    tex.Save();
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = { 0.0f, 0.0f, 1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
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
    GXColor color = { 0xFF, 0xFF, 0xFF, 0 };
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
    tex.Restore();
}
inline unsigned char clCSPartsNintendo::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsNintendo::Update() {
    if (state != STATE_DONE) {
        if (t < 30.0f) {
            alpha = 255.0f * Saturate<float>(t / 30.0f, 0.0f, 1.0f);
        } else if (t >= 90.0f) {
            alpha = 255.0f * (1.0f - Saturate<float>((t - 90.0f) / 28.0f, 0.0f, 1.0f));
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

    tex.Save();
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, GX_ALWAYS, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = { 0.0f, 0.0f, 1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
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
    GXColor color = { 0xFF, 0xFF, 0xFF, 0 };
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
    tex.Save();
}
inline unsigned char clCSPartsNamco::IsDone() {
    return state == STATE_DONE;
}
inline void clCSPartsNamco::Update() {
    if (state != STATE_DONE) {
        if (t < 30.0f) {
            alpha = 255.0f * Saturate<float>(t / 30.0f, 0.0f, 1.0f);
        } else if (t >= 90.0f) {
            alpha = 255.0f * (1.0f - Saturate<float>((t - 90.0f) / 28.0f, 0.0f, 1.0f));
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
static const PairPos kPairPositions[5] = {
    { 20.0f, 30.0f }, { 320.0f, 40.0f }, { 560.0f, 20.0f }, { 10.0f, 440.0f }, { 580.0f, 450.0f },
};
static const float kPairStartTimes[5] = {
    6.0f, 8.0f, 10.0f, 5.0f, 7.0f,
};
static const PairPos kPairPos = {320.0f, -50.0f};

inline VObjPair::VObjPair() {
    int k;
    a = new clCSModel("cream_l.dat", 0);
    b = new clCSModel("eff_plate_cream_s.dat", 0);
    started = 0;
    mode = 0;
    t = 0.0f;
    for (k = 0; k < 5; k++) {
        on[k] = 1;
        pos[k].x = kPairPositions[k].x;
        pos[k].y = kPairPositions[k].y;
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
                    float s = 0.03f * Saturate<float>((t - kPairStartTimes[i]) / 3.0f, 0.0f, 1.0f);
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
                float s = 0.055f * Saturate<float>(t / 3.0f, 0.0f, 1.0f);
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
    db = teSingleton<clRankLog>::GetInstance();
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
    Draw2D_Sprite(0, 320.0f, 45.0f, RES_SEL_BAR_ORANGE, 0);
    Draw2D_Sprite(0, 110.0f + slideL, 60.0f, course + RES_CARD_STAGE_MARIO, 0);
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "TIME ATTACK　RANKING");
    } else {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "タイムアタック　ランキング");
    }
    Draw2D_Sprite(0, 320.0f + slideL, 137.0f, 0x76A, 0);
    Draw2D_Sprite(0, 144.0f + slideL, 127.0f, course * 2 + RES_SEL4_COURSE_NAME_0, 0);
    Draw2D_Sprite(0, slideL + sx, 127.0f, RES_SEL4_RANK_1ST, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 157.0f, RES_SEL4_NORMAL, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 214.0f, RES_SEL4_REVERSE, 0);
    Draw2D_Sprite(0, 320.0f + slideL, 317.0f, 0x76A, 0);
    Draw2D_Sprite(0, 144.0f + slideL, 307.0f, course * 2 + 0x751, 0);
    Draw2D_Sprite(0, slideL + sx, 307.0f, RES_SEL4_RANK_1ST, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 337.0f, RES_SEL4_NORMAL, 0);
    Draw2D_Sprite(0, 101.0f + slideR, 394.0f, RES_SEL4_REVERSE, 0);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 0, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 0, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 180.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 177.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 180.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0, 0);
    }
    if (db != 0) {
        name = ((clRankLog *)db)->GetTitleName(e->title, e->titleCount, e->chara, 0);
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
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 236.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 240.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 360.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 357.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 360.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 364.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 1);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 1);
    Draw2D_WTextF1(0, 68.0f + slideR, 416.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 412.0f, Chara_GetIconId(e->chara), 0);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 416.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0, 0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 420.0f);

    if (!started) {
        started = 1;
    }
    fade = g_attractFadeFrames;
    now = t;
    if (now < fade) {
        alpha = Saturate<float>(1.0f - now / fade, 0.0f, 1.0f);
    } else if (now > 300.0f - fade) {
        alpha = Saturate<float>((now - (300.0f - fade)) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
    if ((t += 1.0f) >= 300.0f) {
        state = STATE_DONE;
    }
}
inline clCSPartsRanking::~clCSPartsRanking() {
    delete teSingleton<clDrawManager>::ms_instance;
    teSingleton<clDrawManager>::ms_instance = 0;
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
            c.mode = RESCTRL_TEV_COLOR;
            c.SetSize(w, h);
            c.SetColor(0xFFFFFFFF);
            c.Show(0.5f * w + 98.0f, 0.5f * h + 309.0f, 1.0f);
            c.DrawOnce(6);
        }
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, 1.0f, RES_TITLE_YEAR_2007_E, 0);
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
static const DemoPhase g_salesCameraKeys[10] = {
    {200.0f, 0},
    {100.0f, 1},
    {120.0f, 2},
    {60.0f, 3},
    {60.0f, 4},
    {60.0f, 5},
    {240.0f, 6},
    {300.0f, 7},
    {180.0f, 8},
    {240.0f, 9},
};
/* Nothing reads it. */
static const char *sDemoArchive = "DN_stadium_short_a.dat";

inline void clCSPartsSales::Draw() {
    if (this->active && this->cam->Ready()) {
        int j;
        this->lobjs->ApplyForCObj();
        this->cam->DebugFlush();
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        this->stage->RenderJObjTree(7);
        for (j = 0; j < 6; j++) {
            if (this->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(this->jobjs[j], 0x10);
                this->effects[j]->DispatchEffectRenderByState();
                HSD_JObjDispAll(this->jobjs[j], 0, 7, 0);
                this->effects[j]->EndRenderOverride();
                this->effects[j]->SubmitRender();
                HSD_JObjSetFlagsAll(this->jobjs[j], 0x10);
            }
        }
        this->scene->RenderJObjTree(7);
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
    TPLHolder *res;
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
    res->InitSprite((G2DSprite *)&inst.d);
    inst.res->SelectTexture((G2DSprite *)&inst.d, 0);
    ((G2DSprite *)&inst.d)->SetRect((G2DRect *)&e->x, 0, 0);
    ((G2DSprite *)&inst.d)->SetPos(x, y, 1.0f);
    ((G2DSprite *)&inst.d)->SetScale(sx, sy);
    ((G2DSprite *)&inst.d)->SetAngle(rot);
    ((G2DSprite *)&inst.d)->SetRGBA((int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b), (int)(255.0f * a));
    if (flags & 1) {
        ((G2DSprite *)&inst.d)->SetBlend(4, 1);
    }
    if (flags & 2) {
        inst.d.drawMode = G2D_DRAW_TINT;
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
    this->cam = this->list->AcquireACamera(g_salesCameraKeys[this->keyIdx].id);
    this->lobjs = this->list->AcquireLights(g_salesCameraKeys[this->keyIdx].id);
    this->scene = this->list->AcquireModel(g_salesCameraKeys[this->keyIdx].id);
    if (this->cam != 0) {
        CamAnim_SetFrame(this->cam, this->keyT);
        this->cam->Tick(-1.0f);
    }
    if (this->scene != 0) {
        this->scene->SetAnimFrame(this->keyT);
        this->scene->Exec();
    }
    SetCourseScene3D(this->cam);
    CourseScene_UpdateJoints(this);
    for (n = 0; n < 6; n++) {
        this->drivers[n]->itemBus->SnapshotAndFullReset();
    }
    for (i = 0;; i++) {
        if (kDemoItemEvents[i].time < 0.0f) {
            break;
        }
            if (this->t == kDemoItemEvents[i].time) {
                if (kDemoItemEvents[i].set) {
                    this->drivers[kDemoItemEvents[i].kart]->itemBus->ApplyItemEventSet(kDemoItemEvents[i].item, 1);
                    this->effects[kDemoItemEvents[i].kart]->SetSecondaryItemVisual(kDemoItemEvents[i].item, 1);
                    if (kDemoItemEvents[i].item == 50) {
                        this->drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 0.20943947f;
                    }
                } else {
                    this->drivers[kDemoItemEvents[i].kart]->itemBus->ApplyItemEventClear(kDemoItemEvents[i].item);
                    this->effects[kDemoItemEvents[i].kart]->ClearItemVisual(kDemoItemEvents[i].item);
                    if (kDemoItemEvents[i].item == 50) {
                        this->drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 0.0f;
                    }
                }
            }
    }
    if (1080.0f == this->t) {
        this->effects[2]->SuppressTireEffect();
        this->effects[4]->SuppressTireEffect();
        this->effects[5]->SuppressTireEffect();
    }
    if (1234.0f == this->t) {
        this->effects[2]->ResumeTireEffect(1.0f);
    }
    if (1243.0f == this->t) {
        this->effects[5]->ResumeTireEffect(1.0f);
    }
    if (1270.0f == this->t) {
        this->effects[4]->ResumeTireEffect(1.0f);
    }
    if (1560.0f == this->t) {
        this->color = 16;
        this->effects[3]->ResetTireStrength(1.0f, 1.0f);
        this->effects[0]->ResetTireStrength(1.0f, 1.0f);
    }
    for (i = 0; i < 6; i++) {
        this->drivers[i]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        this->effects[i]->Tick(0);
        if (this->jobjs[i] != 0) {
            this->effects[i]->SetTerrainTypes(this->color, this->color);
        } else {
            this->effects[i]->SetTerrainTypes(0, 0);
        }
    }
    for (n = 0; n < 6; n++) {
        this->drivers[n]->itemBus->TickStruckFrames();
    }
    for (i = 0; this->tracks[i].keys != 0; i++) {
        const CourseSprKey *k = this->tracks[i].keys;
        if (!(this->t < k[0].time)) {
            int id = this->tracks[i].id;
            int flags = this->tracks[i].flags;
            int j;
            for (j = 1;; j++) {
                if (k[j].time < 0.0f) {
                    break;
                }
                if (!(this->t > k[j].time)) {
                    const CourseSprKey *b = &k[j];
                    const CourseSprKey *a = b - 1;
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
        this->flare->Update();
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
        float a = Saturate<float>((this->t - 1715.0f) / 5.0f, 0.0f, 1.0f);
        switch (this->variant) {
        case 1:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x55, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, 0x56, 0);
            break;
        case 2:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_LOGO_E, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_STRIP_E, 0);
            break;
        default:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_LOGO, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_STRIP, 0);
            Draw2D_SpriteRGBA(0, 576.0f, 130.0f, 1.0f, 1.0f, 1.0f, a, RES_RANK_2ND, 0);
            break;
        }
        this->arr->SetPos(280.0f, 16.0f);
        this->arr->SetScale(1.0f, 1.0f);
        TextRenderer_Draw(TextRenderer_GetInstance(), this->arr, 0);
        this->arr[1].SetPos(280.0f, 32.0f);
        this->arr[1].SetScale(1.0f, 1.0f);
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
            this->alpha = Saturate<float>((this->t - (2100.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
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
                delete (clNormal3D *)obj;
                break;
            case 1:
                delete (clCamera *)obj;
                break;
            case 2:
                delete (clACamera *)obj;
                break;
            case 3:
                delete (LObjList *)obj;
                break;
            default:
                delete obj;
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
        delete this->stage;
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
    delete teSingleton<clDrawManager>::ms_instance;
    teSingleton<clDrawManager>::ms_instance = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
inline void clCSPartsSales::Release() {
    delete this;
}
/* two frame clear colours, RGB */
static const unsigned char kClearColors[8] = {0, 0, 0, 255, 255, 255, 0, 0};
static const CourseModeInfo g_salesPages[21] = {
    {0x1, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut0"},
    {0x78, 0xD, 1, 0, {0, 0}, 0x0, 0x0, "cut1"},
    {0x78, 0xE, 1, 0, {0, 0}, 0x0, 0x0, "cut2"},
    {0x78, 0xF, 1, 0, {0, 0}, 0x0, 0x0, "cut3"},
    {0xF0, 0x10, 1, 1, {0, 0}, 0xF0, 0x0, "cut4"},
    {0x78, 0x11, 1, 1, {0, 0}, 0x0, 0x0, "cut5"},
    {0xB4, 0x12, 1, 1, {0, 0}, 0xB4, 0x0, "cut6"},
    {0xF0, 0x13, 1, 1, {0, 0}, 0xAF, 0x0, "cut7"},
    {0xD2, 0x14, 1, 1, {0, 0}, 0xB4, 0x0, "cut8"},
    {0x59, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut9"},
    {0x3C, 0x15, 0, 0, {0, 0}, 0x0, 0x1, "cut10"},
    {0x78, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut11"},
    {0xB4, 0x16, 0, 0, {0, 0}, 0x0, 0x1, "cut12"},
    {0x78, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut13"},
    {0x78, 0x17, 1, 1, {0, 0}, 0x0, 0x0, "cut14"},
    {0xB4, 0x18, 1, 1, {0, 0}, 0x0, 0x0, "cut15"},
    {0x5A, 0x19, 1, 1, {0, 0}, 0x0, 0x0, "cut16"},
    {0x96, 0x1A, 1, 1, {0, 0}, 0x0, 0x0, "cut17"},
    {0xF0, -1, 0, 0, {0, 0}, 0x0, 0x0, "cut18"},
    {0xF0, 0x1B, 1, 1, {0, 0}, 0xF0, 0x0, "cut19"},
    {0xBE, 0x1C, 0, 0, {0, 0}, 0x0, 0x0, "cut20"},
};
static const RaceKartDescR g_salesKarts[11] = {
    {0x00000000, "chara_mario_null_joint", 1, 1},
    {0x00000003, "chara_peach_null_joint", 1, 1},
    {0x00000006, "chara_donkey_null_joint", 1, 1},
    {0x00000008, "chara_pacman_null_joint", 1, 1},
    {0x0000000A, "chara_monster_null_joint", 1, 1},
    {0x00000007, "chara_yoshi_null_joint", 1, 0},
    {0x00000002, "chara_wario_null_joint", 0, 1},
    {0x00000001, "chara_luigi_null_joint", 0, 1},
    {0x00000005, "chara_kinopio_null_joint", 0, 1},
    {0x0000000C, "chara_mamechi_null_joint", 0, 1},
    {0x0000000B, "chara_waluigi_null_joint", 0, 1},
};
static const int g_salesSpriteIds[48] = {
    0x000000D3, 0x00000139, 0x000000D4, 0x000000D7, 0x000000D8, 0x000000D6, 0x000000D1, 0x000000CF, 0x000000CE, 0x0000012D, 0x000000D0, 0x0000012C, 0x0000012E, 0x0000012F, 0x00000130, 0x000000D2, 0x00000131, 0x00000132, 0x00000133, 0x00000134, 0x00000135, 0x00000136, 0x00000137, 0x00000138, 0x000000D3, 0x00000139, 0x000000D4, 0x000000D7, 0x000000D8, 0x000000D6, 0x000000D1, 0x000000CF, 0x000000CE, 0x0000012D, 0x000000D0, 0x0000012C, 0x0000012E, 0x0000012F, 0x00000130, 0x000000D2, 0x00000131, 0x00000132, 0x00000133, 0x00000134, 0x00000135, 0x00000136, 0x00000137, 0x00000138,
};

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
        if (IsCardPlayAvailable() == 1) {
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
    lights = HSD_LObjLoadDesc(GetCourseLightDesc());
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
                drivers[i]->InitModels(0, g_salesKarts[i].character, mtx[i], i, 0, 0);
            }
            effects[i] = new KartVisual(0, drivers[i], 0.0f, 0.0f, g_salesKarts[i].character, 1, 0.0f);
            effects[i]->ResetTireStrength(0.0f, 1.0f);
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
    clCSPartsSales2_LoadModeModel(this, this->mode);
    enum { ToonSmoke = 149, ToonSmokeS = 150 };
    FileLoader_Open(g_effectModelTable[ToonSmoke].archive);
    FileLoader_Open(g_effectModelTable[ToonSmokeS].archive);
    for (i = 0; i < scriptCount; i++) {
        AttractScriptEntry *e = &script[i];
        int type = e->type;
        if (type == 4 || (unsigned int)(type - 5) <= 2 || type == 8) {
            if (e->scene < this->mode) {
                clCSPartsSales2_ApplyScriptPart(this, type, e->arg);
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
                        delete this->models[k];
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
            clCSPartsSales2_LoadModeModel(this, next);
        }
    }
    if (g_salesPages[this->mode].id != -1) {
        if (this->objs[this->mode] != 0) {
            CamAnim_SetFrame(this->objs[this->mode], (float)this->timer);
            this->objs[this->mode]->Tick(-1.0f);
        }
        if (this->models[this->mode] != 0) {
            this->models[this->mode]->SetAnimFrame((float)this->timer);
            this->models[this->mode]->Exec();
        }
        SetCourseScene3D(this->objs[this->mode]);
        if (this->objs[this->mode] != 0 && this->camera != 0) {
            this->objs[this->mode]->GetInterest(&scissor);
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
                    delete this->sprites[j];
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
            DrawEffect *eff = DrawEffect_SpawnByType((unsigned char)this->script[this->scriptIdx].arg);
            if (eff != 0) {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                if (this->script[this->scriptIdx].joint != 0 && this->models[this->mode] != 0) {
                    HSD_JObj *jobj = this->models[this->mode]->ResolveJointByName(this->script[this->scriptIdx].joint);
                    if (jobj != 0) {
                        HSD_JObjSetupMatrix(jobj);
                        Mtx44_GetTranslation_RowMajor(&pos, jobj->mtx);
                        Vec3_Copy(&eff->pos, &pos);
                    }
                }
                g_drawEffectTypeCallbacks[this->script[this->scriptIdx].arg](eff);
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
                this->stream = ClStream_PlayMono(VoiceClip_Get(this->script[this->scriptIdx].arg)->path, 0, 0);
                if (this->stream != -1) {
                    ClStream_SetVolume(this->stream, (g_backupData.sound.streamVolume & 0x7F) * 2);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            clCSPartsSales2_ApplyScriptPart(this, this->script[this->scriptIdx].type, this->script[this->scriptIdx].arg);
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
            this->drivers[i]->itemBus->SnapshotAndFullReset();
        }
    }
    {
        Vec from;
        Vec to;
        for (i = 0; i < 11; i++) {
            if (this->drivers[i] != 0) {
                HSD_JObj *jobj = 0;
                if (this->models[this->mode] != 0) {
                    jobj = this->models[this->mode]->ResolveJointByName((char *)g_salesKarts[i].joint);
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
                    this->drivers[i]->ItemStateMachine_Timed(0, BuildOrientationFromYaw(yaw1 - yaw0) / 0.017453289f / 90.0f, dist);
                    col = 0;
                    if (this->timer < g_salesPages[this->mode].tintUntil) {
                        col = 0x20;
                    }
                    this->effects[i]->SetTireStrengthAndRate(0.0f, 1.0f);
                    this->effects[i]->SetFullTireStrength(0);
                    this->effects[i]->SetTerrainTypes(col, col);
                    this->effects[i]->Tick(0);
                    if (this->drivers[i]->chara == CHARA_BLINKY) {
                        this->drivers[i]->SetFrontTireSpinAndPropeller(-Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetJointByIdx(this->drivers[i], 0)));
                    }
                    this->active[i] = 1;
                } else {
                    this->active[i] = 0;
                    this->effects[i]->SetTerrainTypes(0, 0);
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (this->drivers[i] != 0) {
            this->drivers[i]->itemBus->TickStruckFrames();
        }
    }
    if (this->objs[this->mode] != 0 && this->env != 0) {
        this->env->UpdateAndCullZones_Timed();
    }
    {
        Vec eye = { 0.0f, 0.0f, -1.0f };
        Vec target = { 0.0f, 0.0f, 0.0f };
        if (this->objs[this->mode] != 0) {
            this->objs[this->mode]->GetEyePosition(&eye);
            this->objs[this->mode]->GetInterest(&target);
        }
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
        SprSlot_ClearAll();
    }
    for (i = 0; i < 48; i++) {
        if (this->sprites[i] != 0 && this->spriteOn[i] == 2 && !this->sprites[i]->AdvanceAnim(0.0165f) && this->mode != 20) {
            delete this->sprites[i];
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
        SetCourseScene3D(this->objs[this->mode]);
        if (this->objs[this->mode]->Ready()) {
            unsigned char wave;
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            this->lists[this->mode]->ApplyForCObj();
            if (g_salesPages[this->mode].transparent) {
                TransparentDraw_SortAndDispatch();
            }
            this->objs[this->mode]->DebugFlush();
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
                    this->effects[i]->FlushRenderIfReady();
                    this->drivers[i]->RenderTimed(2, 1);
                    this->effects[i]->FlushPendingRender();
                    this->effects[i]->DispatchEffectRenderByState();
                    this->drivers[i]->RenderTimed(3, 1);
                    this->effects[i]->EndRenderOverride();
                    if (wave == 1) {
                        HSD_TObjSetReflectionOffset(this->uv[i].u, this->uv[i].v);
                    }
                    this->effects[i]->DispatchEffectRenderByState();
                    this->drivers[i]->RenderTimed(4, 1);
                    this->effects[i]->EndRenderOverride();
                    if (wave == 1) {
                        HSD_TObjClearReflectionOffset();
                    }
                    this->effects[i]->SubmitRender();
                }
            }
            if (this->mode < 0x14 || this->timer < 0xB4) {
                this->models[this->mode]->RenderJObjTree(7);
            }
            Scene_DrawItemsAndFlush();
            this->objs[this->mode]->Render();
            HSD_LObjDeleteCurrentAll(0);
        }
    }
    for (i = 0; i < 48; i++) {
        if (this->sprites[i] != 0 && this->spriteOn[i] == 2) {
            this->sprites[i]->Draw();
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
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, a, RES_TITLE_YEAR_2007_E, 0);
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
            delete this->models[i];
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
            delete this->sprites[i];
        }
    }
    SetCourseScene3D(0);
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete teSingleton<clDrawManager>::ms_instance;
    teSingleton<clDrawManager>::ms_instance = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}
unsigned char clCSPartsSales2::IsDone() {
    return done;
}
/* Loads or frees what a script entry of type 4..8 names: 4 frees the karts,
 * 5 builds the karts of character arg, 6 frees the environment, camera and
 * lights, 7 loads the coin model, 8 loads sales sprite arg. */
extern "C" void clCSPartsSales2_ApplyScriptPart(clCSPartsSales2 *self, int part, int arg) {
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
                    self->drivers[i]->InitModels(0, k[i].character, self->mtx[i], i, 0, 2);
                }
                self->effects[i] = new KartVisual(0, self->drivers[i], 0.0f, 0.0f, k[i].character, 1, 0.0f);
                self->effects[i]->ResetTireStrength(0.0f, 1.0f);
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
        self->coin = new clCSModel("mario_coin.dat", 0);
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
extern "C" void clCSPartsSales2_LoadModeModel(clCSPartsSales2 *self, int mode) {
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
            self->models[mode]->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if (self->models[mode] != 0) {
            self->models[mode]->Exec();
        }
        if (g_salesPages[mode].id == 0x15) {
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_01_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_02_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_03_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_04_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_05_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_06_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_07_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_08_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_09_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_10_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_11_joint"), 0x10);
            self->models[mode]->HideJObj(self->models[mode]->ResolveJointByName("chara_pop_12_joint"), 0x10);
        }
    }
}
clCSPartsRogo2::clCSPartsRogo2(int which, int st) {
    TextPanelIds ids = {{ 316, 314, 218, 217 }};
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
    text[0].SetTexture("MAIN  BD ID %s", info->serial);
    text[1].SetTexture("MEDIA BD ID %s", info->mbSerial);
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
        text[0].SetPos(153.0f, 416.0f);
        text[0].SetScale(1.0f, 1.0f);
        col = 0xFFFFFF00 | ((int)(255.0f * a) & 0xFF);
        text[0].color = col;
        r = TextRenderer_GetInstance();
        TextRenderer_Draw(r, &text[0], 0);
        text[1].SetPos(153.0f, 442.0f);
        text[1].SetScale(1.0f, 1.0f);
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
/* Twelve x0, y0, x1, y1 boxes nothing reads. */
static const float sUnusedBoxes[48] = {
    434.0f, 38.0f, 522.0f, 45.0f,
    446.0f, 38.0f, 494.0f, 41.0f,
    434.0f, 38.0f, 522.0f, 45.0f,
    435.0f, 37.0f, 550.0f, 51.0f,
    434.0f, 38.0f, 522.0f, 45.0f,
    443.0f, 37.0f, 551.0f, 44.0f,
    438.0f, 42.0f, 565.0f, 48.0f,
    435.0f, 40.0f, 481.0f, 44.0f,
    438.0f, 44.0f, 560.0f, 47.0f,
    436.0f, 41.0f, 547.0f, 46.0f,
    437.0f, 40.0f, 572.0f, 46.0f,
    436.0f, 41.0f, 563.0f, 46.0f,
};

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
    char *handle;

    if (state == STATE_DONE) {
        return;
    }
    Draw2D_Sprite(0, 320.0f, 240.0f, RES_AT_NAMCAM_FRAME, 0);
    Draw2D_Sprite(5, 97.0f, 284.0f, RES_AT_NAMCAM_MARIO, 0);
    Draw2D_Sprite(5, 544.0f, 284.0f, RES_AT_NAMCAM_PACMAN, 0);
    if (logo) {
        Draw2D_Sprite(6, 320.0f, 160.0f, RES_NAMCAM_CAMERA_UNAVAILABLE, 0);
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
            alpha = Saturate<float>(1.0f - t / fade, 0.0f, 1.0f);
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
        alpha = Saturate<float>(t / fade, 0.0f, 1.0f);
        if (t >= fade) {
            state = STATE_DONE;
        }
        break;
    }
    if (0.0f < alpha) {
        ResCtrl c;
        c.Clear();
        c.mode = RESCTRL_TEV_COLOR;
        c.Show(320.0f, 240.0f, 1.0f);
        c.SetSize(640.0f, 480.0f);
        c.SetColor((unsigned char)(255.0f * alpha));
        c.DrawOnce(7);
    }
}
void clCSPartsNamcam2::Draw() {
    SpriteHandle_DrawSingleLayer(0);
    if (cam != 0) {
        cam->Draw(99.0f, 3.0f, 539.0f, 285.0f, (float)g_backupData.panel.namCamOffsetX, (float)g_backupData.panel.namCamOffsetY);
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
extern const char *g_attractKindNames[15] = {
    "NINTENDO", "NAMCO", "SALES", "EXPLAIN", "RANKING", "TITLE", "TITLE_C", "NAMCAM", "PLAYDEMOSALES2", "NINTENDO_LOGO", "BNG_NAME", "NAMCO_LOGO", "BNG_LOGO", "NAMCAM2", 0,
};

extern const AttractStep g_attractStatusEntries[12] = {
    {11, 0, 0},
    {10, 0, 0},
    {13, 0, 0},
    {12, 0, 0},
    {9, 0, 1},
    {5, 180, 1},
    {3, 0, 1},
    {5, 180, 1},
    {8, 0, 1},
    {14, 0, 1},
    {6, 600, 1},
    {16, 0, 0},
};

extern "C" struct clSceneInterface *clCSSceneAttract_Create(void) {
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
    unused38 = 0;
    if (g_backupData.options.region == 2) {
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
        StrPcb_GetInstance()->ResetCommandsZero(1);
        StrPcb_GetInstance()->ResetCommandsNeutralDefault();
    }
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        delete teSingleton<clMenuInput>::ms_instance;
        teSingleton<clMenuInput>::ms_instance = 0;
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
    PreloadResource(RES_CARD_ERROR_NO_PLAY);
    PreloadResource(RES_CARD_ERROR_NO_NEW_CARD);
}
clCSSceneAttract::~clCSSceneAttract() {
    ReleaseResource(RES_CARD_ERROR_NO_PLAY);
    ReleaseResource(RES_CARD_ERROR_NO_NEW_CARD);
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
        alpha = Saturate<float>(1.0f - timer / fade, 0.0f, 1.0f);
    }
    start = duration - (int)fade;
    if (timer > start) {
        alpha = Saturate<float>((timer - start) / fade, 0.0f, 1.0f);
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
            StrPcb_GetInstance()->ResetCommandsZero(1);
            StrPcb_GetInstance()->ResetCommandsNeutralDefault();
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
                clRankLog *db = teSingleton<clRankLog>::GetInstance();
                if (db != 0) {
                    db->OnAttract();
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
    if (!done) {
        if (scene != 0) {
            scene->Draw();
        }
        ServiceMode_UpdateScheduleGate();
        if (Backup_IsCardRwAvailable() && IsCardPlayAvailable() == 1) {
            if (!CardRwAvailable_Get() || CardRwOff_Get()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, RES_CARD_ERROR_NO_PLAY, 0);
            } else if (Sci2Card_IsDispenserEmpty()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, RES_CARD_ERROR_NO_NEW_CARD, 0);
            } else {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 0.0f, RES_CARD_ERROR_NO_NEW_CARD, 0);
            }
        }
        SpriteHandle_DrawSingleLayer(0);
        if (g_attractStatusEntries[index].showCredits) {
            float s = LUT_Sin12Bit(Saturate<float>(1.5f * bannerT, 0.0f, 180.0f));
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
inline clCSPartsSales::clCSPartsSales(int noBgm)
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
    if ((unsigned char)noBgm == 0) {
        bgmOn = 1;
    }
    if (isEnglishVersion() == 1) {
        if (Backup_IsCardRwAvailable() == 1) {
            tracks = kSprTracksEnCard;
        } else {
            tracks = kSprTracksEnNoCard;
        }
    } else {
        if (Backup_IsCardRwAvailable() == 1) {
            tracks = kSprTracksJpCard;
        } else {
            tracks = kSprTracksJpNoCard;
        }
    }
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    g_kartStartSlot = -1;
    for (i = 0; i < 6; i++) {
        PSMTXIdentity(mtx[i]);
        drivers[i] = new KartDriver;
        drivers[i]->InitModels(0, g_opDemoCharacters[i], mtx[i], i, 0, 0);
        effects[i] = new KartVisual(0, drivers[i], 0.0f, 0.0f, g_opDemoCharacters[i], 1, 0.0f);
        jobjs[i] = 0;
        effects[i]->SuppressTireEffect();
        hidden[i] = 1;
    }
    color = 1;
    stage = new clNormal3D("MR_highway_DEMO_A.dat", 0);
    flare = new clLensFlare("halation.dat", stage->ResolveJointByName("MR_highway_sun_joint"), 1.0f, 1.0f);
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
    arr[0].SetTexture("MAIN  BD ID %s", info->serial);
    arr[1].SetTexture("MEDIA BD ID %s", info->mbSerial);
    list = new SprScene;
    SetResourceLoadingFlag(1);
    for (j = 0; j < 10; j++) {
        clNormal3D *o;
        list->AcquireACamera(g_salesCameraKeys[j].id);
        list->AcquireLights(g_salesCameraKeys[j].id);
        if ((o = list->AcquireModel(g_salesCameraKeys[j].id)) != 0) {
            o->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
    }
    PreloadEffectResources(1);
    PreloadEffectResources(9);
    PreloadItemResources(0x32);
    PreloadItemResources(0x39);
    PreloadItemResources(8);
}
extern "C" inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int noBgm) {
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new clCSPartsSales(noBgm);
}
inline clACamera *SprScene::AcquireACamera(int id) {
    return (clACamera *)Acquire(id, 2);
}
inline LObjList *SprScene::AcquireLights(int id) {
    return (LObjList *)Acquire(id, 3);
}
/*
 * SprScene::Acquire (0x8014DD80): returns the cached object for (id, type),
 * bumping its reference count, or builds it from g_attractModelFiles[id] and
 * appends it to the cache: type 0 clNormal3D, 1 clCamera, 2 clACamera
 * (started), 3 LObjList. Returns 0 if the allocation fails.
 */
inline void *SprScene::Acquire(unsigned int id, unsigned int type)
{
    SceneCacheEntry entry;
    unsigned int key;

    if (id >= 29 || type >= 4) {
        return 0;
    }

    key = id | (type << 29);
    if (this->scenes.size() != 0) {
        for (std::list<SceneCacheEntry>::iterator node = this->scenes.begin(); node != this->scenes.end(); ++node) {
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

    this->scenes.push_back(entry);
    return entry.obj;
}
inline clNormal3D *SprScene::AcquireModel(int id) {
    return (clNormal3D *)Acquire(id, 0);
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
    clItemBoxManager_GetOrCreate(kDemoCoinTable);
    CoinSystem_Init(kDemoCoinTable, 2);
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    g_kartStartSlot = -1;
    for (i = 0; i < 2; i++) {
        objs[i] = new clCSPartsKart(kDemoKartCharas[i], i);
        objs[i]->effect->SetTerrainTypes(TERRAINF_MUD, TERRAINF_MUD);
        objs[i]->effect->ResetTireStrength(0.0f, 1.0f);
        hidden[i] = 0;
        jobjs[i] = 0;
    }
    marker = new HomingMarker(objs[0]->robj);
    cache = new SprScene;
    SetResourceLoadingFlag(1);
    cache->AcquireACamera(10);
    cache->AcquireACamera(11);
    cache->AcquireACamera(12);
    cache->AcquireLights(10);
    cache->AcquireLights(11);
    cache->AcquireLights(12);
    {
        clNormal3D *o;
        if ((o = cache->AcquireModel(10)) != 0) {
            o->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if ((o = cache->AcquireModel(11)) != 0) {
            o->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
        }
        if ((o = cache->AcquireModel(12)) != 0) {
            o->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 0.0f);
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
/* mode picks the first page; variant is an int passed as a pointer: the
 * Sales2 start page, -1 = wait (mode 1), the Rogo2 logo (mode 2) or the demo
 * (mode 5). */
clCSSceneAttract::clCSSceneAttract(int mode, void *variant)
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
    unused38 = 0;
    course = 0;
    demoIndex = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        delete teSingleton<clMenuInput>::ms_instance;
        teSingleton<clMenuInput>::ms_instance = 0;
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
        scene = new clCSPartsSales2(1, (int)variant);
        break;
    case 2:
        scene = new clCSPartsRogo2((int)variant, 2);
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
        scene = (clTaskInterface *)clCSPartsPlayDemo_Create((int)variant);
        break;
    case 6:
        scene = clCSPartsExplain_Create();
        break;
    }
}

/* Steps the running page; true once it is finished. The debug menu
 * (DbgMenu.cpp) runs a single page through these two. */
unsigned char clCSSceneAttract::UpdatePage() {
    scene->Update();
    return scene->IsDone();
}

void clCSSceneAttract::DrawPage() {
    scene->Draw();
    HSD_StateInvalidate(-1);
}

/* The scenes' fade length in frames; clCSScenePlayDemo reads it too.
 * Defined last: the functions above must not see its value, or they fold
 * it into a literal of their own. */
extern "C" const float g_attractFadeFrames = 30.0f;
