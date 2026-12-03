#include "game/types/text_word.h"

/* Assertion strings used by the JObj helpers. */
extern char lbl_806D7174[7];
extern char lbl_806D717C[5];
/*
 * 0x8012BF5C..0x801313D0: coin game, boss Koopa, shells and coin particles.
 */

#include "game/singleton.h"

struct CoinVObj {
    virtual ~CoinVObj();
    virtual unsigned char Begin();
    virtual void Draw();
};

class GXChannel {
public:
    GXChannel(void *jobj, void *dobj, int flags, int bind);
    ~GXChannel();
    unsigned char data[0x14];
};

extern "C" {
extern void *Archive_GetRootJObj(void *);
extern void CObj_DebugVizPathFlush(void *);
extern float (*CObj_GetProjMatrix_Cached(void *))[4];
extern void CourseEnvironment_RenderObjects_Timed(void *);
extern void DrawEffect_TickAndCull(void);
extern void GXChannel_PushTransform(GXChannel *, float (*)[4]);
extern void *GetCourseScene3D(void);
extern void *HSD_JObjGetDObj(void *);
extern void ItemObjectManager_Render(void);
extern void KartItem_DispatchEffectRenderByState(void *);
extern void KartItem_FlushPendingRender_v2(void *);
extern void Object_DriveAnimMatrix(void *);
extern void Object_RenderJObjIfWithinRange(void *);
extern void Object_RenderJObjTree(void *, int);
extern void Object_SetAnimBinding(void *, void *, int);
extern void Object_SetColorAlphaOnly(void *, float, int);
extern void PSMTXConcat(float (*)[4], float (*)[4], float (*)[4]);
extern void PSMTXRotRad(float (*)[4], char, float);
extern void PSMTXScale(float (*)[4], float, float, float);
extern void Subsystem36c_DispatchPass2_Timed(void *);
extern void Subsystem36c_DispatchPass4_Timed(void *);
extern void TransitionEffect_RenderPass(CoinVObj *, int);
extern void TransparentDraw_SortAndDispatch(void);
extern void clDrawMan_Buckets_Dispatch(CoinVObj *);
extern void clDrawMan_Buckets_Reset(CoinVObj *);
extern void clDrawMan_EndFrame_NoOp(CoinVObj *);
extern void KartPreview_Draw(void *);
extern void SceneFog_Apply(void);
extern void DebrisBurst_Draw(void *);
extern void ScreenParticleLayer_Draw(void *);
extern void HomingTarget_Draw(void *);
extern float CGameCoin_8012BF5C_data_806CF58C;
extern float CGameCoin_8012BF5C_data_806CF590;
extern float CGameCoin_8012BF5C_data_806CF594;
extern float CGameCoin_8012BF5C_data_806CF598;
extern CoinVObj *lbl_806D109C;
extern CoinVObj *g_drawManager;
extern unsigned int lbl_806D7138;
extern const float lbl_806D7140;
extern const float lbl_806D7150;
extern unsigned int lbl_806D7154;
extern unsigned int lbl_806D7158;
extern void HSD_StateInvalidate(int);
extern void HudManager_DrawMasked(void *, unsigned int);
extern void HudManager_DrawAll(void *);
extern const unsigned int lbl_806DC1B8;
extern void CObj_ApplyScissor(void *, void *);
extern void CObj_ApplyViewport(void *, void *);
extern void CObj_LoadIntoGX(void *, void *);
extern void CObj_LoadProjMatrix(void *, void *);
extern void ChallengeGoalCamera_Update(void *, void *, float (*)[4]);
extern float Cosf_LUT_Wrap(float);
extern void CourseEnvironment_UpdateAndCullZones_Timed(void *);
extern void DebugPrintf(const char *, ...);
extern void Fog_UpdateFromCourseScene3D(void);
int GetDisplayBufferIndex(void);
extern void *GetInputManager(void);
extern void *GetRaceContextPtr(void);
extern void HSD_JObjSetMtxDirtySub(struct CoinJObj *);
extern void HSD_JObjSetupMatrixSub(struct CoinJObj *);
extern void HUD_FrameUpdate(void *);
extern unsigned char InputCmd_GetDetectedFlag(void *);
extern void InputCmd_PushSample(void *, int, float, float, float);
extern void InputCmd_TickAndDetectAndClear(void *);
extern struct CoinInputPlayer *InputMgr_GetPlayer(void *, int);
extern unsigned char Input_IsItemButtonPressed(unsigned int);
extern unsigned char IsCardValid(void);
extern unsigned char IsRaceStarted(void);
extern void ItemEffectBus_ApplyItemEventClear(void *, int);
extern void ItemEffectBus_ApplyItemEventSet(void *, int, int);
extern void ItemEffectBus_SnapshotAndFullReset(void *);
extern void ItemEffectBus_TickTornadoCooldown(void *);
extern void ItemObjectManager_PerFrameUpdate(void *);
extern void ItemObjectManager_Update(void);
extern float LUT_Sin12Bit(float);
extern void LakituStart_UpdateCountdown(void *);
extern int NokoNokoChallenge_CalcResultText(void *, unsigned char, int);
extern int *NokoNokoChallenge_GetCoinDivisor(void);
extern void NokoNokoChallenge_SaveResult(struct CGameCoin *, int, int);
extern int NokoNokoChallenge_TransitionToResult(struct CGameCoin *);
extern void Object_SetByte10_Return1(void *, int);
extern void PSMTXCopy(float (*)[4], float (*)[4]);
extern void PSMTXTrans(float (*)[4], float, float, float);
extern float PSVECSquareMag(struct CoinVec *);
extern void RenderObj_ItemStateMachine_Timed(void *, int, float, float);
extern void RumbleUpdate(void);
extern void SetCoinCount(int);
extern void SetCourseScene3D(void *);
extern void SetRumbleMode(int, int, int);
extern float Sinf_LUT_Wrap(float);
extern void SoundMgr_Play(int);
extern void SoundMgr_PlaySE(int);
extern void SoundObj_PlaySE(void *, int);
extern void SoundObj_PlaySE_Direct(void *, int);
extern void SoundVolumePan_Update(void *);
extern void TornadoEffect_ApplyItemVisual_Primary(void *, int);
extern void TornadoEffect_ApplyItemVisual_Secondary(void *, int, int);
extern void TornadoEffect_ClearFlagC0AndSetC4(void *, float);
extern void TornadoEffect_SetFlagC0(void *);
extern void TornadoEffect_Tick(void *, int);
extern void TransitionEffect_Tick(CoinVObj *);
extern void Vec3_Normalize(struct CoinVec *, struct CoinVec *);
extern void Vec3_Subtract(struct CoinVec *, struct CoinVec *, struct CoinVec *);
extern void VfxSlotMgr_Update(struct CoinVec *, struct CoinVec *);
extern void __assert(const char *, int, const char *);
extern void KartPreview_Update(void *, float);
extern void KartPreview_AnimDropShell(void *);
extern unsigned char KartPreview_AnimThrowShell(void *);
extern unsigned char KartPreview_AnimHoldShell(void *);
extern void KartPreview_AnimShellHit(void *);
extern void KartPreview_AnimJump(void *);
extern void KartPreview_AnimFireballHit(void *);
extern void KartPreview_StartPose(void *);
extern void SetRumbleOutput(int, int);
extern void WeatherSystem_Update(void *);
extern unsigned char SoundMgr_IsActive(int);
extern void SoundMgr_Stop(int);
extern void WeatherSystem_OnFinish(int);
extern void DebrisBurst_Update(void *);
extern int DebrisBurst_TriggerNear(void *, struct CoinVec *, float);
extern int DebrisBurst_CountActive(void *);
extern unsigned char DebrisBurst_AllActive(void *);
extern void ScreenParticleLayer_Update(void *);
extern void PosCache_SetPosition(void *, struct CoinVec *);
extern void MarkerHandle_Reset(void *);
extern void MarkerHandle_Arm(void *);
extern void JObjTree_TranslateTObjs(void *, float, float);
extern void ClSound_FadeOut(int, int);
extern unsigned char HudManager_ResultOverlayDone(void *);
extern void HudManager_ShowChallengeResult(void *, int, int, int);
extern void HudManager_SetSpeed(void *, float);
extern unsigned char g_lakituStartAnimDone;
extern struct InputState *g_pInputState;
extern unsigned char g_raceEnded;
extern float g_raceTimeRemaining;
extern void *g_weatherSystem;
extern unsigned int lbl_806D7148;
extern unsigned int lbl_806D715C;
extern unsigned int lbl_806D7160;
extern unsigned int lbl_806D7164;
extern unsigned int lbl_806D7168;
extern unsigned int lbl_806D716C;
extern unsigned int lbl_806D7170;
extern unsigned int lbl_806D7184;
extern unsigned int lbl_806D7188;
extern unsigned int lbl_806D718C;
extern unsigned int lbl_806D7190;
extern unsigned int lbl_806D7194;
extern unsigned int lbl_806D7198;
extern unsigned int lbl_806D719C;
extern unsigned int lbl_806D71A0;
extern unsigned int lbl_806D71A4;
extern unsigned int lbl_806D71A8;
extern unsigned int lbl_806D71AC;
extern unsigned int lbl_806D71B0;
extern unsigned int lbl_806D71B4;
extern unsigned int lbl_806D71B8;
extern unsigned int lbl_806D71BC;
extern unsigned int lbl_806D71C0;
extern unsigned int lbl_806D71C4;
extern unsigned int lbl_806D71C8;
extern unsigned int lbl_806D71CC;
extern unsigned int lbl_806D71D0;
extern unsigned int lbl_806D71D4;
extern unsigned int lbl_806D71D8;
extern unsigned int lbl_806D71DC;
extern unsigned int lbl_806D71E0;
extern unsigned int lbl_806D71E4;
extern unsigned int lbl_806D71E8;
extern unsigned int lbl_806D71EC;
extern unsigned int lbl_806D71F0;
extern unsigned int lbl_806D71F4;
extern unsigned int lbl_806D71F8;
extern unsigned int lbl_806D71FC;
extern unsigned int lbl_806D7200;
extern unsigned int lbl_806D7204;
extern unsigned int lbl_806D7208;

extern const char CGameCoin_8012BF5C_rodata_80356730[];
extern void HSD_CObjAnim(void *);
extern void HSD_CObjReqAnim(void *, float);
extern void HSD_JObjClearFlagsAll(struct CoinJObj *, int);
extern void HSD_JObjSetFlagsAll(struct CoinJObj *, int);
extern void Object_SetField8_AndDirty(void *, float);
extern float Saturate_Double(float, float, float);
extern void clNormal3D_Exec(void *);
extern int g_characterId;
extern unsigned int lbl_806D720C;
extern unsigned int lbl_806D7210;
extern unsigned int lbl_806D7214;
extern unsigned int lbl_806D7218;
extern unsigned int lbl_806D721C;
extern unsigned int lbl_806D7220;
extern unsigned int lbl_806D7224;
extern unsigned int lbl_806D7228;
extern unsigned int lbl_806D722C;
extern const char DefeatDemo_Update_rodata_80356C58[];
extern unsigned int lbl_806D7134;
extern unsigned int lbl_806D7234;
extern unsigned int lbl_806D7238;
extern unsigned int lbl_806D723C;
extern unsigned int lbl_806D7240;
extern unsigned int lbl_806D7244;
extern unsigned int lbl_806D7248;
extern unsigned int lbl_806D724C;
extern unsigned int lbl_806D7250;
extern float lbl_80495994[];
extern float lbl_80495A94[];
extern void PSMTXMultVec(float (*)[4], struct CoinVec *, struct CoinVec *);
extern float Vec3_Dot(struct CoinVec *, struct CoinVec *);
extern float KoopaFireball_Update_data_806CF578;
extern float KoopaFireball_Update_data_806CF57C;
extern float KoopaFireball_Update_data_806CF580;
extern float KoopaFireball_Update_data_806CF584;
extern float KoopaFireball_Update_data_806CF588;
extern int KoopaFireball_Update_bss_806D1510;
extern unsigned int lbl_806D7254;
extern unsigned int lbl_806D7258;
extern unsigned int lbl_806D725C;
extern unsigned char Contains__10ZoneVolumeFP5Vec3f(void *, struct CoinVec *);
extern void HomingTarget_Update(void *);
extern unsigned int lbl_806D7260;
extern unsigned int lbl_806D7264;
extern void AudioChannel_DtorWithSeStop(void *, int);
extern void ClRomTable_PurgeAll(void);
extern void CourseEnvironment_Dtor(void *, int);
extern void InputCmd_Dtor(void *, int);
extern void ItemObjectManager_Reset(void);
extern void KartDriver_Dtor(void *, int);
extern void LakituStart_Dtor(void *, int);
extern void MemoryManager_TimedFree(void *);
extern void Object_DtorWithGXSync(void *, int);
extern void RankingTable_Init(void *);
extern void SceneDrawList_Reset(void);
extern void SetActiveCamera(void *, int);
extern void SetPlayerCarObject(void *);
extern void SetResourceLoadingFlag(unsigned char);
extern void VfxSlotMgr_Shutdown(void);
extern void VisualEffectHolder_Dtor(void *, int);
extern void clRom_PurgeAll(void);
extern void __dt__7clCGameFv(void *, int);
extern void ZoneList_dtor(void *, int);
extern void ChallengeGoalCamera_dtor(void *, int);
extern void KartPreview_dtor(void *, int);
extern void DestroyRumbleController(void);
extern void WeatherSystem_Dtor(void *, int);
extern void DebrisBurst_Destroy(void *, int);
extern void __dt__7DemoVfxFv(void *, int);
extern void __dt__12EffectHandleFv(void *, int);
extern void fn_80254134(void *, int);
extern void *g_raceCamera;
extern CoinVObj *g_itemBoxManager;
void *Alloc(unsigned long size);
extern void ChallengeGoalCamera_Init();
void *CourseEnvironment_ResolveJointInSlot0(void *env, const char *name);
void CourseObjectManager_Init(void);
void DMAChannelManager_Init(void);
void DrawManager_GetOrCreate(void);
extern void GameMode_BaseInit();
int *GetKartModelNameEntry(int chara, int arg);
void GetStartPosition(int idx, float *x, float *y, float *z);
void HSD_JObjSetFlags(void *jobj, unsigned int flags);
extern void HUD_Init();
void HUD_RegisterOverlay(void *hud, int id, int arg);
void InitRumbleController(int arg);
extern void InputCmd_Init();
extern void InputManager_Init();
void ItemObjectManager_Init(void);
extern void KartAudioChannel_Init();
void KartAudioChannel_ResetSEsAndSetFlag(void *o, int flag);
extern void KartDriver_New_Full();
extern void LakituStart_Init();
float *MiniGame_GetCourseData(void);
int MiniGame_GetTimerValue(void);
void PreloadEffectResources(int id);
void ProcessSystemTick(int arg);
extern void Scene3D_Init();
void SoundChannels_ClearAll(void);
void SoundDriver_GetOrCreate(int arg);
void StrPcb_ForceRun_Neutral(void *pcb);
struct CoinStrPcb {
    unsigned char pad0[0x48];
    float speed;  /* coin wheel step speed */
};
extern struct CoinStrPcb *StrPcb_GetInstance(void);
extern void StrPcb_ResetCommands_Neutral(struct CoinStrPcb *, int);
void TireEffect_ResetSpin(void *o, float a, float b);
extern void TornadoEffect_Ctor();
void TornadoEffect_SetColorPairC8CC(void *o, int a, int b);
void TransitionEffect_GetOrCreate(void);
extern void WeatherSystem_Init();
extern void clNormal3D_Construct();
void clNormal3D_SetFlags(void *o, unsigned int flags, int arg);
extern void ZoneList_ctor();
extern void KartPreview_ctor();
extern void fn_8016E064();
extern void fn_8016F010();
extern void EffectHandle_ctor();
extern int lbl_806D12BC;
extern void *lbl_803FDF28[];
extern void *lbl_803FDF40[];
extern unsigned int __vt__7clCGame[];
extern void HSD_CObjAddAnim(void *, void *);
extern struct CoinJObj *ResolveJointByName(void *, const char *);
extern void clNormal3D_SetScale(void *, float, int, float, float, float);
extern unsigned int __vt__9clACamera[];
extern unsigned long OSGetTick(void);
extern void Object_SetJObjPositionXYZ(void *, float, float, float);
extern float BossKoopa_Init_data_806CF570;
extern float BossKoopa_Init_data_806CF574;
extern void PSMTXIdentity(float (*)[4]);
extern void *LinkedNode_GetField10_OrFallback(void *, int);
extern void Object_RenderJObjEx(void *, void *, int);
extern void Object_SetJObjPositionVec(void *, void *);
extern void Object_SetJObjRotationY(void *, float);
extern void Object_SetJObjScaleXYZ(void *, float, float, float);
extern unsigned int lbl_806D7130;
extern unsigned int lbl_806D713C;
extern float LUT_CosineDeg(float);
extern unsigned int lbl_806D7230;
extern int Clamp_Int(int, int, int);
extern void StrPcb_ResetCommands_Zero(struct CoinStrPcb *, int);
extern int abs(int);
extern const unsigned int lbl_806D7268;
extern const unsigned int lbl_806D726C;
extern unsigned int lbl_806D7270;
struct CGameCoin;
void fn_8012BF5C(CGameCoin *self);
struct DefeatDemo;
void DefeatDemo_Update(DefeatDemo *self);
struct BossKoopa;
void BossKoopa_UpdateAnim(BossKoopa *self);
struct KoopaFireball;
void KoopaFireball_Update(KoopaFireball *self);
struct CoinShell;
void Shell_UpdateState(CoinShell *self);
struct CGameCoin;
void CGameCoin_InitDefeatDemo(void);
void BossKoopa_Init(void);
struct CGameCoinFields;
void CGameCoin_InitFields(CGameCoinFields *self);
struct CoinParticleManager;
struct CoinInput;
void CGameCoin_ProcessInput(CoinInput *s);

}

