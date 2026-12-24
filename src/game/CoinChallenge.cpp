/*
 * Coin challenge mini game (clCGameYI), .text 0x802143E4..0x802151C8.
 * One TU: Draw, Update, destructor, constructor; it owns the coin course
 * tables, the vtable and the RTTI of clCGameYI / clCGame / clJobRunner.
 * Flags: GC/2.6, -inline deferred (functions below are in reverse address
 * order), -RTTI on, -rostr.
 * It owns its whole .sdata2 pool. The 1.0f before 0.1f order comes from
 * IsIdleInput: a 0.1f compared twice in Update's own body is CSE'd early and
 * created before 1.0f; inside an inline helper it is created after.
 * Merged 2026-11-09 from CoinChallengeRender.cpp, CoinChallengeUpdate.cpp,
 * anon_80214B3C.cpp and CoinChallengeInit.cpp; 2026-12-03 ScoreDisplay.cpp
 * (CoinIcons::CoinIcons, last in .text, 0x802151C8..0x80215508).
 */
#include "game/SceneFog.h"
#include "game/types/clItemBoxManager.h"
#include "game/Scene3D.h"
#include "game/HudManager.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/clsound/ClSound.h"
#include "game/types/size_t.h"
#include "game/HudPartMask.h"
#include "game/singleton.h"

void operator delete(void *p) throw();

