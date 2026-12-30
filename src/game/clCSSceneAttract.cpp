/* 0x8014D4B8..0x80157F1C (from 0x80157940 the <list> code the compiler
 * generates for the scene cache): clCSSceneAttract, the attract (demo loop)
 * scene, and the pages it steps through: clCSPartsTitle, Ranking, Namco,
 * Nintendo, Sales, Explain (with clCSPartsKart), Namcam, and the keyed Namcam2,
 * Rogo2, Sales2. Real classes: the unit emits their base lists, vtables, RTTI
 * and names. -inline deferred -rostr, so the functions are in reverse address
 * order and the class actions run at the end of the file. clCSPartsExplain,
 * clCSPartsSales and their Create functions are inline: they are generated
 * behind clCSSceneAttract(int, void *), last statement first, and that puts
 * every exception table in the original order.
 *
 * The pages are keyless (their virtuals are defined `inline`, except
 * clCSPartsTitle::Update), so their members are generated in their class
 * actions, last referenced first, as in the target, and inside a class in the
 * order the class body declares them: Release, destructor, Update, IsDone, Draw
 * (the table keeps the base's slot order). -sym on gives every header its own
 * part of .text, which places clTaskInterface's members and the list helpers
 * behind the unit's own functions (docs/thread_tips.md, "clCSSceneAttract: the
 * text order comes out by itself"). The member bodies still read the object
 * through their old view structs where that is what matches (a view variable,
 * not a macro); clCSPartsSales, clCSPartsExplain and clCSPartsSales2 had to use
 * their real members. Notes: docs/notes/rtti_classes.md, "clCSSceneAttract". */
#include "game/KeepWithin.h"
#include "game/SpriteAnimIds.h"
#include "game/VoiceIds.h"
#include "game/Clamp.h"
#include "game/DegToRad.h"
#include "game/TerrainFlags.h"
#include "game/clstream/ClStream.h"
#include "game/G2DLoad.h"
#include "game/DrawManagerFrame.h"
#include "game/clItemBoxManager.h"
#include "game/StrPcbDevice.h"
#include "game/GameIds.h"
#include "game/misc3d/Backup_Region.h"
#include "game/clFlow.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/sprite/Sprite.h"
#include "game/sprite/OptionalSprite.h"
#include "game/clsound/ClSound.h"
#include "game/misc3d/Draw2D.h"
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
#include "game/types/Vec.h"
#include <dolphin/gx/GXVert.h>
#include "game/clCSSceneAttract.h"
#include "game/clCSSceneCreators.h"
#include "game/RaceShadow.h"
#include "game/HideJointInline.h"
#include "game/Lerp.h"
#include "game/FloatStep.h"
#include "game/types/List.h"
#include "game/types/G2DSprite.h"
#include "game/types/TPLHolder.h"
#include "game/clDrawManager.h"
#include "game/types/teSingleton.h"
#include "game/SpriteGroupCreate.h"
#include "game/types/operator_new.h"
#include "game/BootDispatcher.h"
#include "game/DrawEffectPoolFns.h"
#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include <dolphin/mtx.h>
#include "game/PreloadEffectResources.h"
#include "game/PreloadItemResources.h"
#include "game/clNormal3D.h"
#include "game/clRom.h"
#include "game/types/clScreenEffect.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/CreditMgr.h"
#include "game/PCBCheck.h"
#include "game/types/PcbSyncTable.h"
#include "game/Sci2CardRW.h"
#include "game/Backup.h"
#include "game/NamCam.h"
#include "game/Rumble.h"
#include "game/texPalette.h"
#include "game/RankLog.h"
#include "game/types/BackupData.h"
#include "game/Profiler.h"
#include "game/TextRenderer_Draw.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/SceneDrawList.h"
#include "game/DrawEffectPool.h"
#include "game/LObjList.h"
#include "game/TransparentDraw.h"
#include "game/MathLib.h"
#include "game/PreviewModel.h"
#include "game/clGameMain.h"
#include "game/CourseTables.h"
#include "game/CoinSystem.h"
#include "game/types/clCSModel.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/tobj.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/HSD_LObj.h"
#include "game/HsdRefInline.h"
#include "game/types/SpawnRow.h"
#include "game/types/NamCamCapture.h"
#include "game/speed_curves.h"
#include "game/shared_param_table.h"
#include "game/unused_zero.h"
#include "game/types/ListNode.h"
#include "game/clCSPartsPlayDemo.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clCSSceneAttract.h"
#include "game/types/KartVisual.h"
#include "game/types/clItemBoxResponder.h"
#include "game/HomingMarker.h"
#include "game/types/clACamera.h"
#include "game/types/clLensFlare.h"
#include "game/types/ConfettiField.h"
#include "game/types/TextManager.h"
#include "game/types/GXStateSaver.h"
#include "game/JObjInline.h"
#include "game/CourseEnvironment.h"
#include "game/types/clShadow.h"
#include "game/types/TaEntry.h"
#include "game/types/clMenuInput.h"
extern "C" {
#include "sound/SoundChannels.h"
#include "triforce/amsys.h"
#include "sysdolphin/baselib/state.h"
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
}

/* The animated-camera 3D scenes (SprScene::AcquireACamera, the sales
 * reels); defined below with clCamera. */
class clACamera;

/* AttractStep::kind, by the names in g_attractKindNames (whose missing comma
 * joins PLAYDEMO and SALES2, so that every name after them is one off). */
enum AttractKind {
    ATTRACT_NINTENDO = 0,
    ATTRACT_NAMCO = 1,
    ATTRACT_SALES = 2,
    ATTRACT_EXPLAIN = 3,
    ATTRACT_RANKING = 4,
    ATTRACT_TITLE = 5,
    ATTRACT_TITLE_C = 6,
    ATTRACT_NAMCAM = 7,
    ATTRACT_PLAYDEMO = 8,
    ATTRACT_SALES2 = 9,
    ATTRACT_NINTENDO_LOGO = 10,
    ATTRACT_BNG_NAME = 11,
    ATTRACT_NAMCO_LOGO = 12,
    ATTRACT_BNG_LOGO = 13,
    ATTRACT_NAMCAM2 = 14,
    ATTRACT_KINDS = 15 /* from here on: the end of the loop */
};

/* One step of the attract loop (g_attractStatusEntries): kind picks the
 * part (the switch in clCSSceneAttract::Update), arg its parameter;
 * showCredits draws the coin/credit banner during the step. */
struct AttractStep {
    unsigned int kind; /* AttractKind */
    unsigned int arg;
    unsigned char showCredits;
};

/* Iterator passed and returned by value (copy ctor: hidden pointer ABI). */
struct ListPos {
    ListNode *n;
    ListPos(ListNode *p) : n(p) {}
    ListPos(const ListPos &p) : n(p.n) {}
};

class clDrawManager;