struct CoinVec {
    float x;
    float y;
    float z;
};

struct CoinQuat {
    float x;
    float y;
    float z;
    float w;
};

struct CoinJObj {
    unsigned char pad0[0x8];
    CoinJObj *next;
    unsigned char padC[0x8];
    unsigned int flags;
    unsigned char pad18[0x4];
    CoinQuat rotate;
    CoinVec scale;
    CoinVec translate;
    float mtx[3][4];
};

struct clNormal3D {
    unsigned char opaque[0x5C];
    clNormal3D(const char *path, int flags);
};

struct CoinAnimLeaf {
    void *value;
};

struct CoinAnimNode {
    void *opaque;
    CoinAnimLeaf *next;
};

struct CoinAnimDesc {
    void *opaque;
    CoinAnimNode *next;
};

static inline void *CoinAnimLeaf_Value(CoinAnimLeaf *leaf) {
    if (leaf == 0) return 0;
    return leaf->value;
}

static inline void *CoinAnimNode_Value(CoinAnimNode *node) {
    if (node == 0) return 0;
    return CoinAnimLeaf_Value(node->next);
}

static inline void *CoinAnimDesc_Value(CoinAnimDesc *desc) {
    if (desc == 0) return 0;
    return CoinAnimNode_Value(desc->next);
}

/* The scene classes under their real names. clACamera's destructor is
 * inline, so this unit emits a weak copy of its table (the linker keeps
 * clCGameDemoWC/Dtor.cpp's and drops this one), which leaves the names
 * "clACamera", "clCamera" at the end of the pool as in the target. */
struct clCamera {
    virtual ~clCamera();
    virtual unsigned char Ready();
    virtual void Render();
    clCamera(const char *path);
    void *cobj;
    unsigned char pad8[0x24];
    CoinAnimDesc *animDesc;
    unsigned char pad30[0x3054];
    unsigned char animFirst;
    float animSpeed;
    float animFrame;
};

struct clACamera : clCamera {
    clACamera(const char *path) : clCamera(path) {
        animSpeed = -1.0f;
        animFrame = 0.0f;
    }
    virtual ~clACamera() {}
    void Start() {
        if (cobj) {
            animFirst = 1;
            animFrame = 0.0f;
            animSpeed = 1.0f;
            HSD_CObjAddAnim(cobj, CoinAnimDesc_Value(animDesc));
            HSD_CObjReqAnim(cobj, animFrame);
            HSD_CObjAnim(cobj);
        }
    }
};

struct DefeatDemo {
    void *body;
    void *hand;
    void *effect;
    clCamera *scene;
    float frame;
    unsigned char first;
    void *spinA;
    void *spinB;
    void *spinC;
    CoinJObj *wheelA;
    CoinJObj *wheelB;
    float wheelAngleA;
    float wheelAngleB;
    CoinJObj *flash;

    DefeatDemo();
};

struct KoopaFlame {
    float life;
    CoinVec vel;
    CoinVec pos;
    float scale;
    float alpha;
    float grow;
};

struct KoopaFireball {
    void *model;
    CoinJObj *jobj;
    float angle;
    int cooldown;
    unsigned char active;
    int rnd64;
    int rnd48;
    unsigned char first;
    CoinVec dir;
    KoopaFlame flames[64];

    KoopaFireball(const char *modelPath) {
        int i;

        model = 0;
        jobj = 0;
        angle = 0.0f;
        cooldown = 0;
        active = 0;
        first = 1;
        rnd64 = 0;
        rnd48 = 0;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        for (i = 0; i < 64; i++) {
            flames[i].life = -1.0f;
        }
        model = new clNormal3D(modelPath, 1);
    }
};

struct BossKoopa {
    void *anims[4];
    int state;
    int reqState;
    float frame;
    unsigned char justChanged;
    float timer;
    int attack;
    KoopaFireball *fireball;
    int wait;
    int waitMin;
    int waitMax;
    int waitRndIdx;
    int attackRndIdx;

    BossKoopa(int waitMin, int waitMax);
};

struct CoinHsdObj;

struct CoinShellSet {
    void *model;
    void *jobj;
    int visible;
    float mC;
    unsigned char anim[0x30];
    float alpha;
    void *kartJoint;
    void *shells;
};

#include "game/types/CGameCoin.h"

static inline void CoinShellSet_Draw(CoinShellSet *self) {
    if (self->visible == 0) {
        return;
    }
    if (self->alpha <= 0.0f) {
        return;
    }
    Object_SetAnimBinding(self->jobj, self->anim, 0);
    Object_DriveAnimMatrix(self->jobj);
    Object_SetColorAlphaOnly(self->jobj, self->alpha, 0);
    Object_RenderJObjTree(self->jobj, 7);
    HomingTarget_Draw(self->model);
}

static inline void KoopaFireball_Draw(KoopaFireball *self) {
    float (*proj)[4];
    int i;
    float scale;
    float alpha;
    float m[3][4];
    float rot[3][4];

    if (self->jobj == 0) {
        return;
    }
    proj = CObj_GetProjMatrix_Cached(GetCourseScene3D());
    GXChannel channel(Archive_GetRootJObj(self->model), HSD_JObjGetDObj(Archive_GetRootJObj(self->model)), 0x40000000, 1);
    for (i = 0; i < 64; i++) {
        if (self->flames[i].life < 0.0f) {
            continue;
        }
        scale = self->flames[i].scale * CGameCoin_8012BF5C_data_806CF58C;
        alpha = self->flames[i].alpha * CGameCoin_8012BF5C_data_806CF590;
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        PSMTXRotRad(rot, 'X', -0.7853982f);
        PSMTXConcat(m, rot, m);
        m[0][3] = self->flames[i].pos.x;
        m[1][3] = self->flames[i].pos.y;
        m[2][3] = self->flames[i].pos.z;
        Object_SetColorAlphaOnly(self->model, alpha, 0);
        GXChannel_PushTransform(&channel, m);
        scale = self->flames[i].scale * CGameCoin_8012BF5C_data_806CF594;
        alpha = self->flames[i].alpha * CGameCoin_8012BF5C_data_806CF598;
        if (self->flames[i].life < 10.0f) {
            alpha *= 0.1f * self->flames[i].life;
        }
        PSMTXScale(m, scale, scale, 1.0f);
        PSMTXConcat(m, proj, m);
        m[0][3] = self->flames[i].pos.x;
        m[1][3] = self->flames[i].pos.y;
        m[2][3] = self->flames[i].pos.z;
        Object_SetColorAlphaOnly(self->model, alpha, 0);
        GXChannel_PushTransform(&channel, m);
    }
}

static inline void BossKoopa_Draw(BossKoopa *self) {
    if (self->state >= 4) {
        return;
    }
    Object_RenderJObjTree(self->anims[self->state], 7);
    KoopaFireball_Draw(self->fireball);
}

struct ShotVec {
    float x, y, z;
    void Zero() { x = y = z = lbl_806D7150; }
};
struct CoinShotTrail { int age; ShotVec pos; };
struct CoinShot {
    int active;
    int x4;
    int timer;
    ShotVec pos;
    ShotVec vel;
    float rot;
    float alpha;
    CoinShotTrail trail[20];
};

#include "game/types/clCGameCoinBase.h"

/* The coin game classes (RTTI names "clCGameKP", "clCGame", "clJobRunner",
 * "clCGameKPCoin", "clCGameCoinBase"). */
#include "game/types/clJobRunner.h"
struct InputCmd; struct TornadoEffect; struct KPRival; struct KPShell;
struct LakituStart; struct InputManager; struct Scene3D; struct ChallengeGoalCamera;
struct HUD; struct KPUnk70; struct KPUnk74; struct KPCourseData; struct clCGameKPCoin;
struct KartAudioChannel;
struct KartDriver {
    char pad0[0x238];
    int x238;
    char pad23C[0x304 - 0x23C];
    void *itemBus;  /* the kart's ItemEffectBus */
    char pad308[0x384 - 0x308];
    KartDriver(int disp, int chara, void *start, int a, int b, int c);
};
struct clCGame : clJobRunner {
    float x4;
    clCGame() {
        x4 = lbl_806D7150;
    }
    virtual ~clCGame();
};
/* Koopa coin challenge (MiniGame). The destructor is declared first, so it
 * is the key function: see the note at its definition. */
struct clCGameKP : clCGame {
    virtual ~clCGameKP();
    virtual int Update();
    virtual void Draw();
    InputCmd *cmd;
    KartDriver *driver;
    TornadoEffect *tornado;
    KartAudioChannel *audio;
    char start[0x30];
    KPRival *rival;
    KPShell *shell;
    LakituStart *lakitu;
    InputManager *env;
    Scene3D *scene;
    ChallengeGoalCamera *goalCam;
    int x60;
    int x64;
    HUD *hud;
    BossKoopa *koopa;
    KPUnk70 *x70;
    KPUnk74 *x74;
    DefeatDemo *demo;
    char pad7C[8];
    KPCourseData *course;
    char pad88[0x1C];
    void *lavaJoint[3];
    void *skydome;
    void *skycloud;
    char padB8[8];
    clCGameKPCoin *shots;
    clCGameKP();
    static clCGameKP *CheckType(clJobRunner *);
    static clCGameCoinBase *CheckCoinType(clJobRunner *);
};