#include "game/types/CoinSpawn.h"
/* --- owned .data 0x804ECC20..0x804EDA78 (tools/own_data.py) --- */
extern "C" CoinSpawn g_coinChallengeCoinsClass0[76] = {
    {-541.5566f, 0.0f, -4344.612f, 1},
    {-534.7105f, 0.0f, -4582.087f, 1},
    {-540.5416f, 0.0f, -4815.255f, 1},
    {-553.5535f, 0.0f, -5067.192f, 1},
    {-589.6848f, 0.0f, -5309.093f, 1},
    {-663.4426f, 0.0f, -5520.617f, 1},
    {-756.7907f, 0.0f, -5738.633f, 1},
    {-859.9077f, 0.0f, -5947.359f, 1},
    {-963.2575f, 0.0f, -6167.148f, 1},
    {-1058.724f, 0.0f, -6391.004f, 1},
    {-1147.963f, 0.0f, -6617.733f, 1},
    {-1205.552f, 0.0f, -6858.954f, 1},
    {-1248.662f, 0.0f, -7084.525f, 1},
    {-1286.953f, 0.0f, -7325.785f, 1},
    {-1328.003f, 0.0f, -7559.73f, 1},
    {-1371.296f, 0.0f, -7799.163f, 1},
    {-1412.353f, 0.0f, -8033.427f, 1},
    {-1454.297f, 0.0f, -8269.529f, 1},
    {-1490.206f, 0.0f, -8490.508f, 1},
    {-1534.238f, 0.0f, -8718.83f, 1},
    {-1576.054f, 0.0f, -8948.096f, 1},
    {-1618.488f, 0.0f, -9178.236f, 1},
    {-1659.874f, 0.0f, -9406.12f, 1},
    {-1697.315f, 0.0f, -9633.663f, 1},
    {-1734.653f, 0.0f, -9873.698f, 1},
    {-1776.345f, 0.0f, -10100.29f, 1},
    {-1826.308f, 0.0f, -10311.92f, 1},
    {-1906.867f, 0.0f, -10535.91f, 1},
    {-2025.922f, 0.0f, -10739.3f, 1},
    {-2166.092f, 0.0f, -10921.41f, 1},
    {-2317.023f, 0.0f, -11099.67f, 1},
    {-2470.241f, 0.0f, -11286.69f, 1},
    {-2620.319f, 0.0f, -11464.63f, 1},
    {-2775.931f, 0.0f, -11648.41f, 1},
    {-2933.8f, 0.0f, -11835.58f, 1},
    {-3088.565f, 0.0f, -12020.78f, 1},
    {-3240.61f, 0.0f, -12203.62f, 1},
    {-3388.551f, 0.0f, -12382.44f, 1},
    {-3540.347f, 0.0f, -12561.37f, 1},
    {-3698.066f, 0.0f, -12750.92f, 1},
    {-3831.997f, 0.0f, -12972.14f, 1},
    {-3924.643f, 0.0f, -13203.48f, 1},
    {-3986.185f, 0.0f, -13427.1f, 1},
    {-4006.028f, 0.0f, -13664.49f, 1},
    {-4000.297f, 0.0f, -13909.78f, 1},
    {-3968.736f, 0.0f, -14146.18f, 1},
    {-3928.433f, 0.0f, -14392.63f, 1},
    {-3880.515f, 0.0f, -14631.45f, 1},
    {-3837.336f, 0.0f, -14866.81f, 1},
    {-3793.096f, 0.0f, -15093.36f, 1},
    {-3748.058f, 0.0f, -15334.96f, 1},
    {-3702.413f, 0.0f, -15573.43f, 1},
    {-3655.638f, 0.0f, -15812.32f, 1},
    {-3613.098f, 0.0f, -16034.84f, 1},
    {-3570.858f, 0.0f, -16260.93f, 1},
    {-3520.269f, 0.0f, -16517.43f, 1},
    {-3475.668f, 0.0f, -16747.47f, 1},
    {-3430.289f, 0.0f, -16982.15f, 1},
    {-3383.017f, 0.0f, -17216.91f, 1},
    {-3329.557f, 0.0f, -17451.32f, 1},
    {-3269.62f, 0.0f, -17695.37f, 1},
    {-3204.325f, 0.0f, -17932.97f, 1},
    {-3112.751f, 0.0f, -18150.13f, 1},
    {-2996.88f, 0.0f, -18355.89f, 1},
    {-2819.951f, 0.0f, -18518.25f, 1},
    {-2613.902f, 0.0f, -18666.55f, 1},
    {-2420.487f, 0.0f, -18785.25f, 1},
    {-2223.474f, 0.0f, -18902.17f, 1},
    {-2019.211f, 0.0f, -19025.23f, 1},
    {-1813.559f, 0.0f, -19147.22f, 1},
    {-1611.952f, 0.0f, -19267.35f, 1},
    {-1410.26f, 0.0f, -19387.55f, 1},
    {-532.5401f, 0.0f, -3694.191f, 1},
    {-532.165f, 0.0f, -3929.771f, 1},
    {-535.9207f, 0.0f, -4133.316f, 1},
    {0.0f, 0.0f, 0.0f, 2}
};
extern "C" CoinSpawn g_coinChallengeCoinsClass1[76] = {
    {-514.0044f, 0.0f, -4377.231f, 1},
    {-521.1787f, 0.0f, -4607.368f, 1},
    {-532.2858f, 0.0f, -4831.117f, 1},
    {-546.8663f, 0.0f, -5058.708f, 1},
    {-597.2064f, 0.0f, -5299.17f, 1},
    {-661.5982f, 0.0f, -5543.813f, 1},
    {-1087.267f, 0.0f, -6874.364f, 1},
    {-1104.415f, 0.0f, -6870.689f, 1},
    {-1050.16f, 0.0f, -6668.326f, 1},
    {-1838.142f, 0.0f, -10200.27f, 1},
    {-1836.077f, 0.0f, -10261.6f, 1},
    {-1853.371f, 0.0f, -10254.23f, 1},
    {-1115.846f, 0.0f, -6939.117f, 1},
    {-1069.589f, 0.0f, -6703.359f, 1},
    {-1074.619f, 0.0f, -6810.863f, 1},
    {-1063.204f, 0.0f, -6755.602f, 1},
    {-1080.806f, 0.0f, -6752.511f, 1},
    {-1092.207f, 0.0f, -6804.448f, 1},
    {-1098.11f, 0.0f, -6942.07f, 1},
    {-1848.835f, 0.0f, -10323.19f, 1},
    {-1869.205f, 0.0f, -10313.53f, 1},
    {-1895.503f, 0.0f, -10372.65f, 1},
    {-1052.529f, 0.0f, -6708.185f, 1},
    {-1874.481f, 0.0f, -10378.71f, 1},
    {-1917.633f, 0.0f, -10423.78f, 1},
    {-1897.335f, 0.0f, -10435.96f, 1},
    {-1818.136f, 0.0f, -10210.51f, 1},
    {-1941.226f, 0.0f, -10475.49f, 1},
    {-1914.725f, 0.0f, -10487.88f, 1},
    {-3974.059f, 0.0f, -14277.76f, 1},
    {-3995.84f, 0.0f, -14284.13f, 1},
    {-3959.598f, 0.0f, -14455.75f, 1},
    {-3959.615f, 0.0f, -14336.16f, 1},
    {-3983.314f, 0.0f, -14341.99f, 1},
    {-3938.26f, 0.0f, -14452.0f, 1},
    {-3930.975f, 0.0f, -14582.78f, 1},
    {-3911.04f, 0.0f, -14581.11f, 1},
    {-3451.252f, 0.0f, -16307.6f, 1},
    {-3426.256f, 0.0f, -16303.37f, 1},
    {-3412.718f, 0.0f, -16488.29f, 1},
    {-3388.339f, 0.0f, -16487.51f, 1},
    {-3970.85f, 0.0f, -14395.51f, 1},
    {-3946.626f, 0.0f, -14513.82f, 1},
    {-3460.06f, 0.0f, -16255.72f, 1},
    {-3437.211f, 0.0f, -16372.04f, 1},
    {-3426.366f, 0.0f, -16426.39f, 1},
    {-3402.695f, 0.0f, -16543.84f, 1},
    {-3392.23f, 0.0f, -16598.8f, 1},
    {-3948.624f, 0.0f, -14392.13f, 1},
    {-3923.553f, 0.0f, -14511.81f, 1},
    {-3432.067f, 0.0f, -16250.1f, 1},
    {-3411.84f, 0.0f, -16369.46f, 1},
    {-3401.121f, 0.0f, -16420.11f, 1},
    {-3377.861f, 0.0f, -16540.69f, 1},
    {-3367.441f, 0.0f, -16592.58f, 1},
    {-3328.55f, 0.0f, -12404.38f, 1},
    {-3359.189f, 0.0f, -12442.92f, 1},
    {-3376.324f, 0.0f, -12430.82f, 1},
    {-3346.365f, 0.0f, -12386.76f, 1},
    {-3392.314f, 0.0f, -12485.5f, 1},
    {-3410.342f, 0.0f, -12471.75f, 1},
    {-1218.438f, 0.0f, -20153.73f, 1},
    {-1238.343f, 0.0f, -20092.01f, 1},
    {-1216.613f, 0.0f, -20094.1f, 1},
    {-1238.972f, 0.0f, -20153.84f, 1},
    {-1240.927f, 0.0f, -20210.01f, 1},
    {-1217.154f, 0.0f, -20213.85f, 1},
    {-1240.043f, 0.0f, -20280.02f, 1},
    {-1238.463f, 0.0f, -20337.08f, 1},
    {-1216.265f, 0.0f, -20341.5f, 1},
    {-1217.398f, 0.0f, -20277.93f, 1},
    {-496.4856f, 0.0f, -3668.466f, 1},
    {-502.7962f, 0.0f, -3908.287f, 1},
    {-508.6494f, 0.0f, -4147.872f, 1},
    {-733.5922f, 0.0f, -5752.212f, 1},
    {0.0f, 0.0f, 0.0f, 2}
};
extern "C" CoinSpawn g_coinChallengeCoinsClass2[76] = {
    {-436.2071f, 0.0f, -4612.894f, 1},
    {-437.6294f, 0.0f, -4889.757f, 1},
    {-493.8167f, 0.0f, -5126.498f, 1},
    {-547.8279f, 0.0f, -5339.205f, 1},
    {-633.818f, 0.0f, -5532.466f, 1},
    {-742.8944f, 0.0f, -5762.118f, 1},
    {-856.0292f, 0.0f, -5958.994f, 1},
    {-978.7716f, 0.0f, -6163.27f, 1},
    {-1081.995f, 0.0f, -6391.004f, 1},
    {-1175.327f, 0.0f, -6624.574f, 1},
    {-1239.757f, 0.0f, -6858.954f, 1},
    {-1276.026f, 0.0f, -7084.525f, 1},
    {-1307.476f, 0.0f, -7325.785f, 1},
    {-1318.652f, 0.0f, -7566.571f, 1},
    {-1325.155f, 0.0f, -7799.163f, 1},
    {-1342.566f, 0.0f, -8040.268f, 1},
    {-1362.739f, 0.0f, -8255.162f, 1},
    {-1397.181f, 0.0f, -8498.266f, 1},
    {-1441.213f, 0.0f, -8714.951f, 1},
    {-1491.54f, 0.0f, -8943.284f, 1},
    {-1551.979f, 0.0f, -9183.403f, 1},
    {-1613.672f, 0.0f, -9410.042f, 1},
    {-1674.779f, 0.0f, -9628.955f, 1},
    {-1744.563f, 0.0f, -9870.278f, 1},
    {-1811.331f, 0.0f, -10096.87f, 1},
    {-1878.068f, 0.0f, -10307.56f, 1},
    {-1960.182f, 0.0f, -10521.09f, 1},
    {-2055.33f, 0.0f, -10734.77f, 1},
    {-2159.251f, 0.0f, -10928.25f, 1},
    {-2284.65f, 0.0f, -11124.07f, 1},
    {-2423.651f, 0.0f, -11342.39f, 1},
    {-2558.75f, 0.0f, -11546.72f, 1},
    {-2681.296f, 0.0f, -11714.25f, 1},
    {-2837.056f, 0.0f, -11918.5f, 1},
    {-3000.001f, 0.0f, -12112.79f, 1},
    {-3118.056f, 0.0f, -12237.34f, 1},
    {-3291.453f, 0.0f, -12407.68f, 1},
    {-3430.767f, 0.0f, -12533.16f, 1},
    {-3580.796f, 0.0f, -12674.63f, 1},
    {-3763.523f, 0.0f, -12845.41f, 1},
    {-3886.418f, 0.0f, -12987.12f, 1},
    {-3957.867f, 0.0f, -13130.03f, 1},
    {-4021.203f, 0.0f, -13312.43f, 1},
    {-4061.575f, 0.0f, -13493.92f, 1},
    {-3972.683f, 0.0f, -14233.7f, 1},
    {-3913.959f, 0.0f, -14477.96f, 1},
    {-3853.79f, 0.0f, -14689.63f, 1},
    {-3789.876f, 0.0f, -14906.45f, 1},
    {-3732.173f, 0.0f, -15101.12f, 1},
    {-3662.649f, 0.0f, -15343.57f, 1},
    {-3599.671f, 0.0f, -15563.06f, 1},
    {-3556.285f, 0.0f, -15787.71f, 1},
    {-3518.117f, 0.0f, -16011.99f, 1},
    {-3486.509f, 0.0f, -16233.78f, 1},
    {-3462.29f, 0.0f, -16482.52f, 1},
    {-3442.299f, 0.0f, -16709.96f, 1},
    {-3420.798f, 0.0f, -16903.72f, 1},
    {-3397.806f, 0.0f, -17123.4f, 1},
    {-3371.814f, 0.0f, -17341.44f, 1},
    {-3349.583f, 0.0f, -17515.67f, 1},
    {-3320.463f, 0.0f, -17714.06f, 1},
    {-3277.056f, 0.0f, -17863.11f, 1},
    {-2823.582f, 0.0f, -18387.28f, 1},
    {-2694.434f, 0.0f, -18472.42f, 1},
    {-2546.561f, 0.0f, -18568.58f, 1},
    {-2365.205f, 0.0f, -18678.14f, 1},
    {-2167.851f, 0.0f, -18785.89f, 1},
    {-1980.289f, 0.0f, -18890.83f, 1},
    {-1820.756f, 0.0f, -18988.58f, 1},
    {-1639.88f, 0.0f, -19111.98f, 1},
    {-1502.921f, 0.0f, -19242.68f, 1},
    {-1394.896f, 0.0f, -19396.56f, 1},
    {-1320.473f, 0.0f, -19574.69f, 1},
    {-439.6927f, 0.0f, -4366.765f, 1},
    {-448.469f, 0.0f, -4145.637f, 1},
    {0.0f, 0.0f, 0.0f, 2}
};
/* per cc class: the coin table for the short and the long round (the same one) */
extern "C" CoinSpawn *g_coinChallengeCoinSets[3][2] = {
    {g_coinChallengeCoinsClass0, g_coinChallengeCoinsClass0},
    {g_coinChallengeCoinsClass1, g_coinChallengeCoinsClass1},
    {g_coinChallengeCoinsClass2, g_coinChallengeCoinsClass2}
};