void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h);
extern "C" {
class clRankLog;
extern const float g_attractFadeFrames;

/* The black over a scene that runs for `end` frames: from full to none at its
 * start and back at its end. */
static inline void Attract_FadeInOut(float &alpha, float &t, float end)
{
    float fade = g_attractFadeFrames;
    if (t < fade) {
        alpha = Saturate<float>(1.0f - t / fade, 0.0f, 1.0f);
    } else if (t > end - fade) {
        alpha = Saturate<float>((t - (end - fade)) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
}

/* The same at the end only. */
static inline void Attract_FadeOut(float &alpha, float &t, float end)
{
    float fade = g_attractFadeFrames;
    if (t > end - fade) {
        alpha = Saturate<float>((t - (end - fade)) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
}
class clCSSceneAttract;
clCSSceneAttract *g_attractScene;
struct clRom;

struct PairPos {
    float x;
    float y;
};

struct VObjPair {
    clCSModel *a;           /* the two models of the pair */
    clCSModel *b;
    unsigned char started;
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
            for (int k = 0; k < 5; k++) {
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

struct RaceUV {
    float u;
    float v;
};

struct CourseModeInfo {
    int time;
    int id;
    unsigned char env;
    unsigned char transparent;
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

/* clCSPartsSales2::mode: the rows of g_salesPages, under their own names. */
enum SalesCut {
    SALES_CUT0,
    SALES_CUT1,
    SALES_CUT2,
    SALES_CUT3,
    SALES_CUT4, /* ends with the logo in English */
    SALES_CUT5,
    SALES_CUT6,
    SALES_CUT7,
    SALES_CUT8,
    SALES_CUT9,
    SALES_CUT10,
    SALES_CUT11,
    SALES_CUT12,
    SALES_CUT13,
    SALES_CUT14,
    SALES_CUT15,
    SALES_CUT16, /* the coin drops in */
    SALES_CUT17, /* and moves aside */
    SALES_CUT18,
    SALES_CUT19,
    SALES_CUT20, /* the title */
    SALES_CUTS
};

/* AttractScriptEntry::type. */
enum AttractScriptType {
    SCRIPT_SPRITE = 0,       /* draw sales sprite arg and free the others */
    SCRIPT_EFFECT = 1,       /* spawn effect arg at joint */
    SCRIPT_BGM = 2,          /* play stream arg */
    SCRIPT_VOICE = 3,        /* play voice clip arg */
    SCRIPT_FREE_KARTS = 4,
    SCRIPT_KART = 5,         /* build the karts of character arg */
    SCRIPT_FREE_CAMERA = 6,  /* the environment, camera and lights */
    SCRIPT_COIN = 7,         /* load the coin model */
    SCRIPT_LOAD_SPRITE = 8   /* sales sprite arg */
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

struct clSceneInterface;

}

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
extern "C" {
/* The attract demo's model, camera and light files, by cut. */
/* The rows of g_attractModelFiles: the attract demo's scenes, named after
 * their files (s01.dat .. AT_demo_cut17.dat). */
enum AttractScene {
    ATTRACT_S01 = 0,
    ATTRACT_S02 = 1,
    ATTRACT_S03 = 2,
    ATTRACT_S04 = 3,
    ATTRACT_S05 = 4,
    ATTRACT_S06 = 5,
    ATTRACT_S07 = 6,
    ATTRACT_S08 = 7,
    ATTRACT_S09 = 8,
    ATTRACT_S10 = 9,
    ATTRACT_DK_01 = 10,
    ATTRACT_DK_02 = 11,
    ATTRACT_DK_03 = 12,
    ATTRACT_CUT1 = 13,
    ATTRACT_CUT2 = 14,
    ATTRACT_CUT3 = 15,
    ATTRACT_CUT4 = 16,
    ATTRACT_CUT5 = 17,
    ATTRACT_CUT6 = 18,
    ATTRACT_CUT7 = 19,
    ATTRACT_CUT8 = 20,
    ATTRACT_CUT10 = 21,
    ATTRACT_CUT11 = 22,
    ATTRACT_CUT13 = 23,
    ATTRACT_CUT14 = 24,
    ATTRACT_CUT15_1 = 25,
    ATTRACT_CUT15_2 = 26,
    ATTRACT_CUT16 = 27,
    ATTRACT_CUT17 = 28
};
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
    {0, 0.0f, 0.0f, 512.0f, 96.0f},
    {0, 0.0f, 96.0f, 512.0f, 96.0f},
    {0, 0.0f, 288.0f, 512.0f, 96.0f},
    {0, 0.0f, 384.0f, 512.0f, 96.0f},
    {0, 0.0f, 192.0f, 96.0f, 96.0f},
    {0, 96.0f, 192.0f, 160.0f, 96.0f},
    {0, 256.0f, 192.0f, 96.0f, 96.0f},
    {0, 352.0f, 192.0f, 160.0f, 96.0f},
    {1, 0.0f, 0.0f, 334.0f, 142.0f},
    {1, 0.0f, 309.0f, 267.0f, 151.0f},
    {1, 0.0f, 142.0f, 267.0f, 167.0f},
    {1, 351.0f, 0.0f, 137.0f, 252.0f},
    {2, 0.0f, 0.0f, 512.0f, 64.0f},
    {2, 0.0f, 64.0f, 512.0f, 143.0f},
    {2, 0.0f, 215.0f, 372.0f, 73.0f},
    {2, 0.0f, 297.0f, 362.0f, 84.0f},
    {2, 512.0f, 64.0f, 163.0f, 246.0f},
    {2, 676.0f, 64.0f, 163.0f, 246.0f},
    {2, 840.0f, 64.0f, 163.0f, 246.0f},
    {2, 2.0f, 388.0f, 574.0f, 56.0f},
    {3, 0.0f, 0.0f, 70.0f, 54.0f},
    {3, 70.0f, 0.0f, 70.0f, 54.0f},
    {3, 140.0f, 0.0f, 70.0f, 54.0f},
    {3, 210.0f, 0.0f, 70.0f, 54.0f},
    {3, 280.0f, 0.0f, 70.0f, 54.0f},
    {3, 350.0f, 0.0f, 160.0f, 54.0f},
    {3, 0.0f, 64.0f, 236.0f, 54.0f},
    {3, 244.0f, 64.0f, 216.0f, 54.0f},
    {3, 0.0f, 120.0f, 45.0f, 97.0f},
    {3, 60.0f, 136.0f, 32.0f, 81.0f},
    {3, 101.0f, 136.0f, 40.0f, 81.0f},
    {3, 160.5f, 120.0f, 85.0f, 85.0f},
    {3, 468.0f, 68.0f, 40.0f, 40.0f},
    {3, 262.0f, 121.0f, 213.0f, 48.0f},
    {3, 262.0f, 172.0f, 213.0f, 48.0f},
    {4, 650.0f, 38.0f, 41.0f, 474.0f},
    {4, 650.0f, 0.0f, 240.0f, 32.0f},
    {4, 0.0f, 0.0f, 640.0f, 480.0f},
    {5, 0.0f, 0.0f, 512.0f, 128.0f},
    {5, 0.0f, 128.0f, 512.0f, 128.0f},
    {5, 0.0f, 256.0f, 176.0f, 128.0f},
    {5, 207.0f, 256.0f, 161.0f, 128.0f},
    {5, 0.0f, 384.0f, 244.0f, 128.0f},
    {6, 0.0f, 0.0f, 512.0f, 128.0f},
    {6, 0.0f, 128.0f, 512.0f, 128.0f},
    {6, 0.0f, 256.0f, 176.0f, 128.0f},
    {6, 207.0f, 256.0f, 161.0f, 128.0f},
    {6, 0.0f, 384.0f, 244.0f, 128.0f},
    {9, 0.0f, 0.0f, 512.0f, 64.0f},
    {7, 0.0f, 343.0f, 328.0f, 139.0f},
    {7, 0.0f, 181.0f, 263.0f, 149.0f},
    {7, 0.0f, 0.0f, 262.0f, 165.0f},
    {7, 285.0f, 0.0f, 135.0f, 264.0f},
    {8, 0.0f, 0.0f, 165.0f, 64.0f},
    {8, 167.0f, 0.0f, 128.0f, 64.0f},
    {8, 299.0f, 0.0f, 97.0f, 64.0f},
    {8, 399.0f, 0.0f, 112.0f, 64.0f},
    {8, 0.0f, 64.0f, 71.0f, 64.0f},
    {8, 76.0f, 64.0f, 177.0f, 64.0f},
    {8, 256.0f, 64.0f, 217.0f, 64.0f},
    {8, 0.0f, 128.0f, 275.0f, 64.0f},
    {8, 0.0f, 192.0f, 293.0f, 64.0f},
    {10, 0.0f, 0.0f, 70.0f, 54.0f},
    {10, 70.0f, 0.0f, 70.0f, 54.0f},
    {10, 140.0f, 0.0f, 70.0f, 54.0f},
    {10, 210.0f, 0.0f, 70.0f, 54.0f},
    {10, 280.0f, 0.0f, 70.0f, 54.0f},
    {10, 0.0f, 64.0f, 187.0f, 54.0f},
    {10, 352.0f, 0.0f, 160.0f, 54.0f},
    {10, 244.0f, 64.0f, 216.0f, 54.0f},
    {10, 0.0f, 120.0f, 45.0f, 97.0f},
    {10, 60.0f, 136.0f, 32.0f, 81.0f},
    {10, 101.0f, 136.0f, 40.0f, 81.0f},
    {10, 160.0f, 120.0f, 85.0f, 85.0f},
    {10, 468.0f, 68.0f, 40.0f, 40.0f},
    {10, 244.0f, 206.0f, 268.0f, 48.0f},
    {10, 296.0f, 131.0f, 215.0f, 30.0f},
    {11, 896.0f, 0.0f, 64.0f, 512.0f},
    {11, 650.0f, 0.0f, 240.0f, 32.0f},
    {11, 0.0f, 0.0f, 640.0f, 480.0f},
};
static const unsigned int g_opDemoCharacters[6] = {
    CHARA_MARIO, CHARA_PEACH, CHARA_BOWSER, CHARA_WARIO, CHARA_BLINKY, CHARA_PACMAN,
};
static const char *g_opDemoJointNames[6] = {
    "op_demo_mario_joint", "op_demo_peach_joint", "op_demo_koopa_joint", "op_demo_wario_joint", "op_demo_monster_joint", "op_demo_pacman_joint",
};

/* .sdata 0x806CF828: the two joints clCSPartsExplain hides. */
const char *g_dkDemoJointNames[2] = {
    "DK_demo_donkey_null_joint", "DK_demo_mario_null_joint",
};
static const CourseItemEvent kDemoItemEvents[7] = {
    {695.0f, 2, ITEM_BANANA, 1}, {719.0f, 2, ITEM_BANANA, 0},
    {750.0f, 3, ITEM_TARAI, 1}, {779.0f, 3, ITEM_TARAI, 0},
    {800.0f, 4, ITEM_DENGEKI_STICK, 1}, {839.0f, 4, ITEM_DENGEKI_STICK, 0},
    {-1.0f, -1, -1, 0},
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
    {505.0f, -90.0f, 78.0f, 0.9f, 0.9f, MTXDegToRad(-52.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys6[5] = {
    {450.0f, 294.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {470.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 294.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {505.0f, 308.0f, -82.0f, 0.9f, 0.9f, MTXDegToRad(-21.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys7[5] = {
    {460.0f, 476.0f, 240.0f, 2.0f, 2.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {480.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {495.0f, 476.0f, 240.0f, 0.9f, 0.9f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
    {505.0f, 702.0f, -1.0f, 0.9f, 0.9f, MTXDegToRad(73.0f), 1.0f, 1.0f, 1.0f, 1.0f},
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
    {840.0f, -180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {848.0f, 108.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {850.0f, 180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {899.0f, 180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
static const CourseSprKey kSprKeys17[5] = {
    {840.0f, -180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {848.0f, 108.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {850.0f, 180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {862.0f, 180.0f, 83.0f, 1.0f, 1.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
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

/* The sales sprite tracks. The Jp tables use sprites 0 to 37, which are cut
 * from the at_sp_* textures; the En tables use 38 and up, from the
 * e_at_sp_* ones. isEnglishVersion() picks the En pair. */
static const CourseSprTrack kSprTracksJpCard[27] = {
    {kSprKeys1, 0, 0},
    {kSprKeys1, 2, 1},
    {kSprKeys2, 1, 0},
    {kSprKeys2, 3, 1},
    {kSprKeys3, 4, 0},
    {kSprKeys3, 6, 1},
    {kSprKeys4, 5, 0},
    {kSprKeys4, 7, 1},
    {kSprKeys8, 12, 0},
    {kSprKeys10, 10, 0},
    {kSprKeys11, 10, 3},
    {kSprKeys12, 9, 0},
    {kSprKeys13, 9, 3},
    {kSprKeys14, 8, 0},
    {kSprKeys15, 8, 3},
    {kSprKeys16, 11, 0},
    {kSprKeys17, 11, 3},
    {kSprKeys18, 13, 0},
    {kSprKeys25, 16, 0},
    {kSprKeys26, 19, 0},
    {kSprKeys23, 17, 0},
    {kSprKeys24, 18, 1},
    {kSprKeys30, 14, 0},
    {kSprKeys31, 14, 3},
    {kSprKeys32, 15, 0},
    {kSprKeys33, 15, 3},
    {0, 0, 0},
};
static const CourseSprTrack kSprTracksJpNoCard[18] = {
    {kSprKeys1, 0, 0},
    {kSprKeys1, 2, 1},
    {kSprKeys2, 1, 0},
    {kSprKeys2, 3, 1},
    {kSprKeys3, 4, 0},
    {kSprKeys3, 6, 1},
    {kSprKeys4, 5, 0},
    {kSprKeys4, 7, 1},
    {kSprKeys8, 12, 0},
    {kSprKeys10, 10, 0},
    {kSprKeys11, 10, 3},
    {kSprKeys12, 9, 0},
    {kSprKeys13, 9, 3},
    {kSprKeys14, 8, 0},
    {kSprKeys15, 8, 3},
    {kSprKeys16, 11, 0},
    {kSprKeys17, 11, 3},
    {0, 0, 0},
};
static const CourseSprTrack kSprTracksEnCard[31] = {
    {kSprKeys1, 38, 0},
    {kSprKeys1, 43, 1},
    {kSprKeys2, 39, 0},
    {kSprKeys2, 44, 1},
    {kSprKeys5, 40, 0},
    {kSprKeys5, 45, 1},
    {kSprKeys6, 41, 0},
    {kSprKeys6, 46, 1},
    {kSprKeys7, 42, 0},
    {kSprKeys7, 47, 1},
    {kSprKeys9, 48, 0},
    {kSprKeys10, 51, 0},
    {kSprKeys11, 51, 3},
    {kSprKeys12, 50, 0},
    {kSprKeys13, 50, 3},
    {kSprKeys14, 49, 0},
    {kSprKeys15, 49, 3},
    {kSprKeys16, 52, 0},
    {kSprKeys17, 52, 3},
    {kSprKeys19, 53, 0},
    {kSprKeys20, 54, 0},
    {kSprKeys21, 55, 0},
    {kSprKeys22, 56, 0},
    {kSprKeys27, 57, 0},
    {kSprKeys28, 58, 0},
    {kSprKeys29, 59, 0},
    {kSprKeys30, 60, 0},
    {kSprKeys31, 60, 3},
    {kSprKeys32, 61, 0},
    {kSprKeys33, 61, 3},
    {0, 0, 0},
};
static const CourseSprTrack kSprTracksEnNoCard[30] = {
    {kSprKeys1, 38, 0},
    {kSprKeys1, 43, 1},
    {kSprKeys2, 39, 0},
    {kSprKeys2, 44, 1},
    {kSprKeys5, 40, 0},
    {kSprKeys5, 45, 1},
    {kSprKeys6, 41, 0},
    {kSprKeys6, 46, 1},
    {kSprKeys7, 42, 0},
    {kSprKeys7, 47, 1},
    {kSprKeys10, 51, 0},
    {kSprKeys11, 51, 3},
    {kSprKeys12, 50, 0},
    {kSprKeys13, 50, 3},
    {kSprKeys14, 49, 0},
    {kSprKeys15, 49, 3},
    {kSprKeys16, 52, 0},
    {kSprKeys17, 52, 3},
    {kSprKeys19, 53, 0},
    {kSprKeys20, 54, 0},
    {kSprKeys21, 55, 0},
    {kSprKeys22, 56, 0},
    {kSprKeys27, 57, 0},
    {kSprKeys28, 58, 0},
    {kSprKeys29, 59, 0},
    {kSprKeys30, 60, 0},
    {kSprKeys31, 60, 3},
    {kSprKeys32, 61, 0},
    {kSprKeys33, 61, 3},
    {0, 0, 0},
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
    {SALES_CUT1, 0, SCRIPT_BGM, BGM_DEMO, 0},
    {SALES_CUT4, 0, SCRIPT_LOAD_SPRITE, 0, 0},
    {SALES_CUT4, 120, SCRIPT_SPRITE, 0, 0},
    {SALES_CUT6, 0, SCRIPT_SPRITE, 1, 0},
    {SALES_CUT7, 0, SCRIPT_SPRITE, 2, 0},
    {SALES_CUT7, 60, SCRIPT_SPRITE, 3, 0},
    {SALES_CUT7, 120, SCRIPT_SPRITE, 4, 0},
    {SALES_CUT7, 180, SCRIPT_SPRITE, 5, 0},
    {SALES_CUT8, 0, SCRIPT_SPRITE, 6, 0},
    {SALES_CUT8, 30, SCRIPT_SPRITE, 7, 0},
    {SALES_CUT8, 60, SCRIPT_SPRITE, 8, 0},
    {SALES_CUT8, 90, SCRIPT_SPRITE, 9, 0},
    {SALES_CUT8, 120, SCRIPT_SPRITE, 10, 0},
    {SALES_CUT8, 150, SCRIPT_SPRITE, 11, 0},
    {SALES_CUT8, 180, SCRIPT_SPRITE, 12, 0},
    {SALES_CUT9, 0, SCRIPT_SPRITE, 13, 0},
    {SALES_CUT10, 0, SCRIPT_EFFECT, DRAWFX_CHARA_POP, 0},
    {SALES_CUT11, 0, SCRIPT_SPRITE, 14, 0},
    {SALES_CUT12, 90, SCRIPT_SPRITE, 15, 0},
    {SALES_CUT13, 0, SCRIPT_SPRITE, 16, 0},
    {SALES_CUT15, 0, SCRIPT_SPRITE, 17, 0},
    {SALES_CUT16, 0, SCRIPT_SPRITE, 18, 0},
    {SALES_CUT16, 0, SCRIPT_COIN, 0, 0},
    {SALES_CUT16, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT16, 0, SCRIPT_KART, CHARA_MARIO, 0},
    {SALES_CUT16, 30, SCRIPT_KART, CHARA_PEACH, 0},
    {SALES_CUT16, 60, SCRIPT_KART, CHARA_DK, 0},
    {SALES_CUT17, 0, SCRIPT_SPRITE, 19, 0},
    {SALES_CUT17, 0, SCRIPT_COIN, 0, 0},
    {SALES_CUT17, 0, SCRIPT_KART, CHARA_PACMAN, 0},
    {SALES_CUT17, 30, SCRIPT_KART, CHARA_BLINKY, 0},
    {SALES_CUT17, 60, SCRIPT_KART, CHARA_WARIO, 0},
    {SALES_CUT17, 90, SCRIPT_KART, CHARA_LUIGI, 0},
    {SALES_CUT17, 120, SCRIPT_KART, CHARA_TOAD, 0},
    {SALES_CUT18, 0, SCRIPT_VOICE, VOICE_DEMO01, 0},
    {SALES_CUT18, 0, SCRIPT_SPRITE, 20, 0},
    {SALES_CUT18, 0, SCRIPT_KART, CHARA_MAMETCH, 0},
    {SALES_CUT18, 30, SCRIPT_KART, CHARA_WALUIGI, 0},
    {SALES_CUT18, 60, SCRIPT_VOICE, VOICE_DEMO02, 0},
    {SALES_CUT18, 60, SCRIPT_SPRITE, 21, 0},
    {SALES_CUT18, 120, SCRIPT_VOICE, VOICE_DEMO03, 0},
    {SALES_CUT18, 120, SCRIPT_SPRITE, 22, 0},
    {SALES_CUT19, 0, SCRIPT_VOICE, VOICE_DEMO04, 0},
    {SALES_CUT19, 100, SCRIPT_VOICE, VOICE_DEMO05, 0},
    {SALES_CUT19, 220, SCRIPT_EFFECT, DRAWFX_FADE_TO_BLACK_A, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_CAMERA, 0, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT20, 0, SCRIPT_LOAD_SPRITE, 23, 0},
    {SALES_CUT20, 0, SCRIPT_EFFECT, DRAWFX_FIRE_MOVIE, 0},
    {SALES_CUT20, 30, SCRIPT_VOICE, VOICE_DEMO06, 0},
    {SALES_CUT20, 120, SCRIPT_SPRITE, 23, 0},
};

static AttractScriptEntry g_attractScriptExport[51] = {
    {SALES_CUT1, 0, SCRIPT_BGM, BGM_DEMO, 0},
    {SALES_CUT4, 0, SCRIPT_LOAD_SPRITE, 24, 0},
    {SALES_CUT4, 120, SCRIPT_SPRITE, 24, 0},
    {SALES_CUT6, 0, SCRIPT_SPRITE, 25, 0},
    {SALES_CUT7, 0, SCRIPT_SPRITE, 26, 0},
    {SALES_CUT7, 60, SCRIPT_SPRITE, 27, 0},
    {SALES_CUT7, 120, SCRIPT_SPRITE, 28, 0},
    {SALES_CUT7, 180, SCRIPT_SPRITE, 29, 0},
    {SALES_CUT8, 0, SCRIPT_SPRITE, 30, 0},
    {SALES_CUT8, 30, SCRIPT_SPRITE, 31, 0},
    {SALES_CUT8, 60, SCRIPT_SPRITE, 32, 0},
    {SALES_CUT8, 90, SCRIPT_SPRITE, 33, 0},
    {SALES_CUT8, 120, SCRIPT_SPRITE, 34, 0},
    {SALES_CUT8, 150, SCRIPT_SPRITE, 35, 0},
    {SALES_CUT8, 180, SCRIPT_SPRITE, 36, 0},
    {SALES_CUT9, 0, SCRIPT_SPRITE, 37, 0},
    {SALES_CUT10, 0, SCRIPT_EFFECT, DRAWFX_CHARA_POP, 0},
    {SALES_CUT11, 0, SCRIPT_SPRITE, 38, 0},
    {SALES_CUT12, 90, SCRIPT_SPRITE, 39, 0},
    {SALES_CUT13, 0, SCRIPT_SPRITE, 40, 0},
    {SALES_CUT15, 0, SCRIPT_SPRITE, 41, 0},
    {SALES_CUT16, 0, SCRIPT_SPRITE, 42, 0},
    {SALES_CUT16, 0, SCRIPT_COIN, 0, 0},
    {SALES_CUT16, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT16, 0, SCRIPT_KART, CHARA_MARIO, 0},
    {SALES_CUT16, 30, SCRIPT_KART, CHARA_PEACH, 0},
    {SALES_CUT16, 60, SCRIPT_KART, CHARA_DK, 0},
    {SALES_CUT17, 0, SCRIPT_SPRITE, 43, 0},
    {SALES_CUT17, 0, SCRIPT_COIN, 0, 0},
    {SALES_CUT17, 0, SCRIPT_KART, CHARA_PACMAN, 0},
    {SALES_CUT17, 30, SCRIPT_KART, CHARA_BLINKY, 0},
    {SALES_CUT17, 60, SCRIPT_KART, CHARA_WARIO, 0},
    {SALES_CUT17, 90, SCRIPT_KART, CHARA_LUIGI, 0},
    {SALES_CUT17, 120, SCRIPT_KART, CHARA_TOAD, 0},
    {SALES_CUT18, 0, SCRIPT_VOICE, VOICE_DEMO01, 0},
    {SALES_CUT18, 0, SCRIPT_SPRITE, 44, 0},
    {SALES_CUT18, 0, SCRIPT_KART, CHARA_MAMETCH, 0},
    {SALES_CUT18, 30, SCRIPT_KART, CHARA_WALUIGI, 0},
    {SALES_CUT18, 60, SCRIPT_VOICE, VOICE_DEMO02, 0},
    {SALES_CUT18, 60, SCRIPT_SPRITE, 45, 0},
    {SALES_CUT18, 120, SCRIPT_VOICE, VOICE_DEMO03, 0},
    {SALES_CUT18, 120, SCRIPT_SPRITE, 46, 0},
    {SALES_CUT19, 0, SCRIPT_VOICE, VOICE_DEMO04, 0},
    {SALES_CUT19, 100, SCRIPT_VOICE, VOICE_DEMO05, 0},
    {SALES_CUT19, 220, SCRIPT_EFFECT, DRAWFX_FADE_TO_BLACK_A, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_CAMERA, 0, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT20, 0, SCRIPT_LOAD_SPRITE, 47, 0},
    {SALES_CUT20, 0, SCRIPT_EFFECT, DRAWFX_FIRE_MOVIE, 0},
    {SALES_CUT20, 30, SCRIPT_VOICE, VOICE_DEMO06, 0},
    {SALES_CUT20, 120, SCRIPT_SPRITE, 47, 0},
};

static AttractScriptEntry g_attractScriptNoCard[46] = {
    {SALES_CUT1, 0, SCRIPT_BGM, BGM_DEMO, 0},
    {SALES_CUT4, 0, SCRIPT_LOAD_SPRITE, 24, 0},
    {SALES_CUT4, 120, SCRIPT_SPRITE, 24, 0},
    {SALES_CUT6, 0, SCRIPT_SPRITE, 25, 0},
    {SALES_CUT7, 0, SCRIPT_SPRITE, 26, 0},
    {SALES_CUT7, 60, SCRIPT_SPRITE, 27, 0},
    {SALES_CUT7, 120, SCRIPT_SPRITE, 28, 0},
    {SALES_CUT7, 180, SCRIPT_SPRITE, 29, 0},
    {SALES_CUT8, 0, SCRIPT_SPRITE, 30, 0},
    {SALES_CUT8, 30, SCRIPT_SPRITE, 31, 0},
    {SALES_CUT8, 60, SCRIPT_SPRITE, 32, 0},
    {SALES_CUT8, 90, SCRIPT_SPRITE, 33, 0},
    {SALES_CUT8, 120, SCRIPT_SPRITE, 34, 0},
    {SALES_CUT8, 150, SCRIPT_SPRITE, 35, 0},
    {SALES_CUT8, 180, SCRIPT_SPRITE, 36, 0},
    {SALES_CUT9, 0, SCRIPT_SPRITE, 37, 0},
    {SALES_CUT10, 0, SCRIPT_EFFECT, DRAWFX_CHARA_POP, 0},
    {SALES_CUT11, 0, SCRIPT_SPRITE, 38, 0},
    {SALES_CUT12, 90, SCRIPT_SPRITE, 39, 0},
    {SALES_CUT13, 0, SCRIPT_SPRITE, 40, 0},
    {SALES_CUT16, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT16, 0, SCRIPT_KART, CHARA_MARIO, 0},
    {SALES_CUT16, 30, SCRIPT_KART, CHARA_PEACH, 0},
    {SALES_CUT16, 60, SCRIPT_KART, CHARA_DK, 0},
    {SALES_CUT17, 0, SCRIPT_KART, CHARA_PACMAN, 0},
    {SALES_CUT17, 30, SCRIPT_KART, CHARA_BLINKY, 0},
    {SALES_CUT17, 60, SCRIPT_KART, CHARA_WARIO, 0},
    {SALES_CUT17, 90, SCRIPT_KART, CHARA_LUIGI, 0},
    {SALES_CUT17, 120, SCRIPT_KART, CHARA_TOAD, 0},
    {SALES_CUT18, 0, SCRIPT_VOICE, VOICE_DEMO01, 0},
    {SALES_CUT18, 0, SCRIPT_SPRITE, 44, 0},
    {SALES_CUT18, 0, SCRIPT_KART, CHARA_MAMETCH, 0},
    {SALES_CUT18, 30, SCRIPT_KART, CHARA_WALUIGI, 0},
    {SALES_CUT18, 60, SCRIPT_VOICE, VOICE_DEMO02, 0},
    {SALES_CUT18, 60, SCRIPT_SPRITE, 45, 0},
    {SALES_CUT18, 120, SCRIPT_VOICE, VOICE_DEMO03, 0},
    {SALES_CUT18, 120, SCRIPT_SPRITE, 46, 0},
    {SALES_CUT19, 0, SCRIPT_VOICE, VOICE_DEMO04, 0},
    {SALES_CUT19, 100, SCRIPT_VOICE, VOICE_DEMO05, 0},
    {SALES_CUT19, 220, SCRIPT_EFFECT, DRAWFX_FADE_TO_BLACK_A, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_CAMERA, 0, 0},
    {SALES_CUT20, 0, SCRIPT_FREE_KARTS, 0, 0},
    {SALES_CUT20, 0, SCRIPT_LOAD_SPRITE, 47, 0},
    {SALES_CUT20, 0, SCRIPT_EFFECT, DRAWFX_FIRE_MOVIE, 0},
    {SALES_CUT20, 30, SCRIPT_VOICE, VOICE_DEMO06, 0},
    {SALES_CUT20, 120, SCRIPT_SPRITE, 47, 0},
};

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
    int english;
    unsigned char noCam;

    clCSPartsNamcam() {
        state = 0;
        t = 0.0f;
        scroll = 0.0f;
        alpha = 0.0f;
        english = isEnglishVersion();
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

/* What a SceneCacheEntry holds. */
enum CachedKind {
    CACHED_MODEL,   /* clNormal3D */
    CACHED_CAMERA,  /* clCamera */
    CACHED_ACAMERA, /* clACamera */
    CACHED_LIGHTS   /* LObjList */
};

struct SceneCacheEntry {
    unsigned int key;  /* id | CachedKind << 29 */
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

/* One queued sprite draw: its texture holder and sprite. */
struct SprInst {
    TPLHolder *res;
    G2DSprite d;
    SprInst(TPLHolder *r) {
        res = r;
    }
    ~SprInst();
};

static TPLHolder *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key);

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
                n->res->DrawAtZ(&n->d, -1.0f);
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
                if (n->ref > 0) {
                    n->ref = 0;
                } else {
                    if (n->res != 0) {
                        delete n->res;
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
        for (unsigned int i = 0; i < 2; i++) {
            FlushLayer(i);
        }
    }

public:
    clACamera *AcquireACamera(int id);
    LObjList *AcquireLights(int id);
    void *Acquire(unsigned int id, unsigned int type);
    clNormal3D *AcquireModel(int id);
};

/* Returns attract sprite file key (0..11), loading it on first use and
 * counting the users. */
static TPLHolder *SprCache_Get(std::list<SprCacheVal> *cache, unsigned int key) {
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
    SprCacheVal v;
    v.key = key;
    v.ref = 1;
    v.res = new TPLHolder(g_attractSpriteFiles[key]);
    cache->push_back(v);
    return v.res;
}

/* One demo kart of the explain page: a KartDriver with its tornado effect,
 * which answers item boxes with its position. */
class clCSPartsKart : public clItemBoxResponder {
public:
    virtual ~clCSPartsKart();
    virtual int Respond(float *x, float *y, float *z);
    void SetMatrix(const float (*m)[4]);
    KartDriver *robj;
    KartVisual *effect;
    float mtx[3][4];
    float pos[3];

    clCSPartsKart(int id, int slot) : clItemBoxResponder(pos) {
        PSMTXIdentity(mtx);
        for (int i = 0; i < 3; i++) {
            pos[i] = 0.0f;
        }
        robj = new KartDriver;
        robj->InitFull(0, id, mtx, slot, 0, 0);
        effect = new KartVisual(0, robj, 0.0f, 0.0f, id, 1, 0.0f);
    }
};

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
    int phase;
    float phaseT;
    float blink;
    clCSPartsKart *objs[2];
    HSD_JObj *jobjs[2];
    unsigned char hidden[2];
    HomingMarker *marker; /* objs[0]'s lock-on marker, aimed at objs[1] */
    SprScene *cache;

    clCSPartsExplain();
};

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
    unsigned int keyIdx;
    float keyT;
    KartDriver *drivers[6];
    KartVisual *effects[6];
    float mtx[6][3][4];
    HSD_JObj *jobjs[6];
    unsigned char hidden[6];
    int color;
    clLensFlare *flare;
    ConfettiField *confetti;
    unsigned char confettiOn;
    VObjPair *pair;
    SprScene *list;
    TextManager *arr;

    clCSPartsSales(int playBgm); /* 0 on the attract loop's first pass: no demo music then */
    void UpdateJoints();
};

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
        if (g_currentSceneState != SYNC_NAMCAM_END) {
            SetSyncTarget(SYNC_ATTRACT);
        }
        Frame_SetClearColor(0xFF, 0xFF, 0xFF, 0xFF);
    }
    int state;
    float t;
    unsigned char alpha;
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
        coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME);
        if (lang == REGION_JPN) {
            sprite = new Sprite(SPR_JP_AT_ANIM_C27_TITLE);
        } else {
            sprite = new Sprite(SPR_E_AT_ANIM_C27_TITLE);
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

/* The steps of the two NamCam pages (state). */
enum NamcamPageStep {
    NAMCAM_SHOW,    /* fades in and stays 600 frames */
    NAMCAM_SYNC,    /* until the linked cabinets are as far */
    NAMCAM_FADE_OUT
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

/* One frame of either page: `alpha` is the black over it. */
static inline void Namcam_Step(int &state, float &t, float &alpha, float fade) {
    switch (state) {
    case NAMCAM_SHOW:
        t += 1.0f;
        if (t < fade) {
            alpha = Saturate<float>(1.0f - t / fade, 0.0f, 1.0f);
        } else {
            alpha = 0.0f;
        }
        if (t >= 600.0f) {
            SetSyncTarget(SYNC_NAMCAM_END);
            state = NAMCAM_SYNC;
            t = 0.0f;
        }
        break;
    case NAMCAM_SYNC:
        alpha = 0.0f;
        if (PcbSync_AllKartsInValidSelectState()) {
            state = NAMCAM_FADE_OUT;
            t = 0.0f;
        }
        break;
    case NAMCAM_FADE_OUT:
        t += 1.0f;
        alpha = Saturate<float>(t / fade, 0.0f, 1.0f);
        if (t >= fade) {
            state = clCSSceneAttract::clTaskInterface::STATE_DONE;
        }
        break;
    }
}

/* The logos clCSPartsRogo2 shows (which). */
enum RogoLogo {
    LOGO_NINTENDO,
    LOGO_BNG_NAME,
    LOGO_NAMCO,
    LOGO_BNG
};

/* What the board ids under the logo do (state). */
enum RogoText {
    ROGO_FADE_IN,
    ROGO_HOLD,
    ROGO_FADE_OUT /* after 180 frames */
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

/* The characters of the explain page's two karts: Donkey Kong, whose
 * marker locks on, and Mario. */
static const int kDemoKartCharas[2] = {CHARA_DK, CHARA_MARIO};
/* the logo quad's width and height */
static const float kLogoSize[2] = {269.0f, 16.0f};

/* A white bar at alpha behind the logo line of the race demo (under the
 * screen's middle). */
static void RaceDrawLogo(float alpha) {
    if (alpha <= 0.0f) {
        return;
    }
    ResCtrl c;
    float h;
    float w = kLogoSize[0];
    h = kLogoSize[1];
    c.mode = RESCTRL_TEV_COLOR;
    c.SetSize(w, h);
    c.SetWhiteAlpha(alpha);
    c.Show(0.5f * w + 99.0f, 0.5f * h + 309.0f);
    c.DrawOnce(6);
}

/* RaceDrawLogo from frame `start` on: 70% after `half` frames, all of it
 * after as many again. */
static inline void Race_PopLogo(int timer, float start, float half) {
    float a;
    float t = (float)timer - start;
    if (t <= half) {
        a = 0.7f * (t / half);
    } else {
        a = 0.3f * ((t - half) / half) + 0.7f;
    }
    if (a > 1.0f) {
        a = 1.0f;
    }
    RaceDrawLogo(a);
}

/* A caption's alpha: in over 30 frames from `in`, out over 30 from `out`. */
static inline void Demo_FadeInOut(float &fade, float &t, float in, float out) {
    if (t < in + 30.0f) {
        fade = (t - in) / 30.0f;
    } else if (t >= out) {
        fade = 1.0f - (t - out) / 30.0f;
    } else {
        fade = 1.0f;
    }
}

/* The pulse of a caption's glow, 0 to 1. */
static inline void Demo_Glow(float &glow, float t) {
    glow = LUT_SinDeg(4.5f * t);
    if (glow < 0.0f) {
        glow = -glow;
    }
}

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
    int cardSlot;
    int scriptIdx;
    clMap *env;
    clShadow *camera;
    HSD_LObj *lights;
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

    void ApplyScriptPart(int part, int arg);

    void LoadModeModel(int mode);
    void CreateKart(int i, int kartType);
};

/* Loads cut mode's animated camera from path once and shows its first frame. */
static void LoadCam_(clACamera *(&cams)[21], int mode, const char *path) {
    clACamera *&cam = cams[mode];
    if (cam == 0) {
        cam = new clACamera(path);
        if (cam != 0) {
            cam->Start(0.0f, 1.0f);
        }
        if (cam != 0) {
            cam->Tick(-1.0f);
        }
    }
}

/* The ranking entry's title, a little narrower in Japanese. */
static inline void TaDrawTitle(clRankLog *db, TaEntry *e, float x, float y) {
    if (db != 0) {
        const char *name = db->GetTitleName(e->title, e->titleCount, e->chara, 0);
        if (name != 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1Scaled(0, x, y, 0.9f, 1.0f, name);
            } else {
                Draw2D_TextF1Scaled(0, x, y, 0.8f, 1.0f, name);
            }
        }
    }
}

/* Follows the six karts' joints of the opening demo scene; a kart whose
 * joint is missing this frame is moved below the ground and its tyre
 * effects stop until it is back. */
inline void clCSPartsSales::UpdateJoints() {
    for (int i = 0; i < 6; i++) {
        jobjs[i] = scene->ResolveJointByName(g_opDemoJointNames[i]);
        if (jobjs[i] != 0) {
            PSMTXCopy(HSD_JObjGetMtxPtr(jobjs[i]), mtx[i]);
            if (hidden[i]) {
                effects[i]->ResumeTireEffect(0.0f);
                hidden[i] = 0;
            }
        } else if (!hidden[i]) {
            mtx[i][1][3] = -800.0f;
            effects[i]->SuppressTireEffect();
            hidden[i] = 1;
        }
    }
}

inline void clCSPartsKart::SetMatrix(const float (*m)[4]) {
    PSMTXCopy(m, mtx);
    for (int i = 0; i < 3; i++) {
        pos[i] = mtx[i][3];
    }
}

/* clCSPartsExplain's rows of g_attractSprites: the game instructions in
 * Japanese (at_sp_tech01.tpl) and in English (e_at_sp_tech01.tpl). */
enum ExplainSprite {
    EXPLAIN_WHEEL = 0x14,  /* five frames, the button lights up */
    EXPLAIN_TEXT_COINS = 0x19,
    EXPLAIN_TEXT_ITEM_BOX,
    EXPLAIN_TEXT_USE_ITEM,
    EXPLAIN_FRAME_LEFT,
    EXPLAIN_FRAME_MIDDLE,
    EXPLAIN_FRAME_RIGHT,
    EXPLAIN_POINTER,
    EXPLAIN_POINTER_GLOW,
    EXPLAIN_TITLE_LIT,
    EXPLAIN_TITLE,
    EXPLAIN_EN_WHEEL = 0x3E,
    EXPLAIN_EN_TEXT_COINS = 0x43,
    EXPLAIN_EN_TEXT_ITEM_BOX,
    EXPLAIN_EN_TEXT_USE_ITEM,
    EXPLAIN_EN_FRAME_LEFT,
    EXPLAIN_EN_FRAME_MIDDLE,
    EXPLAIN_EN_FRAME_RIGHT,
    EXPLAIN_EN_POINTER,
    EXPLAIN_EN_POINTER_GLOW,
    EXPLAIN_EN_TITLE,
    EXPLAIN_EN_TITLE_LIT,
};

/* An unscaled, unrotated, untinted layer-0 sprite of clCSPartsExplain. */
#define COURSE_DRAW(id, flags, x, y, a) \
    this->cache->Draw(0, id, flags, x, y, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, a)

inline clCSSceneAttract::clTaskInterface *clCSPartsExplain_Create(void);
inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int playBgm);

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

/* Takes the camera's next picture, if there is one, into its texture. */
static inline void TakePicture(NamCamCapture *cam) {
    unsigned int info[3]; /* THPDecGetInfo writes a 12-byte descriptor. */
    if (cam != 0 && CameraAvailable_Get() && cam->active) {
        char *handle;
        if (NamCam_PollImage(&handle, 0) == 1) {
            NamCam_LoadImage(handle, cam->tex, info);
            cam->ready = 1;
        }
    }
}

/* The NamCam attract page: scrolling banners, the guide and the live camera
 * picture; fades in, shows 600 frames, waits for the other cabinets and
 * fades out. */
inline void clCSPartsNamcam::Update() {
    float x;

    if (state == STATE_DONE) {
        return;
    }
    if (scroll <= 149.0f) {
        x = 317.0f - 438.0f * (scroll / 149.0f);
    } else {
        x = 758.0f - 438.0f * ((scroll - 150.0f) / 149.0f);
    }
    float u = scroll / 299.0f;
    float y1 = 758.0f - 879.0f * u;
    float y2 = 876.0f - 1120.0f * u;
    if (english == 1) {
        Draw2D_Sprite(0, 320.0f, 240.0f, RES_AT_NAMCAM_BACK_E);
        Draw2D_Sprite(0, x, 95.0f, RES_AT_NAMCAM_TITLE_E, DRAW2D_ADD);
        Draw2D_Sprite(0, y1, 288.0f, RES_AT_NAMCAM_TITLE_E, DRAW2D_ADD);
        Draw2D_SpriteRotated(0, y2, 411.0f, DEG_TO_RAD(-90.0f), RES_AT_NAMCAM_STRIP_E);
    } else {
        Draw2D_Sprite(0, 320.0f, 240.0f, RES_AT_NAMCAM_BACK);
        Draw2D_Sprite(0, x, 95.0f, RES_AT_NAMCAM_TITLE, DRAW2D_ADD);
        Draw2D_Sprite(0, y1, 288.0f, RES_AT_NAMCAM_TITLE, DRAW2D_ADD);
        Draw2D_SpriteRotated(0, y2, 411.0f, DEG_TO_RAD(-90.0f), RES_AT_NAMCAM_STRIP);
    }
    Draw2D_SpriteScaled(1, 320.0f, 144.0f, 0.75f, 0.75f, RES_NAMCAM_GUIDE_MARIO);
    if (noCam) {
        Draw2D_Sprite(1, 320.0f, 160.0f, RES_NAMCAM_CAMERA_UNAVAILABLE);
    }
    TakePicture(cam);
    scroll += 1.0f;
    if (scroll >= 300.0f) {
        scroll = 0.0f;
    }
    float fade = g_attractFadeFrames;
    Namcam_Step(state, t, alpha, fade);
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
    if (active && cam != 0) {
        if (cam->Ready()) {
            lobjs->ApplyForCObj();
            cam->DebugFlush();
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            stage->RenderJObjTree(7);
            for (int j = 0; j < 2; j++) {
                if (jobjs[j] != 0) {
                    HSD_JObjClearFlagsAll(jobjs[j], JOBJ_HIDDEN);
                    objs[j]->effect->DispatchEffectRenderByState();
                    HSD_JObjDispAll(jobjs[j], 0, 7, 0);
                    objs[j]->effect->EndRenderOverride();
                    objs[j]->effect->SubmitRender();
                    HSD_JObjSetFlagsAll(jobjs[j], JOBJ_HIDDEN);
                }
            }
            scene->RenderJObjTree(7);
            Scene_DrawItemsAndFlush();
            if (t < 300.0f) {
                SINGLETON_INSTANCE(teSingleton<clItemBoxManager>::ms_instance)->Draw();
            }
            if (t >= 600.0f) {
                CoinRows_DrawTimed();
            }
            if (t >= 300.0f && t < 600.0f) {
                marker->Draw();
            }
            cam->Render();
        }
        cache->FlushAll();
        if (alpha > 0.0f) {
            DrawColoredQuad(0, 0, 0, (int)(255.0f * alpha), 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
}

inline unsigned char clCSPartsExplain::IsDone() {
    return state == STATE_DONE;
}

/* The how-to-play demo: three 300-frame scenes (item boxes, the homing
 * marker, coins) with their captions fading in and out over each, the
 * blinking corner prompt, and a fade at both ends of the 900 frames. */
inline void clCSPartsExplain::Update() {
    float fade;
    float s;

    if (state == STATE_DONE) {
        return;
    }
    if (!active) {
        active = 1;
    }
    if (this->t < 300.0f) {
        phase = 10;
        phaseT = this->t;
    } else if (this->t < 600.0f) {
        phase = 11;
        phaseT = this->t - 300.0f;
    } else {
        phase = 12;
        phaseT = this->t - 600.0f;
        if (phaseT >= 300.0f) {
            phaseT = 299.0f;
        }
    }
    cam = cache->AcquireACamera(phase);
    lobjs = cache->AcquireLights(phase);
    scene = cache->AcquireModel(phase);

    if (cam != 0) {
        cam->SetFrame(phaseT);
        cam->Tick(-1.0f);
    }
    if (scene != 0) {
        scene->SetAnimFrame(phaseT);
        scene->Exec();
    }
    SetCourseScene3D(cam);

    for (int i = 0; i < 2; i++) {
        objs[i]->robj->itemBus->SnapshotAndFullReset();
        jobjs[i] = scene->ResolveJointByName(g_dkDemoJointNames[i]);
        HSD_JObj *jobj = jobjs[i];
        if (jobj != 0) {
            HSD_JObjSetupMatrix(jobj);
            objs[i]->SetMatrix(jobj->mtx);
            if (hidden[i]) {
                objs[i]->effect->ResumeTireEffect(0.0f);
                objs[i]->effect->ResetTireStrength(0.0f, 1.0f);
                hidden[i] = 0;
            }
        } else if (!hidden[i]) {
            float m[3][4];
            PSMTXTrans(m, 0.0f, -800.0f, 0.0f);
            objs[i]->SetMatrix(m);
            objs[i]->effect->SuppressTireEffect();
            hidden[i] = 1;
        }
        objs[i]->robj->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        objs[i]->effect->Tick(0);
        objs[i]->robj->itemBus->TickStruckFrames();
    }

    float t = this->t;
    if (t >= 300.0f && t < 600.0f) {
        if (t == 300.0f) {
            marker->SetTarget(objs[1]->robj);
            marker->Start();
        }
        if (this->t == 550.0f) {
            marker->Stop();
        }
        marker->Update();
    }

    t = this->t;
    if (t >= 70.0f && t < 230.0f) {
        Demo_FadeInOut(fade, t, 70.0f, 200.0f);
        Demo_Glow(s, t - 70.0f);
        if (mode == 1) {
            COURSE_DRAW(EXPLAIN_EN_FRAME_LEFT, 0, 169.5f, 121.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 208.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 240.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 272.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 304.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 336.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_RIGHT, 0, 372.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_TEXT_ITEM_BOX, 0, 272.0f, 132.0f, fade);
            COURSE_DRAW(EXPLAIN_EN_POINTER, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_POINTER_GLOW, 1, 313.0f, 239.0f, fade * s);
        } else {
            COURSE_DRAW(EXPLAIN_FRAME_LEFT, 0, 169.5f, 121.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 208.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 240.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 272.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 304.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 336.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 368.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 400.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_RIGHT, 0, 436.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_TEXT_ITEM_BOX, 0, 310.0f, 132.0f, fade);
            COURSE_DRAW(EXPLAIN_POINTER, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(EXPLAIN_POINTER_GLOW, 1, 313.0f, 239.0f, fade * s);
        }
    }

    t = this->t;
    if (t >= 370.0f && t < 530.0f) {
        Demo_FadeInOut(fade, t, 370.0f, 500.0f);
        unsigned int n = (unsigned int)(t - 370.0f) % 9;
        if (n >= 5) {
            n = 9 - n;
        }
        if (mode == 1) {
            COURSE_DRAW(EXPLAIN_EN_FRAME_LEFT, 0, 169.5f, 111.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 208.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 240.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 272.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 304.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 336.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 368.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 400.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 432.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_RIGHT, 0, 468.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_TEXT_USE_ITEM, 0, 364.0f, 122.0f, fade);
            COURSE_DRAW(n + EXPLAIN_EN_WHEEL, 0, 213.0f, 121.0f, fade);
        } else {
            COURSE_DRAW(EXPLAIN_FRAME_LEFT, 0, 169.5f, 111.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 208.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 240.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 272.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 304.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 336.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 368.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 400.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 432.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_RIGHT, 0, 468.0f, 119.5f, fade);
            COURSE_DRAW(EXPLAIN_TEXT_USE_ITEM, 0, 364.0f, 122.0f, fade);
            COURSE_DRAW(n + EXPLAIN_WHEEL, 0, 213.0f, 121.0f, fade);
        }
    }

    t = this->t;
    if (t >= 670.0f && t < 830.0f) {
        Demo_FadeInOut(fade, t, 670.0f, 800.0f);
        Demo_Glow(s, t - 670.0f);
        if (mode == 1) {
            COURSE_DRAW(EXPLAIN_EN_FRAME_LEFT, 0, 209.5f, 121.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 248.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 280.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 312.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 344.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_MIDDLE, 0, 376.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_FRAME_RIGHT, 0, 412.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_TEXT_COINS, 0, 312.5f, 132.0f, fade);
            COURSE_DRAW(EXPLAIN_EN_POINTER, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(EXPLAIN_EN_POINTER_GLOW, 1, 313.0f, 239.0f, fade * s);
        } else {
            COURSE_DRAW(EXPLAIN_FRAME_LEFT, 0, 209.5f, 121.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 248.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 280.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 312.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 344.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_MIDDLE, 0, 376.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_FRAME_RIGHT, 0, 412.0f, 129.5f, fade);
            COURSE_DRAW(EXPLAIN_TEXT_COINS, 0, 313.0f, 132.0f, fade);
            COURSE_DRAW(EXPLAIN_POINTER, 0, 281.5f, 207.5f, fade);
            COURSE_DRAW(EXPLAIN_POINTER_GLOW, 1, 313.0f, 239.0f, fade * s);
        }
    }

    if (mode == 1) {
        COURSE_DRAW(EXPLAIN_EN_TITLE, 0, 506.0f, 400.0f, 1.0f);
        if (blink >= 30.0f) {
            COURSE_DRAW(EXPLAIN_EN_TITLE_LIT, 0, 532.0f, 401.0f, 1.0f);
        }
    } else if (blink < 30.0f) {
        COURSE_DRAW(EXPLAIN_TITLE_LIT, 0, 533.5f, 400.0f, 1.0f);
    } else {
        COURSE_DRAW(EXPLAIN_TITLE, 0, 533.5f, 400.0f, 1.0f);
    }
    if ((blink += 1.0f) >= 60.0f) {
        blink = 0.0f;
    }

    if (this->t < 300.0f) {
        SINGLETON_INSTANCE(teSingleton<clItemBoxManager>::ms_instance)->Update();
    }
    if (this->t >= 600.0f) {
        CoinSystem_TimedUpdate();
    }
    Vec eye;
    Vec target;
    cam->GetEyePosition(&eye);
    cam->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    GXDrawDone();
    cache->ReleaseUnused();
    Attract_FadeInOut(alpha, this->t, 900.0f);
    this->t += 1.0f;
    if (this->t >= 900.0f) {
        state = STATE_DONE;
    }
}

/* Frees the karts, the marker, the item, effect, coin and item box systems
 * and the caches. */
inline clCSPartsExplain::~clCSPartsExplain() {
    SetCourseScene3D(0);
    delete marker;
    for (int i = 0; i < 2; i++) {
        delete objs[i];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    if (stage != 0) {
        delete stage;
    }
    delete cache;
    delete teSingleton<clItemBoxManager>::ms_instance;
    teSingleton<clItemBoxManager>::ms_instance = 0;
    CoinSystem_Shutdown();
    teSingleton<clDrawManager>::DeleteInstance();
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

/* An untextured r, g, b, a rectangle in screen pixels. */
void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h) {
    float proj[4][4];
    float view[3][4];

    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetZCompLoc(GX_FALSE);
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
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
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

/* Draws the logo, from 117, 154 to 493, 258. */
static inline void Logo_DrawQuad(GXTexObj *texObj) {
    GXLoadTexObj(texObj, GX_TEXMAP0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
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

/* One texture, as it is, with the material's alpha. */
static inline void Logo_SetTev() {
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_DECAL);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
}

/* No depth test, alpha blending, the whole screen. */
static inline void Logo_SetViewport() {
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_TRUE);
    GXSetZCompLoc(GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
}

/* One frame of either logo page: fade in over 30 frames, hold to 90, fade
 * out over 28 and end at 120. */
static inline void Logo_Step(int &state, float &t, unsigned char &alpha) {
    if (state != clCSSceneAttract::clTaskInterface::STATE_DONE) {
        if (t < 30.0f) {
            alpha = 255.0f * Saturate<float>(t / 30.0f, 0.0f, 1.0f);
        } else if (t >= 90.0f) {
            alpha = 255.0f * (1.0f - Saturate<float>((t - 90.0f) / 28.0f, 0.0f, 1.0f));
        } else {
            alpha = 0xFF;
        }
        t += 1.0f;
        if (t >= 120.0f) {
            state = clCSSceneAttract::clTaskInterface::STATE_DONE;
        }
    }
}

/* The Nintendo logo on white at alpha (see clCSPartsNamco::Draw). */
inline void clCSPartsNintendo::Draw() {
    float proj[4][4];
    float view[3][4];

    tex.Save();
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    Logo_SetViewport();
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = { 0.0f, 0.0f, 1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    Logo_SetTev();
    GXColor color = { 0xFF, 0xFF, 0xFF, 0 };
    color.a = alpha;
    GXSetChanMatColor(GX_COLOR0A0, color);
    Logo_DrawQuad(&texObj);
    tex.Restore();
}

inline unsigned char clCSPartsNintendo::IsDone() {
    return state == STATE_DONE;
}

inline void clCSPartsNintendo::Update() {
    Logo_Step(state, t, alpha);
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

/* The Namco logo on white at alpha; ends with Save where the Nintendo copy
 * restores (original_bugs.md). */
inline void clCSPartsNamco::Draw() {
    float proj[4][4];
    float view[3][4];

    tex.Save();
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    Logo_SetViewport();
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    Vec eye = { 0.0f, 0.0f, 1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    Logo_SetTev();
    GXColor color = { 0xFF, 0xFF, 0xFF, 0 };
    color.a = alpha;
    GXSetChanMatColor(GX_COLOR0A0, color);
    Logo_DrawQuad(&texObj);
    tex.Save();
}

inline unsigned char clCSPartsNamco::IsDone() {
    return state == STATE_DONE;
}

inline void clCSPartsNamco::Update() {
    Logo_Step(state, t, alpha);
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

/* The cream splash: five small plates and one big one, all at their start
 * places. */
inline VObjPair::VObjPair() {
    a = new clCSModel("cream_l.dat", 0);
    b = new clCSModel("eff_plate_cream_s.dat", 0);
    started = 0;
    mode = 0;
    t = 0.0f;
    for (int k = 0; k < 5; k++) {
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

/* In mode 1 each small plate pops up at its start time and then falls; the
 * big one pops up at once, falls more slowly and stretches; each goes off
 * below the screen. */
inline void VObjPair::Update() {
    if (!started) {
        started = 1;
    } else {
        t += 1.0f;
    }
    if (mode == 1) {
        for (int i = 0; i < 5; i++) {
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

/* The time attack ranking page of one course: the top record of the short
 * and long round, normal and reverse, sliding in over 30 frames; 300 frames
 * with a fade at both ends. The short round's reverse row repeats its
 * normal row (original_bugs.md). */
inline void clCSPartsRanking::Update() {
    int i;
    float slideL;
    float sx;
    if (state == STATE_DONE) {
        return;
    }
    int course = cup - 1;
    clRankLog *const db = teSingleton<clRankLog>::GetInstance();
    slideL = 0.0f;
    float slideR = slideL;
    if (t < 30.0f) {
        slideL = -640.0f + 640.0f * (t / 30.0f);
        slideR = 640.0f - 640.0f * (t / 30.0f);
    }
    int idL = -1;
    int idR = -1;
    switch (cup) {
    case CUP_MR:
        sx = 244.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    case CUP_DK:
        sx = 244.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    case CUP_WC:
        sx = 276.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    case CUP_PC:
        sx = 256.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    case CUP_KP:
        sx = 260.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    case CUP_RB:
        sx = 296.0f;
        idL = RES_CREDITS;
        idR = RES_CREDITS;
        break;
    }
    Draw2D_Sprite(0, 256.0f, 240.0f, idL);
    Draw2D_Sprite(0, 576.0f, 240.0f, idR);
    Draw2D_Sprite(0, 320.0f, 45.0f, RES_SEL_BAR_ORANGE);
    Draw2D_Sprite(0, 110.0f + slideL, 60.0f, course + RES_CARD_STAGE_MARIO);
    if (isEnglishVersion() == 1) {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "TIME ATTACK　RANKING");
    } else {
        Draw2D_TextF1(0, 318.0f + slideR, 43.0f, "タイムアタック　ランキング");
    }
    Draw2D_Sprite(0, 320.0f + slideL, 137.0f, RES_TITLE_LINE);
    Draw2D_Sprite(0, 144.0f + slideL, 127.0f, course * 2 + RES_SEL4_COURSE_NAME_0);
    Draw2D_Sprite(0, slideL + sx, 127.0f, RES_SEL4_RANK_1ST);
    Draw2D_Sprite(0, 101.0f + slideR, 157.0f, RES_SEL4_NORMAL);
    Draw2D_Sprite(0, 101.0f + slideR, 214.0f, RES_SEL4_REVERSE);
    Draw2D_Sprite(0, 320.0f + slideL, 317.0f, RES_TITLE_LINE);
    Draw2D_Sprite(0, 144.0f + slideL, 307.0f, course * 2 + RES_COURSE_LOGO_0);
    Draw2D_Sprite(0, slideL + sx, 307.0f, RES_SEL4_RANK_1ST);
    Draw2D_Sprite(0, 101.0f + slideR, 337.0f, RES_SEL4_NORMAL);
    Draw2D_Sprite(0, 101.0f + slideR, 394.0f, RES_SEL4_REVERSE);

    float time = TaRecord_GetTime_Indexed(0, 1, cup, 0, 0);
    TaEntry *e = TaRecord_GetEntry_Indexed(0, 1, cup, 0, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 180.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 177.0f, Chara_GetIconId(e->chara));
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 180.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0);
    }
    if (db != 0) {
        const char *name = db->GetTitleName(e->title, e->titleCount, e->chara, 0);
        if (name != 0) {
            if (isEnglishVersion() == 1) {
                Draw2D_TextF1Scaled(0, 422.0f + slideR, 184.0f, 0.9f, 1.0f, name);
            } else {
                Draw2D_TextF1Scaled(0, 422.0f + slideR, 184.0f, 0.8f, 1.0f, name);
            }
        }
    }

    Draw2D_WTextF1(0, 68.0f + slideR, 236.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 233.0f, Chara_GetIconId(e->chara));
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 236.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 240.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 0);
    Draw2D_WTextF1(0, 68.0f + slideR, 360.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 357.0f, Chara_GetIconId(e->chara));
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 360.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 364.0f);

    time = TaRecord_GetTime_Indexed(0, 1, cup, 1, 1);
    e = TaRecord_GetEntry_Indexed(0, 1, cup, 1, 1);
    Draw2D_WTextF1(0, 68.0f + slideR, 416.0f, e->name);
    Draw2D_Sprite(0, 209.0f + slideR, 412.0f, Chara_GetIconId(e->chara));
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, 18.0f * (7 - i) + (255.0f + slideR), 416.0f, Time_GetClockDigit(i, time) + RES_SEL4_CLOCK_DIGIT_0);
    }
    TaDrawTitle(db, e, 422.0f + slideR, 420.0f);

    if (!started) {
        started = 1;
    }
    Attract_FadeInOut(alpha, t, 300.0f);
    if ((t += 1.0f) >= 300.0f) {
        state = STATE_DONE;
    }
}

inline clCSPartsRanking::~clCSPartsRanking() {
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
}

inline void clCSPartsRanking::Release() {
    delete this;
}

/* The title logo animation, the white bar under it, the year and the fade. */
inline void clCSPartsTitle::Draw() {
    if (on) {
        DrawSprite(sprite);
        if (lang != 0) {
            ResCtrl c;
            float w = kLogoSize[0];
            float h = kLogoSize[1];
            c.mode = RESCTRL_TEV_COLOR;
            c.SetSize(w, h);
            c.SetColor(0xFFFFFFFF);
            c.Show(0.5f * w + 98.0f, 0.5f * h + 309.0f);
            c.DrawOnce(6);
        }
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, 1.0f, RES_TITLE_YEAR_2007_E);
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
    {200.0f, ATTRACT_S01},
    {100.0f, ATTRACT_S02},
    {120.0f, ATTRACT_S03},
    {60.0f, ATTRACT_S04},
    {60.0f, ATTRACT_S05},
    {60.0f, ATTRACT_S06},
    {240.0f, ATTRACT_S07},
    {300.0f, ATTRACT_S08},
    {180.0f, ATTRACT_S09},
    {240.0f, ATTRACT_S10},
};

/* Nothing reads it. */
static const char *sDemoArchive = "DN_stadium_short_a.dat";

/* The opening demo's frame: the scene with the karts (those whose joint is
 * gone hidden), items, the lens flare, confetti, the sprites, the cream
 * splash and the fade. */
inline void clCSPartsSales::Draw() {
    if (active && cam->Ready()) {
        lobjs->ApplyForCObj();
        cam->DebugFlush();
        teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
        stage->RenderJObjTree(7);
        for (int j = 0; j < 6; j++) {
            if (jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(jobjs[j], JOBJ_HIDDEN);
                effects[j]->DispatchEffectRenderByState();
                HSD_JObjDispAll(jobjs[j], 0, 7, 0);
                effects[j]->EndRenderOverride();
                effects[j]->SubmitRender();
                HSD_JObjSetFlagsAll(jobjs[j], JOBJ_HIDDEN);
            }
        }
        scene->RenderJObjTree(7);
        Scene_DrawItemsAndFlush();
        if (flare != 0) {
            flare->Draw();
        }
        cam->Render();
    }
    if (confettiOn) {
        confetti->Draw();
    }
    SpriteHandle_DrawSingleLayer(0);
    list->FlushAll();
    if (pair != 0) {
        pair->Draw();
    }
    if (alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
}

inline unsigned char clCSPartsSales::IsDone() {
    return state == STATE_DONE;
}

/* push_back, written out: list<SprInst>::push_back is only instantiated
 * after Draw is compiled, too late to be expanded in it. */
static void SprList_PushBack(std::list<SprInst> *l, SprInst *h) {
    l->insert(l->end(), *h);
}

/* Queues attract sprite id on layer 0 or 1 at x, y with scale, rotation
 * and colour, unless its bounding box is off the screen; flags 1 adds,
 * flags 2 tints. */
inline void SprScene::Draw(unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a) {
    if (layer >= 2) {
        return;
    }
    if (id >= 80) {
        return;
    }
    float hw = 0.5f * g_attractSprites[id].w * sx;
    float hh = 0.5f * g_attractSprites[id].h * sy;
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
    SprEntry *e = (SprEntry *)&g_attractSprites[id];
    TPLHolder *res = SprCache_Get(&cache, e->key);
    if (res == 0) {
        return;
    }
    SprInst inst(res);
    res->InitSprite(&inst.d);
    inst.res->SelectTexture(&inst.d, 0);
    inst.d.SetRect((G2DRect *)&e->x, 0, 0);
    inst.d.SetPos(x, y, 1.0f);
    inst.d.SetScale(sx, sy);
    inst.d.SetAngle(rot);
    inst.d.SetRGBA((int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b), (int)(255.0f * a));
    if (flags & 1) {
        inst.d.SetBlend(4, 1);
    }
    if (flags & 2) {
        inst.d.drawMode = G2D_DRAW_TINT;
    }
    SprList_PushBack(&layers[layer], &inst);
}

/* The opening demo (2100 frames): the demo music, ten camera cuts, the
 * scripted item events of the six karts, their tyre marks, the keyed
 * caption sprites, confetti at 440..539, the cream splash from 1710, the
 * title logo from 1715 and a fade at the end. */
inline void clCSPartsSales::Update() {
    int i;

    if (state == STATE_DONE) {
        return;
    }
    if (!bgmOn && clSound::playStream(BGM_DEMO)) {
        bgmOn = 1;
    }
    if (!active) {
        active = 1;
        keyIdx = 0;
        keyT = 0.0f;
    } else {
        keyT += 1.0f;
    }
    if (keyT >= g_salesCameraKeys[keyIdx].time) {
        if (keyIdx == 9) {
            keyT = g_salesCameraKeys[keyIdx].time - 1.0f;
        } else {
            keyIdx++;
            keyT = 0.0f;
        }
    }
    cam = list->AcquireACamera(g_salesCameraKeys[keyIdx].id);
    lobjs = list->AcquireLights(g_salesCameraKeys[keyIdx].id);
    scene = list->AcquireModel(g_salesCameraKeys[keyIdx].id);
    if (cam != 0) {
        cam->SetFrame(keyT);
        cam->Tick(-1.0f);
    }
    if (scene != 0) {
        scene->SetAnimFrame(keyT);
        scene->Exec();
    }
    SetCourseScene3D(cam);
    UpdateJoints();
    for (unsigned int n = 0; n < 6; n++) {
        drivers[n]->itemBus->SnapshotAndFullReset();
    }
    for (i = 0;; i++) {
        if (kDemoItemEvents[i].time < 0.0f) {
            break;
        }
        if (t == kDemoItemEvents[i].time) {
            if (kDemoItemEvents[i].set) {
                drivers[kDemoItemEvents[i].kart]->itemBus->ApplyItemEventSet(kDemoItemEvents[i].item, 1);
                effects[kDemoItemEvents[i].kart]->SetSecondaryItemVisual(kDemoItemEvents[i].item, 1);
                if (kDemoItemEvents[i].item == ITEM_BANANA) {
                    drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 2.0f * GAME_PI / 30.0f;
                }
            } else {
                drivers[kDemoItemEvents[i].kart]->itemBus->ApplyItemEventClear(kDemoItemEvents[i].item);
                effects[kDemoItemEvents[i].kart]->ClearItemVisual(kDemoItemEvents[i].item);
                if (kDemoItemEvents[i].item == ITEM_BANANA) {
                    drivers[kDemoItemEvents[i].kart]->itemBus->slipYawRate = 0.0f;
                }
            }
        }
    }
    if (t == 1080.0f) {
        effects[2]->SuppressTireEffect();
        effects[4]->SuppressTireEffect();
        effects[5]->SuppressTireEffect();
    }
    if (t == 1234.0f) {
        effects[2]->ResumeTireEffect(1.0f);
    }
    if (t == 1243.0f) {
        effects[5]->ResumeTireEffect(1.0f);
    }
    if (t == 1270.0f) {
        effects[4]->ResumeTireEffect(1.0f);
    }
    if (t == 1560.0f) {
        color = 16;
        effects[3]->ResetTireStrength(1.0f, 1.0f);
        effects[0]->ResetTireStrength(1.0f, 1.0f);
    }
    for (i = 0; i < 6; i++) {
        drivers[i]->ItemStateMachine_Timed(0, 0.0f, 0.0f);
        effects[i]->Tick(0);
        if (jobjs[i] != 0) {
            effects[i]->SetTerrainTypes(color, color);
        } else {
            effects[i]->SetTerrainTypes(0, 0);
        }
    }
    for (unsigned int n = 0; n < 6; n++) {
        drivers[n]->itemBus->TickStruckFrames();
    }
    for (i = 0; tracks[i].keys != 0; i++) {
        const CourseSprKey *k = tracks[i].keys;
        if (!(t < k[0].time)) {
            int id = tracks[i].id;
            int flags = tracks[i].flags;
            for (int j = 1;; j++) {
                if (k[j].time < 0.0f) {
                    break;
                }
                if (!(t > k[j].time)) {
                    const CourseSprKey *b = &k[j];
                    const CourseSprKey *a = b - 1;
                    float f = (t - a->time) / (b->time - a->time);
                    list->Draw(0, id, flags,
                                Lerp(a->x, b->x, f), Lerp(a->y, b->y, f),
                                Lerp(a->sx, b->sx, f), Lerp(a->sy, b->sy, f),
                                Lerp(a->rot, b->rot, f), Lerp(a->r, b->r, f),
                                Lerp(a->g, b->g, f), Lerp(a->b, b->b, f),
                                Lerp(a->a, b->a, f));
                    break;
                }
            }
        }
    }
    if (flare != 0) {
        flare->Update();
    }
    if (t >= 440.0f && t <= 539.0f) {
        confettiOn = 1;
    } else {
        confettiOn = 0;
    }
    if (confettiOn) {
        confetti->Update();
    }
    if (t >= 1710.0f) {
        if (pair == 0) {
            pair = new VObjPair;
        }
        if (pair != 0) {
            if (pair->mode == 0) {
                pair->mode = 1;
            }
            pair->Update();
        }
    }
    if (t >= 1715.0f) {
        float a = Saturate<float>((t - 1715.0f) / 5.0f, 0.0f, 1.0f);
        switch (variant) {
        case REGION_ENG_A:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_LOGO_E2);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_STRIP_E2);
            break;
        case REGION_ENG:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_LOGO_E);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_STRIP_E);
            break;
        default:
            Draw2D_SpriteRGBA(0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_LOGO);
            Draw2D_SpriteRGBA(0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a, RES_TITLE_STRIP);
            Draw2D_SpriteRGBA(0, 576.0f, 130.0f, 1.0f, 1.0f, 1.0f, a, RES_RANK_2ND);
            break;
        }
        arr->SetPos(280.0f, 16.0f);
        arr->SetScale(1.0f, 1.0f);
        TextRenderer::GetInstance()->Draw(arr, 0);
        arr[1].SetPos(280.0f, 32.0f);
        arr[1].SetScale(1.0f, 1.0f);
        TextRenderer::GetInstance()->Draw(&arr[1], 0);
    }
    Vec eye;
    Vec target;
    cam->GetEyePosition(&eye);
    cam->GetInterest(&target);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    GXDrawDone();
    list->ReleaseUnused();
    t += 1.0f;
    Attract_FadeOut(alpha, t, 2100.0f);
    if (t >= 2100.0f) {
        state = STATE_DONE;
    }
}

/* Frees every cached model, camera, animated camera and light list. */
inline void SprScene::FreeScenes() {
    while (scenes.size() != 0) {
        SceneCacheEntry &n = *scenes.begin();
        void *obj = n.obj;
        if (obj != 0) {
            switch (n.key >> 29) {
            case CACHED_MODEL:
                delete (clNormal3D *)obj;
                break;
            case CACHED_CAMERA:
                delete (clCamera *)obj;
                break;
            case CACHED_ACAMERA:
                delete (clACamera *)obj;
                break;
            case CACHED_LIGHTS:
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

/* Stops the demo music and frees the karts, effects, item and coin systems
 * and the caches. */
inline clCSPartsSales::~clCSPartsSales() {
    SetCourseScene3D(0);
    clSound::stopStreamIfPlaying(BGM_DEMO);
    for (int i = 0; i < 6; i++) {
        delete effects[i];
        delete drivers[i];
    }
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    if (stage != 0) {
        delete stage;
    }
    if (flare != 0) {
        delete flare;
    }
    if (confetti != 0) {
        delete confetti;
    }
    if (pair != 0) {
        delete pair;
    }
    delete list;
    delete[] arr;
    arr = 0;
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}

inline void clCSPartsSales::Release() {
    delete this;
}

/* The two frame clear colours, RGB: black and white. */
static const unsigned char kClearColors[2][3] = {{0, 0, 0}, {255, 255, 255}};
static const CourseModeInfo g_salesPages[SALES_CUTS] = {
    {1, -1, 0, 0, 0, 0, "cut0"},
    {120, ATTRACT_CUT1, 1, 0, 0, 0, "cut1"},
    {120, ATTRACT_CUT2, 1, 0, 0, 0, "cut2"},
    {120, ATTRACT_CUT3, 1, 0, 0, 0, "cut3"},
    {240, ATTRACT_CUT4, 1, 1, 240, 0, "cut4"},
    {120, ATTRACT_CUT5, 1, 1, 0, 0, "cut5"},
    {180, ATTRACT_CUT6, 1, 1, 180, 0, "cut6"},
    {240, ATTRACT_CUT7, 1, 1, 175, 0, "cut7"},
    {210, ATTRACT_CUT8, 1, 1, 180, 0, "cut8"},
    {89, -1, 0, 0, 0, 0, "cut9"},
    {60, ATTRACT_CUT10, 0, 0, 0, 1, "cut10"},
    {120, -1, 0, 0, 0, 0, "cut11"},
    {180, ATTRACT_CUT11, 0, 0, 0, 1, "cut12"},
    {120, -1, 0, 0, 0, 0, "cut13"},
    {120, ATTRACT_CUT13, 1, 1, 0, 0, "cut14"},
    {180, ATTRACT_CUT14, 1, 1, 0, 0, "cut15"},
    {90, ATTRACT_CUT15_1, 1, 1, 0, 0, "cut16"},
    {150, ATTRACT_CUT15_2, 1, 1, 0, 0, "cut17"},
    {240, -1, 0, 0, 0, 0, "cut18"},
    {240, ATTRACT_CUT16, 1, 1, 240, 0, "cut19"},
    {190, ATTRACT_CUT17, 0, 0, 0, 0, "cut20"},
};
static const RaceKartDescR g_salesKarts[11] = {
    {CHARA_MARIO, "chara_mario_null_joint", 1, 1},
    {CHARA_PEACH, "chara_peach_null_joint", 1, 1},
    {CHARA_DK, "chara_donkey_null_joint", 1, 1},
    {CHARA_PACMAN, "chara_pacman_null_joint", 1, 1},
    {CHARA_BLINKY, "chara_monster_null_joint", 1, 1},
    {CHARA_YOSHI, "chara_yoshi_null_joint", 1, 0},
    {CHARA_WARIO, "chara_wario_null_joint", 0, 1},
    {CHARA_LUIGI, "chara_luigi_null_joint", 0, 1},
    {CHARA_TOAD, "chara_kinopio_null_joint", 0, 1},
    {CHARA_MAMETCH, "chara_mamechi_null_joint", 0, 1},
    {CHARA_WALUIGI, "chara_waluigi_null_joint", 0, 1},
};

/* Creates kart `i` with the character g_salesKarts gives it, its tyre
 * effects off. The first one is the player's. */
inline void clCSPartsSales2::CreateKart(int i, int kartType) {
    drivers[i] = new KartDriver;
    if (drivers[i] != 0) {
        drivers[i]->InitModels(0, g_salesKarts[i].character, mtx[i], i, 0, kartType);
    }
    effects[i] = new KartVisual(0, drivers[i], 0.0f, 0.0f, g_salesKarts[i].character, 1, 0.0f);
    effects[i]->ResetTireStrength(0.0f, 1.0f);
    if (i == 0) {
        g_playerRenderObj = drivers[i];
    }
}
static const int g_salesSpriteIds[48] = {
    SPR_AT_ANIM_C5_TITLE,
    SPR_JP_AT_ANIM_C7_WORD,
    SPR_AT_ANIM_C8_CHARA,
    SPR_AT_ANIM_C9_CHARA_PAC,
    SPR_AT_ANIM_C9_CHARA_PEACH,
    SPR_AT_ANIM_C9_CHARA_LUIGI,
    SPR_AT_ANIM_C10_CHARA_YOSHI,
    SPR_AT_ANIM_C10_CHARA_MPAC,
    SPR_AT_ANIM_C10_CHARA_DK,
    SPR_JP_AT_ANIM_C10_CHARA_KINO,
    SPR_AT_ANIM_C10_CHARA_WARIO,
    SPR_JP_AT_ANIM_C10_CHARA_AKABEI,
    SPR_JP_AT_ANIM_C10_CHARA_KOOPA,
    SPR_JP_AT_ANIM_C11_WORD,
    SPR_JP_AT_ANIM_C13_CHARA,
    SPR_AT_ANIM_C15_SMOKE,
    SPR_JP_AT_ANIM_C17_CHARA,
    SPR_JP_AT_ANIM_C19_WORD,
    SPR_JP_AT_ANIM_C20_WORD,
    SPR_JP_AT_ANIM_C21_WORD,
    SPR_JP_AT_ANIM_C22_WORD,
    SPR_JP_AT_ANIM_C23_WORD,
    SPR_JP_AT_ANIM_C24_WORD,
    SPR_JP_AT_ANIM_C27_TITLE,
    SPR_AT_ANIM_C5_TITLE,
    SPR_JP_AT_ANIM_C7_WORD,
    SPR_AT_ANIM_C8_CHARA,
    SPR_AT_ANIM_C9_CHARA_PAC,
    SPR_AT_ANIM_C9_CHARA_PEACH,
    SPR_AT_ANIM_C9_CHARA_LUIGI,
    SPR_AT_ANIM_C10_CHARA_YOSHI,
    SPR_AT_ANIM_C10_CHARA_MPAC,
    SPR_AT_ANIM_C10_CHARA_DK,
    SPR_JP_AT_ANIM_C10_CHARA_KINO,
    SPR_AT_ANIM_C10_CHARA_WARIO,
    SPR_JP_AT_ANIM_C10_CHARA_AKABEI,
    SPR_JP_AT_ANIM_C10_CHARA_KOOPA,
    SPR_JP_AT_ANIM_C11_WORD,
    SPR_JP_AT_ANIM_C13_CHARA,
    SPR_AT_ANIM_C15_SMOKE,
    SPR_JP_AT_ANIM_C17_CHARA,
    SPR_JP_AT_ANIM_C19_WORD,
    SPR_JP_AT_ANIM_C20_WORD,
    SPR_JP_AT_ANIM_C21_WORD,
    SPR_JP_AT_ANIM_C22_WORD,
    SPR_JP_AT_ANIM_C23_WORD,
    SPR_JP_AT_ANIM_C24_WORD,
    SPR_JP_AT_ANIM_C27_TITLE,
};

/* The attract sales script: the script of the region (and card play),
 * starting at page mode (-1 keeps the first); card tells whether a card
 * reader is on. */
clCSPartsSales2::clCSPartsSales2(unsigned char card, int mode) {
    int i;

    DrawManager_GetOrCreate();
    SpriteHandle_ResetAll();
    SceneLights_Init();
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    switch (Backup_GetRegion()) {
    case REGION_ENG_A:
        if (IsCardPlayAvailable() == 1) {
            script = g_attractScriptExport;
            scriptCount = sizeof(g_attractScriptExport) / sizeof(g_attractScriptExport[0]);
        } else {
            script = g_attractScriptNoCard;
            scriptCount = sizeof(g_attractScriptNoCard) / sizeof(g_attractScriptNoCard[0]);
        }
        break;
    case REGION_ENG:
        script = g_attractScriptNoCard;
        scriptCount = sizeof(g_attractScriptNoCard) / sizeof(g_attractScriptNoCard[0]);
        break;
    default:
        script = g_attractScriptJp;
        scriptCount = sizeof(g_attractScriptJp) / sizeof(g_attractScriptJp[0]);
        break;
    }
    KeepAtLeast(mode, -1);
    KeepAtMost(mode, SALES_CUT20);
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
    cardOn = card;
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
    env = new clMap;
    Race_CreateShadow(lights, camera, 0x200);
    for (i = 0; i < 11; i++) {
        drivers[i] = 0;
        effects[i] = 0;
        active[i] = 0;
        PSMTXIdentity(mtx[i]);
        uv[i].u = 0.0f;
        uv[i].v = 0.0f;
        if (g_salesKarts[i].enabled) {
            CreateKart(i, 0);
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
    LoadModeModel(this->mode);
    enum { ToonSmoke = 149, ToonSmokeS = 150 };
    FileLoader_Open(g_effectModelTable[ToonSmoke].archive);
    FileLoader_Open(g_effectModelTable[ToonSmokeS].archive);
    for (i = 0; i < scriptCount; i++) {
        AttractScriptEntry *e = &script[i];
        if (e->type == SCRIPT_FREE_KARTS || e->type == SCRIPT_KART || e->type == SCRIPT_FREE_CAMERA ||
            e->type == SCRIPT_COIN || e->type == SCRIPT_LOAD_SPRITE) {
            if (e->scene < this->mode) {
                ApplyScriptPart(e->type, e->arg);
            }
        }
    }
    stream = -1;
    coin = 0;
    PreviewModel_InitLists();
}

/* Frees one cut. */
static inline void DeleteCut(clACamera *&camera, LObjList *&lights, clNormal3D *&model) {
    if (camera != 0) {
        delete camera;
    }
    if (lights != 0) {
        delete lights;
    }
    if (model != 0) {
        delete model;
    }
}

/* Makes the sprite for a cut's text, where it has one. */
static inline void LoadSprite(Sprite **sprites, int *spriteOn, int idx) {
    if (sprites[idx] == 0 && g_salesSpriteIds[idx] != -1) {
        sprites[idx] = new Sprite(g_salesSpriteIds[idx]);
        spriteOn[idx] = 1;
    }
}

/* The promotion movie: steps through its cuts when each one's time is up
 * (loading the next cut 15 frames early and freeing the last one), waits
 * at the first cut for the other cabinets, then runs the cut's camera and
 * scene, its script (sprites, effects, music and voices with a card,
 * karts, coins), the karts on their joints with tyre marks, and the coin
 * flying in on cuts 16 and 17. */
void clCSPartsSales2::Update() {
    int i;

    if (!done) {
        timer++;
    }
    if (g_salesPages[mode].time <= timer) {
        if (started == 0) {
            int next = mode + 1;
            if (next < SALES_CUTS) {
                mode = next;
                if (mode == SALES_CUT1) {
                    SetSyncTarget(SYNC_MOVIE_START);
                }
                timer = 0;
                if (coin != 0) {
                    delete coin;
                }
                coin = 0;
                int k = mode - 1;
                DeleteCut(objs[k], lists[k], models[k]);
                objs[k] = 0;
                lists[k] = 0;
                models[k] = 0;
            } else {
                done = 1;
            }
        } else {
            done = 1;
        }
    }
    int st = PcbSyncTable_Ptr()->ready;
    if (mode == SALES_CUT1 && g_currentSceneState == SYNC_MOVIE_START) {
        if (g_pcbSyncReady && st == 2) {
            SetSyncTarget(SYNC_ATTRACT);
        } else if (st == 1) {
            SetSyncTarget(SYNC_ATTRACT);
        } else {
            return;
        }
    }
    Frame_SetClearColor(kClearColors[g_salesPages[mode].clearColor][0],
                        kClearColors[g_salesPages[mode].clearColor][1],
                        kClearColors[g_salesPages[mode].clearColor][2], 0);
    int next = mode + 1;
    if (next < SALES_CUTS && g_salesPages[mode].time - 15 <= timer) {
        LoadModeModel(next);
    }
    if (g_salesPages[mode].id != -1) {
        if (objs[mode] != 0) {
            objs[mode]->SetFrame((float)timer);
            objs[mode]->Tick(-1.0f);
        }
        if (models[mode] != 0) {
            models[mode]->SetAnimFrame((float)timer);
            models[mode]->Exec();
        }
        SetCourseScene3D(objs[mode]);
        if (objs[mode] != 0 && camera != 0) {
            Vec scissor;
            objs[mode]->GetInterest(&scissor);
            camera->SetViewport(scissor.x, scissor.y, scissor.z, 0.0f, 1.0f, 0.0f);
        }
    }
    while (scriptIdx < scriptCount) {
        if (script[scriptIdx].scene < mode) {
            scriptIdx++;
            continue;
        }
        if (mode < script[scriptIdx].scene) {
            break;
        }
        if (script[scriptIdx].frame < timer) {
            scriptIdx++;
            continue;
        }
        if (timer < script[scriptIdx].frame) {
            break;
        }
        switch (script[scriptIdx].type) {
        case SCRIPT_SPRITE: {
            int j;
            int idx = script[scriptIdx].arg;
            for (j = 0; j < 48; j++) {
                if (sprites[j] != 0 && j != idx) {
                    delete sprites[j];
                    sprites[j] = 0;
                    spriteOn[j] = 3;
                }
            }
            LoadSprite(sprites, spriteOn, idx);
            if (spriteOn[idx] == 1) {
                spriteOn[idx] = 2;
            }
            break;
        }
        case SCRIPT_EFFECT: {
            DrawEffect *eff = DrawEffect_SpawnByType(script[scriptIdx].arg);
            if (eff != 0) {
                Vec pos = { 0.0f, 0.0f, 0.0f };
                if (script[scriptIdx].joint != 0 && models[mode] != 0) {
                    HSD_JObj *jobj = models[mode]->ResolveJointByName(script[scriptIdx].joint);
                    if (jobj != 0) {
                        HSD_JObjSetupMatrix(jobj);
                        Mtx44_GetTranslation_RowMajor(&pos, jobj->mtx);
                        Vec3_Copy(&eff->pos, &pos);
                    }
                }
                g_drawEffectTypeCallbacks[script[scriptIdx].arg](eff);
            }
            break;
        }
        case SCRIPT_BGM:
            if (cardOn) {
                if (cardSlot != -1) {
                    if (clSound::isStreamPlaying(cardSlot)) {
                        clSound::stopStream(cardSlot);
                    }
                    cardSlot = -1;
                }
                if (clSound::playStream(script[scriptIdx].arg)) {
                    clSound::setStreamVolume(script[scriptIdx].arg, 100);
                    cardSlot = script[scriptIdx].arg;
                }
            }
            break;
        case SCRIPT_VOICE:
            if (cardOn) {
                if (stream != -1) {
                    clStream::stop(stream);
                    stream = -1;
                }
                stream = clStream::playMono(VoiceClip_Get(script[scriptIdx].arg)->path, 0, 0);
                if (stream != -1) {
                    clStream::setVolume(stream, (g_backupData.sound.streamVolume & 0x7F) * 2);
                }
            }
            break;
        case SCRIPT_FREE_KARTS:
        case SCRIPT_KART:
        case SCRIPT_FREE_CAMERA:
        case SCRIPT_COIN:
        case SCRIPT_LOAD_SPRITE:
            ApplyScriptPart(script[scriptIdx].type, script[scriptIdx].arg);
            break;
        }
        scriptIdx++;
    }
    if (stream != -1 && !clStream::isActive(stream)) {
        clStream::stop(stream);
        stream = -1;
    }
    for (i = 0; i < 11; i++) {
        if (drivers[i] != 0) {
            drivers[i]->itemBus->SnapshotAndFullReset();
        }
    }
    for (i = 0; i < 11; i++) {
        if (drivers[i] != 0) {
            HSD_JObj *jobj = 0;
            if (models[mode] != 0) {
                jobj = models[mode]->ResolveJointByName((char *)g_salesKarts[i].joint);
            }
            if (jobj != 0) {
                Vec from;
                Vec to;
                Mtx44_GetTranslation_RowMajor(&from, mtx[i]);
                float yaw0 = Mtx_GetYawOfPosZ(mtx[i]);
                HSD_JObjSetupMatrix(jobj);
                PSMTXCopy(jobj->mtx, mtx[i]);
                Mtx44_GetTranslation_RowMajor(&to, mtx[i]);
                float yaw1 = Mtx_GetYawOfPosZ(mtx[i]);
                float dist = Vec3_Distance(&from, &to);
                drivers[i]->ItemStateMachine_Timed(0, Angle_Wrap(yaw1 - yaw0) / DEG_TO_RAD(1.0f) / 90.0f, dist);
                int col = 0;
                if (timer < g_salesPages[mode].tintUntil) {
                    col = 0x20;
                }
                effects[i]->SetTireStrengthAndRate(0.0f, 1.0f);
                effects[i]->SetFullTireStrength(0);
                effects[i]->SetTerrainTypes(col, col);
                effects[i]->Tick(0);
                if (drivers[i]->chara == CHARA_BLINKY) {
                    drivers[i]->SetFrontTireSpinAndPropeller(-Mtx_GetPitchOfPosZ(drivers[i]->GetJointByIdx(KARTJOINT_TIRE_FL)));
                }
                active[i] = 1;
            } else {
                active[i] = 0;
                effects[i]->SetTerrainTypes(0, 0);
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (drivers[i] != 0) {
            drivers[i]->itemBus->TickStruckFrames();
        }
    }
    if (objs[mode] != 0 && env != 0) {
        env->UpdateAndCullZones_Timed();
    }
    Vec eye = { 0.0f, 0.0f, -1.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };
    if (objs[mode] != 0) {
        objs[mode]->GetEyePosition(&eye);
        objs[mode]->GetInterest(&target);
    }
    ItemObjectManager_Update();
    VfxSlotMgr_Update(eye, target);
    SprSlot_ClearAll();
    for (i = 0; i < 48; i++) {
        if (sprites[i] != 0 && spriteOn[i] == 2 && !sprites[i]->AdvanceAnim(0.0165f) && mode != SALES_CUT20) {
            delete sprites[i];
            sprites[i] = 0;
            spriteOn[i] = 3;
        }
    }
    if (coin != 0) {
        float x = 320.0f;
        float y = 240.0f;
        float s = 100.0f;
        float rot = 0.0f;
        if (mode == SALES_CUT16) {
            if (timer >= 0 && timer <= 40) {
                rot = 2.0f * GAME_PI / 10.0f * (float)timer;
            } else if (timer >= 40 && timer <= 58) {
                rot = DEG_TO_RAD(20.0f) * ((float)timer - 40.0f);
            }
            x = 320.0f;
            if (timer >= 0 && timer <= 20) {
                y = -19.9f * (float)timer + 586.0f;
            } else if (timer >= 20) {
                y = 188.0f;
            }
        } else if (mode == SALES_CUT17) {
            if (timer >= 0 && timer <= 20) {
                x += -13.3f * (float)timer;
                y = 6.4f * (float)timer + 188.0f;
                s += -3.25f * (float)timer;
            } else if (timer >= 20) {
                x = 54.0f;
                y = 316.0f;
                s = 35.0f;
            }
        }
        s *= 0.01f;
        coin->SetScreenPos(x, y);
        coin->SetPos(0.0f, -0.16f, 0.0f);
        coin->SetRotation(0.0f, rot, 0.0f);
        float k = 0.02f;
        coin->SetScale(s * k, s * k, s * k);
        coin->SetAlpha(1.0f);
        coin->Exec();
        PreviewModel_Queue(coin, 7);
    }
}

/* Draws the cut's scene and karts (with the moving reflection on cuts 17
 * and 19), its sprites and, in English, the white logo bar on cuts 4 and
 * 20, and the year from frame 170 of cut 20. */
void clCSPartsSales2::Draw() {
    int i;
    if (objs[mode] != 0) {
        SetCourseScene3D(objs[mode]);
        if (objs[mode]->Ready()) {
            teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
            lists[mode]->ApplyForCObj();
            if (g_salesPages[mode].transparent) {
                SceneLights_SelectNearest();
            }
            objs[mode]->DebugFlush();
            if (env != 0 && g_salesPages[mode].env) {
                env->RenderObjects_Timed();
                env->RenderSubsystemPass2_Timed();
            }
            unsigned char wave = 0;
            if (mode == SALES_CUT17) {
                wave = 1;
            }
            if (mode == SALES_CUT19) {
                wave = 1;
            }
            for (i = 0; i < 11; i++) {
                if (wave == 1) {
                    uv[i].u += 0.05f;
                    uv[i].v += 0.05f;
                    while (1.0f < uv[i].u) {
                        uv[i].u -= 1.0f;
                    }
                    while (1.0f < uv[i].v) {
                        uv[i].v -= 1.0f;
                    }
                }
                if (drivers[i] != 0 && active[i]) {
                    effects[i]->FlushRenderIfReady();
                    drivers[i]->RenderTimed(KART_RENDER_TIRES, 1);
                    effects[i]->FlushPendingRender();
                    effects[i]->DispatchEffectRenderByState();
                    drivers[i]->RenderTimed(KART_RENDER_DRIVER, 1);
                    effects[i]->EndRenderOverride();
                    if (wave == 1) {
                        HSD_TObjSetReflectionOffset(uv[i].u, uv[i].v);
                    }
                    effects[i]->DispatchEffectRenderByState();
                    drivers[i]->RenderTimed(KART_RENDER_KART, 1);
                    effects[i]->EndRenderOverride();
                    if (wave == 1) {
                        HSD_TObjClearReflectionOffset();
                    }
                    effects[i]->SubmitRender();
                }
            }
            if (mode < SALES_CUT20 || timer < 180) {
                models[mode]->RenderJObjTree(7);
            }
            Scene_DrawItemsAndFlush();
            objs[mode]->Render();
            HSD_LObjDeleteCurrentAll(0);
        }
    }
    for (i = 0; i < 48; i++) {
        if (sprites[i] != 0 && spriteOn[i] == 2) {
            sprites[i]->Draw();
        }
    }
    if (isEnglishVersion() == 1) {
        if (mode == SALES_CUT4) {
            if (timer >= 210) {
                Race_PopLogo(timer, 210.0f, 7.0f);
            }
        } else if (mode == SALES_CUT20) {
            if (timer >= 120) {
                Race_PopLogo(timer, 120.0f, 5.0f);
            }
        }
    }
    if (mode == SALES_CUT20 && timer >= 170) {
        float a;
        float t = (float)timer - 170.0f;
        if (t <= 3.0f) {
            a = 0.7f * (t / 3.0f);
        } else {
            a = 0.3f * ((t - 3.0f) / 3.0f) + 0.7f;
        }
        if (a >= 1.0f) {
            a = 1.0f;
        }
        Draw2D_SpriteAlpha(6, 49.0f, 445.5f, a, RES_TITLE_YEAR_2007_E);
    }
    SpriteHandle_DrawSingleLayer(0);
    SpriteHandle_DrawSingleLayer(4);
    PreviewModel_RenderLayer(7);
    SpriteHandle_DrawSingleLayer(6);
}

void clCSPartsSales2::Release() {
    delete this;
}

/* Frees one kart. */
static inline void DeleteKart(KartDriver *&driver, KartVisual *&visual) {
    if (driver != 0) {
        delete driver;
    }
    if (visual != 0) {
        delete visual;
    }
}
clCSPartsSales2::~clCSPartsSales2() {
    if (coin != 0) {
        delete coin;
    }
    PreviewModel_FreeLists();
    if (cardOn && cardSlot != -1 && clSound::isStreamPlaying(cardSlot)) {
        clSound::stopStream(cardSlot);
    }
    if (env != 0) {
        delete env;
    }
    g_raceShadow = 0;
    Frame_SetHook(0, 0);
    if (camera != 0) {
        delete camera;
    }
    if (lights != 0) {
        HsdRef_Unref(lights);
    }
    for (int i = 0; i < 21; i++) {
        DeleteCut(objs[i], lists[i], models[i]);
    }
    for (int i = 0; i < 11; i++) {
        DeleteKart(drivers[i], effects[i]);
    }
    for (int i = 0; i < 48; i++) {
        if (sprites[i] != 0) {
            delete sprites[i];
        }
    }
    SetCourseScene3D(0);
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneLights_Reset();
    teSingleton<clDrawManager>::DeleteInstance();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}

unsigned char clCSPartsSales2::IsDone() {
    return done;
}

/* Loads or frees what a script entry of type SCRIPT_FREE_KARTS or above
 * names. */
void clCSPartsSales2::ApplyScriptPart(int part, int arg) {
    switch (part) {
    case SCRIPT_FREE_KARTS:
        for (int i = 0; i < 11; i++) {
            DeleteKart(drivers[i], effects[i]);
            drivers[i] = 0;
            effects[i] = 0;
            active[i] = 0;
            PSMTXIdentity(mtx[i]);
            g_playerRenderObj = 0;
        }
        break;
    case SCRIPT_KART: {
        for (int i = 0; i < 11; i++) {
            if (arg == (int)g_salesKarts[i].character) {
                CreateKart(i, 2);
            }
        }
        break;
    }
    case SCRIPT_FREE_CAMERA:
        if (env != 0) {
            delete env;
        }
        env = 0;
        g_raceShadow = 0;
        Frame_SetHook(0, 0);
        if (camera != 0) {
            delete camera;
        }
        if (lights != 0) {
            HsdRef_Unref(lights);
        }
        camera = 0;
        lights = 0;
        break;
    case SCRIPT_COIN:
        coin = new clCSModel("mario_coin.dat", 0);
        coin->SetScreenScale(0.0f, 1.0f);
        coin->SetAlpha(0.0f);
        break;
    case SCRIPT_LOAD_SPRITE:
        LoadSprite(sprites, spriteOn, arg);
        break;
    }
}

/* Loads cut mode's camera, lights and scene (once each); the character
 * line-up scene starts with its twelve pop-up characters hidden. */
void clCSPartsSales2::LoadModeModel(int mode) {
    if (g_salesPages[mode].id == -1) {
        return;
    }
    const char *path = g_attractModelFiles[g_salesPages[mode].id];
    LoadCam_(objs, mode, path);
    if (lists[mode] == 0) {
        lists[mode] = new LObjList(path, 1);
    }
    if (models[mode] == 0) {
        models[mode] = new clNormal3D(path, 0);
        if (models[mode] != 0) {
            models[mode]->SetAnimLoop();
        }
        if (models[mode] != 0) {
            models[mode]->Exec();
        }
        if (g_salesPages[mode].id == 0x15) {
            Model_HideJoint(models[mode], "chara_pop_01_joint");
            Model_HideJoint(models[mode], "chara_pop_02_joint");
            Model_HideJoint(models[mode], "chara_pop_03_joint");
            Model_HideJoint(models[mode], "chara_pop_04_joint");
            Model_HideJoint(models[mode], "chara_pop_05_joint");
            Model_HideJoint(models[mode], "chara_pop_06_joint");
            Model_HideJoint(models[mode], "chara_pop_07_joint");
            Model_HideJoint(models[mode], "chara_pop_08_joint");
            Model_HideJoint(models[mode], "chara_pop_09_joint");
            Model_HideJoint(models[mode], "chara_pop_10_joint");
            Model_HideJoint(models[mode], "chara_pop_11_joint");
            Model_HideJoint(models[mode], "chara_pop_12_joint");
        }
    }
}
clCSPartsRogo2::clCSPartsRogo2(int which, int st) {
    int ids[4] = {
    SPR_JP_AT_ANIM_CO_LOGO_NIN,
    SPR_JP_AT_ANIM_CO_LOGO_BNGNAME,
    SPR_AT_ANIM_CO_LOGO_NAM,
    SPR_AT_ANIM_CO_LOGO_BNGMARK
};

    SpriteHandle_ResetAll();
    done = 0;
    sprite = 0;
    sprite = new Sprite(ids[which]);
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
    AmInfo *info = AmSys_GetInfo();
    text[0].SetTexture("MAIN  BD ID %s", info->serial);
    text[1].SetTexture("MEDIA BD ID %s", info->mbSerial);
    state = st;
    timer = 0;
    switch (st) {
    case ROGO_FADE_IN:
        alpha = 0.0f;
        break;
    case ROGO_HOLD:
        alpha = 1.0f;
        break;
    case ROGO_FADE_OUT:
        alpha = 1.0f;
        break;
    }
}

/* Plays the logo animation once; the caption fades in, holds, or (fade out
 * state) fades out over 60 frames after frame 180. */
void clCSPartsRogo2::Update() {
    SprSlot_ClearAll();
    if (sprite != 0 && !sprite->AdvanceAnim(0.0165f)) {
        delete sprite;
        sprite = 0;
        done = 1;
    }
    timer++;
    switch (state) {
    case ROGO_FADE_IN:
        Float_StepUp(&alpha, 1.0f / 60.0f, 1.0f);
        break;
    case ROGO_HOLD:
        break;
    case ROGO_FADE_OUT:
        if (timer > 180) {
            Float_StepDown(&alpha, 1.0f / 60.0f, 0.0f);
        }
        break;
    }
}

/* The logo animation and the two caption lines at alpha. */
void clCSPartsRogo2::Draw() {
    float a;
    DrawSprite(sprite);
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (0.0f < (a = alpha)) {
        text[0].SetPos(153.0f, 416.0f);
        text[0].SetScale(1.0f, 1.0f);
        unsigned int col = 0xFFFFFF00 | ((int)(255.0f * a) & 0xFF);
        text[0].color = col;
        TextRenderer *r = TextRenderer::GetInstance();
        r->Draw(&text[0], 0);
        text[1].SetPos(153.0f, 442.0f);
        text[1].SetScale(1.0f, 1.0f);
        text[1].color = col;
        r = TextRenderer::GetInstance();
        r->Draw(&text[1], 0);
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
        logo = 0;
        cam = new NamCamCapture;
        cam->Start();
    } else {
        logo = 1;
        cam = 0;
    }
    banner = new Sprite(SPR_TAB_NAMCAMSHOT_FRAME);
    if (banner != 0) {
        banner->SetPos(320.0f, 137.0f);
    }
    if (Backup_GetRegion() == REGION_JPN) {
        ticker = new Sprite(SPR_JP_AT_NAMCAM_MSG);
        width = 450.0f;
    } else {
        ticker = new Sprite(SPR_E_AT_NAMCAM_MSG);
        width = 790.0f;
    }
}

/* The second NamCam page: the frame, the mascots, the banner, the scrolling
 * ticker and the live picture; same timing as clCSPartsNamcam. */
void clCSPartsNamcam2::Update() {

    if (state == STATE_DONE) {
        return;
    }
    Draw2D_Sprite(0, 320.0f, 240.0f, RES_AT_NAMCAM_FRAME);
    Draw2D_Sprite(5, 97.0f, 284.0f, RES_AT_NAMCAM_MARIO);
    Draw2D_Sprite(5, 544.0f, 284.0f, RES_AT_NAMCAM_PACMAN);
    if (logo) {
        Draw2D_Sprite(6, 320.0f, 160.0f, RES_NAMCAM_CAMERA_UNAVAILABLE);
    }
    SprSlot_ClearAll();
    AdvanceSprite(banner);
    DrawSprite(banner);
    if (ticker != 0) {
        scroll += 4.0f;
        if (640.0f + width < scroll) {
            scroll = 0.0f;
        }
        float ofs = 0.0f;
        float left = 640.0f + width - scroll - width;
        ticker->SetPos(left + ofs, 409.0f);
        ticker->rot = ofs;
        ticker->AdvanceAnim(0.0165f);
        ticker->Draw();
    }
    TakePicture(cam);
    float fade = g_attractFadeFrames;
    Namcam_Step(state, t, alpha, fade);
    if (0.0f < alpha) {
        ResCtrl c;
        c.Clear();
        c.mode = RESCTRL_TEV_COLOR;
        c.Show(320.0f, 240.0f);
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
/* Original bug: no comma after "PLAYDEMO", so each name from SALES2 on is
 * one off and NAMCAM2 (kind 14) reads the closing 0 (original_bugs.md). */
extern const char *g_attractKindNames[15] = {
    "NINTENDO", "NAMCO", "SALES", "EXPLAIN", "RANKING", "TITLE", "TITLE_C", "NAMCAM", "PLAYDEMOSALES2", "NINTENDO_LOGO", "BNG_NAME", "NAMCO_LOGO", "BNG_LOGO", "NAMCAM2", 0,
};

extern const AttractStep g_attractStatusEntries[12] = {
    {ATTRACT_BNG_NAME, 0, 0},
    {ATTRACT_NINTENDO_LOGO, 0, 0},
    {ATTRACT_BNG_LOGO, 0, 0},
    {ATTRACT_NAMCO_LOGO, 0, 0},
    {ATTRACT_SALES2, 0, 1},
    {ATTRACT_TITLE, 180, 1},
    {ATTRACT_EXPLAIN, 0, 1},
    {ATTRACT_TITLE, 180, 1},
    {ATTRACT_PLAYDEMO, 0, 1},
    {ATTRACT_NAMCAM2, 0, 1},
    {ATTRACT_TITLE_C, 600, 1},
    {ATTRACT_KINDS + 1, 0, 0},
};

clSceneInterface *clCSSceneAttract_Create(void) {
    return new clCSSceneAttract;
}
void clCSSceneAttract_DebugPrint(void) {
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
/* The attract loop from its start: credits, rumble (off in REGION_ENG),
 * the PCB commands reset and the attract sync target set. */
clCSSceneAttract::clCSSceneAttract() {
    loopCount = 0;
    scene = 0;
    index = 0;
    kind = 0;
    firstLoop = 1;
    bannerT = 0.0f;
    bannerPhase = 0;
    coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME);
    creditChanged = 0;
    unused38 = 0;
    if (g_backupData.options.region == REGION_ENG) {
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
    /* The menu input singleton (clTestMode.cpp keeps it). Its delete here
     * and in the other constructor makes the unit emit its inline
     * destructors and weak tables, which the linker drops (zero-filled in
     * place, as in the target). */
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::DeleteInstance();
    }
    InitRumbleController(1);
    SetRumbleOutput(0, rumble);
    if (g_currentSceneState != SYNC_NAMCAM_END) {
        SetSyncTarget(SYNC_ATTRACT);
    }
    SetLocalPcbRole(PCBROLE_NONE);
    g_playConfirmed = 0;
    SetResourceLoadingFlag(0);
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME) <= 0;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    g_attractScene = this;
    clSound::setAttractMode(1);
    FlowCoinDisplay_Show(0);
    PreloadResource(RES_CARD_ERROR_NO_PLAY);
    PreloadResource(RES_CARD_ERROR_NO_NEW_CARD);
}

/* Ends the running part, once the graphics chip is done with it. */
static inline void ReleasePart(clCSSceneAttract::clTaskInterface *&scene) {
    if (scene != 0) {
        GXDrawDone();
        scene->Release();
        scene = 0;
    }
}
clCSSceneAttract::~clCSSceneAttract() {
    ReleaseResource(RES_CARD_ERROR_NO_PLAY);
    ReleaseResource(RES_CARD_ERROR_NO_NEW_CARD);
    ReleasePart(scene);
    FlowCoinDisplay_Show(0);
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    g_attractScene = 0;
    clSound::setAttractMode(0);
    Frame_SetClearColor(0, 0, 0, 0xFF);
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    SetResourceLoadingFlag(0);
}

/* Runs the title animation for duration frames (counted again from 0 when
 * the coins needed change) and fades out at the end; the fade-in is lost
 * (original_bugs.md). */
void clCSPartsTitle::Update() {
    if (state == STATE_DONE) {
        return;
    }
    if (!on) {
        on = 1;
    }
    AdvanceSprite(sprite);
    int prev = coinsNeeded;
    coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME);
    if (coinsNeeded != prev) {
        timer = 0;
    }
    timer++;
    float fade = g_attractFadeFrames;
    if (alpha && timer < (int)fade) {
        alpha = Saturate<float>(1.0f - timer / fade, 0.0f, 1.0f);
    }
    int start = duration - (int)fade;
    if (timer > start) {
        alpha = Saturate<float>((timer - start) / fade, 0.0f, 1.0f);
    } else {
        alpha = 0.0f;
    }
    if (timer >= duration) {
        state = STATE_DONE;
    }
}

/* The start of another round of the attract loop. */
static inline void StartRound(int &loopCount) {
    loopCount++;
    ServiceMode_UpdateScheduleGate();
    OperationClock_Commit();
    RaceFlow_ResetState_FullColdInit();
}

/* The attract loop: a coin jumps to the title page; when a page ends the
 * next step of g_attractStatusEntries starts (the BNG logo only once, the
 * coin title page skipped, back to step 1 at the end), with the logos, the
 * opening demo, how to play, the course rankings in turn, the title, the
 * NamCam pages, the play demos in turn and the promotion movie. */
void clCSSceneAttract::Update() {
    int prev = coinsNeeded;
    coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME);
    if (coinsNeeded != prev) {
        creditChanged = 1;
        const AttractStep *e = g_attractStatusEntries;
        if (e[index].kind != ATTRACT_TITLE_C) {
            int i = 0;
            while (1) {
                if (e->kind >= ATTRACT_KINDS) {
                    break;
                }
                if (e->kind == ATTRACT_TITLE_C) {
                    ReleasePart(scene);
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
            if (g_attractStatusEntries[index].kind == ATTRACT_BNG_LOGO) {
                if (g_attractBngLogoShown == 1) {
                    index++;
                }
                g_attractBngLogoShown = 1;
            }
            if (g_attractStatusEntries[index].kind >= ATTRACT_KINDS) {
                index = 1;
                firstLoop = 0;
                clRankLog *db = teSingleton<clRankLog>::GetInstance();
                if (db != 0) {
                    db->OnAttract();
                }
            }
        } while (g_attractStatusEntries[index].kind == ATTRACT_TITLE_C);
    }
    if (scene == 0) {
        kind = g_attractStatusEntries[index].kind;
        switch (kind) {
        case ATTRACT_NINTENDO:
            StartRound(loopCount);
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNintendo;
            break;
        case ATTRACT_NAMCO:
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNamco;
            break;
        case ATTRACT_SALES:
            if (firstLoop) {
                scene = clCSPartsSales_Create(0);
            } else {
                scene = clCSPartsSales_Create(1);
            }
            break;
        case ATTRACT_EXPLAIN:
            scene = clCSPartsExplain_Create();
            break;
        case ATTRACT_RANKING:
            if (g_attractStatusEntries[index].arg == 1 && course != 0 && course != 3) {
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
        case ATTRACT_TITLE: {
            int arg = g_attractStatusEntries[index].arg;
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsTitle(arg, 1);
            Draw();
            break;
        }
        case ATTRACT_TITLE_C: {
            int arg = g_attractStatusEntries[index].arg;
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsTitle(arg, 0);
            break;
        }
        case ATTRACT_NAMCAM:
            Frame_PostDrawOverlay();
            Frame_UpdatePerFrameState();
            scene = new clCSPartsNamcam;
            break;
        case ATTRACT_PLAYDEMO:
            scene = clCSPartsPlayDemo_Create(demoIndex);
            if (++demoIndex >= 4) {
                demoIndex = 0;
            }
            break;
        case ATTRACT_SALES2:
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
        case ATTRACT_NINTENDO_LOGO:
            StartRound(loopCount);
            if (rogoShown) {
                scene = new clCSPartsRogo2(LOGO_NINTENDO, ROGO_FADE_IN);
            } else {
                scene = new clCSPartsRogo2(LOGO_NINTENDO, ROGO_HOLD);
            }
            rogoShown = 1;
            break;
        case ATTRACT_BNG_NAME:
            scene = new clCSPartsRogo2(LOGO_BNG_NAME, ROGO_FADE_IN);
            break;
        case ATTRACT_NAMCO_LOGO:
            scene = new clCSPartsRogo2(LOGO_NAMCO, ROGO_FADE_OUT);
            break;
        case ATTRACT_BNG_LOGO:
            scene = new clCSPartsRogo2(LOGO_BNG, ROGO_HOLD);
            break;
        case ATTRACT_NAMCAM2:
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

/* The page, the card reader's state icon (no card play, no new cards) and
 * the pulsing coin banner on pages that show credits. */
void clCSSceneAttract::Draw() {
    if (!done) {
        if (scene != 0) {
            scene->Draw();
        }
        ServiceMode_UpdateScheduleGate();
        if (Backup_IsCardRwAvailable() && IsCardPlayAvailable() == 1) {
            if (!CardRwAvailable_Get() || CardRwOff_Get()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, RES_CARD_ERROR_NO_PLAY);
            } else if (Sci2Card_IsDispenserEmpty()) {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f, RES_CARD_ERROR_NO_NEW_CARD);
            } else {
                Draw2D_SpriteScaledAlpha(0, 8.0f, 8.0f, 1.0f, 1.0f, 0.0f, RES_CARD_ERROR_NO_NEW_CARD);
            }
        }
        SpriteHandle_DrawSingleLayer(0);
        if (g_attractStatusEntries[index].showCredits) {
            float s = LUT_SinDeg(Saturate<float>(1.5f * bannerT, 0.0f, 180.0f));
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
        HSD_StateInvalidate(HSD_STATE_ALL);
    }
}

/* The opening demo: the six karts, the Mario highway stage with its sun
 * flare, confetti, the cream splash, the board ids, the caption tracks for
 * the language and card reader, and its ten scenes preloaded. Without
 * playBgm the music flag starts set, so no music is started. */
inline clCSPartsSales::clCSPartsSales(int playBgm)
{
    unsigned int j;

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
    if ((unsigned char)playBgm == 0) {
        bgmOn = 1;
    }
    if (isEnglishVersion() == 1) {
        if (Backup_IsCardRwAvailable() == 1) {
            tracks = kSprTracksEnCard;
        } else {
            tracks = kSprTracksEnNoCard;
        }
    } else if (Backup_IsCardRwAvailable() == 1) {
        tracks = kSprTracksJpCard;
    } else {
        tracks = kSprTracksJpNoCard;
    }
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
    g_kartStartSlot = -1;
    for (int i = 0; i < 6; i++) {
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
    confetti->spinSpeed = MTXDegToRad(3.0f);
    confetti->swaySpeed = 0.05f;
    confetti->fallSpeed = 0.15f;
    pair = new VObjPair;
    arr = new TextManager[2];
    arr[0].font = 0;
    arr[1].font = 0;
    AmInfo *info = AmSys_GetInfo();
    arr[0].SetTexture("MAIN  BD ID %s", info->serial);
    arr[1].SetTexture("MEDIA BD ID %s", info->mbSerial);
    list = new SprScene;
    SetResourceLoadingFlag(1);
    for (j = 0; j < 10; j++) {
        clNormal3D *o;
        list->AcquireACamera(g_salesCameraKeys[j].id);
        list->AcquireLights(g_salesCameraKeys[j].id);
        if ((o = list->AcquireModel(g_salesCameraKeys[j].id)) != 0) {
            o->SetAnimLoop();
        }
    }
    PreloadEffectResources(FXSET_CUP_MR);
    PreloadEffectResources(FXSET_KART);
    PreloadItemResources(ITEM_BANANA);
    PreloadItemResources(ITEM_TARAI);
    PreloadItemResources(ITEM_DENGEKI_STICK);
}
inline clCSSceneAttract::clTaskInterface *clCSPartsSales_Create(int playBgm) {
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new clCSPartsSales(playBgm);
}

inline clACamera *SprScene::AcquireACamera(int id) {
    return (clACamera *)Acquire(id, CACHED_ACAMERA);
}

inline LObjList *SprScene::AcquireLights(int id) {
    return (LObjList *)Acquire(id, CACHED_LIGHTS);
}

/* Returns the cached object for (id, type), bumping its reference count, or
 * builds it from g_attractModelFiles[id] and appends it to the cache (a
 * clACamera is started). Returns 0 if the allocation fails. */
inline void *SprScene::Acquire(unsigned int id, unsigned int type)
{
    SceneCacheEntry entry;

    if (id >= 29 || type >= 4) {
        return 0;
    }

    unsigned int key = id | (type << 29);
    if (scenes.size() != 0) {
        for (std::list<SceneCacheEntry>::iterator node = scenes.begin(); node != scenes.end(); ++node) {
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
    case CACHED_MODEL:
        entry.obj = new clNormal3D(g_attractModelFiles[id], 0);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case CACHED_CAMERA:
        entry.obj = new clCamera(g_attractModelFiles[id]);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case CACHED_ACAMERA: {
        clACamera *scene = new clACamera(g_attractModelFiles[id]);
        entry.obj = scene;
        if (scene == 0) {
            return 0;
        }
        scene->Start(0.0f, 1.0f);
        break;
    }
    case CACHED_LIGHTS:
        entry.obj = new LObjList(g_attractModelFiles[id], 1);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    default:
        return 0;
    }

    scenes.push_back(entry);
    return entry.obj;
}

inline clNormal3D *SprScene::AcquireModel(int id) {
    return (clNormal3D *)Acquire(id, CACHED_MODEL);
}

/* The how-to-play demo: the DK stage, two karts on mud, the homing marker,
 * item boxes, coins, the three scenes and the captions of the language. */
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
    CoinSystem_Init(kDemoCoinTable, COIN_KIND_MARIO);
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
    cache->AcquireACamera(ATTRACT_DK_01);
    cache->AcquireACamera(ATTRACT_DK_02);
    cache->AcquireACamera(ATTRACT_DK_03);
    cache->AcquireLights(ATTRACT_DK_01);
    cache->AcquireLights(ATTRACT_DK_02);
    cache->AcquireLights(ATTRACT_DK_03);
    clNormal3D *o;
    if ((o = cache->AcquireModel(ATTRACT_DK_01)) != 0) {
        o->SetAnimLoop();
    }
    if ((o = cache->AcquireModel(ATTRACT_DK_02)) != 0) {
        o->SetAnimLoop();
    }
    if ((o = cache->AcquireModel(ATTRACT_DK_03)) != 0) {
        o->SetAnimLoop();
    }
    PreloadEffectResources(FXSET_CUP_DK);
    PreloadEffectResources(FXSET_KART);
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
inline clCSSceneAttract::clTaskInterface *clCSPartsExplain_Create(void)
{
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new clCSPartsExplain;
}

/* mode picks the first page; variant is an int passed as a pointer: the
 * Sales2 start page, -1 = wait (mode 1), the Rogo2 logo (mode 2) or the demo
 * (mode 5). */
clCSSceneAttract::clCSSceneAttract(int mode, int variant)
{
    g_attractScene = this;
    loopCount = 0;
    scene = 0;
    index = 0;
    kind = 0;
    firstLoop = 1;
    bannerT = 0.0f;
    bannerPhase = 0;
    coinsNeeded = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME);
    creditChanged = 0;
    unused38 = 0;
    course = 0;
    demoIndex = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    if (teSingleton<clMenuInput>::GetInstance() != 0) {
        teSingleton<clMenuInput>::DeleteInstance();
    }
    SetSyncTarget(SYNC_ATTRACT);
    SetLocalPcbRole(PCBROLE_NONE);
    g_playConfirmed = 0;
    SetResourceLoadingFlag(0);
    g_creditReadyAtTitle = CreditMgr_GetCoinsNeeded(CREDIT_SLOT_GAME) <= 0;
    CreditMgr_SetActiveSlot(CREDIT_SLOT_GAME);
    clSound::setAttractMode(1);
    switch (mode) {
    case ATTRACTPAGE_SALES:
        scene = clCSPartsSales_Create(1);
        break;
    case ATTRACTPAGE_SALES2:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsSales2(1, variant);
        break;
    case ATTRACTPAGE_LOGO:
        scene = new clCSPartsRogo2(variant, ROGO_FADE_OUT);
        break;
    case ATTRACTPAGE_NAMCAM:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsNamcam;
        break;
    case ATTRACTPAGE_NAMCAM2:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new clCSPartsNamcam2;
        break;
    case ATTRACTPAGE_PLAYDEMO:
        scene = clCSPartsPlayDemo_Create((int)variant);
        break;
    case ATTRACTPAGE_EXPLAIN:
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
    HSD_StateInvalidate(HSD_STATE_ALL);
}

/* The scenes' fade length in frames; clCSScenePlayDemo reads it too.
 * Defined last: the functions above must not see its value, or they fold
 * it into a literal of their own. */
extern "C" const float g_attractFadeFrames = 30.0f;