extern "C" void fn_8012BF5C(CGameCoin *self) { /* 0x8012BF5C size:0x370 */
    if (self->scene->Ready() == 1) {
        clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(g_drawManager));
        TransparentDraw_SortAndDispatch();
        CObj_DebugVizPathFlush(self->scene);
        SceneFog_Apply();
        KartItem_DispatchEffectRenderByState(self->effects);
        KartPreview_Draw(self->m48);
        KartItem_FlushPendingRender_v2(self->effects);
        Object_RenderJObjIfWithinRange(self->lakitu);
        CourseEnvironment_RenderObjects_Timed(self->env);
        DebrisBurst_Draw(self->m70);
        Subsystem36c_DispatchPass2_Timed(self->env);
        self->particles->Draw();
        CoinShellSet_Draw(self->shellSet);
        ItemObjectManager_Render();
        BossKoopa_Draw(self->koopa);
        DrawEffect_TickAndCull();
        ScreenParticleLayer_Draw(self->m74);
        clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(g_drawManager));
        clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(g_drawManager));
        Subsystem36c_DispatchPass4_Timed(self->env);
        TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 2);
        TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 4);
        self->scene->Render();
    }
}

#define self ((CGameCoin *)this)
void clCGameKP::Draw() { /* 0x8012C2CC size:0x26C */
    DefeatDemo *demo;

    if (self->active == 0) {
        return;
    }
    if (self->demoMode == 0) {
        fn_8012BF5C(self);
    } else if (self->defeated != 0) {
        if (self->defeatDemo->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(g_drawManager));
            TransparentDraw_SortAndDispatch();
            CObj_DebugVizPathFlush(self->defeatDemo->scene);
            SceneFog_Apply();
            demo = self->defeatDemo;
            Object_RenderJObjTree(demo->body, 7);
            Object_RenderJObjTree(demo->hand, 7);
            Object_RenderJObjTree(demo->effect, 7);
            ScreenParticleLayer_Draw(self->m74);
            self->particles->Draw();
            clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(g_drawManager));
            clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(g_drawManager));
            TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 2);
            TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 4);
            self->defeatDemo->scene->Render();
        }
    } else {
        if (self->scene->Ready() == 1) {
            clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(g_drawManager));
            TransparentDraw_SortAndDispatch();
            CObj_DebugVizPathFlush(self->scene);
            SceneFog_Apply();
            KartPreview_Draw(self->m48);
            Object_RenderJObjIfWithinRange(self->lakitu);
            CourseEnvironment_RenderObjects_Timed(self->env);
            Subsystem36c_DispatchPass2_Timed(self->env);
            ScreenParticleLayer_Draw(self->m74);
            clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(g_drawManager));
            clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(g_drawManager));
            TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 2);
            TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 4);
            self->scene->Render();
        }
    }
    HudManager_DrawMasked(self->hud, lbl_806DC1B8);
    HudManager_DrawAll(self->hud);
    TransitionEffect_RenderPass(SINGLETON_INSTANCE(lbl_806D109C), 1);
    HSD_StateInvalidate(0x7F);
}
#undef self

/* Coin game constants at 0x80356730..0x80357008. */
extern "C" const char CGameCoin_8012BF5C_rodata_80356730[0x418] = {
    0x3F, 0x80, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x33, 0x3F, 0x66, 0x66, 0x66, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x44, 0x7A, 0x00, 0x00, 0x42, 0x85, 0x55, 0x56, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x3B, 0x80, 0x00, 0x42, 0x85, 0x55, 0x56, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0x85, 0x55, 0x56, 0x45, 0x9C, 0x40, 0x00, 0x42, 0x85, 0x55, 0x56, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x44, 0x7A, 0x00, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x44, 0xFA, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x3B, 0x80, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x7A, 0x00, 0x00,
    0x42, 0xA6, 0xAA, 0xAB, 0x45, 0x9C, 0x40, 0x00, 0x42, 0xA6, 0xAA, 0xAB, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x70, 0x00, 0x00, 0x43, 0x48, 0x00, 0x00,
    0x42, 0x8C, 0x00, 0x00, 0x42, 0x8C, 0x00, 0x00,
};
static const unsigned int s_shellPathData[15] = {
    0xC29C0000, 0, 0xC3460000, 0x42580000, 0, 0xC3460000,
    0x43988000, 0, 0x43A28000, 0xC3858000, 0, 0x439F0000,
    4, 0, 0,
};
static const float s_shellStart[3] = { 0.0f, 0.0f, 365.0f };
static const float s_laneTargets[15] = { -70.5f, -55.0f, 70.5f, -43.5f, -55.0f, -4.0f, 0.0f, -55.0f, -4.0f, 40.0f, -55.0f, -5.5f, 68.5f, -55.0f, 72.0f };
static const float s_laneYaw[5] = { 12.0f, 6.0f, 0.0f, -8.0f, -16.0f };
/* The course parameters used when the mini game has none (KPCourseData /
 * CoinCourseParams below). */
static const struct KPDefaultCourse {
    int shellWait;
    float speed;
    int x8;
    int xC;
    unsigned char loseShellOnHit;
    unsigned char pad11[3];
} s_defaultCourse = { 120, 5.0f, 20, 120, 1, { 0, 0, 0 } };
/* .sdata: the tuning values, then the RTTI records. */
float BossKoopa_Init_data_806CF570 = -18.0f;
float BossKoopa_Init_data_806CF574 = -38.0f;
float KoopaFireball_Update_data_806CF578 = 0.2f;
float KoopaFireball_Update_data_806CF57C = 0.2f;
float KoopaFireball_Update_data_806CF580 = 1.5f;
float KoopaFireball_Update_data_806CF584 = 0.12f;
float KoopaFireball_Update_data_806CF588 = 0.12f;
float CGameCoin_8012BF5C_data_806CF58C = 1.0f;
float CGameCoin_8012BF5C_data_806CF590 = 0.8f;
float CGameCoin_8012BF5C_data_806CF594 = 0.7f;
float CGameCoin_8012BF5C_data_806CF598 = 1.0f;
/* ASSUMED, not in the target (matching_rules §0, dead-stripped user rule): an uncalled
 * type check puts the RTTI names "clCGameKP",
 * "clCGame" (.sdata2) and "clJobRunner" here in the pool, after the default
 * course table; mwld strips the function. */
clCGameKP *clCGameKP::CheckType(clJobRunner *p) { return dynamic_cast<clCGameKP *>(p); }
static const char s_hitNo[16] = "Hit No = %d\n";
static const char s_startCoin[44] = "Start to KPCoin. Coin kind is %d.  %s - %d\n";
static const char s_coinHpp[16] = "CGameCoin.hpp";
extern "C" const char DefeatDemo_Update_rodata_80356C58[40] = "!(jobj->flags & JOBJ_USE_QUATERNION)";
static const char s_lakituFile[20] = "jyugemu_start.dat";
static const char s_shellFile[24] = "it_a_03_black_shell.dat";
static const char s_lavaJoint1[28] = "KP_castle_zyougan01_joint";
static const char s_lavaJoint2[28] = "KP_castle_zyougan02_joint";
static const char s_lavaJoint3[28] = "KP_castle_zyougan03_joint";
static const char s_skydomeJoint[32] = "KP_castle_kp01_skydome_joint";
static const char s_skycloudJoint[32] = "KP_castle_kp03_skycloud_joint";
static const char s_coinFile[16] = "mario_coin.dat";
static const char s_kiraFile[16] = "k_kira13.dat";
extern "C" const unsigned int lbl_80356D60[0x9C] = {
    TEXT_WORD('c', 'h', 'a', 'l'), TEXT_WORD('l', 'e', 'n', 'g'), TEXT_WORD('e', '_', 'd', 'e'), TEXT_WORD('m', 'o', '_', 'K'), TEXT_WORD('P', '_', 'e', 'n'), TEXT_WORD('d', '.', 'd', 'a'),
    TEXT_WORD('t', 0, 0, 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'm', 'e', 'k'), TEXT_WORD('a', '_', 'k', 'o'), TEXT_WORD('o', 'p', 'a', '_'), TEXT_WORD('e', 'n', 'd', '.'),
    TEXT_WORD('d', 'a', 't', 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'k', 'o', 'o'), TEXT_WORD('p', 'a', '_', 'e'), TEXT_WORD('n', 'd', '.', 'd'), TEXT_WORD('a', 't', 0, 0),
    TEXT_WORD('k', 'o', 'o', 'p'), TEXT_WORD('a', 'd', 'e', 'a'), TEXT_WORD('d', '.', 'd', 'a'), TEXT_WORD('t', 0, 0, 0), TEXT_WORD('K', 'P', '_', 'c'), TEXT_WORD('a', 'l', 'l', 'e'),
    TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('z', 'y', 'o', 'u'), TEXT_WORD('g', 'a', 'n', '0'), TEXT_WORD('1', '_', 'j', 'o'), TEXT_WORD('i', 'n', 't', 0), TEXT_WORD('K', 'P', '_', 'c'),
    TEXT_WORD('a', 'l', 'l', 'e'), TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('z', 'y', 'o', 'u'), TEXT_WORD('g', 'a', 'n', '0'), TEXT_WORD('2', '_', 'j', 'o'), TEXT_WORD('i', 'n', 't', 0),
    TEXT_WORD('K', 'P', '_', 'c'), TEXT_WORD('a', 'l', 'l', 'e'), TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('z', 'y', 'o', 'u'), TEXT_WORD('g', 'a', 'n', '0'), TEXT_WORD('3', '_', 'j', 'o'),
    TEXT_WORD('i', 'n', 't', 0), TEXT_WORD('K', 'P', '_', 'c'), TEXT_WORD('a', 'l', 'l', 'e'), TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('k', 'p', '0', '1'), TEXT_WORD('_', 's', 'k', 'y'),
    TEXT_WORD('d', 'o', 'm', 'e'), TEXT_WORD('_', 'j', 'o', 'i'), TEXT_WORD('n', 't', 0, 0), TEXT_WORD('K', 'P', '_', 'c'), TEXT_WORD('a', 'l', 'l', 'e'), TEXT_WORD('n', 'g', 'e', '_'),
    TEXT_WORD('k', 'p', '0', '3'), TEXT_WORD('_', 's', 'k', 'y'), TEXT_WORD('c', 'l', 'o', 'u'), TEXT_WORD('d', '_', 'j', 'o'), TEXT_WORD('i', 'n', 't', 0), TEXT_WORD('k', 'p', 'c', 'h'),
    TEXT_WORD('_', 'm', 'a', 'g'), TEXT_WORD('u', 'm', 'a', '_'), TEXT_WORD('f', 'l', 'u', 'i'), TEXT_WORD('d', '_', 'p', 'a'), TEXT_WORD('r', 't', 's', '_'), TEXT_WORD('c', 'h', 'm', 'f'),
    TEXT_WORD('_', 'i', 'n', '_'), TEXT_WORD('j', 'o', 'i', 'n'), TEXT_WORD('t', 0, 0, 0), TEXT_WORD('k', 'o', 'o', 'p'), TEXT_WORD('a', '_', 'f', 'i'), TEXT_WORD('r', 'e', '.', 'd'),
    TEXT_WORD('a', 't', 0, 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'm', 'e', 'k'), TEXT_WORD('a', '_', 'k', 'o'), TEXT_WORD('o', 'p', 'a', '_'), TEXT_WORD('t', 'a', 'm', 'b'),
    TEXT_WORD('.', 'd', 'a', 't'), 0x00000000, TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'm', 'e', 'k'), TEXT_WORD('a', '_', 'k', 'o'), TEXT_WORD('o', 'p', 'a', '_'),
    TEXT_WORD('f', 'r', 'a', 'm'), TEXT_WORD('e', '.', 'd', 'a'), TEXT_WORD('t', 0, 0, 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'm', 'e', 'k'), TEXT_WORD('a', '_', 'k', 'o'),
    TEXT_WORD('o', 'p', 'a', '_'), TEXT_WORD('d', 'a', 'm', 'a'), TEXT_WORD('g', 'e', '_', 'l'), TEXT_WORD('.', 'd', 'a', 't'), 0x00000000, TEXT_WORD('b', 'o', 's', 's'),
    TEXT_WORD('_', 'm', 'e', 'k'), TEXT_WORD('a', '_', 'k', 'o'), TEXT_WORD('o', 'p', 'a', '_'), TEXT_WORD('d', 'a', 'm', 'a'), TEXT_WORD('g', 'e', '_', 'r'), TEXT_WORD('.', 'd', 'a', 't'),
    0x00000000, TEXT_WORD('_', '2', 'c', 'h'), TEXT_WORD('a', 'l', 'l', 'e'), TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('m', 'e', 'k', 'a'), TEXT_WORD('_', 'k', 'o', 'o'),
    TEXT_WORD('p', 'a', '_', 'f'), TEXT_WORD('l', 'a', 'm', 'e'), TEXT_WORD('_', 'n', 'u', 'l'), TEXT_WORD('l', '_', 'j', 'o'), TEXT_WORD('i', 'n', 't', 0), TEXT_WORD('b', 'o', 's', 's'),
    TEXT_WORD('_', 'k', 'o', 'o'), TEXT_WORD('p', 'a', '_', 't'), TEXT_WORD('a', 'm', 'b', '.'), TEXT_WORD('d', 'a', 't', 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'k', 'o', 'o'),
    TEXT_WORD('p', 'a', '_', 'f'), TEXT_WORD('r', 'a', 'm', 'e'), TEXT_WORD('.', 'd', 'a', 't'), 0x00000000, TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'k', 'o', 'o'),
    TEXT_WORD('p', 'a', '_', 'd'), TEXT_WORD('a', 'm', 'a', 'g'), TEXT_WORD('e', '_', 'l', '.'), TEXT_WORD('d', 'a', 't', 0), TEXT_WORD('b', 'o', 's', 's'), TEXT_WORD('_', 'k', 'o', 'o'),
    TEXT_WORD('p', 'a', '_', 'd'), TEXT_WORD('a', 'm', 'a', 'g'), TEXT_WORD('e', '_', 'r', '.'), TEXT_WORD('d', 'a', 't', 0), TEXT_WORD('_', '2', 'c', 'h'), TEXT_WORD('a', 'l', 'l', 'e'),
    TEXT_WORD('n', 'g', 'e', '_'), TEXT_WORD('k', 'o', 'o', 'p'), TEXT_WORD('a', '_', 'f', 'l'), TEXT_WORD('a', 'm', 'e', '_'), TEXT_WORD('n', 'u', 'l', 'l'), TEXT_WORD('_', '1', '_', 'j'),
    TEXT_WORD('o', 'i', 'n', 't'), 0x00000000, TEXT_WORD('c', 'l', 'M', 'e'), TEXT_WORD('n', 'u', 'I', 'n'), TEXT_WORD('p', 'u', 't', 0), TEXT_WORD('t', 'e', 'S', 'i'),
    TEXT_WORD('n', 'g', 'l', 'e'), TEXT_WORD('t', 'o', 'n', '<'), TEXT_WORD('c', 'l', 'M', 'e'), TEXT_WORD('n', 'u', 'I', 'n'), TEXT_WORD('p', 'u', 't', '>'), 0x00000000,
};
/* ASSUMED, not in the target (matching_rules §0, dead-stripped user rule): as above
 * for "clCGameCoinBase", after the file names. The
 * names "clCGameKPCoin", "clACamera" and "clCamera" that end the pool come
 * from the tables the compiler writes at the end of the unit. */