#include "game/types/Vec3.h"
struct SpriteHandle;

#include "game/types/HsdObj.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;
#include "game/types/KartDriver.h"
#include "game/types/VObj.h"
#include "game/types/clCamera.h"
#include "game/types/clCarObject.h"
#include "game/types/clShadow.h"
#include "game/types/WeatherSystem.h"
#include "game/types/LakituStart.h"
#include "game/types/CourseEnvironment.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/HudManager.h"

extern "C" {
#include "game/types/clDrawManager.h"
#include "game/types/clScreenEffect.h"
extern unsigned char g_raceEnded, g_lakituStartAnimDone, g_autoAccelerate;
extern unsigned char g_coinChallengeBonusPending[8];
extern float g_raceTimeRemaining;
extern WeatherSystem *g_weatherSystem;
extern class clShadow *g_raceCamera;
extern int g_characterId, g_roundIndex, g_ccClass, g_pcbSlotMode, g_courseObjectLap;

/* Draw */
#include "game/clDrawManager.h"
#include "game/TransparentDraw.h"
#include "game/car.h"
#include "game/CourseEnvironment.h"
#include "game/clItemBoxManager.h"
void DrawEffect_TickAndCull();
void TransitionEffect_RenderPass(void*, int);
void SpriteHandle_DrawSingleLayer(int);
void HSD_StateInvalidate(int);

/* Update */
struct RaceContextSlot *GetRaceContextPtr(void);
#include "game/RaceContext.h"
struct InputManager;
struct InputManager *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(struct InputManager *, int);
unsigned char IsRaceStarted();
unsigned char NokoNokoChallenge_HandleBrakeInput(void *, int);
#include "game/ChallengeGoalCamera.h"
#include "game/LakituStart.h"
void SpriteLayer_SetResource(void *, int);
#include "game/SpriteGroupCreate.h"
#ifdef __MWERKS__
void VfxSlotMgr_Update(Vec3, Vec3);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxSlotMgr_Update(Vec3 *, Vec3 *);
static inline void VfxSlotMgr_Update_ByValue(Vec3 a0, Vec3 a1) { VfxSlotMgr_Update(&a0, &a1); }
#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue
#endif
void SpriteHandle_SetPos(void *, float, float);
void SpriteHandle_RecomputeCull(void *);
void TransitionEffect_Tick(void *);
#include "game/CoinMilage.h"
int NokoNokoChallenge_CalcResultText(void *, int, int);
void NokoNokoChallenge_SaveResult(void *, int, unsigned int);
#include "game/CObjLineBuffer.h"
int NokoNokoChallenge_TransitionToResult(void *);

/* destructor */
#include "game/BootDispatcher.h"
void SetPlayerCarObject(struct clCarObject *car);
void SpriteHandle_Destroy(SpriteHandle *h);
#include "game/CoinSystem.h"
void VfxSlotMgr_Shutdown(void);
#include "game/ClRomTable_PurgeAll.h"
#include "game/SceneDrawList.h"
void SpriteHandle_ResetAll(void);
#include "game/clRom.h"

/* constructor */
void DMAChannelManager_Init(); void* TransitionEffect_GetOrCreate();
void SoundChannels_ClearAll(); void ItemObjectManager_Init();
void CourseObjectManager_Init(); void SetReverseRoundFlag(unsigned char);
void* GetCourseDataPtr(); HSD_LObj* HSD_LObjLoadDesc(void*);
void ProcessSystemTick(int);
int GetStartPosition(int,float*,float*,float*); float GetCourseStartYaw();
int GetDisplayBufferIndex();
struct CICar;
const char** GetKartModelNameEntry(int,int);
void SetCourseScene3D(clCamera*);
int MiniGame_GetTimerValue(); void PreloadEffectResources(int);
const float* MiniGame_GetCourseData(); int* NokoNokoChallenge_GetCoinDivisor();
void CourseObjects_Activate();
}