clCGameCoinBase *clCGameKP::CheckCoinType(clJobRunner *p) { return dynamic_cast<clCGameCoinBase *>(p); }

static inline void CoinJObj_SetMtxDirty(CoinJObj *jobj) {
    unsigned int flags;
    unsigned char dirty;

    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D7174, 0x25D, lbl_806D717C);
        }
        flags = jobj->flags;
        dirty = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            dirty = 1;
        }
        if (!dirty) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

static inline void CoinJObj_SetRotationY(CoinJObj *jobj, float y) {
    if (jobj == 0) {
        __assert(lbl_806D7174, 0x2B8, lbl_806D717C);
    }
    if (jobj->flags & 0x00020000) {
        __assert(lbl_806D7174, 0x2B9, DefeatDemo_Update_rodata_80356C58);
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x02000000)) {
        CoinJObj_SetMtxDirty(jobj);
    }
}

static inline void CoinJObj_SetScaleX(CoinJObj *jobj, float x) {
    if (jobj == 0) {
        __assert(lbl_806D7174, 0x325, lbl_806D717C);
    }
    jobj->scale.x = x;
    if (!(jobj->flags & 0x02000000)) {
        CoinJObj_SetMtxDirty(jobj);
    }
}

static inline void CoinJObj_SetScaleY(CoinJObj *jobj, float y) {
    if (jobj == 0) {
        __assert(lbl_806D7174, 0x333, lbl_806D717C);
    }
    jobj->scale.y = y;
    if (!(jobj->flags & 0x02000000)) {
        CoinJObj_SetMtxDirty(jobj);
    }
}

static inline void CoinJObj_SetScaleZ(CoinJObj *jobj, float z) {
    if (jobj == 0) {
        __assert(lbl_806D7174, 0x341, lbl_806D717C);
    }
    jobj->scale.z = z;
    if (!(jobj->flags & 0x02000000)) {
        CoinJObj_SetMtxDirty(jobj);
    }
}

static inline void CoinScene3D_SetAnimFrame(clCamera *scene, float frame) {
    if (scene->animFrame < 0.0f || frame < 0.0f) {
        return;
    }
    scene->animFirst = 1;
    scene->animFrame = frame;
}

static inline void CoinScene3D_UpdateAnim(clCamera *scene) {
    if (scene->animSpeed == -1.0f) {
        return;
    }
    if (scene->animFirst) {
        scene->animFirst = 0;
    } else {
        scene->animFrame += scene->animSpeed;
    }
    HSD_CObjReqAnim(scene->cobj, scene->animFrame);
    HSD_CObjAnim(scene->cobj);
}

struct CoinShell {
    void *effect;
    int m4;
    int state;
    float t;
    float mtx[3][4];
    float alpha;
    CoinJObj *joint;
    void *ground;
    unsigned char landed;
    unsigned char pad4D[3];
    CoinVec aim;
    CoinVec vel;
    float speed;
};

struct CoinTrail {
    int t;
    float pos[3];
};

struct CoinParticle {
    int active;
    int m4;
    int timer;
    float pos[3];
    float vel[3];
    float rotY;
    float alpha;
    CoinTrail trail[20];
};

struct CoinParticleManager {
    void *vtbl;
    void *jobj;
    void *trailJobj;
    int sinIdx;
    int heightIdx;
    CoinParticle particles[6];
    int trailCount;
};

struct CoinInput {
    char pad0[4];
    unsigned char active;      /* 0x04 */
    char pad5;
    unsigned char armed;       /* 0x06 */
    char pad7;
    int notch;                 /* 0x08 */
    int idleTimer;             /* 0x0C */
    int cooldown;              /* 0x10 */
    int dir;                   /* 0x14 */
    int cmd;                   /* 0x18 */
    int lastCmd;               /* 0x1C */
    unsigned int buttons;      /* 0x20 */
    unsigned int prevButtons;  /* 0x24 */
};

static inline void CoinJObj_SetupMatrix(CoinJObj *jobj) {
    unsigned int flags;
    unsigned char dirty;

    if (jobj == 0) {
        __assert(lbl_806D7174, 0x47C, lbl_806D717C);
    }
    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D7174, 0x25D, lbl_806D717C);
        }
        flags = jobj->flags;
        dirty = 0;
        if (!(flags & 0x00800000) && (flags & 0x40)) {
            dirty = 1;
        }
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

static inline float (*CoinJObj_GetMtxPtr(CoinJObj *jobj))[4] {
    CoinJObj_SetupMatrix(jobj);
    return jobj->mtx;
}

static inline void Shell_AttachToJoint(CoinShell *self) {
    float (*jm)[4];
    float m[3][4];

    if (self->joint != 0) {
        jm = CoinJObj_GetMtxPtr(self->joint);
        PSMTXCopy(jm, self->mtx);
        PSMTXRotRad(m, 'Z', -1.5707964f);
        PSMTXConcat(self->mtx, m, self->mtx);
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(self->mtx, m, self->mtx);
        self->mtx[0][3] = 2.5f * self->mtx[0][1] + jm[0][3];
        self->mtx[1][3] = 2.5f * self->mtx[1][1] + jm[1][3];
        self->mtx[2][3] = 2.5f * self->mtx[2][1] + jm[2][3];
    }
}

#pragma push
/* Coin game update and its inline helpers. */
struct CoinCourseParams {
    int shellWait;             /* 0x00 */
    unsigned char pad4[0xC];
    unsigned char loseShellOnHit; /* 0x10 */
};
#pragma pop

/* same __vt__9clCGameKP as CoinInputPlayer, with the slot at 0x28 typed */
struct CoinUpdatePad {
    virtual void v08();
    virtual void v0C();
    virtual float Steer();
    virtual void v14();
    virtual float Accel();
    virtual float Brake();
    virtual unsigned char Pressed(int mask);
    virtual unsigned char Held(int mask);
    virtual unsigned int Buttons(int mask);
};


static inline void CoinParticleManager_Spawn(CoinParticleManager *pm, int kind, const CoinVec &pos, float angle) {
    int idx;

    if (!IsCardValid()) {
        return;
    }
    DebugPrintf(s_startCoin, kind, s_coinHpp, 0x1F2);
    if (SoundMgr_IsActive(0xAB) == 1) {
        SoundMgr_Stop(0xAB);
    }
    SoundMgr_PlaySE(0xAB);
    idx = 0;
    for (int i = 0; i < 6; i++) {
        if (pm->particles[i].active == 0) {
            idx = i;
            break;
        }
    }
    pm->particles[idx].active = 1;
    pm->particles[idx].timer = 0;
    pm->particles[idx].alpha = 0.0f;
    pm->particles[idx].rotY = 0.0f;
    pm->particles[idx].pos[0] = pos.x;
    pm->particles[idx].pos[1] = pos.y;
    pm->particles[idx].pos[2] = pos.z;
    pm->particles[idx].vel[0] = 3.0f * Cosf_LUT_Wrap(angle);
    pm->particles[idx].vel[1] = 3.0f;
    pm->particles[idx].vel[2] = 3.0f * Sinf_LUT_Wrap(angle);
    switch (kind) {
    case 0:
        pm->particles[idx].vel[0] *= 0.9f;
        pm->particles[idx].vel[2] *= 0.9f;
        break;
    case 1:
        pm->particles[idx].vel[0] *= 1.45f;
        pm->particles[idx].vel[2] *= 1.45f;
        pm->particles[idx].vel[1] *= 0.73f;
        break;
    case 2:
        pm->particles[idx].vel[0] *= 0.9f;
        pm->particles[idx].vel[2] *= 0.9f;
        pm->particles[idx].vel[1] *= 1.4f;
        pm->trailCount = 10;
        break;
    }
}

static inline unsigned char CoinShell_IsReady(CoinShell *shell) {
    if (shell->state == 3 && shell->t >= 60.0f) return 1;
    return 0;
}

static inline unsigned char CoinShell_IsFlying(CoinShell *shell) {
    if (shell->state == 4) return 1;
    return 0;
}

static inline int CoinHitIsNear(int hit) {
    unsigned char near = 1;
    if (!(hit == 0 || hit == 1)) near = 0;
    return near != 0;
}

/* Copy the SDK vector as an aggregate, preserving its component bits. */
#pragma cplusplus off
static inline void CoinVec_Copy(struct CoinVec *dst, const struct CoinVec *src) {
    *dst = *src;
}
#pragma cplusplus on

static inline void CoinShell_Aim(CoinShell *ss, const float *target) {
    ss->aim.x = target[0];
    ss->aim.y = target[1];
    ss->aim.z = target[2];
    PosCache_SetPosition(ss->effect, &ss->aim);
}

static inline void CoinShell_UpdateAim(CoinShell *ss, const float *target) {
    if (ss->state == 3) CoinShell_Aim(ss, target);
}

static inline void CoinShell_Arm(CoinShell *ss, const float *target) {
    if (ss->state == 2) {
        CoinShell_Aim(ss, target);
        MarkerHandle_Arm(ss->effect);
        ss->state = 3;
        ss->t = 0.0f;
        ss->alpha = 0.0f;
        Shell_AttachToJoint(ss);
    }
}

static inline unsigned char KoopaFireball_HitsPlayer(KoopaFireball *fb, const CoinVec &pos) {
    CoinVec d;
    float dy;
    for (int i = 0; i < 64; i++) {
        if (fb->flames[i].life < 0.0f) continue;
        Vec3_Subtract((CoinVec *)&pos, &fb->flames[i].pos, &d);
        d.y = 0.0f;
        if (!(PSVECSquareMag(&d) < 400.0f)) continue;
        dy = pos.y - d.y;
        if (dy < 0.0f) dy = -dy;
        if (dy < 5.0f) return 1;
    }
    return 0;
}

static inline void CoinShell_EndFlight(CoinShell *ss) {
    if (ss->state == 4) {
        ss->state = 5;
        ss->t = 0.0f;
        ss->alpha = 1.0f;
        SoundMgr_PlaySE(0xC9);
    }
}

static inline void CoinShell_LaunchFromJoint(CoinShell *ss) {
    float m[3][4];
    CoinJObj *j = ss->joint;
    if (j != 0) {
        CoinJObj_SetupMatrix(j);
        PSMTXRotRad(ss->mtx, 'Y', 3.1415927f);
        PSMTXScale(m, 1.0f, 1.0f, 1.0f);
        PSMTXConcat(ss->mtx, m, ss->mtx);
        ss->mtx[0][3] = 2.5f * ss->mtx[0][1] + j->mtx[0][3];
        ss->mtx[1][3] = 2.5f * ss->mtx[1][1] + j->mtx[1][3];
        ss->mtx[2][3] = 2.5f * ss->mtx[2][1] + j->mtx[2][3];
        ss->vel.x = ss->aim.x - ss->mtx[0][3];
        ss->vel.y = ss->aim.y - ss->mtx[1][3];
        ss->vel.z = ss->aim.z - ss->mtx[2][3];
        Vec3_Normalize(&ss->vel, &ss->vel);
    }
}