/* Construction views: the kart and the scene are built in place by their
 * init functions, without a vtable store of their own. */
struct CICar {
    unsigned char opaque[0x118];
    CICar(const float* x,const float* z) {
        int character=g_characterId;
        float yaw=GetCourseStartYaw();
        int display=GetDisplayBufferIndex();
        CarObject_Init(this,display,character,*x,*z,yaw,0,0,1,6,0,0);
    }
};

/* Coin counter sprites: [4] tens digit, [5] ones digit. */
struct CoinIcons {
    SpriteHandle *icons[9];
    unsigned char exiting;
    float slide;
    CoinIcons(int goal);
    ~CoinIcons() {
        for (int i = 0; i < 9; i++) {
            SpriteHandle_Destroy(icons[i]);
        }
        SpriteHandle_ResetAll();
    }
};

#include "game/types/clJobRunner.h"
#include "game/types/clCGame.h"
#include "game/types/clCGameYI.h"

/* Also read by ScoreDisplay_Init (ScoreDisplay.cpp). */
extern "C" extern const float g_coinChallengeHudPos[18];
extern const float g_coinChallengeHudPos[18] = {
    320.0f, 71.25f, 250.0f, 69.25f, 320.0f, 33.25f, 285.0f, 71.25f, 315.0f, 69.25f,
    345.0f, 69.25f, 365.0f, 76.25f, 380.0f, 83.25f, 398.0f, 83.25f
};

#include "game/FlowScene.h"
#include "game/KartItem.h"
#include "game/StrPcbDevice.h"
#include "game/ItemObjectManager.h"
extern "C" {
void PreloadResource(int res);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void ResCtrl_Clear(ResCtrl *ctrl);
}

/* Last in .text (0x802151C8), so first under -inline deferred. */
CoinIcons::CoinIcons(int n) {
    PreloadResource(0x14B9);
    PreloadResource(0x14C4);
    PreloadResource(0x14C6);
    ResCtrl rc;
    rc.resId = 0x14B9;
    rc.Show(g_coinChallengeHudPos[0], g_coinChallengeHudPos[1], 1.0f);
    icons[0] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14C6;
    rc.Show(g_coinChallengeHudPos[2], g_coinChallengeHudPos[3], 1.0f);
    icons[1] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14C8;
    rc.Show(g_coinChallengeHudPos[4], g_coinChallengeHudPos[5], 1.0f);
    icons[2] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14C5;
    rc.Show(g_coinChallengeHudPos[6], g_coinChallengeHudPos[7], 1.0f);
    icons[3] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14BA;
    rc.Show(g_coinChallengeHudPos[8], g_coinChallengeHudPos[9], 1.0f);
    icons[4] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14BA;
    rc.Show(g_coinChallengeHudPos[10], g_coinChallengeHudPos[11], 1.0f);
    icons[5] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x14C4;
    float s = 0.8f;
    rc.Show(g_coinChallengeHudPos[12], g_coinChallengeHudPos[13], 1.0f);
    rc.SetScale(s);
    icons[6] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = n / 10 + 0x14BA;
    rc.Show(g_coinChallengeHudPos[14], g_coinChallengeHudPos[15], 1.0f);
    rc.SetScale(0.6f);
    icons[7] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    ResCtrl_Clear(&rc);
    rc.resId = n % 10 + 0x14BA;
    rc.Show(g_coinChallengeHudPos[16], g_coinChallengeHudPos[17], 1.0f);
    rc.SetScale(0.6f);
    icons[8] = (SpriteHandle *)SpriteHandle_CreateDefault(&rc, 0);
    exiting = 0;
    slide = 0.0f;
}