static inline void CoinShell_Launch(CoinShell *ss) {
    if (CoinShell_IsReady(ss)) {
        MarkerHandle_Reset(ss->effect);
        ss->state = 4;
        ss->t = 0.0f;
        ss->alpha = 1.0f;
        ss->landed = 0;
        CoinShell_LaunchFromJoint(ss);
    }
}

static inline float CoinQuantize(float v) {
    return (float)(int)(10000.0f * v) / 10000.0f;
}

#define self ((CGameCoin *)this)
int clCGameKP::Update() { /* 0x8012C538 size:0x2164 */
    void *bus;
    CoinUpdatePad *pad;
    CoinShell *ss;
    CoinVec pos;
    CoinVec side;
    CoinVec fwd;
    CoinVec eye;
    CoinVec at;
    CoinVec shellPos;
    CoinVec coinPos;
    CoinVec eye2;
    CoinVec at2;
    float tmp[3][4];
    float spawnMtx[3][4];
    float steer;
    float accel;
    float brake;
    float steer2;
    unsigned char busy;
    unsigned char hitFlame;
    int hit;
    int n;
    int coins;
    int *divisor;
    int dir;
    KoopaFireball *fb;
    CGameCoin *me = self; /* the kart matrix is reached through a copy of
                           * this, which keeps its address from being
                           * computed once for the whole function */

    if (!self->active) {
        self->active = 1;
    }
    if (!IsRaceStarted()) {
        if (self->m7D == 0) {
            SoundMgr_Play(0x33);
            self->m7D = 1;
        }
    } else if (self->m7D == 1) {
        ClSound_FadeOut(0x33, 1);
        self->m7D = 0;
    }
    {
        CoinInput *input = (CoinInput *)g_pInputState;
        CGameCoin_ProcessInput(SINGLETON_INSTANCE(input));
    }
    ItemObjectManager_PerFrameUpdate(GetRaceContextPtr());
    pad = (CoinUpdatePad *)InputMgr_GetPlayer(GetInputManager(), 0);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 370.0f;

    if (self->demoMode == 0) {
        steer = pad->Steer();
        bus = self->driver->itemBus;
        ItemEffectBus_SnapshotAndFullReset(bus);
        if (IsRaceStarted()) {
            busy = 0;
            if (self->update.jumpT >= 0.0f || self->update.hitT >= 0.0f || self->update.lane != self->update.laneTarget) {
                busy = 1;
            }
            brake = pad->Brake();
            accel = pad->Accel();
            steer2 = pad->Steer();
            InputCmd_PushSample(self->input, 0, CoinQuantize(steer2), CoinQuantize(accel), CoinQuantize(brake));
            InputCmd_TickAndDetectAndClear(self->input);
            Shell_UpdateState((CoinShell *)self->shellSet);

            struct ShellUpdate {
                CoinShell *active;
                int particleKind;
            } shell;
            shell.active = (CoinShell *)self->shellSet;
            switch (shell.active->state) {
            case 0:
                if (self->update.shellWait > 0) {
                    self->update.shellWait--;
                } else if (shell.active->state == 0) {
                    shell.active->state = 1;
                    shell.active->t = 0.0f;
                    shell.active->alpha = 1.0f;
                    PSMTXRotRad(shell.active->mtx, 'Y', -1.5707964f);
                    PSMTXScale(spawnMtx, 0.8f, 0.8f, 0.8f);
                    PSMTXConcat(shell.active->mtx, spawnMtx, shell.active->mtx);
                    shell.active->mtx[0][3] = s_shellStart[0];
                    shell.active->mtx[1][3] = 50.0f + s_shellStart[1];
                    shell.active->mtx[2][3] = s_shellStart[2];
                }
                break;
            case 1:
                if (shell.active->mtx[1][3] < 12.0f + self->kartMtx[1][3]) {
                    if (shell.active->state == 1) {
                        shell.active->state = 2;
                        shell.active->t = 0.0f;
                        shell.active->alpha = 0.0f;
                    }
                }
                break;
            case 2:
                if (KartPreview_AnimHoldShell(self->m48)) {
                    CoinShell_Arm((CoinShell *)self->shellSet, s_laneTargets + self->update.laneTarget * 3);
                    self->update.shellWait = self->update.course->shellWait;
                    SetRumbleOutput(0, 1);
                    SetRumbleOutput(1, 1);
                }
                break;
            case 3:
                if (!busy) {
                    if (CoinShell_IsReady(shell.active)
                        && Input_IsItemButtonPressed(pad->Buttons(0xE3FF))
                        && KartPreview_AnimThrowShell(self->m48)) {
                        SetRumbleOutput(0, 0);
                        SetRumbleOutput(1, 0);
                        SetRumbleMode(0, 4, 0x1E);
                        SoundMgr_PlaySE(0x68);
                        CoinShell_Launch((CoinShell *)self->shellSet);
                        busy = 1;
                    }
                }
                break;
            case 4:
                shellPos.x = shell.active->mtx[0][3];
                shellPos.y = shell.active->mtx[1][3];
                shellPos.z = shell.active->mtx[2][3];
                hit = DebrisBurst_TriggerNear(self->m70, &shellPos, 5.0f);
                if (hit >= 0) {
                    ss = (CoinShell *)self->shellSet;
                    if (ss->state == 4) {
                        ss->state = 5;
                        ss->t = 0.0f;
                        ss->alpha = 1.0f;
                        SoundMgr_PlaySE(0xC9);
                    }
                    if (hit == 0 || hit == 3) {
                        self->koopa->reqState = 2;
                    }
                    if (hit == 1 || hit == 2) {
                        self->koopa->reqState = 3;
                    }
                    SoundObj_PlaySE(self->audio, 0xB);
                    KartPreview_AnimShellHit(self->m48);
                    if (DebrisBurst_CountActive(self->m70) < 4) {
                        DebugPrintf(s_hitNo, hit);
                        shell.particleKind = CoinHitIsNear(hit);
                        CoinParticleManager_Spawn((CoinParticleManager *)self->particles, shell.particleKind, shellPos, 30.0f);
                        CoinParticleManager_Spawn((CoinParticleManager *)self->particles, shell.particleKind, shellPos, 0.0f);
                        CoinParticleManager_Spawn((CoinParticleManager *)self->particles, shell.particleKind, shellPos, -30.0f);
                    }
                }
                break;
            }

            if (!busy && InputCmd_GetDetectedFlag(self->input)) {
                self->update.jumpT = 0.0f;
                TornadoEffect_SetFlagC0(self->effects);
                SoundObj_PlaySE_Direct(self->audio, 0x56);
                KartPreview_AnimJump(self->m48);
                busy = 1;
            }
            if (!busy) {
                CoinInput *laneInput = (CoinInput *)g_pInputState;
                if (SINGLETON_INSTANCE(laneInput) != 0) {
                    dir = SINGLETON_INSTANCE(laneInput)->dir;
                    if (dir == 1) {
                        if (self->update.lane < 4) {
                            self->update.laneTarget = self->update.lane + 1;
                            self->update.laneT = 0.0f;
                        }
                    } else if (dir == -1) {
                        if (self->update.lane > 0) {
                            self->update.laneTarget = self->update.lane - 1;
                            self->update.laneT = 0.0f;
                        }
                    }
                    if (self->update.lane != self->update.laneTarget) {
                        CoinShell_UpdateAim((CoinShell *)self->shellSet, s_laneTargets + self->update.laneTarget * 3);
                        TornadoEffect_SetFlagC0(self->effects);
                        SoundObj_PlaySE_Direct(self->audio, 0x56);
                        KartPreview_AnimJump(self->m48);
                    }
                }
            }
        }

        if (self->update.jumpT >= 0.0f && self->demoMode == 0) {
            self->update.jumpT += 1.0f;
            if (self->update.jumpT < 30.0f) {
                pos.y += 10.0f * LUT_Sin12Bit(6.0f * self->update.jumpT);
            }
            if (30.0f == self->update.jumpT) {
                TornadoEffect_ClearFlagC0AndSetC4(self->effects, 0.5f);
                SoundObj_PlaySE_Direct(self->audio, 0x57);
            } else if (self->update.jumpT > 35.0f) {
                self->update.jumpT = -1.0f;
            }
        }
        if (self->update.lane != self->update.laneTarget) {
            self->update.laneT += 1.0f;
            if (self->update.laneT < 15.0f) {
                self->update.yaw = s_laneYaw[self->update.lane]
                    + self->update.laneT * (s_laneYaw[self->update.laneTarget] - s_laneYaw[self->update.lane]) / 15.0f;
                pos.y += 5.0f * LUT_Sin12Bit(12.0f * self->update.laneT);
            } else {
                self->update.yaw = s_laneYaw[self->update.laneTarget];
            }
            if (15.0f == self->update.laneT) {
                TornadoEffect_ClearFlagC0AndSetC4(self->effects, 0.2f);
                SoundObj_PlaySE_Direct(self->audio, 0x57);
            } else if (self->update.laneT > 20.0f) {
                self->update.lane = self->update.laneTarget;
            }
        }

        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(tmp, 'Y', 0.017453292f * (180.0f + self->update.yaw));
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        PSMTXTrans(tmp, pos.x, pos.y, pos.z);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);

        BossKoopa_UpdateAnim(self->koopa);
        fb = self->koopa->fireball;
        hitFlame = KoopaFireball_HitsPlayer(fb, pos);
        if (hitFlame) {
            ss = (CoinShell *)self->shellSet;
            if (ss->state == 3 && self->update.course->loseShellOnHit) {
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
                ss = (CoinShell *)self->shellSet;
                if (ss->state == 3) {
                    ss->state = 6;
                    ss->t = 0.0f;
                    MarkerHandle_Reset(ss->effect);
                }
                KartPreview_AnimDropShell(self->m48);
            }
            ss = (CoinShell *)self->shellSet;
            if (CoinShell_IsFlying(ss)) {
                CoinShell_EndFlight(ss);
            }
            ItemEffectBus_ApplyItemEventSet(self->driver->itemBus, 0x5F, 1);
            TornadoEffect_ApplyItemVisual_Secondary(self->effects, 0x5F, 1);
            SoundObj_PlaySE(self->audio, 0xC);
            KartPreview_AnimFireballHit(self->m48);
            self->update.hitT = 0.0f;
        }
        if (self->update.hitT >= 0.0f) {
            float hitT = self->update.hitT;
            hitT += 1.0f;
            self->update.hitT = hitT;
            if (hitT > 60.0f) {
                ItemEffectBus_ApplyItemEventClear(self->driver->itemBus, 0x5F);
                TornadoEffect_ApplyItemVisual_Primary(self->effects, 0x5F);
                self->update.hitT = -1.0f;
            }
        }
        RenderObj_ItemStateMachine_Timed(self->driver, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(self->effects, GetDisplayBufferIndex());
        SoundVolumePan_Update(self->audio);
        KartPreview_Update(self->m48, -steer);
        ItemEffectBus_TickTornadoCooldown(self->driver->itemBus);

        at.x = eye.x = 0.0f;
        at.y = eye.y = 0.0f;
        at.z = eye.z = 370.0f;
        side.x = self->kartMtx[0][1];
        side.y = self->kartMtx[1][1];
        side.z = self->kartMtx[2][1];
        fwd.x = self->kartMtx[0][2];
        fwd.y = self->kartMtx[1][2];
        fwd.z = self->kartMtx[2][2];
        Vec3_Normalize(&side, &side);
        Vec3_Normalize(&fwd, &fwd);
        eye.x = eye.x - 40.0f * fwd.x;
        eye.y = eye.y - 40.0f * fwd.y;
        eye.z = eye.z - 40.0f * fwd.z;
        eye.y += 23.0f;
        at.y += 17.3f;
        CObj_LoadIntoGX(self->scene, &eye);
        CObj_ApplyViewport(self->scene, &at);
    } else if (self->defeated == 0) {
        PSMTXScale(me->kartMtx, 1.0f, 1.0f, 1.0f);
        PSMTXRotRad(tmp, 'Y', 3.1415927f);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        PSMTXTrans(tmp, pos.x, pos.y, pos.z);
        PSMTXConcat(tmp, me->kartMtx, me->kartMtx);
        RenderObj_ItemStateMachine_Timed(self->driver, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(self->effects, GetDisplayBufferIndex());
        KartPreview_Update(self->m48, 0.0f);
        ChallengeGoalCamera_Update(self->goalCam, self->scene, self->kartMtx);
    }

    Fog_UpdateFromCourseScene3D();
    LakituStart_UpdateCountdown(self->lakitu);
    CourseEnvironment_UpdateAndCullZones_Timed(self->env);
    self->particles->Begin(); /* __vt__9clCGameKP slot 0xC: the particle manager's update */
    DebrisBurst_Update(self->m70);
    ScreenParticleLayer_Update(self->m74);
    JObjTree_TranslateTObjs(self->update.spinA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(self->update.spinB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(self->update.spinC, 0.0f, -0.002f);
    self->update.wheelAngleA += 0.00087266444f;
    if (self->update.wheelAngleA >= 6.283184f) {
        self->update.wheelAngleA -= 6.283184f;
    }
    self->update.wheelAngleB += 0.0005817763f;
    if (self->update.wheelAngleB >= 6.283184f) {
        self->update.wheelAngleB -= 6.283184f;
    }
    CoinJObj_SetRotationY(self->update.wheelA, self->update.wheelAngleA);
    CoinJObj_SetRotationY(self->update.wheelB, self->update.wheelAngleB);

    if (IsRaceStarted() && self->demoMode == 0) {
        if (DebrisBurst_AllActive(self->m70)) {
            self->demoMode = 1;
            self->defeated = 1;
            SetRumbleOutput(0, 0);
            SetRumbleOutput(1, 0);
        } else if (g_raceTimeRemaining >= 0.0f) {
            g_raceTimeRemaining -= 0.016666668f;
            if (g_raceTimeRemaining < 0.0f) {
                g_raceTimeRemaining = 0.0f;
                self->demoMode = 1;
                SetRumbleOutput(0, 0);
                SetRumbleOutput(1, 0);
            }
        }
    }
    HudManager_SetSpeed(self->hud, g_raceTimeRemaining);
    HUD_FrameUpdate(self->hud);
    {
        CoinVObj *transition = lbl_806D109C;
        TransitionEffect_Tick(SINGLETON_INSTANCE(transition));
    }

    if (self->demoMode != 0) {
        if (self->update.demoFrame == 0) {
            coins = 0;
            n = DebrisBurst_CountActive(self->m70);
            divisor = NokoNokoChallenge_GetCoinDivisor();
            if (divisor != 0) {
                if (n > 0 && n <= 4) {
                    coins = divisor[n - 1];
                } else {
                    coins = 0;
                }
                SetCoinCount(coins);
            }
            if (self->defeated) {
                self->koopa->reqState = 4;
                if (SoundMgr_IsActive(0x37) == 1) {
                    SoundMgr_Stop(0x37);
                }
                HudManager_ShowChallengeResult(self->hud, 1, NokoNokoChallenge_CalcResultText(self, 1, 0), DebrisBurst_CountActive(self->m70));
                SetCourseScene3D(self->defeatDemo->scene);
                g_raceEnded = 1;
                g_lakituStartAnimDone = 0;
            } else {
                self->koopa->reqState = 4;
                if (SoundMgr_IsActive(0x37) == 1) {
                    SoundMgr_Stop(0x37);
                }
                KartPreview_StartPose(self->m48);
                HudManager_ShowChallengeResult(self->hud, 0, NokoNokoChallenge_CalcResultText(self, 0, 0), DebrisBurst_CountActive(self->m70));
                Object_SetByte10_Return1(self->scene, 1);
                WeatherSystem_OnFinish(0);
                g_lakituStartAnimDone = 0;
            }
            NokoNokoChallenge_SaveResult(self, coins, self->defeated);
        } else if (self->defeated) {
            DefeatDemo_Update(self->defeatDemo);
        }
        self->update.demoFrame++;
        if (self->update.demoFrame == 200 && self->defeated == 1) {
            CObj_ApplyScissor(self->defeatDemo->scene, &coinPos);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, 10.0f);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, 25.0f);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, 50.0f);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, -10.0f);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, -25.0f);
            CoinParticleManager_Spawn((CoinParticleManager *)self->particles, 2, coinPos, -50.0f);
        }
        if (HudManager_ResultOverlayDone(self->hud)) {
            return NokoNokoChallenge_TransitionToResult(self);
        }
    } else {
        CObj_LoadProjMatrix(self->scene, &eye);
        CObj_ApplyScissor(self->scene, &at);
        ItemObjectManager_Update();
        CoinVec_Copy(&at2, &at);
        CoinVec_Copy(&eye2, &eye);
        VfxSlotMgr_Update(&eye2, &at2);
    }
    if (g_weatherSystem != 0) {
        WeatherSystem_Update(g_weatherSystem);
    }
    RumbleUpdate();
    return -2;
}
#undef self