static inline void* PresentOrNull(void* p) {
    if (!p) p = 0;
    return p;
}
static inline clDrawManager *PresentOrNull(clDrawManager *p) {
    if (!p) p = 0;
    return p;
}
static inline clItemBoxManager *PresentOrNull(clItemBoxManager *p) {
    if (!p) p = 0;
    return p;
}

/* -inline deferred: functions are emitted in reverse source order. */
clCGameYI::clCGameYI() {
    DrawManager_GetOrCreate(); SetResourceLoadingFlag(0); DMAChannelManager_Init();
    TransitionEffect_GetOrCreate(); SoundChannels_ClearAll(); ItemObjectManager_Init();
    CourseObjectManager_Init(); SetReverseRoundFlag(0);
    env=new CourseEnvironment;
    lights=HSD_LObjLoadDesc(GetCourseDataPtr());
    shadow=new clShadow(1000.0f, 0.1f, 256, 256, lights);
    SetActiveCamera(0,shadow); g_raceCamera=shadow; ProcessSystemTick(0);
    RankingTable_Init(GetRaceContextPtr()); g_pcbSlotMode=0; clItemBoxManager_GetOrCreate(0);
    float x,z; GetStartPosition(0,&x,0,&z);
    car=(clCarObject*)new CICar(&x,&z); car->coinSePending=0; car->coinBonusEnabled=0;
    {KartDriver*r=car->GetDriver(); r->effectsEnabled=1;}
    {KartDriver*r=car->GetDriver(); r->localPlayer=1;}
    SetPlayerCarObject(car);
    lakitu=new LakituStart("jyugemu_start.dat",0,0.0f,0.0f,0.0f);
    scene=new clCamera(*GetKartModelNameEntry(g_characterId,-1)); goalCam=new ChallengeGoalCamera; ProcessSystemTick(0);
    float projectionX,projectionZ;
    Scene3D_GetCameraPos(scene,&projectionX,&projectionZ);
    projectionX+=10.0f; Scene3D_SetupProjection(scene,projectionX,projectionZ);
    hud=new HudManager(0);
    hud->RegisterOverlay(6, 0); hud->RegisterOverlay(17, 0);
    hud->RegisterOverlay(18, 0); hud->RegisterOverlay(14, 0);
    g_lakituStartAnimDone=0; SetCourseScene3D(scene); g_raceEnded=0;
    g_courseObjectLap=1; active=0; won=0; endDelay=0; resultFrames=0;
    g_raceTimeRemaining=(float)MiniGame_GetTimerValue();
    PreloadEffectResources(9); PreloadEffectResources(10);
    targetCoins=(int)*MiniGame_GetCourseData(); icons=new CoinIcons(targetCoins);
    CoinIcons* display=icons;
    SpriteLayer_SetResource(display->icons[5],0x14BA);
    SpriteLayer_SetResource(display->icons[4],0x1ECD);
    awards=0; divisor=*NokoNokoChallenge_GetCoinDivisor();
    int highRound=(g_roundIndex>=4) ? 1 : 0;
    CoinSystem_Init(g_coinChallengeCoinSets[g_ccClass][highRound],1);
    CourseObjects_Activate();
    if(!g_weatherSystem) g_weatherSystem=new WeatherSystem(1);
    SetResourceLoadingFlag(1);
}