extern "C" void DefeatDemo_Update(DefeatDemo *self) { /* 0x8012E69C size:0x5A8 */
    float s;

    if (self->first == 1) {
        self->first = 0;
    } else {
        self->frame += 1.0f;
        if (self->frame >= 270.0f) {
            self->frame = 269.0f;
        }
    }
    if (self->frame == 180.0f && g_characterId != 4) {
        SoundMgr_Play(0x13B);
    }
    CoinScene3D_SetAnimFrame(self->scene, self->frame);
    CoinScene3D_UpdateAnim(self->scene);
    Object_SetField8_AndDirty(self->body, self->frame);
    clNormal3D_Exec(self->body);
    Object_SetField8_AndDirty(self->hand, self->frame);
    clNormal3D_Exec(self->hand);
    Object_SetField8_AndDirty(self->effect, self->frame);
    clNormal3D_Exec(self->effect);
    JObjTree_TranslateTObjs(self->spinA, 0.0f, 0.002f);
    JObjTree_TranslateTObjs(self->spinB, 0.0f, -0.002f);
    JObjTree_TranslateTObjs(self->spinC, 0.0f, -0.002f);
    self->wheelAngleA += 0.00087266444f;
    if (self->wheelAngleA >= 6.283184f) {
        self->wheelAngleA -= 6.283184f;
    }
    self->wheelAngleB += 0.0005817763f;
    if (self->wheelAngleB >= 6.283184f) {
        self->wheelAngleB -= 6.283184f;
    }
    CoinJObj_SetRotationY(self->wheelA, self->wheelAngleA);
    CoinJObj_SetRotationY(self->wheelB, self->wheelAngleB);
    if (self->frame < 192.0f || self->frame > 230.0f) {
        HSD_JObjSetFlagsAll(self->flash, 0x10);
    } else {
        HSD_JObjClearFlagsAll(self->flash, 0x10);
        s = Saturate_Double((self->frame - 192.0f) / 3.0f, 0.0f, 1.0f);
        CoinJObj_SetScaleX(self->flash, 0.5f * s + 0.5f);
        CoinJObj_SetScaleZ(self->flash, 0.5f * s + 0.5f);
        if (self->frame < 198.0f) {
            CoinJObj_SetScaleY(self->flash, 8.0f * Saturate_Double((self->frame - 192.0f) / 6.0f, 0.0f, 1.0f) + 1.0f);
        } else {
            CoinJObj_SetScaleY(self->flash, 9.0f - 8.8f * Saturate_Double((self->frame - 198.0f) / 32.0f, 0.0f, 1.0f));
        }
    }
}

static inline void KoopaFireball_SetActive(KoopaFireball *fb, unsigned char on) {
    if (fb->active != on) {
        fb->active = on;
        if (fb->active) {
            fb->cooldown = 0;
            fb->first = 1;
        }
    }
}

static inline float BossKoopa_Rand64(BossKoopa *self) {
    if (self->waitRndIdx >= 64) {
        self->waitRndIdx = 0;
    }
    return lbl_80495994[self->waitRndIdx++];
}

static inline float BossKoopa_Rand48(BossKoopa *self) {
    if (self->attackRndIdx >= 48) {
        self->attackRndIdx = 0;
    }
    return lbl_80495A94[self->attackRndIdx++];
}

extern "C" void BossKoopa_UpdateAnim(BossKoopa *self) { /* 0x8012EC44 size:0x438 */
    float r;
    float t;

    if (self->state != self->reqState) {
        self->state = self->reqState;
        self->frame = 0.0f;
        self->justChanged = 1;
        self->timer = 0.0f;
        if (self->state == 0) {
            self->wait = (int)((self->waitMax - self->waitMin) * BossKoopa_Rand64(self) + self->waitMin);
        }
    }
    if (self->state == 4) {
        return;
    }
    if (self->justChanged) {
        self->justChanged = 0;
    } else {
        self->timer += 1.0f;
    }
    switch (self->state) {
    case 0:
        if (self->timer >= 60.0f) {
            self->timer = 0.0f;
        }
        self->frame = self->timer;
        if (IsRaceStarted()) {
            if (self->wait > 0) {
                self->wait--;
            } else {
                self->reqState = 1;
                r = BossKoopa_Rand48(self);
                if (r < 0.5f) {
                    self->attack = 0;
                } else if (r < 0.75f) {
                    self->attack = 1;
                } else {
                    self->attack = 2;
                }
            }
        }
        break;
    case 1:
        switch (self->attack) {
        case 0:
            self->frame = self->timer;
            if (self->timer > 198.0f) {
                self->reqState = 0;
            }
            break;
        case 1:
            self->frame = 1.2f * self->timer;
            if (self->timer > 165.0f) {
                self->reqState = 0;
            }
            break;
        case 2:
            t = self->timer;
            if (t < 60.0f) {
                self->frame = t;
            } else {
                self->frame = 0.75f * (t - 60.0f) + 60.0f;
            }
            if (self->timer > 244.0f) {
                self->reqState = 0;
            }
            break;
        case 3:
            t = self->timer;
            if (t <= 150.0f) {
                self->frame = t;
            } else if (t <= 200.0f) {
                self->frame = 150.0f - (t - 150.0f);
            } else {
                self->frame = t - 100.0f;
            }
            if (self->timer > 298.0f) {
                self->reqState = 0;
            }
            break;
        }
        break;
    case 2:
    case 3:
        self->frame = self->timer;
        if (self->timer >= 69.0f) {
            self->reqState = 1;
            self->attack = 3;
        }
        break;
    }
    Object_SetField8_AndDirty(self->anims[self->state], self->frame);
    clNormal3D_Exec(self->anims[self->state]);
    if (self->state == 1 && self->frame >= 60.0f && self->frame <= 150.0f) {
        KoopaFireball_SetActive(self->fireball, 1);
        if (!SoundMgr_IsActive(0x37)) {
            SoundMgr_PlaySE(0x37);
        }
    } else {
        KoopaFireball_SetActive(self->fireball, 0);
        if (SoundMgr_IsActive(0x37) == 1) {
            SoundMgr_Stop(0x37);
        }
    }
    KoopaFireball_Update(self->fireball);
}

static inline float KoopaFireball_Rand64(KoopaFireball *self) {
    if (self->rnd64 >= 64) {
        self->rnd64 = 0;
    }
    return lbl_80495994[self->rnd64++];
}

static inline float KoopaFireball_Rand48(KoopaFireball *self) {
    if (self->rnd48 >= 48) {
        self->rnd48 = 0;
    }
    return lbl_80495A94[self->rnd48++];
}

extern "C" void KoopaFireball_Update(KoopaFireball *self) { /* 0x8012F07C size:0x3E0 */
    float (*mtx)[4];
    int i;
    float m[3][4];
    CoinVec d;
    float dot;

    if (self->jobj == 0) {
        return;
    }
    if (self->cooldown != 0) {
        self->cooldown--;
    }
    if (self->active) {
        mtx = CoinJObj_GetMtxPtr(self->jobj);
        for (i = 0; i < 64; i++) {
            if (self->flames[i].life < 0.0f) {
                self->flames[i].pos.x = mtx[0][3];
                self->flames[i].pos.y = mtx[1][3];
                self->flames[i].pos.z = mtx[2][3];
                self->flames[i].vel.x = mtx[0][2];
                self->flames[i].vel.y = mtx[1][2];
                self->flames[i].vel.z = mtx[2][2];
                PSMTXRotRad(m, 'X', 0.017453292f * self->angle);
                PSMTXMultVec(m, &self->flames[i].vel, &self->flames[i].vel);
                self->flames[i].scale = KoopaFireball_Update_data_806CF57C * KoopaFireball_Rand64(self) + KoopaFireball_Update_data_806CF578;
                self->flames[i].grow = KoopaFireball_Update_data_806CF588 * KoopaFireball_Rand48(self) + KoopaFireball_Update_data_806CF584;
                self->flames[i].alpha = 1.0f - 0.2f * KoopaFireball_Rand48(self);
                if (self->cooldown != 0) {
                    self->flames[i].alpha *= 0.5f;
                }
                self->flames[i].life = 0.0f;
                if (self->cooldown == 0) {
                    if (self->first) {
                        self->cooldown = KoopaFireball_Update_bss_806D1510;
                        self->first = 0;
                        self->dir.x = mtx[0][2];
                        self->dir.y = mtx[1][2];
                        self->dir.z = mtx[2][2];
                        Vec3_Normalize(&self->dir, &self->dir);
                    } else {
                        d.x = mtx[0][2];
                        d.y = mtx[1][2];
                        d.z = mtx[2][2];
                        Vec3_Normalize(&d, &d);
                        dot = Vec3_Dot(&d, &self->dir);
                        if (dot < 0.0f) {
                            dot = -dot;
                        }
                        if (dot > 0.999f) {
                            self->cooldown = KoopaFireball_Update_bss_806D1510;
                        } else {
                            self->cooldown = 0;
                        }
                        self->dir.x = d.x;
                        self->dir.y = d.y;
                        self->dir.z = d.z;
                    }
                }
                break;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        if (self->flames[i].life >= 0.0f) {
            self->flames[i].pos.x += self->flames[i].vel.x * KoopaFireball_Update_data_806CF580;
            self->flames[i].pos.y += self->flames[i].vel.y * KoopaFireball_Update_data_806CF580;
            self->flames[i].pos.z += self->flames[i].vel.z * KoopaFireball_Update_data_806CF580;
            if (self->flames[i].vel.y < 0.5f) {
                self->flames[i].vel.y += 0.01f;
                if (self->flames[i].vel.y > 0.5f) {
                    self->flames[i].vel.y = 0.5f;
                }
            }
            self->flames[i].scale += self->flames[i].grow;
            if ((self->flames[i].life += 1.0f) >= 64.0f) {
                self->flames[i].life = -1.0f;
            }
        }
    }
}

static inline void Shell_UpdateRolling(CoinShell *self) {
    CoinVec pos;
    float m[3][4];

    self->t += 1.0f;
    pos.x = self->mtx[0][3];
    pos.y = self->mtx[1][3];
    pos.z = self->mtx[2][3];
    PSMTXScale(m, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(self->mtx, m, self->mtx);
    PSMTXRotRad(m, 'Y', 0.5235988f);
    PSMTXConcat(self->mtx, m, self->mtx);
    pos.x = self->vel.x * self->speed + pos.x;
    pos.y = self->vel.y * self->speed + pos.y;
    pos.z = self->vel.z * self->speed + pos.z;
    self->mtx[0][3] = pos.x;
    self->mtx[1][3] = pos.y;
    self->mtx[2][3] = pos.z;
    if (!self->landed) {
        if (Contains__10ZoneVolumeFP5Vec3f(self->ground, &pos) == 1) {
            self->landed = 1;
        }
    } else if (pos.y < -110.0f || !Contains__10ZoneVolumeFP5Vec3f(self->ground, &pos)) {
        self->state = 5;
        self->t = 0.0f;
    }
}

extern "C" void Shell_UpdateState(CoinShell *self) { /* 0x8012F45C size:0x458 */
    if (self->state == 0) {
        return;
    }
    switch (self->state) {
    case 3:
        Shell_AttachToJoint(self);
        if (self->t < 60.0f) {
            self->t += 1.0f;
            self->alpha = Saturate_Double(self->t / 60.0f, 0.0f, 1.0f);
        }
        break;
    case 1:
        self->mtx[1][3] -= 0.2f;
        break;
    case 4:
        Shell_UpdateRolling(self);
        break;
    case 5:
        if (self->t < 30.0f) {
            self->t += 1.0f;
            self->alpha = -self->alpha * (self->t / 30.0f) + self->alpha;
        } else {
            self->state = 0;
            self->t = 0.0f;
            self->alpha = 0.0f;
        }
        break;
    case 6:
        if (self->t < 30.0f) {
            self->t += 1.0f;
            Shell_AttachToJoint(self);
            self->alpha = -self->alpha * (self->t / 30.0f) + self->alpha;
        } else {
            self->state = 0;
            self->t = 0.0f;
            self->alpha = 0.0f;
        }
        break;
    }
    HomingTarget_Update(self->effect);
}

struct CoinHsdClassInfo {
    unsigned char pad0[0x30];
    void (*release)(struct CoinHsdObj *o);
    void (*destroy)(struct CoinHsdObj *o);
};

struct CoinHsdObj {
    CoinHsdClassInfo *info;
    unsigned short ref;
};

static inline int CoinHsdObj_RefDec(CoinHsdObj *o) {
    int ret = o->ref == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    return o->ref-- == 0;
}

static inline void CoinHsdObj_Unref(CoinHsdObj *o) {
    if (o == 0) {
        return;
    }
    if (CoinHsdObj_RefDec(o)) {
        if (o != 0) {
            o->info->release(o);
            o->info->destroy(o);
        }
    }
}

static inline void CoinShellSet_Delete(CoinShellSet *set) {
    if (set != 0) {
        __dt__12EffectHandleFv(set->model, 1);
        Object_DtorWithGXSync(set->jobj, 1);
        ZoneList_dtor(set->shells, 1);
        MemoryManager_TimedFree(set);
    }
}

static inline void KoopaFireball_Delete(KoopaFireball *fireball) {
    if (fireball != 0) {
        Object_DtorWithGXSync(fireball->model, 1);
        MemoryManager_TimedFree(fireball);
    }
}

static inline void BossKoopa_Delete(BossKoopa *koopa) {
    int i;

    if (koopa != 0) {
        KoopaFireball_Delete(koopa->fireball);
        for (i = 0; i < 4; i++) {
            Object_DtorWithGXSync(koopa->anims[i], 1);
        }
        if (SoundMgr_IsActive(0x37) == 1) {
            SoundMgr_Stop(0x37);
        }
        MemoryManager_TimedFree(koopa);
    }
}

static inline void DefeatDemo_Delete(DefeatDemo *demo) {
    if (demo != 0) {
        Object_DtorWithGXSync(demo->body, 1);
        Object_DtorWithGXSync(demo->hand, 1);
        Object_DtorWithGXSync(demo->effect, 1);
        delete demo->scene;
        MemoryManager_TimedFree(demo);
    }
}


#include "game/types/InputState.h"
static inline InputState *input_state(void)
{
    if (g_pInputState == 0) {
        return 0;
    }
    return g_pInputState;
}
static inline void CreateInputState(void)
{
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        p->__vt__9clCGameKP = lbl_803FDF28;
        g_pInputState = p;
        p->__vt__9clCGameKP = lbl_803FDF40;
        p->enabled = 0;
        p->flag5 = 1;
        p->flag6 = 1;
        p->words08[0] = 0;
        p->words08[1] = 0;
        p->words08[2] = 0;
        p->dir = 0;
        p->held = 0;
        p->edge = 0;
        p->words20[0] = 0;
        p->words20[1] = 0;
    }
}

#include "game/types/InputManager.h"
struct InputCmd { char data[0x30]; InputCmd(int frames); };
struct PlayerDriver : KartDriver {
    PlayerDriver(int chara, void *start) : KartDriver(GetDisplayBufferIndex(), chara, start, 0, 0, 0) {}
};
struct TornadoEffect {
    char data[0x154];
    TornadoEffect(int a, KartDriver *drv, float x, float y, int chara, int b, float z);
};
struct KartAudioChannel { char data[0x38]; KartAudioChannel(int chara, int a, int b, int c, int d); };
struct KPRival {
    char pad0[0x164];
    int x164;
    KPRival(int chara, void *start);
};
#include "game/types/LakituStart.h"
#include "game/types/Scene3D.h"
#include "game/types/ChallengeGoalCamera.h"
#include "game/types/HUD.h"
#include "game/types/WeatherSystem.h"
struct KPShellPath { char data[0x20]; KPShellPath(); };
struct KPShellTrack { int data; KPShellTrack(const void *path, int arg); };
struct KPUnk70 { char data[0x10]; KPUnk70(); };
struct KPUnk74 { char data[0x898]; KPUnk74(); };


inline clCGameCoinBase::clCGameCoinBase(const char *modelFile, const char *trailFile, int trails) {
    xC = 0;
    x10 = 0;
    trailCount = trails;
    model = new clNormal3D(modelFile, 1);
    clNormal3D_SetFlags(model, 0x40000000, 0);
    trailModel = new clNormal3D(trailFile, 1);
    HSD_JObjSetFlags(Archive_GetRootJObj(trailModel), 0x200);
    for (int i = 0; i < 6; i++) {
        shots[i].active = 0;
        shots[i].timer = 0;
        shots[i].rot = lbl_806D7150;
        shots[i].alpha = lbl_806D7150;
        shots[i].x4 = 0;
        shots[i].pos.Zero();
        shots[i].vel.Zero();
        for (int j = 0; j < 20; j++) {
            shots[i].trail[j].age = -1;
        }
    }
    if (trailCount >= 20) {
        trailCount = 19;
    }
}

inline clCGameCoinBase::~clCGameCoinBase() {
    Object_DtorWithGXSync(model, 1);
    Object_DtorWithGXSync(trailModel, 1);
}

/* The coins shot out of a hit (seven trail points each). */
struct clCGameKPCoin : clCGameCoinBase {
    clCGameKPCoin(const char *modelFile, const char *trailFile) : clCGameCoinBase(modelFile, trailFile, 7) {}
    virtual ~clCGameKPCoin();
    virtual void Update();
    virtual void Draw();
};

struct KPShell {
    KPShellPath *path;
    clNormal3D *model;
    int x8;
    float xC;
    char pad10[0x30];
    float x40;
    int x44;
    KPShellTrack *track;
    unsigned char x4C;
    float x50, x54, x58;
    char pad5C[0xC];
    float speed;
    KPShell(int target, float spd) {
        path = 0;
        model = 0;
        x8 = 0;
        xC = lbl_806D7150;
        x40 = lbl_806D7150;
        x44 = 0;
        track = 0;
        x4C = 0;
        x50 = lbl_806D7150;
        x54 = lbl_806D7150;
        x58 = lbl_806D7150;
        path = new KPShellPath;
        model = new clNormal3D(s_shellFile, 1);
        clNormal3D_SetFlags(model, 0x40000000, 0);
        x44 = target;
        speed = spd;
        track = new KPShellTrack(s_shellPathData, 1);
    }
};

struct KPCourseData {
    int x0;
    float speed;
    int x8;
    int xC;
};

clCGameKP::clCGameKP() {
    float x, y, z;

    CGameCoin_InitFields((CGameCoinFields *)this);
    DrawManager_GetOrCreate();
    SetResourceLoadingFlag(0);
    DMAChannelManager_Init();
    TransitionEffect_GetOrCreate();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    env = new InputManager;
    x60 = 0;
    x64 = 0;
    g_raceCamera = 0;
    ProcessSystemTick(0);
    cmd = new InputCmd(0x3C);
    RankingTable_Init(GetRaceContextPtr());
    lbl_806D12BC = 0;
    SoundDriver_GetOrCreate(0);
    GetStartPosition(0, &x, &y, &z);
    driver = new PlayerDriver(g_characterId, start);
    driver->x238 = 1;
    tornado = new TornadoEffect(1, driver, lbl_806D7150, lbl_806D7150, g_characterId, 1, lbl_806D7150);
    TireEffect_ResetSpin(tornado, lbl_806D7150, lbl_806D7140);
    TornadoEffect_SetColorPairC8CC(tornado, 1, 1);
    audio = new KartAudioChannel(g_characterId, 1, 1, 0, 0);
    KartAudioChannel_ResetSEsAndSetFlag(audio, 1);
    rival = new KPRival(g_characterId, start);
    lakitu = new LakituStart(s_lakituFile, 0, lbl_806D7150, lbl_806D7150, lbl_806D7150);
    scene = new Scene3D(*GetKartModelNameEntry(g_characterId, -1));
    goalCam = new ChallengeGoalCamera;
    ProcessSystemTick(0);
    hud = new HUD(0);
    HUD_RegisterOverlay(hud, 6, 0);
    HUD_RegisterOverlay(hud, 0x11, 0);
    HUD_RegisterOverlay(hud, 0x12, 0);
    HUD_RegisterOverlay(hud, 0xE, 0);
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(scene);
    g_raceEnded = 0;
    g_raceTimeRemaining = MiniGame_GetTimerValue();
    PreloadEffectResources(5);
    PreloadEffectResources(9);
    PreloadEffectResources(0xA);
    course = (KPCourseData *)MiniGame_GetCourseData();
    if (course == 0) {
        course = (KPCourseData *)&s_defaultCourse;
    }
    shell = new KPShell(rival->x164, course->speed);
    koopa = new BossKoopa(course->x8, course->xC);
    x70 = new KPUnk70;
    x74 = new KPUnk74;
    demo = new DefeatDemo;
    lavaJoint[0] = CourseEnvironment_ResolveJointInSlot0(env, s_lavaJoint1);
    lavaJoint[1] = CourseEnvironment_ResolveJointInSlot0(env, s_lavaJoint2);
    lavaJoint[2] = CourseEnvironment_ResolveJointInSlot0(env, s_lavaJoint3);
    skydome = CourseEnvironment_ResolveJointInSlot0(env, s_skydomeJoint);
    skycloud = CourseEnvironment_ResolveJointInSlot0(env, s_skycloudJoint);
    shots = new clCGameKPCoin(s_coinFile, s_kiraFile);
    if (g_weatherSystem == 0) {
        g_weatherSystem = new WeatherSystem(1);
    }
    InitRumbleController(0);
    SetResourceLoadingFlag(1);
    if (input_state() == 0) {
        CreateInputState();
    }
    StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
    StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
    {
        InputState *in = input_state();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
}

DefeatDemo::DefeatDemo() { /* 0x801303E4 size:0x2A8 */
    const char *pool = CGameCoin_8012BF5C_rodata_80356730;

    body = 0;
    hand = 0;
    effect = 0;
    scene = 0;
    frame = 0.0f;
    first = 1;
    spinA = 0;
    spinB = 0;
    spinC = 0;
    wheelA = 0;
    wheelB = 0;
    wheelAngleA = 0.0f;
    wheelAngleB = 0.0f;
    flash = 0;
    if (g_characterId == 4) {
        body = new clNormal3D(pool + 0x630, 0);
        hand = new clNormal3D(pool + 0x64C, 0);
    } else {
        body = new clNormal3D(pool + 0x630, 0);
        hand = new clNormal3D(pool + 0x664, 0);
    }
    effect = new clNormal3D(pool + 0x678, 0);
    clNormal3D_SetScale(body, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    clNormal3D_SetScale(hand, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    clNormal3D_SetScale(effect, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    scene = new clACamera(pool + 0x630);
    ((clACamera *)scene)->Start();
    spinA = ResolveJointByName(body, pool + 0x688);
    spinB = ResolveJointByName(body, pool + 0x6A4);
    spinC = ResolveJointByName(body, pool + 0x6C0);
    wheelA = ResolveJointByName(body, pool + 0x6DC);
    wheelB = ResolveJointByName(body, pool + 0x6FC);
    flash = ResolveJointByName(effect, pool + 0x71C);
}

#define OS_BUS_CLOCK (*(unsigned long *)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)
#define OSTicksToSeconds(ticks) ((ticks) / OS_TIMER_CLOCK)

BossKoopa::BossKoopa(int waitMin, int waitMax) { /* 0x8013068C size:0x3FC */
    const char *pool = CGameCoin_8012BF5C_rodata_80356730;

    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    anims[3] = 0;
    state = 0;
    reqState = 0;
    frame = 0.0f;
    justChanged = 1;
    timer = 0.0f;
    wait = 60;
    attack = 0;
    fireball = 0;
    waitRndIdx = OSTicksToSeconds(OSGetTick()) % 64;
    attackRndIdx = OSTicksToSeconds(OSGetTick()) % 48;
    this->waitMin = waitMin;
    this->waitMax = waitMax;
    fireball = new KoopaFireball(pool + 0x744);
    if (g_characterId == 4) {
        anims[0] = new clNormal3D(pool + 0x754, 0);
        anims[1] = new clNormal3D(pool + 0x770, 0);
        anims[2] = new clNormal3D(pool + 0x78C, 0);
        anims[3] = new clNormal3D(pool + 0x7AC, 0);
        fireball->jobj = ResolveJointByName(anims[1], pool + 0x7CC);
        fireball->angle = BossKoopa_Init_data_806CF574;
    } else {
        anims[0] = new clNormal3D(pool + 0x7F4, 0);
        anims[1] = new clNormal3D(pool + 0x808, 0);
        anims[2] = new clNormal3D(pool + 0x820, 0);
        anims[3] = new clNormal3D(pool + 0x838, 0);
        fireball->jobj = ResolveJointByName(anims[1], pool + 0x850);
        fireball->angle = BossKoopa_Init_data_806CF570;
    }
    clNormal3D_SetScale(anims[0], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[0], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetScale(anims[1], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[1], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetScale(anims[2], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[2], 0.0f, 15.0f, 40.0f);
    clNormal3D_SetScale(anims[3], 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetJObjPositionXYZ(anims[3], 0.0f, 15.0f, 40.0f);
}

struct CGameCoinFields {
    unsigned char pad0[0x8];
    int m8;
    int mC;
    int m10;
    int m14;
    float mtx[3][4];
    int m48;
    int m4C;
    int m50[11];
    unsigned char m7C;
    unsigned char m7D;
    unsigned char m7E;
    unsigned char m7F;
    int m80;
    int m84;
    int m88;
    int m8C;
    int m90;
    float m94;
    float m98;
    int m9C;
    float mA0;
    int mA4;
    int mA8;
    int mAC;
    int mB0;
    int mB4;
    float mB8;
    float mBC;
};

extern "C" void CGameCoin_InitFields(CGameCoinFields *self) { /* 0x80130A88 size:0xD4 */
    self->m8 = 0;
    self->mC = 0;
    self->m10 = 0;
    self->m14 = 0;
    PSMTXIdentity(self->mtx);
    self->m48 = 0;
    self->m4C = 0;
    self->m94 = -1.0f;
    self->m98 = -1.0f;
    self->m84 = 0;
    self->m9C = 0;
    self->mA0 = 0.0f;
    self->m88 = 2;
    self->m8C = 2;
    self->m50[0] = 0;
    self->m50[1] = 0;
    self->m50[2] = 0;
    self->m50[3] = 0;
    self->m50[4] = 0;
    self->m50[5] = 0;
    self->m50[6] = 0;
    self->m50[7] = 0;
    self->m50[8] = 0;
    self->m50[9] = 0;
    self->m50[10] = 0;
    self->m7C = 0;
    self->m7D = 0;
    self->m7E = 0;
    self->m7F = 0;
    self->m80 = 0;
    self->mA4 = 0;
    self->mA8 = 0;
    self->mAC = 0;
    self->mB0 = 0;
    self->mB4 = 0;
    self->mB8 = 0.0f;
    self->mBC = 0.0f;
}

#define self ((CoinParticleManager *)this)
void clCGameKPCoin::Draw() { /* 0x80130B5C size:0x1D0 */
    int i;
    int j;
    void *node;
    float t;
    float scale;

    for (i = 0; i < 6; i++) {
        if (self->particles[i].active != 0) {
            Object_SetJObjPositionVec(self->jobj, self->particles[i].pos);
            Object_SetJObjRotationY(self->jobj, 0.017453289f * self->particles[i].rotY);
            Object_SetJObjScaleXYZ(self->jobj, 1.2f, 1.2f, 1.2f);
            Object_SetColorAlphaOnly(self->jobj, self->particles[i].alpha, 0);
            Object_RenderJObjEx(self->jobj, LinkedNode_GetField10_OrFallback(self->jobj, 0), 7);
            node = LinkedNode_GetField10_OrFallback(self->jobj, 0);
            Object_RenderJObjEx(self->jobj, node == 0 ? 0 : ((CoinJObj *)node)->next, 7);
            for (j = 0; j < self->trailCount; j++) {
                t = self->particles[i].trail[j].t / 10.0f;
                scale = 2.0f - t;
                Object_SetJObjPositionVec(self->trailJobj, self->particles[i].trail[j].pos);
                Object_SetJObjScaleXYZ(self->trailJobj, scale, scale, scale);
                Object_SetColorAlphaOnly(self->trailJobj, (1.0f - t) * self->particles[i].alpha, 0);
                Object_RenderJObjTree(self->trailJobj, 7);
            }
        }
    }
}
#undef self

static inline unsigned char CoinTrail_Spawn(CoinTrail *tr, float angle, float height) {
    if (tr->t >= 0) {
        return 0;
    }
    tr->t = 0;
    angle = 360.0f * angle;
    tr->pos[0] = 5.0f * LUT_Sin12Bit(angle);
    tr->pos[1] = 10.0f * height;
    tr->pos[2] = 5.0f * LUT_CosineDeg(angle);
    return 1;
}

#define self ((CoinParticleManager *)this)
void clCGameKPCoin::Update() { /* 0x80130D2C size:0x2B0 */
    CoinTrail *trail;
    int i;
    int j;

    for (i = 0; i < 6; i++) {
        if (self->particles[i].active != 0) {
            trail = self->particles[i].trail;
            self->particles[i].pos[0] += self->particles[i].vel[0];
            self->particles[i].pos[1] += self->particles[i].vel[1];
            self->particles[i].pos[2] += self->particles[i].vel[2];
            self->particles[i].vel[1] -= 0.1f;
            self->particles[i].rotY += 5.0f;
            if (self->particles[i].rotY > 360.0f) {
                self->particles[i].rotY -= 360.0f;
            }
            self->particles[i].alpha = 1.0f - self->particles[i].timer / 100.0f;
            for (j = 0; j < self->trailCount; j++) {
                if (trail[j].t >= 0) {
                    trail[j].pos[1] -= 2.0f;
                    if (++trail[j].t > 10) {
                        trail[j].t = -1;
                    }
                }
            }
            if ((self->particles[i].timer & 3) == 0) {
                for (j = 0; j < self->trailCount; j++) {
                    if (CoinTrail_Spawn(&trail[j], lbl_80495994[self->sinIdx], lbl_80495A94[self->heightIdx]) == 1) {
                        trail[j].pos[0] += self->particles[i].pos[0];
                        trail[j].pos[1] += self->particles[i].pos[1];
                        trail[j].pos[2] += self->particles[i].pos[2];
                        break;
                    }
                }
                if (++self->sinIdx >= 64) {
                    self->sinIdx = 0;
                }
                if (++self->heightIdx >= 48) {
                    self->heightIdx = 0;
                }
            }
            if (++self->particles[i].timer >= 100) {
                self->particles[i].active = 0;
            }
        }
    }
}
#undef self

clCGameKPCoin::~clCGameKPCoin() { /* 0x80130FDC size:0x80 */
}

/* Fakematch (tools/text_order.json): the key function is defined after
 * clCGameKPCoin's members so that clCGameKP's table is queued last and
 * emitted first, ahead of clCGameKPCoin's (the target's .data order);
 * reorder_text.py moves the code back to its place after Shell_UpdateState.
 * No arrangement in source order gives both the data and the name order
 * (searched, docs/notes/rtti_classes.md). */
#define self ((CGameCoin *)this)
clCGameKP::~clCGameKP() { /* 0x8012F8B4 size:0x3A4 */
    delete self->particles;
    DestroyRumbleController();
    if (g_weatherSystem != 0) {
        WeatherSystem_Dtor(g_weatherSystem, 1);
        g_weatherSystem = 0;
    }
    SetActiveCamera(0, 0);
    SetCourseScene3D(0);
    delete self->scene;
    LakituStart_Dtor(self->lakitu, 1);
    ChallengeGoalCamera_dtor(self->goalCam, 1);
    SetPlayerCarObject(0);
    KartDriver_Dtor(self->driver, 1);
    VisualEffectHolder_Dtor(self->effects, 1);
    AudioChannel_DtorWithSeStop(self->audio, 1);
    KartPreview_dtor(self->m48, 1);
    InputCmd_Dtor(self->input, 1);
    g_raceCamera = 0;
    if (self->m60 != 0) {
        delete self->m60;
    }
    if (self->lights != 0) {
        CoinHsdObj_Unref(self->lights);
    }
    CourseEnvironment_Dtor(self->env, 1);
    fn_80254134(self->hud, 1);
    CoinShellSet_Delete(self->shellSet);
    BossKoopa_Delete(self->koopa);
    DebrisBurst_Destroy(self->m70, 1);
    __dt__7DemoVfxFv(self->m74, 1);
    DefeatDemo_Delete(self->defeatDemo);
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    RankingTable_Init(GetRaceContextPtr());
    delete g_itemBoxManager;
    g_itemBoxManager = 0;
    SceneDrawList_Reset();
    delete lbl_806D109C;
    lbl_806D109C = 0;
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
    delete g_drawManager;
    g_drawManager = 0;
}
#undef self

struct CoinInputPlayer {
    virtual void v08();
    virtual void v0C();
    virtual float Steer();
    virtual void v14();
    virtual float Accel();
    virtual float Brake();
    virtual unsigned char Pressed(int mask);
    virtual unsigned char Held(int mask);
    virtual void v28();
    virtual unsigned int Down(int mask);
};

/* Steering-wheel coin input: walks the wheel notch position one step at a
 * time towards the clamped stick position and turns notch crossings into
 * coin pulses, then latches the button command for this frame. */

static inline float CoinPcbSpeed(void)
{
    return StrPcb_GetInstance()->speed;
}

extern "C" void CGameCoin_ProcessInput(CoinInput *s)
{
    CoinInputPlayer *pl;
    int target;
    unsigned char flipped;
    int notch;
    int oldAbs;
    unsigned char moved;
    int cmd;

    if (!(CoinPcbSpeed() < *(float *)&lbl_806D7140)) {
        if (--s->idleTimer <= 0) {
            CoinStrPcb *pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                StrPcb_ResetCommands_Neutral(pcb, 0);
            }
        }
    }
    if (!s->active) {
        return;
    }
    pl = InputMgr_GetPlayer(GetInputManager(), 0);
    s->dir = 0;
    target = Clamp_Int((int)(*(float *)&lbl_806D7194 * pl->Steer()), -3, 3);
    notch = s->notch;
    moved = 0;
    flipped = 0;
    do {
        if (notch > target) {
            notch--;
        } else if (notch < target) {
            notch++;
        }
        oldAbs = abs(s->notch);
        switch (abs(notch)) {
        case 0:
            s->armed = 1;
            s->cooldown = 0;
            break;
        case 1:
        case 2:
            if (oldAbs <= 0) {
                s->armed = 1;
                s->cooldown = 0;
            } else if (oldAbs <= 2 && s->cooldown <= 0) {
                if (s->armed == 1) {
                    s->armed = 0;
                    flipped = 1;
                    s->cooldown = 40;
                } else {
                    s->cooldown = 10;
                }
                moved = 1;
            }
            break;
        case 3:
        case 4:
            if (oldAbs <= 2) {
                s->armed = 1;
                s->cooldown = 8;
            } else if (s->cooldown <= 0) {
                if (s->armed == 1) {
                    s->armed = 0;
                    flipped = 1;
                    s->cooldown = 6;
                } else {
                    s->cooldown = 6;
                }
                moved = 1;
            }
            break;
        }
        s->notch = notch;
    } while (notch != target);
    if (s->cooldown > 0) {
        s->cooldown--;
    }
    if (moved == 1) {
        if (target > 0) {
            s->dir = 1;
        } else if (target < 0) {
            s->dir = -1;
        }
    }
    if (flipped == 1) {
        s->idleTimer = 0;
        if (!(CoinPcbSpeed() < *(float *)&lbl_806D7140)) {
            CoinStrPcb *pcb;
            s->idleTimer = 2;
            pcb = StrPcb_GetInstance();
            if (pcb != 0) {
                StrPcb_ResetCommands_Zero(pcb, 0);
            }
        }
    }
    s->buttons = 0;
    cmd = 0;
    if (pl->Down(0x2000)) {
        s->buttons |= lbl_806D7268;
    }
    if (pl->Accel() > *(float *)&lbl_806D7270) {
        s->buttons |= lbl_806D726C;
    }
    if (s->buttons & ~s->prevButtons) {
        cmd = 1;
    } else if (pl->Brake() > *(float *)&lbl_806D7270) {
        cmd = 2;
    } else if (pl->Down(0x400)) {
        cmd = 3;
    }
    if (cmd == s->lastCmd) {
        s->lastCmd = cmd;
        if (cmd != 1) {
            cmd = 0;
        }
    } else {
        s->lastCmd = cmd;
    }
    s->prevButtons = s->buttons;
    s->cmd = cmd;
}