clCGameYI::~clCGameYI() {
    if (g_weatherSystem != 0) {
        delete g_weatherSystem;
        g_weatherSystem = 0;
    }
    SetActiveCamera(0, 0);
    delete scene;
    delete lakitu;
    delete goalCam;
    SetPlayerCarObject(0);
    delete car;
    g_raceCamera = 0;
    if (shadow != 0) {
        delete shadow;
    }
    if (lights != 0) {
        ObjUnref(lights);
    }
    delete env;
    delete icons;
    delete hud;
    CoinSystem_Shutdown();
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    RankingTable_Init(GetRaceContextPtr());
    delete g_itemBoxManager;
    g_itemBoxManager = 0;
    SceneDrawList_Reset();
    delete g_screenEffect;
    g_screenEffect = 0;
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    delete g_drawManager;
    g_drawManager = 0;
}

static inline void *getTransition() {
    return SINGLETON_INSTANCE(g_screenEffect);
}

static inline void SetCoinIcons(CoinIcons *sprites, int shown) {
    if (shown > 99) shown = 99;
    int tens = shown / 10;
    SpriteLayer_SetResource(sprites->icons[5], shown % 10 + 0x14ba);
    short tensResource = 0x1ecd;
    if (tens > 0) tensResource = tens + 0x14ba;
    SpriteLayer_SetResource(sprites->icons[4], tensResource);
}

static inline void UpdateCoinIcons(CoinIcons *sprites) {
    SpriteHandle **cursor;
    int i;
    if (sprites->exiting != 0) {
        if (sprites->slide >= 1.0f) goto sprites_done;
        float accelerator = 640.0f;
        const float *positions = g_coinChallengeHudPos;
        cursor = sprites->icons;
        sprites->slide += 0.1f;
        for (int j = 0; j < 9; ++j, positions += 2, ++cursor)
            SpriteHandle_SetPos(*cursor, accelerator * sprites->slide + positions[0], positions[1]);
    }
    {
        for (i = 0; i < 9; ++i, sprites = (CoinIcons *)((char *)sprites + 4))
            SpriteHandle_RecomputeCull(sprites->icons[0]);
    }
sprites_done:
    return;
}

static inline bool IsIdleInput(float accelerator, float brake) {
    return accelerator < 0.1f && brake < 0.1f;
}

int clCGameYI::Update() {
    int before;
    int after;
    InputPlayer *input;
    float accelerator, brake;
    Vec3 projection, scissor;
    if (active == 0) active = 1;
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    if (g_raceEnded != 1) {
        input = InputMgr_GetPlayer(GetInputManager(), 0);
        if (g_autoAccelerate == 0) accelerator = input->GetAccelerator();
        else accelerator = 0.8f;
        brake = input->GetBrake();
        int holding = 0;
        if (IsIdleInput(accelerator, brake) && IsRaceStarted()) holding = 1;
        if (NokoNokoChallenge_HandleBrakeInput(this, holding) == 1) accelerator = 1.0f;
        car->ApplyInput(input->GetSteering(), accelerator, brake, IsRaceStarted());
        CarObject_FrameUpdate(car, 0);
        car->UpdateCamera(scene, 0);
    } else {
        car->ApplyInput(0.0f, 0.0f, 0.0f, 1);
        car->SetSpeedScale(0.2f);
        CarObject_FrameUpdate(car, 0);
        if (endDelay > 0) car->UpdateCamera(scene, 0);
        else ChallengeGoalCamera_Update(goalCam, scene, KartDriver_GetKartRootMtx(car->GetDriver()));
    }
    Fog_UpdateFromCourseScene3D();
    lakitu->UpdateCountdown();
    env->UpdateAndCullZones_Timed();
    before = car->GetDriver()->coins;
    CoinSystem_TimedUpdate();
    if (g_raceEnded != 1) {
        after = car->GetDriver()->coins;
        SetCoinIcons(icons, Clamp_Int(after, 0, targetCoins));
        if (after != before && IsCardValid() == 1) {
            if (divisor - 1 == after % divisor) g_coinChallengeBonusPending[0] = 1;
            if (before / divisor != after / divisor) ++awards;
        }
        if (after >= targetCoins) {
            won = 1;
            endDelay = 30;
            g_raceEnded = 1;
        }
    }
    CObj_GetEyePosition(scene, &projection);
    CObj_GetInterest(scene, &scissor);
    ItemObjectManager_Update();
    VfxSlotMgr_Update(projection, scissor);
    if (IsRaceStarted() == 1 && g_raceEnded != 1) {
        float zero;
        float remaining;
        remaining = g_raceTimeRemaining;
        zero = 0.0f;
        if (remaining >= zero) {
            g_raceTimeRemaining = remaining - 0.016666668f;
            if (g_raceTimeRemaining < zero) {
                g_raceTimeRemaining = zero;
                g_raceEnded = 1;
            }
        }
    }
    hud->SetSpeed(g_raceTimeRemaining);
    hud->SetSpeedPercent(100.0f * car->GetSpeedRatio());
    hud->SetKartSpeed(car->GetCurrentSpeed());
    hud->FrameUpdate();
    UpdateCoinIcons(icons);
    TransitionEffect_Tick(getTransition());
    if (g_raceEnded == 1) {
        if (endDelay > 0) --endDelay;
        else {
            if (resultFrames == 0) {
                SetCoinCount(awards);
                if (won != 0) {
                    KartDriver *render = car->GetDriver();
                    hud->ShowChallengeResult(1, NokoNokoChallenge_CalcResultText(this, 1, 0), render->coins);
                    KartMovement_ResetOnGoal(car->GetDriver());
                } else {
                    KartDriver *render = car->GetDriver();
                    hud->ShowChallengeResult(0, NokoNokoChallenge_CalcResultText(this, 0, 0), render->coins);
                    KartMovement_ResetOnTimeout(car->GetDriver());
                }
                NokoNokoChallenge_SaveResult(this, awards, won);
                icons->exiting = 1;
                CObj_SetMode(scene, 1);
                g_lakituStartAnimDone = 0;
            } else if (hud->ResultOverlayDone()) return NokoNokoChallenge_TransitionToResult(this);
            ++resultFrames;
        }
    }
    if (g_weatherSystem) g_weatherSystem->Update();
    return -2;
}

void clCGameYI::Draw() {
    if (active) {
        if (scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(PresentOrNull(g_drawManager));
            clDrawMan_SetMaxClipZ(PresentOrNull(g_drawManager), 2000.0f);
            TransparentDraw_SortAndDispatch();
            scene->DebugFlush();
            SceneFog_Apply();
            car->Render(0);
            Object_RenderJObjIfWithinRange(lakitu);
            env->RenderObjects_Timed();
            CoinRows_DrawTimed();
            clItemBoxManager_Draw(PresentOrNull(g_itemBoxManager));
            env->RenderSubsystemPass2_Timed();
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            clDrawMan_EndFrame_NoOp(PresentOrNull(g_drawManager));
            clDrawMan_Buckets_Dispatch(PresentOrNull(g_drawManager));
            env->RenderSubsystemPass4_Timed();
            TransitionEffect_RenderPass(PresentOrNull(g_screenEffect), 2);
            TransitionEffect_RenderPass(PresentOrNull(g_screenEffect), 4);
            TransitionEffect_RenderPass(PresentOrNull(g_screenEffect), 6);
            hud->DrawMasked(g_hudPartMask14 | g_hudPartMask6);
            SpriteHandle_DrawSingleLayer(1);
            scene->Render();
        }
        hud->DrawMasked(g_hudPartMask16);
        ((HudManager *)hud)->DrawAll();
        TransitionEffect_RenderPass(PresentOrNull(g_screenEffect), 1);
        HSD_StateInvalidate(0x7f);
    }
}
