#include "game/singleton.h"

/* sdata symbols referenced from asm */
extern unsigned char Scene_8014E0C4_data_806CF828[8];
extern unsigned char lbl_806D7F70[8];
extern unsigned char lbl_806D8134[7];
extern unsigned char lbl_806D813C[5];
/*
 * 0x8014E0C4..0x80157940: scene objects (kart/driver demo scene, menu
 * panels and their list helpers).
 */
#pragma cplusplus on

struct TextObjB {
    char pad0[0x20];
    unsigned int color;
    char pad24[0x230 - 0x24];
};

struct TextPairB {
    TextObjB top;
    TextObjB bottom;
};

struct TextPanelB {
    void *vt;
    unsigned char done;
    char pad5[3];
    void *sprite;
    TextPairB *text;
    int state;
    int timer;
    float alpha;
};


struct ResCtrl {
    int resId;
    int field4;
    int mode;
    int fieldc;
    unsigned char flag;
    char pad11[3];
    float x, y, z, width, height, field28, scaleX, scaleY;
    unsigned int colors[4];
    char pad44[0x14];
    ResCtrl();
    ~ResCtrl() {}
    inline void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    inline void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    inline void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
};

class VObjD {
public:
    virtual void v8();
    virtual ~VObjD();
    char pad4[8];
    void *robj;
    void *effect;
    float mtx[3][4];
    float pos[3];
};

class SceneCam {
public:
    virtual void _keySceneCam();
    virtual unsigned char Begin();
    virtual void End();
};

struct CreditPanel {
    void *vt;
    int f4;
    int state;
    float alpha;
    char pad10[4];
    int timer;
    int duration;
    unsigned char on;
    char pad1D[3];
    int credits;
    void *sprite;
};

struct ObjListSet;

struct CoursePanel {
    void *vt;
    int state;
    float t;
    float alpha;
    int mode;
    void *obj14;
    SceneCam *cam;
    void *lobjs;
    void *obj20;
    unsigned char active;
    char pad25[3];
    int phase;
    float phaseT;
    float blink;
    VObjD *objs[2];
    void *jobjs[2];
    unsigned char hidden[2];
    char pad46[2];
    void *obj48;
    ObjListSet *obj4C;
};


struct NamCamObj {
    unsigned char active;
    unsigned char loaded;
    char pad2[2];
    void *buf;
};

struct CamPanel {
    void *vt;
    char pad4[0xC];
    NamCamObj *cam;
    char pad14[0xC];
    void *sprA;
    void *sprB;
};

struct VfxVec;
struct GXColorB {
    unsigned char r, g, b, a;
};

struct Vec3f {
    float x, y, z;
};

struct CamVecs {
    Vec3f eye;
    Vec3f up;
    Vec3f target;
};

union WGPipe {
    unsigned char u8;
    float f32;
};

#define GXFIFO (*(volatile WGPipe *)0xCC008000)

class VObjE {
public:
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
};

struct AttractEntry {
    int f0;
    int f4;
    unsigned char on;
};

struct AttractPanel {
    void *vt;
    unsigned char done;
    char pad5[3];
    VObjE *obj;
    int idx;
    char pad10[0x18];
    float t;
    int blink;
};

struct TexFadePanel {
    void *vt;
    int state;
    float t;
    unsigned char alpha;
    char padD[7];
    char texObj[0x20];
    char tlut[0x10];
};

struct ScrollSprite {
    char pad0[0xC];
    float x;
    float y;
    char pad14[8];
    float z;
    inline void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

struct NamCamPanel {
    void *vt;
    int state;
    float t;
    float scroll;
    NamCamObj *cam;
    float alpha;
    int mode;
    unsigned char logo;
    char pad1D[3];
    struct ScrollSprite *sprA;
    struct ScrollSprite *sprB;
    float width;
};

union ColWord {
    unsigned int w;
    struct {
        unsigned int rgb : 24;
        unsigned int a : 8;
    } f;
};

struct TextObj {
    char pad0[0x20];
    unsigned int color;
    char pad24[0x230 - 0x24];
};

struct TextPair {
    TextObj top;
    TextObj bottom;
};

struct TextPanel {
    void *vt;
    unsigned char done;
    char pad5[3];
    void *sprite;
    struct TextPair *text;
    int state;
    int timer;
    float alpha;
};


class VObjC {
public:
    virtual void v8();
    virtual void vC();
};

struct DemoPanel {
    void *vt;
    int f4;
    VObjC *f8;
};

struct FadeTimer {
    void *vt;
    int state;
    float t;
    unsigned char alpha;
};

struct FadeHolder2 {
    char pad0[0x10];
    void *fade;
    float alpha;
};


struct StatusInfo {
    char pad0[0xC];
    int fC;
    int f10;
    int f14;
};

struct LNode;
struct LIter {
    LNode *n;
};

struct ListHead {
    int count;
    LNode *f4;
    LNode *head;
};

struct FadeHolder {
    char pad0[0x10];
    void *fade;
};

struct QuadFade {
    char pad0[0xC];
    float alpha;
    unsigned char on;
};


class VObj {
public:
    virtual ~VObj();
};

struct Base {
    void *vt;
};

struct PalObj {
    void *vt;
    char pad4[0xC];
    void *pal;
};

struct StateObj {
    void *vt;
    int state;
    int state8;
};


extern "C" {
void *Alloc(unsigned long size);
void Frame_PostDrawOverlay(void);
void Frame_UpdatePerFrameState(void);
void MemoryManager_TimedFree(void *p);
extern void CourseObjectManager_Init();
extern void DrawManager_GetOrCreate();
void *FUN_8003b120(int size);
extern void ItemObjectManager_Init();
extern void KartDriver_Init(void *drv, int a, int kart, float (*mtx)[4], int slot, int b, int c);
extern void KartDriver_New_Empty();
void MemoryManager_Free(void *p);
extern void Object_ReleaseAnimResource();
extern void PSMTXIdentity(float (*m)[4]);
extern void PreloadEffectResources();
extern void PreloadItemResources();
void *ResolveJointByName(void *root, char *name);
void SetResourceLoadingFlag(int on);
extern void SoundChannels_ClearAll();
extern void TexMgr_SetTexture();
extern void TornadoEffect_Ctor();
void TornadoEffect_SetFlagC0(void *e);
extern void __construct_array();
extern void __construct_new_array();
extern void clNormal3D_Construct();
extern void clNormal3D_SetScale();
void SpriteHandle_ResetAll(void);
extern void __ct__9clCSModelFPvUc();
extern void fn_80140874();
void *fn_8014DD5C(void *spr, int phase);
void *fn_8014E004(void *spr, int phase);
void *fn_8014E028(void *spr, int phase);
extern void fn_80157B20();
extern void fn_80157D18();
extern unsigned char Backup_IsCardRwAvailable(void);
int Backup_GetRegion(void);
extern void __ct__11clLensFlareFPCcP8HSD_JObjff();
extern void AmSys_GetInfo();
int isJapanese(void);
extern unsigned int g_kartStartSlot;
extern unsigned int lbl_806D7F68;
extern const float lbl_806D8064;
extern const float lbl_806D8068;
extern unsigned int lbl_806D8070;
extern unsigned int lbl_806D8074;
extern unsigned int lbl_806D8078;
extern unsigned int lbl_806D807C;
extern unsigned int lbl_806D8080;
extern unsigned int dtor_800869D0[];
extern unsigned int fn_80149214[];
extern unsigned int __vt__14clCSPartsSales[];
extern unsigned int __vt__Q216clCSSceneAttract15clTaskInterface[];
extern void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int count);
extern void HSD_StateInvalidate(int mask);
extern unsigned char IsCardValid(void);
extern float LUT_Sin12Bit(float x);
extern int PcbSync_CountJoinedPcbsAdvancedKarts(void);
float Saturate_Double(float x, float lo, float hi);
extern unsigned char Sci2Card_GetReceiptTestFlag(void);
extern unsigned char ServiceEnable_Get(void);
extern void ServiceMode_UpdateScheduleGate(void);
extern unsigned char ServiceValue_Get(void);
extern void __cvt_fp2unsigned();
void SpriteHandle_DrawSingleLayer(int layer);
extern void Draw2D_SpriteScaledAlpha(int a, int res, int b, float x, float y, float sx, float sy, float alpha);
extern unsigned int lbl_806D8084;
extern unsigned int lbl_806D8088;
extern unsigned int lbl_806D808C;
extern unsigned int lbl_806D8090;
extern unsigned int lbl_806D8094;
int CreditMgr_GetCreditCount(int slot);
void GXDrawDone(void);
unsigned char GetVBlankFlag(void);
void NamCam_End(void);
void NamCam_Init(void);
extern void OperationClock_Commit();
extern void RaceFlow_ResetState_FullColdInit();
extern void RumbleUpdate();
extern void SetCourseParams();
extern void SetSyncTarget(int target);
extern void Sprite_InitWithAnim();
void *StrPcb_GetInstance(void);
void StrPcb_ResetCommands_NeutralDefault(void *pcb);
void StrPcb_ResetCommands_Zero(void *pcb, int arg);
extern void TEXBindPaletteEntry_RGB();
extern void TEXLoadPalette_Retry();
extern void TitleTracker_OnAttract_Stub();
unsigned char VBlankValue_Get(void);
void fn_8002CFB8(int a, int b, int c, int d);
void fn_801699D8(int a, int b);
extern void SpriteAnim_SeekEnd();
void fn_801B7CD0(int a);
extern void fn_801F6804(void *p);
extern unsigned int g_cupId;
extern unsigned int g_currentSceneState;
extern struct TitleDB *lbl_806D10A0;
extern unsigned int lbl_806D12E1;
extern unsigned int jumptable_8048FDCC[];
extern unsigned int __vt__14clCSPartsTitle[];
extern unsigned int __vt__16clCSPartsRanking[];
extern unsigned int __vt__14clCSPartsNamco[];
extern unsigned int __vt__17clCSPartsNintendo[];
extern unsigned int __vt__15clCSPartsNamcam[];
extern void dtor_80080330();
unsigned char Sprite_AdvanceAnim(void *s, float dt);
extern const float lbl_806D8060;
extern unsigned int lbl_806D8098;
extern unsigned int lbl_806D80A0;
void CreditMgr_SetActiveSlot(int slot);
void clRom_PurgeAll(void);
void fn_80120A08(int id);
void fn_80169C44(void);
void ClSound_SetAttractMode(int a);
extern struct StatusInfo *Scene_8014E0C4_bss_806D1580;
extern unsigned int __vt__16clSceneInterface[];
void InitRumbleController(int on);
unsigned char PreloadResource(int id);
void SetLocalPcbRole(int role);
extern VObj *g_pInputState;
extern bool lbl_806D117C;
extern unsigned char lbl_806D12B0;
extern unsigned char lbl_806D12E2;
extern int lbl_80598A60[];
extern void __dt__16clSceneInterfaceFv();
void OverlayText(int a, int b, int line, const char *fmt, ...);
extern const char *Scene_8014E0C4_data_8048FD50[];
void Sprite_Destroy(void *s, int flag);
extern unsigned int __vt__16clCSPartsNamcam2[];
void FlashFadeOverlay_Draw(void *h, float a, float b, float c, float d, float e, float f);
extern unsigned int lbl_806D80A8;
extern unsigned int lbl_806D80AC;
extern unsigned int lbl_806D80B0;
extern unsigned int lbl_806D80B4;
extern int NamCam_GetImageHandle(void *out, int arg);
extern void NamCam_LoadImage(void *handle, void *buf, void *out);
extern unsigned char PcbSync_AllKartsInValidSelectState(void);
extern void ResCtrl_Init();
void SpriteHandle_DrawOnce(struct ResCtrl *c, int layer);
extern void ResCtrl_Clear(struct ResCtrl *c);
extern void Draw2D_Sprite(int layer, int id, int flag, float x, float y);
void SpriteAnim_Draw(void *p);
void SprSlot_ClearAll(void);
extern unsigned int lbl_806D80B8;
extern unsigned int lbl_806D80C4;
extern unsigned int lbl_806D80C8;
extern unsigned int lbl_806D80D4;
extern unsigned int lbl_806D80D8;
extern unsigned int lbl_806D80DC;
extern unsigned int lbl_806D80E0;
extern unsigned int lbl_806D80E4;
extern unsigned int lbl_806D80E8;
extern unsigned int lbl_806D80EC;
extern void dtor_80082960();
extern unsigned int lbl_806D80F0;
extern unsigned int lbl_806D80F4;
extern unsigned int lbl_806D80F8;
void __destroy_new_array(void *p, void *dtor);
extern unsigned int __vt__14clCSPartsRogo2[];
void SpriteHandle_DrawAllLayersThunk2(void);
void fn_801F8A34(void *a, void *b, int c);
void *fn_801F8E58(void);
void fn_801F93D0(void *t, float sx, float sy);
void fn_801F93EC(void *t, float x, float y);
extern unsigned int lbl_806D80FC;
extern unsigned int lbl_806D8100;
extern unsigned int lbl_806D8104;
extern unsigned int lbl_806D8108;
void HSD_CObjAnim(void *cobj);
void HSD_CObjReqAnim(void *cobj, float frame);
extern void JObj_Hide();
extern void Scene3D_Init();
extern void SceneModel_Init();
void clNormal3D_Exec(void *o);
extern unsigned int lbl_806D806C;
extern unsigned int __vt__9clACamera[];
void CourseEnvironment_Dtor(void *p, int flag);
void KartDriver_Dtor(void *p, int flag);
void SetActiveCamera(void *cam, int a);
void TireEffect_ResetSpin(void *e, float a, float b);
void VisualEffectHolder_Dtor(void *p, int flag);
void fn_8013D4B0(void *p, float a);
extern void fn_8013D738();
extern unsigned int g_playerRenderObj;
extern void *g_raceCamera;
void ClRomTable_PurgeAll(void);
void ItemObjectManager_Reset(void);
void LObjList_Destroy(void *p, int flag);
void Object_DtorWithGXSync(void *o, int flag);
void SceneDrawList_Reset(void);
void SetCourseScene3D(void *s);
void VfxSlotMgr_Shutdown(void);
void fn_8013DB9C(void);
unsigned char clStream_IsPlaying(int slot);
void clStream_stop(int slot);
extern struct VObj *lbl_806D10AC;
extern unsigned int __vt__15clCSPartsSales2[];
void CObj_DebugVizPathFlush(void *c);
void CourseEnvironment_RenderObjects_Timed(void *env);
void DrawEffect_TickAndCull(void);
void HSD_LObjDeleteCurrentAll(int a);
void ItemObjectManager_Render(void);
void KartDriver_RenderTimed(void *d, int pass, int a);
void KartItem_DispatchEffectRenderByState(void *e);
void KartItem_FlushPendingRender(void *e);
void KartItem_FlushPendingRender_v2(void *e);
void KartItem_FlushRenderIfReady(void *e);
void LObjList_ApplyForCObj(void *l);
void Object_RenderJObjTree(void *j, int mask);
void Subsystem36c_DispatchPass2_Timed(void *env);
void TornadoEffect_SubmitRender(void *e);
void TransparentDraw_SortAndDispatch(void);
void clDrawMan_Buckets_Dispatch(VObj *dm);
void clDrawMan_Buckets_Reset(VObj *dm);
void clDrawMan_EndFrame_NoOp(VObj *dm);
void fn_8013D940(int layer);
void Draw2D_SpriteAlpha(int layer, int id, int c, float x, float y, float s);
void fn_802BD6AC(float u, float v);
void fn_802BD6C0(void);
extern const float lbl_806D7F58[2];
extern unsigned int lbl_806D810C;
extern unsigned int lbl_806D8110;
extern unsigned int lbl_806D8114;
extern unsigned int lbl_806D8118;
extern unsigned int lbl_806D811C;
extern unsigned int lbl_806D8120;
extern unsigned int lbl_806D8124;
extern unsigned int lbl_806D8128;
extern unsigned int lbl_806D812C;
extern unsigned int lbl_806D8130;
float BuildOrientationFromYaw(float yaw);
void CObj_ApplyScissor(void *cam, void *out);
void CObj_LoadProjMatrix(void *cam, void *out);
unsigned char ClSound_PlayBgmStream(int id, int a);
unsigned char ClStream_IsActive(int h);
int ClStream_PlayMono(int id, int a, int b);
void ClStream_Stop(int h);
void CourseEnvironment_UpdateAndCullZones_Timed(void *env);
void *DrawEffect_SpawnByType(unsigned char type);
void HSD_JObjSetupMatrixSub(void *jobj);
void ItemEffectBus_SnapshotAndFullReset(void *bus);
void ItemEffectBus_TickTornadoCooldown(void *bus);
void ItemObjectManager_Update(void);
void *KartDriver_GetJointByIdx(void *drv, int idx);
void KartDriver_TickAction_79268_AndSetSlot5aEulerZ(void *drv, float z);
float Mtx44_GetPitchOfPosZ_Padded(void *m);
void Mtx44_GetTranslation_RowMajor(void *out, void *m);
float Mtx44_GetYawOfPosZ_Padded(void *m);
void Object_SetField8_AndDirty(void *o, float v);
void PSMTXCopy(const void *src, void *dst);
unsigned char *PcbSyncTable_Ptr(void);
void RenderObj_ItemStateMachine_Timed(void *o, int a, float b, float c);
void SceneRender_SetViewportRect(void *cam, float a, float b, float c, float d, float e, float f);
void TornadoEffect_SetColorPairC8CC(void *e, int a, int b);
void TornadoEffect_SetFlagB4(void *e, int f);
void TornadoEffect_SetScalePairB0BC(void *e, float a, float b);
void TornadoEffect_Tick(void *e, int a);
void Vec3_Copy(void *dst, void *src);
void VfxSlotMgr_Update(struct VfxVec eye, struct VfxVec target);
void __assert(char *file, int line, char *expr);
void clStream_setVolume(int id, int vol);
float Vec3_DistanceSqrt(void *a, void *b);
void fn_8013D59C(void *p, float x, float y, float z);
void fn_8013D608(void *p, float x, float y, float z);
void fn_8013D634(void *p, float x, float y, float z);
void fn_8013D660(void *p, float x, float y);
void fn_8013D704(void *p);
void fn_8013DAC8(void *p, int layer);
void ClStream_SetVolume(int h, int vol);
void *fn_801B3A50(int id);
extern unsigned int g_pcbSyncReady;
extern unsigned int lbl_806D80BC;
extern unsigned int lbl_806D80CC;
extern unsigned int lbl_806D8144;
extern unsigned int lbl_806D8148;
extern unsigned int lbl_806D814C;
extern unsigned int lbl_806D8150;
extern unsigned int lbl_806D8154;
extern unsigned int lbl_806D8158;
extern unsigned int lbl_806D815C;
extern unsigned int lbl_806D8160;
extern unsigned int lbl_806D8164;
extern unsigned int lbl_806D8168;
extern unsigned int lbl_806D816C;
extern unsigned int lbl_806D8170;
extern unsigned int lbl_806D8174;
extern unsigned int lbl_806D8178;
extern unsigned int lbl_806D817C;
extern const float lbl_806D8180;
extern unsigned int lbl_80419FB8[];
extern void Camera_Create();
extern void DMAChannelManager_Init();
extern void FileLoader_Open(void *path);
extern void *GetCourseDataPtr();
extern void *HSD_LObjLoadDesc(void *desc);
extern void InputManager_Init();
extern void fn_8013DBF8();
extern unsigned int g_courseVariantIdx;
extern unsigned int g_longRoundFlag;
extern const float lbl_806D80C0;
extern const float lbl_806D8184;
extern unsigned int lbl_8041BC00[];
extern void C_MTXLookAt(float m[3][4], const struct Vec3f *eye, const struct Vec3f *up, const struct Vec3f *target);
extern void C_MTXOrtho(float m[4][4], float t, float b, float l, float r, float n, float f);
extern void GXBegin(int prim, int fmt, unsigned short n);
extern void GXClearVtxDesc(void);
extern void GXLoadPosMtxImm(float m[3][4], unsigned long id);
extern void GXSetBlendMode(int type, int src, int dst, int op);
extern void GXSetChanCtrl(int chan, unsigned char enable, int amb, int mat, unsigned long lights, int diff, int attn);
extern void GXSetChanMatColor(int chan, struct GXColorB color);
extern void GXSetCurrentMtx(unsigned long id);
extern void GXSetNumChans(unsigned char n);
extern void GXSetNumTevStages(unsigned char n);
extern void GXSetNumTexGens(unsigned char n);
extern void GXSetProjection(float m[4][4], int type);
extern void GXSetScissor(unsigned long x, unsigned long y, unsigned long w, unsigned long h);
extern void GXSetTevOp(int stage, int mode);
extern void GXSetTevOrder(int stage, int coord, int map, int color);
extern void GXSetViewport(float x, float y, float w, float h, float n, float f);
extern void GXSetVtxAttrFmt(int fmt, int attr, int cnt, int type, unsigned char frac);
extern void GXSetVtxDesc(int attr, int type);
extern void GXSetZCompLoc(unsigned char before);
extern void GXSetZMode(unsigned char enable, int func, unsigned char update);
extern const GXColorB lbl_806DCF38;
extern unsigned int lbl_806D8188;
struct TaEntry *TaRecord_GetEntry_Indexed(int a, int b, int course, int c, int d);
float TaRecord_GetTime_Indexed(int a, int b, int course, int c, int d);
int fn_8013BFCC(int chr);
int Time_GetClockDigit(int n, float t);
void Draw2D_WTextF1(void *dst, const unsigned short *fmt, float x, float y, ...);
void Draw2D_TextF1Scaled(void *dst, const char *fmt, float x, float y, float sx, float sy, ...);
void Draw2D_TextF1(void *dst, const char *fmt, float x, float y, ...);
const char *get_title_name(void *db, int title, int variant, int chr, int a);
extern unsigned int lbl_806D818C;
extern unsigned int lbl_806D8190;
extern unsigned int lbl_806D8194;
extern unsigned int lbl_806D8198;
extern unsigned int lbl_806D819C;
extern unsigned int lbl_806D81A0;
extern unsigned int lbl_806D81A4;
extern unsigned int lbl_806D81A8;
extern unsigned int lbl_806D81AC;
extern unsigned int lbl_806D81B0;
extern unsigned int lbl_806D81B4;
extern unsigned int lbl_806D81B8;
extern unsigned int lbl_806D81BC;
extern unsigned int lbl_806D81C0;
extern unsigned int lbl_806D81C4;
extern unsigned int lbl_806D81C8;
extern unsigned int lbl_806D81CC;
extern unsigned int lbl_806D81D0;
extern unsigned int lbl_806D81D4;
extern unsigned int lbl_806D81D8;
extern unsigned int lbl_806D81DC;
extern unsigned int lbl_806D81E0;
extern unsigned int lbl_806D81E4;
extern unsigned int lbl_806D81E8;
extern unsigned int lbl_806D81EC;
extern unsigned int lbl_806D81F0;
extern unsigned int lbl_806D81F4;
extern unsigned int lbl_806D81F8;
extern unsigned int lbl_806D81FC;
extern unsigned int lbl_806D8200;
extern unsigned int lbl_806D8204;
extern unsigned int lbl_806D8208;
extern unsigned int lbl_806D820C;
extern unsigned int lbl_806D8210;
extern unsigned int lbl_806D8214;
extern unsigned int lbl_806D8218;
extern unsigned int lbl_806D821C;
extern unsigned int lbl_806D8220;
void TEXReleasePalette(void **pal);
extern unsigned int lbl_806D8224;
extern void GXLoadTexObj(void *obj, int id);
extern void GXSetTexCoordGen2(int dst, int func, int src, unsigned long mtx, unsigned char normalize, unsigned long postmtx);
extern unsigned int lbl_806D8228;
extern unsigned int lbl_806D822C;
extern unsigned int lbl_806D8230;
extern unsigned int lbl_806D8234;
extern unsigned int lbl_806D8238;
extern unsigned int lbl_806D823C;
extern unsigned int lbl_806D8240;
extern unsigned int lbl_806D8244;
extern void GXSavedState_Restore(void *p);
void fn_80140810(void *p, int flag);
extern void __destroy_arr(void *, void *, unsigned long, unsigned long);
void fn_80157940(struct LIter *ret, void *list, struct LIter *b, struct LIter *e);
void fn_80157B38(struct LIter *ret, void *list, struct LIter *b, struct LIter *e);
void ItemEffectBus_ApplyItemEventClear(void *bus, int item);
void ItemEffectBus_ApplyItemEventSet(void *bus, int item, int a);
void TornadoEffect_ApplyItemVisual_Primary(void *e, int item);
void TornadoEffect_ApplyItemVisual_Secondary(void *e, int item, int a);
void TornadoEffect_ClearFlagC0AndSetC4(void *e, float v);
void fn_80140344(void *o);
void Draw2D_SpriteRGBA(int layer, int id, int flags, float x, float y, float sx, float sy, float a, float b);
extern unsigned int lbl_806D80D0;
extern unsigned int lbl_806D8248;
extern unsigned int lbl_806D824C;
extern unsigned int lbl_806D8250;
extern unsigned int lbl_806D8254;
extern unsigned int lbl_806D8258;
extern unsigned int lbl_806D825C;
extern unsigned int lbl_806D8260;
extern unsigned int lbl_806D8264;
extern unsigned int lbl_806D8268;
extern unsigned int lbl_806D826C;
extern unsigned int lbl_806D8270;
extern unsigned int lbl_806D8274;
extern unsigned int lbl_806D8278;
extern unsigned int lbl_806D827C;
extern unsigned int lbl_806D8280;
extern unsigned int lbl_806D8284;
extern unsigned int lbl_806D8288;
extern unsigned int lbl_806D828C;
extern unsigned int lbl_806D8290;
float LookupCos(float a);
float LookupSin(float a);
void fn_80157C60(void *ret, void *list, void *pos, const void *val);
void fn_80157DE0(void *ret, void *list, void *pos, const void *val);
void SpriteTex_SetRect(void *d, void *name, int a, int b);
void SpriteParams_SetPos(void *d, int a, int b);
void SpriteParams_SetRGBA(void *d, int r, int g, int b, int a);
void SpriteParams_SetScale(void *d, float sx, float sy);
void Spinner_SetAngle(void *d, float rot);
void ScrollState_SetXY(void *d, float x, float y, float z);
void G2DSprite_SelectTexture(void *res, void *d, int a);
void G2DSprite_Init(void *res, void *d);
extern void fn_801F7D50();
void fn_801F7E98(void *d);
void HSD_JObjClearFlagsAll(void *j, int flags);
void HSD_JObjDispAll(void *j, int a, int b, int c);
void HSD_JObjSetFlagsAll(void *j, int flags);
void fn_8014017C(void *p);
void __dt__18clItemBoxResponderFv(void *p, int flag);
extern unsigned int __vt__13clCSPartsKart[];
void fn_8013A6F8(void);
void __dt__12HomingMarkerFv(void *o, int flag);
extern VObj *lbl_806D10D0;
extern unsigned int __vt__16clCSPartsExplain[];
void PSMTXTrans(void *m, float x, float y, float z);
void clItemBoxManager_Update(void *mgr);
void fn_8013A534(void);
void fn_801737F0(void *o);
void fn_80173B68(void *o, void *robj);
void fn_80173BE8(void *o);
void fn_80173C34(void *o);
extern unsigned int lbl_806D8294;
extern unsigned int lbl_806D8298;
extern unsigned int lbl_806D829C;
extern unsigned int lbl_806D82A0;
extern unsigned int lbl_806D82A4;
extern unsigned int lbl_806D82A8;
extern unsigned int lbl_806D82AC;
extern unsigned int lbl_806D82B0;
extern unsigned int lbl_806D82B4;
extern unsigned int lbl_806D82B8;
extern unsigned int lbl_806D82BC;
extern unsigned int lbl_806D82C0;
extern unsigned int lbl_806D82C4;
extern unsigned int lbl_806D82C8;
extern unsigned int lbl_806D82CC;
extern unsigned int lbl_806D82D0;
extern unsigned int lbl_806D82D4;
extern unsigned int lbl_806D82D8;
extern unsigned int lbl_806D82DC;
extern unsigned int lbl_806D82E0;
extern unsigned int lbl_806D82E4;
extern unsigned int lbl_806D82E8;
extern unsigned int lbl_806D82EC;
extern unsigned int lbl_806D82F0;
extern unsigned int lbl_806D82F4;
extern unsigned int lbl_806D82F8;
extern unsigned int lbl_806D82FC;
extern unsigned int lbl_806D8300;
extern unsigned int lbl_806D8304;
extern unsigned int lbl_806D8308;
extern unsigned int lbl_806D830C;
extern unsigned int lbl_806D8310;
extern unsigned int lbl_806D8314;
extern unsigned int lbl_806D8318;
extern unsigned int lbl_806D831C;
extern unsigned int lbl_806D8320;
extern unsigned int lbl_806D8324;
extern unsigned int lbl_806D8328;
extern unsigned int lbl_806D832C;
extern unsigned int lbl_806D8330;
extern unsigned int lbl_806D8334;
extern unsigned int lbl_806D8338;
extern unsigned int lbl_806D833C;
extern unsigned int lbl_806D8340;
extern unsigned int lbl_806D8344;
extern unsigned int lbl_806D8348;
extern unsigned int lbl_806D834C;
void clItemBoxManager_Draw(VObj *m);
void fn_80139810(void);
void fn_801737CC(void *p);
extern void Draw2D_SpriteRotated(int layer, int id, int flag, float x, float y, float rot);
extern void Draw2D_SpriteScaled(int layer, int id, int flag, float x, float y, float sx, float sy);
extern unsigned int lbl_806D8350;
extern unsigned int lbl_806D8354;
extern unsigned int lbl_806D8358;
extern unsigned int lbl_806D835C;
extern unsigned int lbl_806D8360;
extern unsigned int lbl_806D8364;
extern unsigned int lbl_806D8368;
extern unsigned int lbl_806D836C;
extern unsigned int lbl_806D8370;
extern unsigned int lbl_806D8374;
extern unsigned int lbl_806D8378;
extern unsigned int lbl_806D837C;
extern unsigned int lbl_806D8380;
extern unsigned int lbl_806D8384;
extern unsigned int lbl_806D8388;
void fn_80157EA8(void *l);
class PairObj : public VObj {
public:
    PairObj(const char *name, int flag);
    virtual ~PairObj();
    virtual void Update();
    char data[0x1C];
};

struct PairPos {
    float x;
    float y;
};

struct VObjPair {
    PairObj *a;
    PairObj *b;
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
    void Draw() {
        if (mode == 1) {
            int k;
            for (k = 0; k < 5; k++) {
                if (on[k] && pos[k].x > 0.0f) {
                    fn_8013D660(b, pos[k].x, pos[k].y);
                    fn_8013D608(b, scale[k].x, scale[k].y, scale[k].x);
                    b->Update();
                }
            }
            if (aOn) {
                fn_8013D660(a, aPos.x, aPos.y);
                fn_8013D608(a, aScale.x, aScale.y, aScale.x);
                a->Update();
            }
        }
    }
    ~VObjPair() {
        delete a;
        delete b;
    }
    static void operator delete(void *p) {
        MemoryManager_TimedFree(p);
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

struct CourseCamKey {
    float time;
    int phase;
};

struct CourseScene {
    void *vt;
    int variant;
    int state;
    float t;
    float alpha;
    void *obj14;
    SceneCam *cam;
    void *lobjs;
    void *obj20;
    CourseSprTrack *tracks;
    unsigned char bgmOn;
    unsigned char active;
    char pad2A[2];
    unsigned int keyIdx;
    float keyT;
    void *drivers[6];
    void *effects[6];
    float mtx[6][3][4];
    void *jobjs[6];
    unsigned char hidden[6];
    char pad1A2[2];
    int color;
    CourseFx *obj1A8;
    void *obj1AC;
    unsigned char on1B0;
    char pad1B1[3];
    VObjPair *pair;
    ObjListSet *list;
    void *arr;
};

struct SetLLink {
    struct SetLNode *prev;
    struct SetLNode *next;
};

struct SetLNode : SetLLink {
    void *obj;
    char data[4];
};

class SetLIter {
public:
    SetLNode *n;
    SetLIter(SetLNode *p) : n(p) {}
    SetLIter(const SetLIter &o) : n(o.n) {}
};

struct SetSubList;
extern "C" SetLIter fn_80157D30(SetSubList *l, SetLIter b, SetLIter e);

struct SetSubList {
    unsigned int size;
    SetLLink anchor;
    SetLNode *begin() { return anchor.next; }
    SetLNode *end() { return (SetLNode *)&anchor; }
    void clear() { fn_80157D30(this, begin(), end()); }
};

extern "C" void GX_EndDraw(int a);
extern "C" void GX_BeginDraw(void);
extern "C" void G2DSprite_DrawAtZ(void *obj, void *data, float a);

struct ObjListSet {
    char pad0[0x18];
    SetSubList sub[2];
    void FlushLayer(unsigned int layer) {
        if (layer < 2 && sub[layer].size != 0) {
            SetLNode *e;
            SetLNode *n;
            GX_EndDraw(0);
            e = sub[layer].end();
            for (n = sub[layer].begin(); n != e; n = n->next) {
                G2DSprite_DrawAtZ(n->obj, n->data, -1.0f);
            }
            GX_BeginDraw();
            sub[layer].clear();
        }
    }
    void FlushAll() {
        unsigned int i;
        for (i = 0; i < 2; i++) {
            FlushLayer(i);
        }
    }
};

struct HsdClassInfo {
    char pad[0x30];
    void (*release)(struct HsdObj *o);
    void (*destroy)(struct HsdObj *o);
};

struct HsdObj {
    HsdClassInfo *info;
    unsigned short ref;
};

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
    int fC;
    int f10;
    const char *name;
};

struct SprEntry {
    unsigned int key;
    char name[8];
    float w;
    float h;
};

extern "C" const SprEntry Scene_8014E0C4_rodata_803644D0[];


struct RaceScriptEntry {
    int start;
    int f4;
    int type;
    int arg;
    const char *joint;
};

struct RaceScene {
    void *vt;
    int started;
    int mode;
    int timer;
    unsigned char done;
    unsigned char cardOn;
    char pad12[2];
    int cardSlot;
    int scriptIdx;
    void *env;
    VObj *camera;
    HsdObj *lights;
    RaceCam *objs[21];
    void *lists[21];
    void *models[21];
    void *drivers[11];
    void *effects[11];
    float mtx[11][3][4];
    unsigned char active[11];
    char pad397;
    RaceUV uv[11];
    void *sprites[48];
    int spriteOn[48];
    unsigned int stream;
    VObj *obj574;
    RaceScriptEntry *script;
    int scriptCount;
};

void *fn_8014E0C4(int a);
asm void __ct__14clCSPartsSalesFi(void *self, int a);
void Draw__16clCSSceneAttractFv(AttractPanel *self);
asm void Update__16clCSSceneAttractFv(void);
void Update__14clCSPartsTitleFv(CreditPanel *self);
DemoPanel *__dt__16clCSSceneAttractFv(DemoPanel *self, short flag);
void __ct__16clCSSceneAttractFv(void *self);
void Release__16clCSSceneAttractFv(VObj *p);
void fn_8014F5E0(void);
void *fn_8014F6A4(void);
unsigned char IsDone__16clCSPartsNamcam2Fv(StateObj *o);
CamPanel *__dt__16clCSPartsNamcam2Fv(CamPanel *self, short flag);
void Release__16clCSPartsNamcam2Fv(VObj *p);
void Draw__16clCSPartsNamcam2Fv(FadeHolder *self);
void Update__16clCSPartsNamcam2Fv(NamCamPanel *self);
void __ct__16clCSPartsNamcam2Fv(void);
unsigned char IsDone__14clCSPartsRogo2Fv(unsigned char *o);
Base *__dt__14clCSPartsRogo2Fv(Base *self, short flag);
void Release__14clCSPartsRogo2Fv(VObj *p);
void Draw__14clCSPartsRogo2Fv(TextPanelB *self);
void Update__14clCSPartsRogo2Fv(TextPanel *self);
asm void __ct__14clCSPartsRogo2Fii(void);
asm void fn_801502AC(void);
asm void fn_8015061C(void);
unsigned char IsDone__15clCSPartsSales2Fv(unsigned char *o);
RaceScene *__dt__15clCSPartsSales2Fv(RaceScene *self, short flag);
void Release__15clCSPartsSales2Fv(VObj *p);
void Draw__15clCSPartsSales2Fv(RaceScene *self);
void Update__15clCSPartsSales2Fv(RaceScene *self);
extern "C" void __ct__15clCSPartsSales2FUci();
void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h);
void Release__14clCSPartsTitleFv(VObj *p);
Base *__dt__14clCSPartsTitleFv(Base *self, short flag);
unsigned char IsDone__14clCSPartsTitleFv(StateObj *o);
void Draw__14clCSPartsTitleFv(CreditPanel *self);
void Release__16clCSPartsRankingFv(VObj *p);
Base *__dt__16clCSPartsRankingFv(Base *self, short flag);
void Update__16clCSPartsRankingFv(struct TaPanel *self);
unsigned char IsDone__16clCSPartsRankingFv(StateObj *o);
void Draw__16clCSPartsRankingFv(QuadFade *self);
void Release__14clCSPartsNamcoFv(VObj *p);
PalObj *__dt__14clCSPartsNamcoFv(PalObj *self, short flag);
void Update__14clCSPartsNamcoFv(FadeTimer *o);
unsigned char IsDone__14clCSPartsNamcoFv(StateObj *o);
void Draw__14clCSPartsNamcoFv(TexFadePanel *self);
void Release__17clCSPartsNintendoFv(VObj *p);
PalObj *__dt__17clCSPartsNintendoFv(PalObj *self, short flag);
void Update__17clCSPartsNintendoFv(FadeTimer *o);
unsigned char IsDone__17clCSPartsNintendoFv(StateObj *o);
void Draw__17clCSPartsNintendoFv(TexFadePanel *self);
void Release__14clCSPartsSalesFv(VObj *p);
CourseScene *__dt__14clCSPartsSalesFv(CourseScene *self, short flag);
struct ObjListSetFull;
ObjListSetFull *fn_801540E0(ObjListSetFull *o, short flag);
void Update__14clCSPartsSalesFv(CourseScene *self);
void fn_80154FB0(struct SprScene *self, unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a);
unsigned char IsDone__14clCSPartsSalesFv(StateObj *o);
void Draw__14clCSPartsSalesFv(CourseScene *self);
Base *__dt__13clCSPartsKartFv(Base *self, short flag);
int Respond__13clCSPartsKartFPfPfPf(char *o, float *a, float *b, float *c);
void Release__16clCSPartsExplainFv(VObj *p);
CoursePanel *__dt__16clCSPartsExplainFv(CoursePanel *self, short flag);
void Update__16clCSPartsExplainFv(CoursePanel *self);
unsigned char IsDone__16clCSPartsExplainFv(StateObj *o);
void Draw__16clCSPartsExplainFv(CoursePanel *self);
void Release__15clCSPartsNamcamFv(VObj *p);
CamPanel *__dt__15clCSPartsNamcamFv(CamPanel *self, short flag);
void Update__15clCSPartsNamcamFv(NamCamPanel *self);
unsigned char IsDone__15clCSPartsNamcamFv(StateObj *o);
void Draw__15clCSPartsNamcamFv(FadeHolder2 *self);
void Draw__Q216clCSSceneAttract15clTaskInterfaceFv(void);
int IsDone__Q216clCSSceneAttract15clTaskInterfaceFv(void);
void Update__Q216clCSSceneAttract15clTaskInterfaceFv(void);
Base *__dt__Q216clCSSceneAttract15clTaskInterfaceFv(Base *self, short flag);
void Release__Q216clCSSceneAttract15clTaskInterfaceFv(void);
void *fn_80157820(void *l);
ListHead *dtor_80157850(ListHead *self, short flag);
ListHead *dtor_801578C8(ListHead *self, short flag);

#pragma section R ".extab_user"

__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; unsigned int f11; unsigned int f12; unsigned int f13; unsigned int f14; unsigned int f15; unsigned int f16; unsigned int f17; unsigned int f18; unsigned int f19; unsigned int f20; unsigned int f21; unsigned int f22; unsigned int f23; unsigned int f24; unsigned int f25; unsigned int f26; unsigned int f27; unsigned int f28; unsigned int f29; unsigned int f30; unsigned int f31; unsigned int f32; unsigned int f33; unsigned int f34; unsigned int f35; unsigned int f36; unsigned int f37; unsigned int f38; unsigned int f39; unsigned int f40; unsigned int f41; unsigned int f42; unsigned int f43; unsigned int f44; void *f45; unsigned int f46; unsigned int f47; void *f48; unsigned int f49; void *f50; unsigned int f51; unsigned int f52; void *f53; unsigned int f54; void *f55; unsigned int f56; unsigned int f57; void *f58; unsigned int f59; void *f60; unsigned int f61; unsigned int f62; void *f63; unsigned int f64; void *f65; unsigned int f66; unsigned int f67; void *f68; unsigned int f69; void *f70; unsigned int f71; void *f72; unsigned int f73; unsigned int f74; void *f75; unsigned int f76; void *f77; unsigned int f78; unsigned int f79; void *f80; unsigned int f81; unsigned int f82; void *f83; unsigned int f84; unsigned int f85; void *f86; unsigned int f87; unsigned int f88; void *f89; unsigned int f90; void *f91; unsigned int f92; unsigned int f93; void *f94; } extab_fn_8014E118 = { 0x400A0000, 0x0000003C, 0x003D00B8, 0x0000013C, 0x000000B0, 0x00000168, 0x000200B8, 0x0000019C, 0x000000C4, 0x000001B8, 0x000C00B8, 0x000001FC, 0x000000D8, 0x00000208, 0x000000B8, 0x0000021C, 0x000600EC, 0x00000240, 0x000400B8, 0x0000025C, 0x00000100, 0x000002A4, 0x000000B8, 0x000002B4, 0x0000011C, 0x000002C8, 0x00000114, 0x000002D4, 0x0000011C, 0x000002E8, 0x00000130, 0x000003A8, 0x0009013C, 0x000003EC, 0x000E00B8, 0x00000430, 0x00000168, 0x00000438, 0x0000015C, 0x00000458, 0x00000150, 0x00000464, 0x002100B8, 0x00000000, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800019, (void *)&MemoryManager_TimedFree, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800019, (void *)&MemoryManager_TimedFree, 0x0100011C, 0x0A80001D, (void *)&MemoryManager_Free, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x07800018, 0x0000000C, (void *)&dtor_80157850, 0x07800018, 0x00000000, (void *)&dtor_801578C8, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv };


__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; unsigned int f11; unsigned int f12; unsigned int f13; unsigned int f14; unsigned int f15; unsigned int f16; unsigned int f17; unsigned int f18; unsigned int f19; unsigned int f20; unsigned int f21; unsigned int f22; unsigned int f23; unsigned int f24; unsigned int f25; unsigned int f26; unsigned int f27; unsigned int f28; unsigned int f29; unsigned int f30; unsigned int f31; unsigned int f32; unsigned int f33; unsigned int f34; unsigned int f35; unsigned int f36; unsigned int f37; unsigned int f38; unsigned int f39; unsigned int f40; unsigned int f41; unsigned int f42; unsigned int f43; unsigned int f44; unsigned int f45; unsigned int f46; unsigned int f47; unsigned int f48; unsigned int f49; unsigned int f50; unsigned int f51; unsigned int f52; unsigned int f53; unsigned int f54; unsigned int f55; void *f56; unsigned int f57; unsigned int f58; void *f59; unsigned int f60; void *f61; unsigned int f62; unsigned int f63; void *f64; unsigned int f65; unsigned int f66; void *f67; unsigned int f68; void *f69; unsigned int f70; unsigned int f71; void *f72; unsigned int f73; void *f74; unsigned int f75; void *f76; unsigned int f77; unsigned int f78; void *f79; unsigned int f80; void *f81; unsigned int f82; void *f83; unsigned int f84; unsigned int f85; void *f86; unsigned int f87; unsigned int f88; void *f89; unsigned int f90; void *f91; unsigned int f92; void *f93; unsigned int f94; unsigned int f95; void *f96; unsigned int f97; unsigned int f98; void *f99; unsigned int f100; void *f101; unsigned int f102; void *f103; unsigned int f104; void *f105; unsigned int f106; void *f107; unsigned int f108; void *f109; unsigned int f110; void *f111; unsigned int f112; void *f113; unsigned int f114; void *f115; unsigned int f116; void *f117; } extab_fn_8014E804 = { 0x180A0000, 0x00000248, 0x000000E4, 0x00000260, 0x001700D8, 0x000002FC, 0x00000104, 0x00000314, 0x000D00F8, 0x00000430, 0x00000118, 0x00000498, 0x00120134, 0x000004F8, 0x0000012C, 0x00000508, 0x00000134, 0x00000520, 0x00000148, 0x00000540, 0x00050134, 0x000005B4, 0x0011015C, 0x00000610, 0x00000154, 0x00000620, 0x0000015C, 0x00000638, 0x00000170, 0x00000658, 0x0005015C, 0x000006C0, 0x000E0184, 0x0000071C, 0x0000017C, 0x0000072C, 0x00130184, 0x000007DC, 0x00000198, 0x00000808, 0x000001A0, 0x00000850, 0x000001A8, 0x00000874, 0x000001B0, 0x000008A0, 0x000001B8, 0x000008C4, 0x000001C0, 0x000008E8, 0x000001C8, 0x0000090C, 0x000001D0, 0x00000000, 0x0780001D, 0x00000034, (void *)&dtor_80080330, 0x0680001D, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x0780001D, 0x00000034, (void *)&dtor_80080330, 0x0680001D, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x0680001D, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x0A80001D, (void *)&MemoryManager_TimedFree, 0x0680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001E, (void *)&MemoryManager_TimedFree, 0x0A80001D, (void *)&MemoryManager_TimedFree, 0x01000134, 0x0A80001D, (void *)&MemoryManager_TimedFree, 0x0680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001E, (void *)&MemoryManager_TimedFree, 0x0A80001D, (void *)&MemoryManager_TimedFree, 0x0100015C, 0x0A80001D, (void *)&MemoryManager_TimedFree, 0x0680001E, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x8A80001E, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree, 0x8A80001D, (void *)&MemoryManager_TimedFree };

















__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; unsigned int f11; unsigned int f12; void *f13; unsigned int f14; unsigned int f15; void *f16; unsigned int f17; void *f18; unsigned int f19; unsigned int f20; void *f21; } extab_fn_801500F4 = { 0x300A0000, 0x00000060, 0x00050038, 0x00000094, 0x00000030, 0x000000D4, 0x00000038, 0x000000DC, 0x00090044, 0x00000120, 0x000C0038, 0x00000000, 0x0A80001A, (void *)&MemoryManager_TimedFree, 0x8680001D, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A80001C, (void *)&MemoryManager_Free, 0x8680001D, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv };
__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; void *f9; unsigned int f10; void *f11; unsigned int f12; void *f13; } extab_fn_801502AC = { 0x380A0000, 0x0000006C, 0x00000020, 0x00000198, 0x00000028, 0x000001C8, 0x00000030, 0x00000000, 0x8A800019, (void *)&MemoryManager_TimedFree, 0x8A80001A, (void *)&MemoryManager_TimedFree, 0x8A800019, (void *)&MemoryManager_TimedFree };

__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; void *f11; unsigned int f12; void *f13; unsigned int f14; void *f15; unsigned int f16; void *f17; } extab_fn_8015061C = { 0x300A0000, 0x000000E8, 0x00000028, 0x00000144, 0x00000030, 0x0000027C, 0x00000038, 0x000002E4, 0x00000040, 0x00000000, 0x8A80001E, (void *)&MemoryManager_TimedFree, 0x8A80001E, (void *)&MemoryManager_TimedFree, 0x8A80001A, (void *)&MemoryManager_TimedFree, 0x8A80001A, (void *)&MemoryManager_TimedFree };










































#pragma section R ".extabindex_user"

__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_8014E118 = {
    (void *)&__ct__14clCSPartsSalesFi, 0x00000500, (void *)&extab_fn_8014E118
};


__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_8014E804 = {
    (void *)&Update__16clCSSceneAttractFv, 0x00000960, (void *)&extab_fn_8014E804
};

















__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_801500F4 = {
    (void *)&__ct__14clCSPartsRogo2Fii, 0x000001B8, (void *)&extab_fn_801500F4
};
__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_801502AC = {
    (void *)&fn_801502AC, 0x00000370, (void *)&extab_fn_801502AC
};

__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_8015061C = {
    (void *)&fn_8015061C, 0x00000308, (void *)&extab_fn_8015061C
};










































}

struct DemoScene1C0 {
    inline DemoScene1C0(int a) { __ct__14clCSPartsSalesFi(this, a); }
    char pad[0x1C0];
};

struct Panel44 {
    inline Panel44() { __ct__16clCSSceneAttractFv(this); }
    char pad[0x44];
};


#include "src/game/Scene_8014E0C4_rodata.inc"

/* .data 0x8048F178..0x8048FDB0 */
extern const char lbl_806D8020[];
extern const char lbl_806D8028[];
extern const char lbl_806D8030[];
extern const char lbl_806D8038[];
extern const char lbl_806D8040[];
extern const char lbl_806D8048[];
extern const char lbl_806D8050[];
extern const char lbl_806D8058[];
extern char Scene_8014E0C4_data_806CF830[];
extern char __RTTI__16clCSSceneAttract[];

#pragma push
#pragma force_active on
static const char *Scene_8014E0C4_data_8048F178[12] = {
    lbl_803643DC, lbl_803643F0, lbl_80364404, lbl_80364418, lbl_8036442C, lbl_80364440, lbl_80364454, lbl_80364468, lbl_8036447C, lbl_80364490, lbl_803644A8, lbl_803644BC,
};

static const char *Scene_8014E0C4_data_8048F1A8[6] = {
    lbl_80364B28, lbl_80364B3C, lbl_80364B50, lbl_80364B64, lbl_80364B78, lbl_80364B90,
};

static RaceScriptEntry lbl_8048F1C0[51] = {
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

static RaceScriptEntry lbl_8048F5BC[51] = {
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

static RaceScriptEntry lbl_8048F9B8[46] = {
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

const char *Scene_8014E0C4_data_8048FD50[15] = {
    lbl_80367438, lbl_806D8020, lbl_806D8028, lbl_806D8030, lbl_806D8038, lbl_806D8040, lbl_806D8048, lbl_806D8050, lbl_80367444, lbl_80367454, lbl_80367464, lbl_80367470, lbl_8036747C, lbl_806D8058, 0,
};

unsigned int sdata_806CF750_data_8048FD8C[3] = { (unsigned int)Scene_8014E0C4_data_806CF830, 0, 0 };

void *__vt__16clCSSceneAttract[6] = { (void *)__RTTI__16clCSSceneAttract, 0, (void *)&__dt__16clCSSceneAttractFv, (void *)&Release__16clCSSceneAttractFv, (void *)&Update__16clCSSceneAttractFv, (void *)&Draw__16clCSSceneAttractFv };
#pragma pop

/* ---- formerly SceneFactory_8014D540.cpp ---- */
#pragma use_lmw_stmw on

/* sdata symbols referenced from asm */
extern unsigned char lbl_806D7F50[8];
/*
 * 0x8014D540..0x8014DD5C: scene factory and its object.
 */


struct ListNode {
    ListNode *prev;
    ListNode *next;
};
struct ListIter {
    ListNode *n;
};
struct List {
    int size;
    ListNode head;
};
extern "C" List *fn_8014E04C(List *self, short flag);

/* TOP-END */

extern "C" {
void *Alloc(unsigned long size);
int CreditMgr_GetCreditCount(int);
void CreditMgr_SetActiveSlot(int);
void *FUN_8003b120(int);
void Frame_PostDrawOverlay(void);
void Frame_UpdatePerFrameState(void);
unsigned char GetVBlankFlag(void);
void NamCam_End(void);
void NamCam_Init(void);
void SetLocalPcbRole(int);
void SetResourceLoadingFlag(int);
void SetSyncTarget(int);
unsigned char VBlankValue_Get(void);
void clRom_PurgeAll(void);
void SpriteHandle_ResetAll(void);
void *fn_8014E0C4(int);
extern void __ct__16clCSPartsNamcam2Fv();
extern void __ct__14clCSPartsRogo2Fii();
extern void __ct__15clCSPartsSales2FUci();
void *fn_80163614(void *);
void ClSound_SetAttractMode(int);
int isJapanese(void);
extern bool lbl_806D117C;
extern unsigned char lbl_806D12B0;
extern const float lbl_806D8064;
extern unsigned int __vt__Q216clCSSceneAttract15clTaskInterface[];
void MemoryManager_TimedFree(void *p);
extern void __dt__16clSceneInterfaceFv();
extern void CoinSystem_Init();
extern void CourseObjectManager_Init();
extern void DrawManager_GetOrCreate();
extern void ItemObjectManager_Init();
extern void KartDriver_InitFull();
extern void KartDriver_New_Empty();
extern void PreloadEffectResources();
extern void SoundChannels_ClearAll();
extern void SoundDriver_GetOrCreate();
extern void TornadoEffect_Ctor();
extern void __construct_array();
extern void clItemBoxResponder_Ctor();
extern void clNormal3D_Construct();
extern void clNormal3D_SetScale();
extern void fn_80157B20();
extern void fn_80157D18();
extern void fn_80173DB4();
extern void fn_801F7D50();
extern unsigned int g_kartStartSlot;
extern const float lbl_806D8068;
extern unsigned int __vt__13clCSPartsKart[];
extern unsigned int __vt__16clCSPartsExplain[];
void *fn_8014D848(void);
asm void __ct__16clCSPartsExplainFv(void *p);

#pragma section R ".extab_user"


__declspec(section ".extab_user") static const struct { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int f3; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int f8; unsigned int f9; unsigned int f10; unsigned int f11; unsigned int f12; unsigned int f13; unsigned int f14; unsigned int f15; unsigned int f16; unsigned int f17; unsigned int f18; unsigned int f19; unsigned int f20; unsigned int f21; unsigned int f22; unsigned int f23; unsigned int f24; unsigned int f25; unsigned int f26; unsigned int f27; unsigned int f28; unsigned int f29; unsigned int f30; unsigned int f31; unsigned int f32; unsigned int f33; unsigned int f34; unsigned int f35; unsigned int f36; unsigned int f37; unsigned int f38; unsigned int f39; unsigned int f40; void *f41; unsigned int f42; unsigned int f43; void *f44; unsigned int f45; void *f46; unsigned int f47; unsigned int f48; void *f49; unsigned int f50; void *f51; unsigned int f52; unsigned int f53; void *f54; unsigned int f55; void *f56; unsigned int f57; unsigned int f58; void *f59; unsigned int f60; unsigned int f61; void *f62; unsigned int f63; unsigned int f64; void *f65; unsigned int f66; unsigned int f67; void *f68; unsigned int f69; void *f70; unsigned int f71; unsigned int f72; void *f73; unsigned int f74; void *f75; unsigned int f76; unsigned int f77; void *f78; unsigned int f79; void *f80; unsigned int f81; unsigned int f82; void *f83; } extab_fn_8014D88C = { 0x400A0000, 0x00000038, 0x001000A8, 0x0000008C, 0x000000A0, 0x000000A8, 0x000D00A8, 0x000000F0, 0x000000C8, 0x00000104, 0x000600BC, 0x00000128, 0x000000B4, 0x0000014C, 0x000200BC, 0x0000017C, 0x000000DC, 0x0000019C, 0x001200A8, 0x000001F8, 0x000000E8, 0x00000204, 0x000000A8, 0x00000210, 0x00000114, 0x00000218, 0x00000108, 0x00000238, 0x000000FC, 0x00000244, 0x005800A8, 0x000003C0, 0x00000128, 0x000003E0, 0x002300A8, 0x00000488, 0x0000013C, 0x000004A8, 0x000000A8, 0x00000000, 0x0A80001A, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x06800019, 0x00000000, (void *)&__dt__18clItemBoxResponderFv, 0x0A800019, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x010000BC, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x07800018, 0x0000000C, (void *)&dtor_80157850, 0x07800018, 0x00000000, (void *)&dtor_801578C8, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv, 0x0A800018, (void *)&MemoryManager_TimedFree, 0x8680001B, 0x00000000, (void *)&__dt__Q216clCSSceneAttract15clTaskInterfaceFv };

#pragma section R ".extabindex_user"


__declspec(section ".extabindex_user") static const struct { void *fn; unsigned int fn_size; void *extab; } extabindex_fn_8014D88C = {
    (void *)&__ct__16clCSPartsExplainFv, 0x000004D0, (void *)&extab_fn_8014D88C
};

}






struct clSceneInterface {
    clSceneInterface() : done(0) {}
    virtual ~clSceneInterface();
    virtual void _keyS();
    unsigned char done;
};

struct LoaderBase {
    LoaderBase() {}
    virtual ~LoaderBase();
};

struct NamCam {
    unsigned char active;
    unsigned char paused;
    void *buf;

    NamCam() : active(0), paused(0), buf(0) { buf = FUN_8003b120(0x4B000); }
    void Stop() {
        if (GetVBlankFlag() && active) {
            active = 0;
            NamCam_End();
        }
    }
    void Start() {
        if (GetVBlankFlag()) {
            if (active == 1) {
                Stop();
            }
            active = 1;
            paused = 0;
            NamCam_Init();
        }
    }
};

struct AttractScene : LoaderBase {
    virtual void _key();
    int state;
    float f08;
    float f0C;
    NamCam *cam;
    float f14;
    int japanese;
    unsigned char noCam;

    AttractScene() {
        state = 0;
        f08 = 0.0f;
        f0C = 0.0f;
        f14 = 0.0f;
        japanese = isJapanese();
        noCam = 0;
        cam = 0;
        if (VBlankValue_Get()) {
            noCam = 1;
        }
        if (noCam == 0) {
            cam = new NamCam;
            cam->Start();
        }
    }
};

struct TitleScene {
    TitleScene(int a, void *arg);
    char pad[0x580];
};

struct SelectScene {
    SelectScene(void *arg, int b);
    char pad[0x1C];
};

struct RankingScene {
    RankingScene();
    char pad[0x2C];
};

struct SceneFactory : clSceneInterface {
    virtual void _key();
    void *scene;
    int f0C;
    int f10;
    int f14;
    unsigned char f18;
    int f1C;
    int f20;
    int f24;
    float f28;
    int f2C;
    int credits;
    unsigned char f34;
    int f38;

    SceneFactory(int mode, void *arg);
};

SceneFactory::SceneFactory(int mode, void *arg)
{
    Scene_8014E0C4_bss_806D1580 = (StatusInfo *)this;
    f14 = 0;
    scene = 0;
    f0C = 0;
    f10 = 0;
    f18 = 1;
    f28 = 0.0f;
    f2C = 0;
    credits = CreditMgr_GetCreditCount(0);
    f34 = 0;
    f38 = 0;
    f1C = 0;
    f20 = 0;
    SpriteHandle_ResetAll();
    clRom_PurgeAll();
    if (SINGLETON_INSTANCE(g_pInputState) != 0) {
        delete g_pInputState;
        g_pInputState = 0;
    }
    SetSyncTarget(4);
    SetLocalPcbRole(0);
    lbl_806D12B0 = 0;
    SetResourceLoadingFlag(0);
    lbl_806D117C = CreditMgr_GetCreditCount(0) <= 0;
    CreditMgr_SetActiveSlot(0);
    ClSound_SetAttractMode(1);
    switch (mode) {
    case 0:
        scene = fn_8014E0C4(1);
        break;
    case 1:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new TitleScene(1, arg);
        break;
    case 2:
        scene = new SelectScene(arg, 2);
        break;
    case 3:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new AttractScene;
        break;
    case 4:
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        scene = new RankingScene;
        break;
    case 5:
        scene = fn_80163614(arg);
        break;
    case 6:
        scene = fn_8014D848();
        break;
    }
}

struct Scene50 {
    inline Scene50() { __ct__16clCSPartsExplainFv(this); }
    char pad[0x50];
};

extern "C" void *fn_8014D848(void)
{
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new Scene50;
}

extern "C" asm void __ct__16clCSPartsExplainFv(void *p) { /* 0x8014D88C size:0x4D0 */
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r5, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r4, __vt__16clCSPartsExplain@ha
    stw r0, 0x54(r1)
    addi r0, r4, __vt__16clCSPartsExplain@l
    lis r6, Scene_8014E0C4_rodata_80363D30@ha
    stmw r24, 0x30(r1)
    mr r27, r3
    addi r3, r5, __vt__Q216clCSSceneAttract15clTaskInterface@l
    addi r31, r6, Scene_8014E0C4_rodata_80363D30@l
    stw r3, 0x0(r27)
    stw r0, 0x0(r27)
    bl DrawManager_GetOrCreate
    li r3, 0x1
    li r0, 0x0
    stb r3, 0x24(r27)
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x4(r27)
    stfs f0, 0x8(r27)
    stfs f0, 0xc(r27)
    bl isJapanese
    stw r3, 0x10(r27)
    li r0, 0x0
    lfs f0, lbl_806D8064(r2)
    li r3, 0x5c
    stw r0, 0x28(r27)
    stfs f0, 0x2c(r27)
    stfs f0, 0x30(r27)
    bl Alloc
    mr. r26, r3
    beq fn_8014D88C_L_8014D918
    addi r4, r31, 0x3810
    li r5, 0x0
    bl clNormal3D_Construct
    fn_8014D88C_L_8014D918:
    stw r26, 0x14(r27)
    li r0, 0x0
    addi r3, r31, 0x3010
    stw r0, 0x18(r27)
    stw r0, 0x1c(r27)
    stw r0, 0x20(r27)
    bl SoundDriver_GetOrCreate
    addi r3, r31, 0x3010
    li r4, 0x2
    bl CoinSystem_Init
    bl SoundChannels_ClearAll
    bl ItemObjectManager_Init
    bl CourseObjectManager_Init
    li r0, -0x1
    li r28, 0x0
    stw r0, g_kartStartSlot(r13)
    la r30, lbl_806D7F50(r2)  /* lbl_806D7F50 */
    li r29, 0x0
    fn_8014D88C_L_8014D960:
    li r3, 0x50
    bl Alloc
    mr. r25, r3
    beq fn_8014D88C_L_8014DA0C
    lwz r26, 0x0(r30)
    addi r4, r25, 0x44
    bl clItemBoxResponder_Ctor
    lis r4, __vt__13clCSPartsKart@ha
    addi r3, r25, 0x14
    addi r0, r4, __vt__13clCSPartsKart@l
    stw r0, 0x0(r25)
    bl PSMTXIdentity
    lfs f0, lbl_806D8064(r2)
    li r3, 0x384
    stfs f0, 0x44(r25)
    stfs f0, 0x48(r25)
    stfs f0, 0x4c(r25)
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014D9B4
    bl KartDriver_New_Empty
    fn_8014D88C_L_8014D9B4:
    stw r24, 0xc(r25)
    mr r5, r26
    mr r7, r28
    addi r6, r25, 0x14
    lwz r3, 0xc(r25)
    li r4, 0x0
    li r8, 0x0
    li r9, 0x0
    bl KartDriver_InitFull
    li r3, 0x154
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014DA08
    lfs f1, lbl_806D8064(r2)
    mr r6, r26
    lwz r5, 0xc(r25)
    li r4, 0x0
    fmr f2, f1
    li r7, 0x1
    fmr f3, f1
    bl TornadoEffect_Ctor
    fn_8014D88C_L_8014DA08:
    stw r24, 0x10(r25)
    fn_8014D88C_L_8014DA0C:
    addi r0, r29, 0x34
    li r4, 0x20
    stwx r25, r27, r0
    li r5, 0x20
    lwzx r3, r27, r0
    lwz r3, 0x10(r3)
    bl TornadoEffect_SetColorPairC8CC
    addi r0, r29, 0x34
    lfs f1, lbl_806D8064(r2)
    lwzx r3, r27, r0
    lfs f2, lbl_806D8068(r2)
    lwz r3, 0x10(r3)
    bl TireEffect_ResetSpin
    addi r0, r28, 0x44
    li r3, 0x0
    stbx r3, r27, r0
    addi r28, r28, 0x1
    addi r0, r29, 0x3c
    addi r29, r29, 0x4
    cmpwi r28, 0x2
    stwx r3, r27, r0
    addi r30, r30, 0x4
    blt fn_8014D88C_L_8014D960
    li r3, 0x30
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014DA84
    lwz r4, 0x34(r27)
    lwz r4, 0xc(r4)
    bl fn_80173DB4
    fn_8014D88C_L_8014DA84:
    stw r24, 0x48(r27)
    li r3, 0x30
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014DAC4
    bl fn_80157B20
    addi r3, r24, 0xc
    bl fn_80157D18
    lis r3, fn_80157820@ha
    lis r5, fn_8014E04C@ha
    addi r4, r3, fn_80157820@l
    li r6, 0xc
    addi r3, r24, 0x18
    addi r5, r5, fn_8014E04C@l
    li r7, 0x2
    bl __construct_array
    fn_8014D88C_L_8014DAC4:
    stw r24, 0x4c(r27)
    li r3, 0x1
    bl SetResourceLoadingFlag
    lwz r3, 0x4c(r27)
    li r4, 0xa
    bl fn_8014E028
    lwz r3, 0x4c(r27)
    li r4, 0xb
    bl fn_8014E028
    lwz r3, 0x4c(r27)
    li r4, 0xc
    bl fn_8014E028
    lwz r3, 0x4c(r27)
    li r4, 0xa
    bl fn_8014E004
    lwz r3, 0x4c(r27)
    li r4, 0xb
    bl fn_8014E004
    lwz r3, 0x4c(r27)
    li r4, 0xc
    bl fn_8014E004
    lwz r3, 0x4c(r27)
    li r4, 0xa
    bl fn_8014DD5C
    cmplwi r3, 0x0
    beq fn_8014D88C_L_8014DB44
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lfs f2, lbl_806D8068(r2)
    fmr f3, f1
    fmr f4, f1
    bl clNormal3D_SetScale
    fn_8014D88C_L_8014DB44:
    lwz r3, 0x4c(r27)
    li r4, 0xb
    bl fn_8014DD5C
    cmplwi r3, 0x0
    beq fn_8014D88C_L_8014DB70
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lfs f2, lbl_806D8068(r2)
    fmr f3, f1
    fmr f4, f1
    bl clNormal3D_SetScale
    fn_8014D88C_L_8014DB70:
    lwz r3, 0x4c(r27)
    li r4, 0xc
    bl fn_8014DD5C
    cmplwi r3, 0x0
    beq fn_8014D88C_L_8014DB9C
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lfs f2, lbl_806D8068(r2)
    fmr f3, f1
    fmr f4, f1
    bl clNormal3D_SetScale
    fn_8014D88C_L_8014DB9C:
    li r3, 0x2
    bl PreloadEffectResources
    li r3, 0x9
    bl PreloadEffectResources
    lwz r0, 0x10(r27)
    cmpwi r0, 0x1
    bne fn_8014D88C_L_8014DC80
    li r29, 0x3e
    li r28, 0x4d8
    fn_8014D88C_L_8014DBC0:
    cmplwi r29, 0x50
    lwz r26, 0x4c(r27)
    bge fn_8014D88C_L_8014DC6C
    addi r3, r31, 0x7a0
    lwzx r30, r3, r28
    cmplwi r30, 0xc
    bge fn_8014D88C_L_8014DC6C
    lwz r0, 0xc(r26)
    cmplwi r0, 0x0
    beq fn_8014D88C_L_8014DC1C
    lwz r4, 0x14(r26)
    addi r3, r26, 0x10
    b fn_8014D88C_L_8014DC14
    fn_8014D88C_L_8014DBF4:
    lwz r0, 0x8(r4)
    cmplw r0, r30
    bne fn_8014D88C_L_8014DC10
    lwz r3, 0xc(r4)
    addi r0, r3, 0x1
    stw r0, 0xc(r4)
    b fn_8014D88C_L_8014DC6C
    fn_8014D88C_L_8014DC10:
    lwz r4, 0x4(r4)
    fn_8014D88C_L_8014DC14:
    cmplw r4, r3
    bne fn_8014D88C_L_8014DBF4
    fn_8014D88C_L_8014DC1C:
    li r0, 0x1
    stw r30, 0x24(r1)
    li r3, 0x4
    stw r0, 0x28(r1)
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014DC4C
    lis r4, Scene_8014E0C4_data_8048F178@ha
    slwi r0, r30, 2
    addi r4, r4, Scene_8014E0C4_data_8048F178@l
    lwzx r4, r4, r0
    bl fn_801F7D50
    fn_8014D88C_L_8014DC4C:
    addi r0, r26, 0x10
    stw r24, 0x2c(r1)
    addi r3, r1, 0x10
    addi r4, r26, 0xc
    stw r0, 0x14(r1)
    addi r5, r1, 0x14
    addi r6, r1, 0x24
    bl fn_80157C60
    fn_8014D88C_L_8014DC6C:
    addi r29, r29, 0x1
    addi r28, r28, 0x14
    cmpwi r29, 0x4c
    ble fn_8014D88C_L_8014DBC0
    b fn_8014D88C_L_8014DD44
    fn_8014D88C_L_8014DC80:
    li r29, 0x14
    li r28, 0x190
    fn_8014D88C_L_8014DC88:
    cmplwi r29, 0x50
    lwz r26, 0x4c(r27)
    bge fn_8014D88C_L_8014DD34
    addi r3, r31, 0x7a0
    lwzx r30, r3, r28
    cmplwi r30, 0xc
    bge fn_8014D88C_L_8014DD34
    lwz r0, 0xc(r26)
    cmplwi r0, 0x0
    beq fn_8014D88C_L_8014DCE4
    lwz r4, 0x14(r26)
    addi r3, r26, 0x10
    b fn_8014D88C_L_8014DCDC
    fn_8014D88C_L_8014DCBC:
    lwz r0, 0x8(r4)
    cmplw r0, r30
    bne fn_8014D88C_L_8014DCD8
    lwz r3, 0xc(r4)
    addi r0, r3, 0x1
    stw r0, 0xc(r4)
    b fn_8014D88C_L_8014DD34
    fn_8014D88C_L_8014DCD8:
    lwz r4, 0x4(r4)
    fn_8014D88C_L_8014DCDC:
    cmplw r4, r3
    bne fn_8014D88C_L_8014DCBC
    fn_8014D88C_L_8014DCE4:
    li r0, 0x1
    stw r30, 0x18(r1)
    li r3, 0x4
    stw r0, 0x1c(r1)
    bl Alloc
    mr. r24, r3
    beq fn_8014D88C_L_8014DD14
    lis r4, Scene_8014E0C4_data_8048F178@ha
    slwi r0, r30, 2
    addi r4, r4, Scene_8014E0C4_data_8048F178@l
    lwzx r4, r4, r0
    bl fn_801F7D50
    fn_8014D88C_L_8014DD14:
    addi r0, r26, 0x10
    stw r24, 0x20(r1)
    addi r3, r1, 0x8
    addi r4, r26, 0xc
    stw r0, 0xc(r1)
    addi r5, r1, 0xc
    addi r6, r1, 0x18
    bl fn_80157C60
    fn_8014D88C_L_8014DD34:
    addi r29, r29, 0x1
    addi r28, r28, 0x14
    cmpwi r29, 0x22
    ble fn_8014D88C_L_8014DC88
    fn_8014D88C_L_8014DD44:
    mr r3, r27
    lmw r24, 0x30(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}


struct SceneCacheList;
extern "C" void *fn_8014DD80(SceneCacheList *list, unsigned int id, unsigned int type);

/* ---- formerly fn_8014DD5C.c ---- */
#pragma push
#pragma auto_inline off
extern "C" void *fn_8014DD5C(void *p0, int p1) {
    return fn_8014DD80((SceneCacheList *)p0, p1, 0);
}

/* ---- formerly fn_8014DD80.cpp ---- */
/*
 * 0x8014DD80..0x8014E004: scene cache lookup / create.
 *
 * Returns the cached scene object for (id, type), bumping its reference
 * count, or creates it (normal model, 3D scene, animated-camera 3D scene or
 * scene model, named by the id's archive path) and appends it to the cache.
 */

void *operator new(unsigned long);
void operator delete(void *);


struct SceneCacheNormal {
    unsigned char opaque[0x5c];
    SceneCacheNormal(const char *path, int flags);
};

struct SceneCacheAnimLeaf { void *value; };
struct SceneCacheAnimNode { void *opaque; SceneCacheAnimLeaf *next; };
struct SceneCacheDescriptor { void *opaque; SceneCacheAnimNode *next; };

static inline void *leaf_value(SceneCacheAnimLeaf *leaf)
{
    if (leaf == 0) return 0;
    return leaf->value;
}

static inline void *node_value(SceneCacheAnimNode *node)
{
    if (node == 0) return 0;
    return leaf_value(node->next);
}

static inline void *descriptor_value(SceneCacheDescriptor *descriptor)
{
    if (descriptor == 0) return 0;
    return node_value(descriptor->next);
}

extern "C" {
void HSD_CObjAddAnim(void *cobj, void *anim);
void HSD_CObjReqAnim(void *cobj, float frame);
void HSD_CObjAnim(void *cobj);
}

struct SceneCacheSceneRoot { virtual void identity(); };

struct SceneCacheScene : SceneCacheSceneRoot {
    void *camera;                       /* 0x0004 */
    unsigned char opaque8[0x24];
    SceneCacheDescriptor *descriptor;   /* 0x002C */
    unsigned char opaque30[0x3054];
    SceneCacheScene(const char *path);
    virtual void identity();
};

struct SceneCacheAnimScene : SceneCacheScene {
    unsigned char active, opaque3085[3]; /* 0x3084 */
    float speed;                         /* 0x3088 */
    float frame;                         /* 0x308C */
    SceneCacheAnimScene(const char *path) : SceneCacheScene(path) {
        speed = -1.0f;
        frame = 0.0f;
    }
    virtual void identity();
    void start() {
        if (camera) {
            active = 1;
            frame = 0.0f;
            speed = 1.0f;
            HSD_CObjAddAnim(camera, descriptor_value(descriptor));
            HSD_CObjReqAnim(camera, frame);
            HSD_CObjAnim(camera);
        }
    }
};

struct SceneCacheModel {
    unsigned char opaque[0x28];
    SceneCacheModel(const char *path, int flags);
};

struct SceneCacheEntry {
    unsigned int key;  /* id | type << 29 */
    int refCount;
    void *obj;
};

struct SceneCacheLink {
    SceneCacheLink *prev;
    SceneCacheLink *next;
};

struct SceneCacheNode : SceneCacheLink {
    SceneCacheEntry entry;
};

struct SceneCacheIter {
    SceneCacheIter(SceneCacheLink *n) : node(n) {}
    SceneCacheLink *node;
};

struct SceneCacheList {
    unsigned int count;
    SceneCacheLink anchor;
    SceneCacheIter end() { return SceneCacheIter(&anchor); }
    SceneCacheIter insert(const SceneCacheIter &pos, const SceneCacheEntry &entry);
};

extern "C" void *fn_8014DD80(SceneCacheList *list, unsigned int id, unsigned int type)
{
    SceneCacheEntry entry;
    SceneCacheLink *node;
    unsigned int key;

    if (id >= 29 || type >= 4) {
        return 0;
    }

    key = id | (type << 29);
    if (list->count != 0) {
        for (node = list->anchor.next; node != &list->anchor; node = node->next) {
            if (((SceneCacheNode *)node)->entry.key == key) {
                ((SceneCacheNode *)node)->entry.refCount++;
                return ((SceneCacheNode *)node)->entry.obj;
            }
        }
    }

    entry.key = key;
    entry.refCount = 1;
    switch (type) {
    case 0:
        entry.obj = new SceneCacheNormal(((const char *const *)&Scene_8014E0C4_rodata_80364368)[id], 0);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case 1:
        entry.obj = new SceneCacheScene(((const char *const *)&Scene_8014E0C4_rodata_80364368)[id]);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    case 2: {
        SceneCacheAnimScene *scene = new SceneCacheAnimScene(((const char *const *)&Scene_8014E0C4_rodata_80364368)[id]);
        entry.obj = scene;
        if (scene == 0) {
            return 0;
        }
        scene->start();
        break;
    }
    case 3:
        entry.obj = new SceneCacheModel(((const char *const *)&Scene_8014E0C4_rodata_80364368)[id], 1);
        if (entry.obj == 0) {
            return 0;
        }
        break;
    default:
        return 0;
    }

    /* list->end() inline here would defer this function past fn_8014E028 */
    SceneCacheIter pos(&list->anchor);
    list->insert(pos, entry);
    return entry.obj;
}

/* ---- formerly fn_8014E004.c / fn_8014E028.c ---- */
extern "C" void *fn_8014E004(void *p0, int p1) {
    return fn_8014DD80((SceneCacheList *)p0, p1, 3);
}

extern "C" void *fn_8014E028(void *p0, int p1) {
    return fn_8014DD80((SceneCacheList *)p0, p1, 2);
}
#pragma pop

/* ---- formerly fn_8014E04C.cpp ---- */
/*
 * 0x8014E04C..0x8014E0C4: list holder dtor.
 */


/* TOP-END */

extern "C" {
void MemoryManager_TimedFree(void *p);
List *fn_8014E04C(List *self, short flag);

#pragma section R ".extab_user"

#pragma section R ".extabindex_user"

}





extern "C" List *fn_8014E04C(List *self, short flag)
{
    if (self) {
        if (self) {
            if (self) {
                ListIter e, f, r;
                e.n = &self->head;
                f.n = self->head.next;
                ((void (*)(ListIter *, List *, ListIter *, ListIter *))fn_80157D30)(&r, self, &f, &e);
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}


#pragma use_lmw_stmw reset
/* ---- Scene_8014E0C4 ---- */

extern "C" void *fn_8014E0C4(int a) {
    Frame_PostDrawOverlay();
    Frame_UpdatePerFrameState();
    return new DemoScene1C0(a);
}

extern "C" asm void __ct__14clCSPartsSalesFi(void *self, int a) { /* 0x8014E118 size:0x500 */
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r6, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r5, __vt__14clCSPartsSales@ha
    stw r0, 0x34(r1)
    addi r0, r5, __vt__14clCSPartsSales@l
    lis r7, Scene_8014E0C4_rodata_80363D30@ha
    stmw r24, 0x10(r1)
    mr r30, r3
    addi r3, r6, __vt__Q216clCSSceneAttract15clTaskInterface@l
    mr r25, r4
    addi r31, r7, Scene_8014E0C4_rodata_80363D30@l
    stw r3, 0x0(r30)
    stw r0, 0x0(r30)
    bl SpriteHandle_ResetAll
    bl DrawManager_GetOrCreate
    bl Backup_GetRegion
    stw r3, 0x4(r30)
    li r3, 0x0
    lfs f1, lbl_806D8070(r2)
    clrlwi. r0, r25, 24
    stw r3, 0x8(r30)
    lfs f0, lbl_806D8064(r2)
    stfs f1, 0xc(r30)
    stfs f0, 0x10(r30)
    stb r3, 0x28(r30)
    stb r3, 0x29(r30)
    stw r3, 0x2c(r30)
    stfs f0, 0x30(r30)
    stw r3, 0x18(r30)
    stw r3, 0x1c(r30)
    stw r3, 0x20(r30)
    stw r3, 0x24(r30)
    stw r3, 0x14(r30)
    stw r3, 0x1a8(r30)
    stw r3, 0x1ac(r30)
    stw r3, 0x1b4(r30)
    bne fn_8014E118_L_8014E1B8
    li r0, 0x1
    stb r0, 0x28(r30)
    fn_8014E118_L_8014E1B8:
    bl isJapanese
    cmpwi r3, 0x1
    bne fn_8014E118_L_8014E1EC
    bl Backup_IsCardRwAvailable
    clrlwi r0, r3, 24
    cmplwi r0, 0x1
    bne fn_8014E118_L_8014E1E0
    addi r0, r31, 0x2d34
    stw r0, 0x24(r30)
    b fn_8014E118_L_8014E210
    fn_8014E118_L_8014E1E0:
    addi r0, r31, 0x2ea8
    stw r0, 0x24(r30)
    b fn_8014E118_L_8014E210
    fn_8014E118_L_8014E1EC:
    bl Backup_IsCardRwAvailable
    clrlwi r0, r3, 24
    cmplwi r0, 0x1
    bne fn_8014E118_L_8014E208
    addi r0, r31, 0x2b18
    stw r0, 0x24(r30)
    b fn_8014E118_L_8014E210
    fn_8014E118_L_8014E208:
    addi r0, r31, 0x2c5c
    stw r0, 0x24(r30)
    fn_8014E118_L_8014E210:
    bl SoundChannels_ClearAll
    bl ItemObjectManager_Init
    bl CourseObjectManager_Init
    li r0, -0x1
    li r28, 0x0
    stw r0, g_kartStartSlot(r13)
    mr r27, r28
    addi r26, r31, 0xde0
    li r25, 0x0
    fn_8014E118_L_8014E234:
    addi r3, r28, 0x64
    add r3, r30, r3
    bl PSMTXIdentity
    li r3, 0x384
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E254
    bl KartDriver_New_Empty
    fn_8014E118_L_8014E254:
    addi r0, r27, 0x34
    addi r6, r28, 0x64
    stwx r24, r30, r0
    mr r7, r25
    lwz r5, 0x0(r26)
    add r6, r30, r6
    lwzx r3, r30, r0
    li r4, 0x0
    li r8, 0x0
    li r9, 0x0
    bl KartDriver_Init
    li r3, 0x154
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E2B4
    lfs f1, lbl_806D8064(r2)
    addi r0, r27, 0x34
    lwzx r5, r30, r0
    li r4, 0x0
    fmr f2, f1
    lwz r6, 0x0(r26)
    fmr f3, f1
    li r7, 0x1
    bl TornadoEffect_Ctor
    fn_8014E118_L_8014E2B4:
    addi r4, r27, 0x4c
    addi r0, r27, 0x184
    stwx r24, r30, r4
    li r3, 0x0
    stwx r3, r30, r0
    lwzx r3, r30, r4
    bl TornadoEffect_SetFlagC0
    addi r0, r25, 0x19c
    addi r25, r25, 0x1
    li r3, 0x1
    addi r27, r27, 0x4
    cmpwi r25, 0x6
    stbx r3, r30, r0
    addi r26, r26, 0x4
    addi r28, r28, 0x30
    blt fn_8014E118_L_8014E234
    stw r3, 0x1a4(r30)
    li r3, 0x5c
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E314
    addi r4, r31, 0x3820
    li r5, 0x0
    bl clNormal3D_Construct
    fn_8014E118_L_8014E314:
    stw r24, 0x14(r30)
    li r3, 0x7c
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E34C
    lwz r3, 0x14(r30)
    addi r4, r31, 0x3848
    bl ResolveJointByName
    lfs f1, lbl_806D8068(r2)
    mr r5, r3
    mr r3, r24
    addi r4, r31, 0x3838
    fmr f2, f1
    bl __ct__11clLensFlareFPCcP8HSD_JObjff
    fn_8014E118_L_8014E34C:
    stw r24, 0x1a8(r30)
    lwz r3, 0x14(r30)
    bl Object_ReleaseAnimResource
    li r0, 0x0
    li r3, 0x24
    stb r0, 0x1b0(r30)
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E374
    bl fn_80140874
    fn_8014E118_L_8014E374:
    stw r24, 0x1ac(r30)
    li r0, 0x3
    lfs f3, lbl_806D8074(r2)
    li r3, 0x98
    lwz r4, 0x1ac(r30)
    lfs f2, lbl_806D8078(r2)
    stw r0, 0xc(r4)
    lfs f1, lbl_806D807C(r2)
    lwz r4, 0x1ac(r30)
    lfs f0, lbl_806D8080(r2)
    stfs f3, 0x8(r4)
    lwz r4, 0x1ac(r30)
    stfs f2, 0x10(r4)
    lwz r4, 0x1ac(r30)
    stfs f1, 0x14(r4)
    lwz r4, 0x1ac(r30)
    stfs f0, 0x18(r4)
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E4B4
    li r3, 0x20
    bl Alloc
    mr. r25, r3
    beq fn_8014E118_L_8014E3E0
    addi r4, r31, 0x3860
    li r5, 0x0
    bl __ct__9clCSModelFPvUc
    fn_8014E118_L_8014E3E0:
    stw r25, 0x0(r24)
    li r3, 0x20
    bl Alloc
    mr. r25, r3
    beq fn_8014E118_L_8014E400
    addi r4, r31, 0x386c
    li r5, 0x0
    bl __ct__9clCSModelFPvUc
    fn_8014E118_L_8014E400:
    stw r25, 0x4(r24)
    addi r4, r31, 0x311c
    li r5, 0x0
    la r3, lbl_806D7F68(r2)  /* lbl_806D7F68 */
    stb r5, 0x8(r24)
    li r0, 0x1
    lfs f7, lbl_806D8064(r2)
    stw r5, 0xc(r24)
    lfs f1, 0x311c(r31)
    stfs f7, 0x10(r24)
    lfs f0, 0x4(r4)
    stb r0, 0x14(r24)
    lfs f2, 0x8(r4)
    stfs f1, 0x1c(r24)
    lfs f1, 0xc(r4)
    stfs f0, 0x20(r24)
    lfs f0, 0x10(r4)
    stfs f7, 0x6c(r24)
    lfs f6, 0x14(r4)
    stb r0, 0x15(r24)
    lfs f5, 0x18(r4)
    stfs f2, 0x24(r24)
    lfs f4, 0x1c(r4)
    stfs f1, 0x28(r24)
    lfs f3, 0x20(r4)
    stfs f7, 0x70(r24)
    lfs f2, 0x24(r4)
    stb r0, 0x16(r24)
    lfs f1, lbl_806D7F68(r2)
    stfs f0, 0x2c(r24)
    lfs f0, 0x4(r3)
    stfs f6, 0x30(r24)
    stfs f7, 0x74(r24)
    stb r0, 0x17(r24)
    stfs f5, 0x34(r24)
    stfs f4, 0x38(r24)
    stfs f7, 0x78(r24)
    stb r0, 0x18(r24)
    stfs f3, 0x3c(r24)
    stfs f2, 0x40(r24)
    stfs f7, 0x7c(r24)
    stb r0, 0x80(r24)
    stfs f1, 0x84(r24)
    stfs f0, 0x88(r24)
    stfs f7, 0x94(r24)
    fn_8014E118_L_8014E4B4:
    stw r24, 0x1b4(r30)
    li r3, 0x470
    bl FUN_8003b120
    mr. r29, r3
    beq fn_8014E118_L_8014E4E8
    lis r4, fn_80149214@ha
    lis r5, dtor_800869D0@ha
    addi r4, r4, fn_80149214@l
    li r6, 0x230
    addi r5, r5, dtor_800869D0@l
    li r7, 0x2
    bl __construct_new_array
    mr r29, r3
    fn_8014E118_L_8014E4E8:
    stw r29, 0x1bc(r30)
    li r0, 0x0
    lwz r3, 0x1bc(r30)
    stw r0, 0x18(r3)
    lwz r3, 0x1bc(r30)
    stw r0, 0x248(r3)
    bl AmSys_GetInfo
    mr r29, r3
    lwz r3, 0x1bc(r30)
    addi r4, r31, 0x3884
    addi r5, r29, 0x18
    crxor 6, 6, 6
    bl TexMgr_SetTexture
    lwz r3, 0x1bc(r30)
    addi r4, r31, 0x3894
    addi r5, r29, 0x2c
    addi r3, r3, 0x230
    crxor 6, 6, 6
    bl TexMgr_SetTexture
    li r3, 0x30
    bl Alloc
    mr. r24, r3
    beq fn_8014E118_L_8014E570
    bl fn_80157B20
    addi r3, r24, 0xc
    bl fn_80157D18
    lis r3, fn_80157820@ha
    lis r5, fn_8014E04C@ha
    addi r4, r3, fn_80157820@l
    li r6, 0xc
    addi r3, r24, 0x18
    addi r5, r5, fn_8014E04C@l
    li r7, 0x2
    bl __construct_array
    fn_8014E118_L_8014E570:
    stw r24, 0x1b8(r30)
    li r3, 0x1
    bl SetResourceLoadingFlag
    li r27, 0x0
    addi r26, r31, 0x3158
    fn_8014E118_L_8014E584:
    lwz r3, 0x1b8(r30)
    lwz r4, 0x4(r26)
    bl fn_8014E028
    lwz r3, 0x1b8(r30)
    lwz r4, 0x4(r26)
    bl fn_8014E004
    lwz r3, 0x1b8(r30)
    lwz r4, 0x4(r26)
    bl fn_8014DD5C
    cmplwi r3, 0x0
    beq fn_8014E118_L_8014E5C8
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lfs f2, lbl_806D8068(r2)
    fmr f3, f1
    fmr f4, f1
    bl clNormal3D_SetScale
    fn_8014E118_L_8014E5C8:
    addi r27, r27, 0x1
    addi r26, r26, 0x8
    cmplwi r27, 0xa
    blt fn_8014E118_L_8014E584
    li r3, 0x1
    bl PreloadEffectResources
    li r3, 0x9
    bl PreloadEffectResources
    li r3, 0x32
    bl PreloadItemResources
    li r3, 0x39
    bl PreloadItemResources
    li r3, 0x8
    bl PreloadItemResources
    mr r3, r30
    lmw r24, 0x10(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

extern "C" void Draw__16clCSSceneAttractFv(AttractPanel *self) {
    if (!self->done) {
        if (self->obj != 0) {
            self->obj->v14();
        }
        ServiceMode_UpdateScheduleGate();
        if (Backup_IsCardRwAvailable() && IsCardValid() == 1) {
            if (!ServiceEnable_Get() || ServiceValue_Get()) {
                Draw2D_SpriteScaledAlpha(0, 0x1553, 0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f);
            } else if (Sci2Card_GetReceiptTestFlag()) {
                Draw2D_SpriteScaledAlpha(0, 0x1554, 0, 8.0f, 8.0f, 1.0f, 1.0f, 1.0f);
            } else {
                Draw2D_SpriteScaledAlpha(0, 0x1554, 0, 8.0f, 8.0f, 1.0f, 1.0f, 0.0f);
            }
        }
        SpriteHandle_DrawSingleLayer(0);
        if (Scene_8014E0C4_rodata_80367488[self->idx].on) {
            float s = LUT_Sin12Bit(Saturate_Double(1.5f * self->t, 0.0f, 180.0f));
            int n = PcbSync_CountJoinedPcbsAdvancedKarts();
            CreditMgr_DrawCoinCreditBanner(0, 0xFFFFFF00 | ((unsigned int)(255.0f * s) & 0xFF), n);
            if ((self->t += 1.0f) >= 120.0f) {
                self->t = 0.0f;
                self->blink = (self->blink + 1) & 1;
            }
        } else {
            self->t = 0.0f;
            self->blink = 0;
        }
        SpriteHandle_DrawSingleLayer(6);
        HSD_StateInvalidate(-1);
    }
}

extern "C" asm void Update__16clCSSceneAttractFv(void) { /* 0x8014E804 size:0x960 */
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lis r3, Scene_8014E0C4_rodata_80363D30@ha
    stw r30, 0x18(r1)
    addi r30, r3, Scene_8014E0C4_rodata_80363D30@l
    li r3, 0x0
    stw r29, 0x14(r1)
    lwz r29, 0x30(r31)
    bl CreditMgr_GetCreditCount
    stw r3, 0x30(r31)
    lwz r0, 0x30(r31)
    cmpw r0, r29
    beq fn_8014E804_L_8014E8BC
    li r0, 0x1
    addi r3, r30, 0x3758
    stb r0, 0x34(r31)
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    lwzx r0, r3, r0
    cmplwi r0, 0x6
    beq fn_8014E804_L_8014E8BC
    li r29, 0x0
    fn_8014E804_L_8014E868:
    lwz r0, 0x0(r3)
    cmplwi r0, 0xf
    bge fn_8014E804_L_8014E8BC
    cmplwi r0, 0x6
    bne fn_8014E804_L_8014E8B0
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    beq fn_8014E804_L_8014E8A8
    bl GXDrawDone
    lwz r3, 0x8(r31)
    lwz r12, 0x0(r3)
    lwz r12, 0xc(r12)
    mtctr r12
    bctrl
    li r0, 0x0
    stw r0, 0x8(r31)
    fn_8014E804_L_8014E8A8:
    stw r29, 0xc(r31)
    b fn_8014E804_L_8014E8BC
    fn_8014E804_L_8014E8B0:
    addi r3, r3, 0xc
    addi r29, r29, 0x1
    b fn_8014E804_L_8014E868
    fn_8014E804_L_8014E8BC:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014E9B8
    lwz r12, 0x0(r3)
    lwz r12, 0x18(r12)
    mtctr r12
    bctrl
    clrlwi. r0, r3, 24
    beq fn_8014E804_L_8014E9B8
    bl GXDrawDone
    lwz r3, 0x8(r31)
    lwz r12, 0x0(r3)
    lwz r12, 0xc(r12)
    mtctr r12
    bctrl
    li r0, 0x0
    stw r0, 0x8(r31)
    bl StrPcb_GetInstance
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014E920
    bl StrPcb_GetInstance
    li r4, 0x1
    bl StrPcb_ResetCommands_Zero
    bl StrPcb_GetInstance
    bl StrPcb_ResetCommands_NeutralDefault
    fn_8014E804_L_8014E920:
    addi r29, r30, 0x3758
    fn_8014E804_L_8014E924:
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    lwz r3, 0xc(r31)
    mulli r0, r3, 0xc
    lwzx r0, r29, r0
    cmplwi r0, 0xd
    bne fn_8014E804_L_8014E960
    lbz r0, lbl_806D12E1(r13)
    cmplwi r0, 0x1
    bne fn_8014E804_L_8014E958
    addi r0, r3, 0x1
    stw r0, 0xc(r31)
    fn_8014E804_L_8014E958:
    li r0, 0x1
    stb r0, lbl_806D12E1(r13)
    fn_8014E804_L_8014E960:
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    lwzx r0, r29, r0
    cmplwi r0, 0xf
    blt fn_8014E804_L_8014E9A4
    li r0, 0x1
    li r3, 0x0
    stw r0, 0xc(r31)
    stb r3, 0x18(r31)
    lwz r0, lbl_806D10A0(r13)
    cmplwi r0, 0x0
    bne fn_8014E804_L_8014E994
    b fn_8014E804_L_8014E998
    fn_8014E804_L_8014E994:
    mr r3, r0
    fn_8014E804_L_8014E998:
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014E9A4
    bl TitleTracker_OnAttract_Stub
    fn_8014E804_L_8014E9A4:
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    lwzx r0, r29, r0
    cmplwi r0, 0x6
    beq fn_8014E804_L_8014E924
    fn_8014E804_L_8014E9B8:
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    bne fn_8014E804_L_8014F114
    lwz r0, 0xc(r31)
    addi r4, r30, 0x3758
    mulli r0, r0, 0xc
    lwzx r0, r4, r0
    stw r0, 0x10(r31)
    lwz r0, 0x10(r31)
    cmplwi r0, 0xe
    bgt fn_8014E804_L_8014F114
    lis r3, jumptable_8048FDCC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8048FDCC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x14(r31)
    addi r0, r3, 0x1
    stw r0, 0x14(r31)
    bl ServiceMode_UpdateScheduleGate
    bl OperationClock_Commit
    bl RaceFlow_ResetState_FullColdInit
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x80
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EAC0
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__17clCSPartsNintendo@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    stw r0, 0x0(r29)
    addi r0, r3, __vt__17clCSPartsNintendo@l
    addi r3, r29, 0x34
    stw r0, 0x0(r29)
    bl fn_801F6804
    li r0, 0x0
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x4(r29)
    stfs f0, 0x8(r29)
    stw r0, 0x10(r29)
    bl isJapanese
    cmpwi r3, 0x1
    bne fn_8014E804_L_8014EA7C
    addi r3, r29, 0x10
    addi r4, r30, 0x38a4
    bl TEXLoadPalette_Retry
    b fn_8014E804_L_8014EA88
    fn_8014E804_L_8014EA7C:
    addi r3, r29, 0x10
    addi r4, r30, 0x38bc
    bl TEXLoadPalette_Retry
    fn_8014E804_L_8014EA88:
    lwz r3, 0x10(r29)
    addi r4, r29, 0x14
    li r5, 0x0
    bl TEXBindPaletteEntry_RGB
    lwz r0, g_currentSceneState(r13)
    cmpwi r0, 0x5
    beq fn_8014E804_L_8014EAAC
    li r3, 0x4
    bl SetSyncTarget
    fn_8014E804_L_8014EAAC:
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    li r6, 0xff
    bl fn_8002CFB8
    fn_8014E804_L_8014EAC0:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x80
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EB4C
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__14clCSPartsNamco@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    stw r0, 0x0(r29)
    addi r0, r3, __vt__14clCSPartsNamco@l
    addi r3, r29, 0x34
    stw r0, 0x0(r29)
    bl fn_801F6804
    li r0, 0x0
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x4(r29)
    stfs f0, 0x8(r29)
    stw r0, 0x10(r29)
    bl isJapanese
    cmpwi r3, 0x1
    bne fn_8014E804_L_8014EB30
    addi r3, r29, 0x10
    addi r4, r30, 0x38d4
    bl TEXLoadPalette_Retry
    b fn_8014E804_L_8014EB3C
    fn_8014E804_L_8014EB30:
    addi r3, r29, 0x10
    addi r4, r30, 0x38e8
    bl TEXLoadPalette_Retry
    fn_8014E804_L_8014EB3C:
    lwz r3, 0x10(r29)
    addi r4, r29, 0x14
    li r5, 0x0
    bl TEXBindPaletteEntry_RGB
    fn_8014E804_L_8014EB4C:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    lbz r0, 0x18(r31)
    cmplwi r0, 0x0
    beq fn_8014E804_L_8014EB70
    li r3, 0x0
    bl fn_8014E0C4
    stw r3, 0x8(r31)
    b fn_8014E804_L_8014F114
    fn_8014E804_L_8014EB70:
    li r3, 0x1
    bl fn_8014E0C4
    stw r3, 0x8(r31)
    b fn_8014E804_L_8014F114
    bl fn_8014D848
    stw r3, 0x8(r31)
    b fn_8014E804_L_8014F114
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    add r3, r4, r0
    lwz r0, 0x4(r3)
    cmplwi r0, 0x1
    bne fn_8014E804_L_8014EBD0
    lwz r0, 0x1c(r31)
    cmpwi r0, 0x0
    beq fn_8014E804_L_8014EBD0
    cmpwi r0, 0x3
    beq fn_8014E804_L_8014EBD0
    ble fn_8014E804_L_8014EBC8
    li r0, 0x0
    stw r0, 0x1c(r31)
    b fn_8014E804_L_8014EBD0
    fn_8014E804_L_8014EBC8:
    li r0, 0x3
    stw r0, 0x1c(r31)
    fn_8014E804_L_8014EBD0:
    lwz r3, 0x1c(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    addi r3, r3, 0x1
    bl SetCourseParams
    li r3, 0x18
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EC34
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__16clCSPartsRanking@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x0(r29)
    addi r3, r3, __vt__16clCSPartsRanking@l
    li r0, 0x0
    stw r3, 0x0(r29)
    stw r0, 0x4(r29)
    stfs f0, 0x8(r29)
    stb r0, 0x10(r29)
    stfs f0, 0xc(r29)
    lwz r0, g_cupId(r13)
    stw r0, 0x14(r29)
    bl DrawManager_GetOrCreate
    fn_8014E804_L_8014EC34:
    stw r29, 0x8(r31)
    lwz r3, 0x1c(r31)
    addi r0, r3, 0x1
    cmpwi r0, 0x6
    stw r0, 0x1c(r31)
    blt fn_8014E804_L_8014F114
    li r0, 0x0
    stw r0, 0x1c(r31)
    b fn_8014E804_L_8014F114
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    add r3, r4, r0
    lwz r29, 0x4(r3)
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x28
    bl Alloc
    mr. r30, r3
    beq fn_8014E804_L_8014ED58
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__14clCSPartsTitle@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    stw r0, 0x0(r30)
    addi r0, r3, __vt__14clCSPartsTitle@l
    stw r0, 0x0(r30)
    bl Backup_GetRegion
    stw r3, 0x4(r30)
    li r4, 0x0
    lfs f0, lbl_806D8064(r2)
    li r0, 0x1
    stw r4, 0x8(r30)
    li r3, 0x0
    stfs f0, 0xc(r30)
    stb r0, 0x10(r30)
    stw r4, 0x14(r30)
    stw r29, 0x18(r30)
    stb r4, 0x1c(r30)
    bl CreditMgr_GetCreditCount
    stw r3, 0x20(r30)
    lwz r0, 0x4(r30)
    cmpwi r0, 0x0
    bne fn_8014E804_L_8014ED04
    li r3, 0x30
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014ECFC
    li r4, 0x138
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_8014E804_L_8014ECFC:
    stw r29, 0x24(r30)
    b fn_8014E804_L_8014ED28
    fn_8014E804_L_8014ED04:
    li r3, 0x30
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014ED24
    li r4, 0x107
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_8014E804_L_8014ED24:
    stw r29, 0x24(r30)
    fn_8014E804_L_8014ED28:
    lwz r3, 0x24(r30)
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014ED44
    li r0, 0x1
    stw r0, 0x4(r3)
    lwz r3, 0x24(r30)
    bl SpriteAnim_SeekEnd
    fn_8014E804_L_8014ED44:
    mr r3, r30
    lwz r12, 0x0(r30)
    lwz r12, 0x10(r12)
    mtctr r12
    bctrl
    fn_8014E804_L_8014ED58:
    stw r30, 0x8(r31)
    mr r3, r31
    lwz r12, 0x0(r31)
    lwz r12, 0x14(r12)
    mtctr r12
    bctrl
    b fn_8014E804_L_8014F114
    lwz r0, 0xc(r31)
    mulli r0, r0, 0xc
    add r3, r4, r0
    lwz r29, 0x4(r3)
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x28
    bl Alloc
    mr. r30, r3
    beq fn_8014E804_L_8014EE70
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__14clCSPartsTitle@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    stw r0, 0x0(r30)
    addi r0, r3, __vt__14clCSPartsTitle@l
    stw r0, 0x0(r30)
    bl Backup_GetRegion
    stw r3, 0x4(r30)
    li r0, 0x0
    lfs f0, lbl_806D8064(r2)
    li r3, 0x0
    stw r0, 0x8(r30)
    stfs f0, 0xc(r30)
    stb r0, 0x10(r30)
    stw r0, 0x14(r30)
    stw r29, 0x18(r30)
    stb r0, 0x1c(r30)
    bl CreditMgr_GetCreditCount
    stw r3, 0x20(r30)
    lwz r0, 0x4(r30)
    cmpwi r0, 0x0
    bne fn_8014E804_L_8014EE1C
    li r3, 0x30
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EE14
    li r4, 0x138
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_8014E804_L_8014EE14:
    stw r29, 0x24(r30)
    b fn_8014E804_L_8014EE40
    fn_8014E804_L_8014EE1C:
    li r3, 0x30
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EE3C
    li r4, 0x107
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_8014E804_L_8014EE3C:
    stw r29, 0x24(r30)
    fn_8014E804_L_8014EE40:
    lwz r3, 0x24(r30)
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014EE5C
    li r0, 0x1
    stw r0, 0x4(r3)
    lwz r3, 0x24(r30)
    bl SpriteAnim_SeekEnd
    fn_8014E804_L_8014EE5C:
    mr r3, r30
    lwz r12, 0x0(r30)
    lwz r12, 0x10(r12)
    mtctr r12
    bctrl
    fn_8014E804_L_8014EE70:
    stw r30, 0x8(r31)
    b fn_8014E804_L_8014F114
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x20
    bl Alloc
    mr. r30, r3
    beq fn_8014E804_L_8014EF7C
    lis r4, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r3, __vt__15clCSPartsNamcam@ha
    addi r0, r4, __vt__Q216clCSSceneAttract15clTaskInterface@l
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x0(r30)
    addi r3, r3, __vt__15clCSPartsNamcam@l
    li r0, 0x0
    stw r3, 0x0(r30)
    stw r0, 0x4(r30)
    stfs f0, 0x8(r30)
    stfs f0, 0xc(r30)
    stfs f0, 0x14(r30)
    bl isJapanese
    stw r3, 0x18(r30)
    li r0, 0x0
    stb r0, 0x1c(r30)
    stw r0, 0x10(r30)
    bl VBlankValue_Get
    clrlwi. r0, r3, 24
    beq fn_8014E804_L_8014EEE8
    li r0, 0x1
    stb r0, 0x1c(r30)
    fn_8014E804_L_8014EEE8:
    lbz r0, 0x1c(r30)
    cmplwi r0, 0x0
    bne fn_8014E804_L_8014EF7C
    li r3, 0x8
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EF24
    li r0, 0x0
    lis r3, 0x5
    stb r0, 0x0(r29)
    subi r3, r3, 0x5000
    stb r0, 0x1(r29)
    stw r0, 0x4(r29)
    bl FUN_8003b120
    stw r3, 0x4(r29)
    fn_8014E804_L_8014EF24:
    stw r29, 0x10(r30)
    lwz r29, 0x10(r30)
    bl GetVBlankFlag
    clrlwi. r0, r3, 24
    beq fn_8014E804_L_8014EF7C
    lbz r0, 0x0(r29)
    cmplwi r0, 0x1
    bne fn_8014E804_L_8014EF68
    bl GetVBlankFlag
    clrlwi. r0, r3, 24
    beq fn_8014E804_L_8014EF68
    lbz r0, 0x0(r29)
    cmplwi r0, 0x0
    beq fn_8014E804_L_8014EF68
    li r0, 0x0
    stb r0, 0x0(r29)
    bl NamCam_End
    fn_8014E804_L_8014EF68:
    li r3, 0x1
    li r0, 0x0
    stb r3, 0x0(r29)
    stb r0, 0x1(r29)
    bl NamCam_Init
    fn_8014E804_L_8014EF7C:
    stw r30, 0x8(r31)
    b fn_8014E804_L_8014F114
    lwz r3, 0x20(r31)
    bl fn_80163614
    stw r3, 0x8(r31)
    lwz r3, 0x20(r31)
    addi r0, r3, 0x1
    cmpwi r0, 0x4
    stw r0, 0x20(r31)
    blt fn_8014E804_L_8014F114
    li r0, 0x0
    stw r0, 0x20(r31)
    b fn_8014E804_L_8014F114
    lbz r0, 0x18(r31)
    cmplwi r0, 0x0
    beq fn_8014E804_L_8014EFE8
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x580
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014EFE0
    li r4, 0x0
    li r5, -0x1
    bl __ct__15clCSPartsSales2FUci
    fn_8014E804_L_8014EFE0:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    fn_8014E804_L_8014EFE8:
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x580
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F00C
    li r4, 0x1
    li r5, -0x1
    bl __ct__15clCSPartsSales2FUci
    fn_8014E804_L_8014F00C:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    lwz r3, 0x14(r31)
    addi r0, r3, 0x1
    stw r0, 0x14(r31)
    bl ServiceMode_UpdateScheduleGate
    bl OperationClock_Commit
    bl RaceFlow_ResetState_FullColdInit
    lwz r0, 0x40(r31)
    cmpwi r0, 0x0
    beq fn_8014E804_L_8014F05C
    li r3, 0x1c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F054
    li r4, 0x0
    li r5, 0x0
    bl __ct__14clCSPartsRogo2Fii
    fn_8014E804_L_8014F054:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F07C
    fn_8014E804_L_8014F05C:
    li r3, 0x1c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F078
    li r4, 0x0
    li r5, 0x1
    bl __ct__14clCSPartsRogo2Fii
    fn_8014E804_L_8014F078:
    stw r29, 0x8(r31)
    fn_8014E804_L_8014F07C:
    li r0, 0x1
    stw r0, 0x40(r31)
    b fn_8014E804_L_8014F114
    li r3, 0x1c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F0A4
    li r4, 0x1
    li r5, 0x0
    bl __ct__14clCSPartsRogo2Fii
    fn_8014E804_L_8014F0A4:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    li r3, 0x1c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F0C8
    li r4, 0x2
    li r5, 0x2
    bl __ct__14clCSPartsRogo2Fii
    fn_8014E804_L_8014F0C8:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    li r3, 0x1c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F0EC
    li r4, 0x3
    li r5, 0x1
    bl __ct__14clCSPartsRogo2Fii
    fn_8014E804_L_8014F0EC:
    stw r29, 0x8(r31)
    b fn_8014E804_L_8014F114
    bl Frame_PostDrawOverlay
    bl Frame_UpdatePerFrameState
    li r3, 0x2c
    bl Alloc
    mr. r29, r3
    beq fn_8014E804_L_8014F110
    bl __ct__16clCSPartsNamcam2Fv
    fn_8014E804_L_8014F110:
    stw r29, 0x8(r31)
    fn_8014E804_L_8014F114:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq fn_8014E804_L_8014F138
    lwz r12, 0x0(r3)
    lwz r12, 0x10(r12)
    mtctr r12
    bctrl
    li r3, 0x0
    bl fn_801B7CD0
    fn_8014E804_L_8014F138:
    lbz r4, 0x3c(r31)
    li r3, 0x0
    bl fn_801699D8
    bl RumbleUpdate
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

extern "C" void Update__14clCSPartsTitleFv(CreditPanel *self) {
    float fade;
    int prev;
    int start;

    if (self->state == 9) {
        return;
    }
    if (!self->on) {
        self->on = 1;
    }
    if (self->sprite != 0) {
        Sprite_AdvanceAnim(self->sprite, 0.0165f);
    }
    prev = self->credits;
    self->credits = CreditMgr_GetCreditCount(0);
    if (self->credits != prev) {
        self->timer = 0;
    }
    self->timer++;
    fade = lbl_806D8060;
    if (self->alpha && self->timer < (int)fade) {
        self->alpha = Saturate_Double(1.0f - self->timer / fade, 0.0f, 1.0f);
    }
    start = self->duration - (int)fade;
    if (self->timer > start) {
        self->alpha = Saturate_Double((self->timer - start) / fade, 0.0f, 1.0f);
    } else {
        self->alpha = 0.0f;
    }
    if (self->timer >= self->duration) {
        self->state = 9;
    }
}

extern "C" DemoPanel *__dt__16clCSSceneAttractFv(DemoPanel *self, short flag) {
    if (self != 0) {
        self->vt = __vt__16clCSSceneAttract;
        fn_80120A08(0x1553);
        fn_80120A08(0x1554);
        if (self->f8 != 0) {
            GXDrawDone();
            self->f8->vC();
            self->f8 = 0;
        }
        fn_801B7CD0(0);
        CreditMgr_SetActiveSlot(0);
        Scene_8014E0C4_bss_806D1580 = 0;
        ClSound_SetAttractMode(0);
        fn_8002CFB8(0, 0, 0, 0xFF);
        fn_801699D8(0, 0);
        fn_80169C44();
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        SetResourceLoadingFlag(0);
        if (self != 0) {
            self->vt = __vt__16clSceneInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

class ModeScene {
public:
    virtual void _keyModeScene();
    ModeScene() { done = 0; }
    virtual ~ModeScene();
    unsigned char done;
};

class StatusScene : public ModeScene {
public:
    virtual void _keyStatusScene();
    StatusScene();
    int f8;
    int fC;
    int f10;
    int f14;
    unsigned char f18;
    int f1C;
    int f20;
    char pad24[4];
    float f28;
    int f2C;
    int credits;
    unsigned char f34;
    int f38;
    unsigned char rumble;
    int f40;
};

StatusScene::StatusScene() {
    f14 = 0;
    f8 = 0;
    fC = 0;
    f10 = 0;
    f18 = 1;
    f28 = 0.0f;
    f2C = 0;
    credits = CreditMgr_GetCreditCount(0);
    f34 = 0;
    f38 = 0;
    if ((int)((unsigned char *)lbl_80598A60)[0x20] == 2) {
        rumble = 0;
    } else {
        rumble = 1;
    }
    rumble = 0;
    f1C = 0;
    f20 = 0;
    f40 = 0;
    if (lbl_806D12E2 == 0) {
        f40 = 1;
        fC = 1;
    }
    lbl_806D12E2 = 0;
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
    fn_801699D8(0, rumble);
    if ((int)g_currentSceneState != 5) {
        SetSyncTarget(4);
    }
    SetLocalPcbRole(0);
    lbl_806D12B0 = 0;
    SetResourceLoadingFlag(0);
    lbl_806D117C = CreditMgr_GetCreditCount(0) <= 0;
    CreditMgr_SetActiveSlot(0);
    Scene_8014E0C4_bss_806D1580 = (StatusInfo *)this;
    ClSound_SetAttractMode(1);
    fn_801B7CD0(0);
    PreloadResource(0x1553);
    PreloadResource(0x1554);
}

extern "C" void Release__16clCSSceneAttractFv(VObj *p) {
    delete p;
}

extern "C" void fn_8014F5E0(void) {
    char *s = (char *)Scene_8014E0C4_rodata_80363D30;
    if (Scene_8014E0C4_bss_806D1580 != 0) {
        OverlayText(1, 1, 2, s + 0x38F8, Scene_8014E0C4_bss_806D1580->f14);
        OverlayText(1, 1, 3, s + 0x3908, Scene_8014E0C4_bss_806D1580->fC);
        OverlayText(1, 1, 4, s + 0x3918, Scene_8014E0C4_bss_806D1580->f10);
        OverlayText(1, 1, 5, s + 0x3928, Scene_8014E0C4_data_8048FD50[Scene_8014E0C4_bss_806D1580->f10]);
    }
}

extern "C" void *fn_8014F6A4(void) {
    return new Panel44;
}

extern "C" unsigned char IsDone__16clCSPartsNamcam2Fv(StateObj *o) {
    return o->state == 9;
}

extern "C" CamPanel *__dt__16clCSPartsNamcam2Fv(CamPanel *self, short flag) {
    if (self != 0) {
        NamCamObj *cam;
        self->vt = __vt__16clCSPartsNamcam2;
        if (self->cam != 0) {
            cam = self->cam;
            if (GetVBlankFlag() && cam->active) {
                cam->active = 0;
                NamCam_End();
            }
            cam = self->cam;
            if (cam != 0) {
                MemoryManager_Free(cam->buf);
                if (GetVBlankFlag()) {
                    if (GetVBlankFlag() && cam->active) {
                        cam->active = 0;
                        NamCam_End();
                    }
                    cam->buf = 0;
                }
                MemoryManager_TimedFree(cam);
            }
        }
        if (self->sprA != 0) {
            Sprite_Destroy(self->sprA, 1);
        }
        if (self->sprB != 0) {
            Sprite_Destroy(self->sprB, 1);
        }
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Release__16clCSPartsNamcam2Fv(VObj *p) {
    delete p;
}

extern "C" void Draw__16clCSPartsNamcam2Fv(FadeHolder *self) {
    SpriteHandle_DrawSingleLayer(0);
    if (self->fade != 0) {
        FlashFadeOverlay_Draw(self->fade, 99.0f, 3.0f, 539.0f, 285.0f, (float)lbl_80598A60[0x13], (float)lbl_80598A60[0x12]);
    }
    SpriteHandle_DrawSingleLayer(4);
    SpriteHandle_DrawSingleLayer(5);
    SpriteHandle_DrawSingleLayer(6);
}

extern "C" void Update__16clCSPartsNamcam2Fv(NamCamPanel *self) {
    float fade;
    NamCamObj *cam;
    char info[0xC];
    void *handle;

    if (self->state == 9) {
        return;
    }
    Draw2D_Sprite(0, 0x1499, 0, 320.0f, 240.0f);
    Draw2D_Sprite(5, 0x149B, 0, 97.0f, 284.0f);
    Draw2D_Sprite(5, 0x149C, 0, 544.0f, 284.0f);
    if (self->logo) {
        Draw2D_Sprite(6, 0x50D, 0, 320.0f, 160.0f);
    }
    SprSlot_ClearAll();
    if (self->sprA != 0) {
        Sprite_AdvanceAnim(self->sprA, 0.0165f);
    }
    if (self->sprA != 0) {
        SpriteAnim_Draw(self->sprA);
    }
    if (self->sprB != 0) {
        self->scroll += 4.0f;
        if (640.0f + self->width < self->scroll) {
            self->scroll = 0.0f;
        }
        {
            float ofs = 0.0f;
            float left = 640.0f + self->width - self->scroll - self->width;
            self->sprB->SetPos(left + ofs, 409.0f);
            self->sprB->z = ofs;
        }
        Sprite_AdvanceAnim(self->sprB, 0.0165f);
        SpriteAnim_Draw(self->sprB);
    }
    cam = self->cam;
    if (cam != 0 && GetVBlankFlag() && cam->active) {
        if (NamCam_GetImageHandle(&handle, 0) == 1) {
            NamCam_LoadImage(handle, cam->buf, info);
            cam->loaded = 1;
        }
    }
    fade = lbl_806D8060;
    switch (self->state) {
    case 0:
        self->t += 1.0f;
        if (self->t < fade) {
            self->alpha = Saturate_Double(1.0f - self->t / fade, 0.0f, 1.0f);
        } else {
            self->alpha = 0.0f;
        }
        if (self->t >= 600.0f) {
            SetSyncTarget(5);
            self->state = 1;
            self->t = 0.0f;
        }
        break;
    case 1:
        self->alpha = 0.0f;
        if (PcbSync_AllKartsInValidSelectState()) {
            self->state = 2;
            self->t = 0.0f;
        }
        break;
    case 2:
        self->t += 1.0f;
        self->alpha = Saturate_Double(self->t / fade, 0.0f, 1.0f);
        if (self->t >= fade) {
            self->state = 9;
        }
        break;
    }
    if (0.0f < self->alpha) {
        ResCtrl c;
        ResCtrl_Clear(&c);
        c.mode = 2;
        c.Show(320.0f, 240.0f, 1.0f);
        c.SetSize(640.0f, 480.0f);
        c.SetColor((unsigned char)(255.0f * self->alpha));
        SpriteHandle_DrawOnce(&c, 7);
    }
}

class SceneBase {
public:
    virtual void _keySceneBase();

    virtual ~SceneBase();
};

class SceneSprite {
public:
    char pad0[4];
    int mode;
    char pad8[4];
    float x;
    float y;
    char pad14[0x1C];
    SceneSprite(int id, int a, int b);
    void SetPos(float px, float py) {
        x = px;
        y = py;
    }
};

class NamCamC {
public:
    unsigned char active;
    unsigned char loaded;
    void *buf;
    NamCamC() {
        active = 0;
        loaded = 0;
        buf = 0;
        buf = FUN_8003b120(0x4B000);
    }
    void Stop() {
        if (GetVBlankFlag() && active) {
            active = 0;
            NamCam_End();
        }
    }
    void Start() {
        if (GetVBlankFlag()) {
            if (active == 1) {
                Stop();
            }
            active = 1;
            loaded = 0;
            NamCam_Init();
        }
    }
};

class NamCamPanelC : public SceneBase {
public:
    virtual void _keyNamCamPanelC();
    NamCamPanelC();
    int state;
    float t;
    float scroll;
    NamCamC *cam;
    float alpha;
    int mode;
    unsigned char logo;
    SceneSprite *sprA;
    SceneSprite *sprB;
    float width;
};

NamCamPanelC::NamCamPanelC() {
    state = 0;
    t = 0.0f;
    scroll = 0.0f;
    alpha = 1.0f;
    mode = isJapanese();
    if (!VBlankValue_Get()) {
        NamCamC *c;
        logo = 0;
        cam = new NamCamC;
        c = cam;
        c->Start();
    } else {
        logo = 1;
        cam = 0;
    }
    sprA = new SceneSprite(0x1AE, 1, 0);
    if (sprA != 0) {
        sprA->SetPos(320.0f, 137.0f);
    }
    if (Backup_GetRegion() == 0) {
        sprB = new SceneSprite(0x13D, 1, 0);
        width = 450.0f;
    } else {
        sprB = new SceneSprite(0x10B, 1, 0);
        width = 790.0f;
    }
}

extern "C" unsigned char IsDone__14clCSPartsRogo2Fv(unsigned char *o) {
    return o[4];
}

extern "C" Base *__dt__14clCSPartsRogo2Fv(Base *self, short flag) {
    if (self != 0) {
        self->vt = __vt__14clCSPartsRogo2;
        if (((void **)self)[2] != 0) {
            Sprite_Destroy(((void **)self)[2], 1);
        }
        __destroy_new_array(((void **)self)[3], (void *)dtor_800869D0);
        ((void **)self)[3] = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        fn_8002CFB8(0, 0, 0, 0);
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Release__14clCSPartsRogo2Fv(VObj *p) {
    delete p;
}

extern "C" void Draw__14clCSPartsRogo2Fv(TextPanelB *self) {
    float a;
    if (self->sprite != 0) {
        SpriteAnim_Draw(self->sprite);
    }
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (0.0f < (a = self->alpha)) {
        unsigned int col;
        void *r;
        fn_801F93EC(&self->text->top, 153.0f, 416.0f);
        fn_801F93D0(&self->text->top, 1.0f, 1.0f);
        col = 0xFFFFFF00 | ((int)(255.0f * a) & 0xFF);
        self->text->top.color = col;
        r = fn_801F8E58();
        fn_801F8A34(r, &self->text->top, 0);
        fn_801F93EC(&self->text->bottom, 153.0f, 442.0f);
        fn_801F93D0(&self->text->bottom, 1.0f, 1.0f);
        self->text->bottom.color = col;
        r = fn_801F8E58();
        fn_801F8A34(r, &self->text->bottom, 0);
    }
    SpriteHandle_DrawSingleLayer(0);
}

extern "C" void Update__14clCSPartsRogo2Fv(TextPanel *self) {
    SprSlot_ClearAll();
    if (self->sprite != 0) {
        if (!Sprite_AdvanceAnim(self->sprite, 0.0165f)) {
            Sprite_Destroy(self->sprite, 1);
            self->sprite = 0;
            self->done = 1;
        }
    }
    self->timer++;
    switch (self->state) {
    case 0:
        self->alpha += 0.016666668f;
        if (1.0f < self->alpha) {
            self->alpha = 1.0f;
        }
        break;
    case 1:
        break;
    case 2:
        if (self->timer > 180) {
            self->alpha = self->alpha - 0.016666668f;
            if (self->alpha < 0.0f) {
                self->alpha = 0.0f;
            }
        }
        break;
    }
}

extern "C" asm void __ct__14clCSPartsRogo2Fii(void) { /* 0x801500F4 size:0x1B8 */
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r7, __vt__Q216clCSSceneAttract15clTaskInterface@ha
    lis r6, __vt__14clCSPartsRogo2@ha
    stw r0, 0x34(r1)
    addi r0, r6, __vt__14clCSPartsRogo2@l
    lis r8, Scene_8014E0C4_rodata_80363D30@ha
    stmw r26, 0x18(r1)
    mr r29, r3
    addi r3, r7, __vt__Q216clCSSceneAttract15clTaskInterface@l
    addi r31, r8, Scene_8014E0C4_rodata_80363D30@l
    mr r27, r4
    mr r30, r5
    stw r3, 0x0(r29)
    stw r0, 0x0(r29)
    lwz r5, 0x3638(r31)
    lwz r4, 0x363c(r31)
    lwz r3, 0x3640(r31)
    lwz r0, 0x3644(r31)
    stw r5, 0x8(r1)
    stw r4, 0xc(r1)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    bl SpriteHandle_ResetAll
    li r0, 0x0
    li r3, 0x30
    stb r0, 0x4(r29)
    stw r0, 0x8(r29)
    bl Alloc
    mr. r26, r3
    beq fn_801500F4_L_80150188
    slwi r0, r27, 2
    addi r4, r1, 0x8
    lwzx r4, r4, r0
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_801500F4_L_80150188:
    stw r26, 0x8(r29)
    lwz r3, 0x8(r29)
    cmplwi r3, 0x0
    beq fn_801500F4_L_801501A0
    li r0, 0x7
    stw r0, 0x4(r3)
    fn_801500F4_L_801501A0:
    lwz r0, 0x8(r29)
    cmplwi r0, 0x0
    bne fn_801500F4_L_801501B4
    li r0, 0x1
    stb r0, 0x4(r29)
    fn_801500F4_L_801501B4:
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    li r6, 0x0
    bl fn_8002CFB8
    li r3, 0x470
    bl FUN_8003b120
    mr. r28, r3
    beq fn_801500F4_L_801501F8
    lis r4, fn_80149214@ha
    lis r5, dtor_800869D0@ha
    addi r4, r4, fn_80149214@l
    li r6, 0x230
    addi r5, r5, dtor_800869D0@l
    li r7, 0x2
    bl __construct_new_array
    mr r28, r3
    fn_801500F4_L_801501F8:
    stw r28, 0xc(r29)
    li r0, 0x0
    lwz r3, 0xc(r29)
    stw r0, 0x18(r3)
    lwz r3, 0xc(r29)
    stw r0, 0x248(r3)
    bl AmSys_GetInfo
    mr r28, r3
    lwz r3, 0xc(r29)
    addi r4, r31, 0x3884
    addi r5, r28, 0x18
    crxor 6, 6, 6
    bl TexMgr_SetTexture
    lwz r3, 0xc(r29)
    addi r4, r31, 0x3894
    addi r5, r28, 0x2c
    addi r3, r3, 0x230
    crxor 6, 6, 6
    bl TexMgr_SetTexture
    stw r30, 0x10(r29)
    li r0, 0x0
    cmpwi r30, 0x1
    stw r0, 0x14(r29)
    beq fn_801500F4_L_80150280
    bge fn_801500F4_L_80150268
    cmpwi r30, 0x0
    bge fn_801500F4_L_80150274
    b fn_801500F4_L_80150294
    fn_801500F4_L_80150268:
    cmpwi r30, 0x3
    bge fn_801500F4_L_80150294
    b fn_801500F4_L_8015028C
    fn_801500F4_L_80150274:
    lfs f0, lbl_806D8064(r2)
    stfs f0, 0x18(r29)
    b fn_801500F4_L_80150294
    fn_801500F4_L_80150280:
    lfs f0, lbl_806D8068(r2)
    stfs f0, 0x18(r29)
    b fn_801500F4_L_80150294
    fn_801500F4_L_8015028C:
    lfs f0, lbl_806D8068(r2)
    stfs f0, 0x18(r29)
    fn_801500F4_L_80150294:
    mr r3, r29
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

extern "C" asm void fn_801502AC(void) { /* 0x801502AC size:0x370 */
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, Scene_8014E0C4_rodata_80363D30@ha
    stw r0, 0x34(r1)
    mulli r0, r4, 0x18
    stmw r25, 0x14(r1)
    addi r31, r5, Scene_8014E0C4_rodata_80363D30@l
    mr r27, r3
    addi r3, r31, 0x31c0
    add r29, r3, r0
    lwzu r0, 0x4(r29)
    cmpwi r0, -0x1
    beq fn_801502AC_L_80150608
    slwi r30, r4, 2
    slwi r4, r0, 2
    add r26, r27, r30
    addi r3, r31, 0x638
    lwz r0, 0x28(r26)
    lwzx r28, r3, r4
    cmplwi r0, 0x0
    bne fn_801502AC_L_80150418
    li r3, 0x3090
    bl Alloc
    mr. r25, r3
    beq fn_801502AC_L_80150334
    mr r4, r28
    bl Scene3D_Init
    lis r3, __vt__9clACamera@ha
    lfs f1, lbl_806D806C(r2)
    addi r0, r3, __vt__9clACamera@l
    lfs f0, lbl_806D8064(r2)
    stw r0, 0x0(r25)
    stfs f1, 0x3088(r25)
    stfs f0, 0x308c(r25)
    fn_801502AC_L_80150334:
    stw r25, 0x28(r26)
    lwz r25, 0x28(r26)
    cmplwi r25, 0x0
    beq fn_801502AC_L_801503C4
    lwz r0, 0x4(r25)
    cmplwi r0, 0x0
    beq fn_801502AC_L_801503C4
    li r0, 0x1
    lfs f1, lbl_806D8064(r2)
    stb r0, 0x3084(r25)
    lfs f0, lbl_806D8068(r2)
    stfs f1, 0x308c(r25)
    stfs f0, 0x3088(r25)
    lwz r3, 0x2c(r25)
    cmplwi r3, 0x0
    bne fn_801502AC_L_8015037C
    li r4, 0x0
    b fn_801502AC_L_801503A8
    fn_801502AC_L_8015037C:
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne fn_801502AC_L_80150390
    li r4, 0x0
    b fn_801502AC_L_801503A8
    fn_801502AC_L_80150390:
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne fn_801502AC_L_801503A4
    li r4, 0x0
    b fn_801502AC_L_801503A8
    fn_801502AC_L_801503A4:
    lwz r4, 0x0(r3)
    fn_801502AC_L_801503A8:
    lwz r3, 0x4(r25)
    bl HSD_CObjAddAnim
    lwz r3, 0x4(r25)
    lfs f1, 0x308c(r25)
    bl HSD_CObjReqAnim
    lwz r3, 0x4(r25)
    bl HSD_CObjAnim
    fn_801502AC_L_801503C4:
    lwz r25, 0x28(r26)
    cmplwi r25, 0x0
    beq fn_801502AC_L_80150418
    lfs f0, lbl_806D806C(r2)
    lfs f1, 0x3088(r25)
    fcmpu cr0, f0, f1
    beq fn_801502AC_L_80150418
    lbz r0, 0x3084(r25)
    cmplwi r0, 0x0
    beq fn_801502AC_L_801503F8
    li r0, 0x0
    stb r0, 0x3084(r25)
    b fn_801502AC_L_80150404
    fn_801502AC_L_801503F8:
    lfs f0, 0x308c(r25)
    fadds f0, f0, f1
    stfs f0, 0x308c(r25)
    fn_801502AC_L_80150404:
    lwz r3, 0x4(r25)
    lfs f1, 0x308c(r25)
    bl HSD_CObjReqAnim
    lwz r3, 0x4(r25)
    bl HSD_CObjAnim
    fn_801502AC_L_80150418:
    add r25, r27, r30
    lwz r0, 0x7c(r25)
    cmplwi r0, 0x0
    bne fn_801502AC_L_80150448
    li r3, 0x28
    bl Alloc
    mr. r26, r3
    beq fn_801502AC_L_80150444
    mr r4, r28
    li r5, 0x1
    bl SceneModel_Init
    fn_801502AC_L_80150444:
    stw r26, 0x7c(r25)
    fn_801502AC_L_80150448:
    add r30, r27, r30
    lwz r0, 0xd0(r30)
    cmplwi r0, 0x0
    bne fn_801502AC_L_80150608
    li r3, 0x5c
    bl Alloc
    mr. r25, r3
    beq fn_801502AC_L_80150474
    mr r4, r28
    li r5, 0x0
    bl clNormal3D_Construct
    fn_801502AC_L_80150474:
    stw r25, 0xd0(r30)
    lwz r3, 0xd0(r30)
    cmplwi r3, 0x0
    beq fn_801502AC_L_8015049C
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lfs f2, lbl_806D8068(r2)
    fmr f3, f1
    fmr f4, f1
    bl clNormal3D_SetScale
    fn_801502AC_L_8015049C:
    lwz r3, 0xd0(r30)
    cmplwi r3, 0x0
    beq fn_801502AC_L_801504AC
    bl clNormal3D_Exec
    fn_801502AC_L_801504AC:
    lwz r0, 0x0(r29)
    cmpwi r0, 0x15
    bne fn_801502AC_L_80150608
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3938
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x394c
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3960
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3974
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3988
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x399c
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x39b0
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x39c4
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x39d8
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x39ec
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3a00
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    lwz r3, 0xd0(r30)
    addi r4, r31, 0x3a14
    bl ResolveJointByName
    mr r4, r3
    lwz r3, 0xd0(r30)
    li r5, 0x10
    bl JObj_Hide
    fn_801502AC_L_80150608:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

extern "C" asm void fn_8015061C(void) { /* 0x8015061C size:0x308 */
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x6
    lis r6, Scene_8014E0C4_rodata_80363D30@ha
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r31, r3
    mr r26, r5
    addi r30, r6, Scene_8014E0C4_rodata_80363D30@l
    beq fn_8015061C_L_801507A0
    bge fn_8015061C_L_80150658
    cmpwi r4, 0x4
    beq fn_8015061C_L_80150668
    bge fn_8015061C_L_801506D8
    b fn_8015061C_L_80150910
    fn_8015061C_L_80150658:
    cmpwi r4, 0x8
    beq fn_8015061C_L_801508BC
    bge fn_8015061C_L_80150910
    b fn_8015061C_L_8015087C
    fn_8015061C_L_80150668:
    mr r30, r31
    mr r29, r31
    li r27, 0x0
    fn_8015061C_L_80150674:
    lwz r3, 0x124(r30)
    cmplwi r3, 0x0
    beq fn_8015061C_L_80150688
    li r4, 0x1
    bl KartDriver_Dtor
    fn_8015061C_L_80150688:
    lwz r3, 0x150(r30)
    cmplwi r3, 0x0
    beq fn_8015061C_L_8015069C
    li r4, 0x1
    bl VisualEffectHolder_Dtor
    fn_8015061C_L_8015069C:
    li r4, 0x0
    addi r0, r27, 0x38c
    stw r4, 0x124(r30)
    addi r3, r29, 0x17c
    stw r4, 0x150(r30)
    stbx r4, r31, r0
    bl PSMTXIdentity
    addi r27, r27, 0x1
    li r0, 0x0
    cmpwi r27, 0xb
    stw r0, g_playerRenderObj(r13)
    addi r30, r30, 0x4
    addi r29, r29, 0x30
    blt fn_8015061C_L_80150674
    b fn_8015061C_L_80150910
    fn_8015061C_L_801506D8:
    mr r28, r31
    addi r29, r30, 0x34d0
    li r27, 0x0
    fn_8015061C_L_801506E4:
    lwz r0, 0x0(r29)
    cmpw r26, r0
    bne fn_8015061C_L_80150784
    li r3, 0x384
    bl Alloc
    mr. r30, r3
    beq fn_8015061C_L_80150704
    bl KartDriver_New_Empty
    fn_8015061C_L_80150704:
    stw r30, 0x124(r31)
    lwz r3, 0x124(r31)
    cmplwi r3, 0x0
    beq fn_8015061C_L_80150730
    lwz r5, 0x0(r29)
    mr r7, r27
    addi r6, r28, 0x17c
    li r4, 0x0
    li r8, 0x0
    li r9, 0x2
    bl KartDriver_Init
    fn_8015061C_L_80150730:
    li r3, 0x154
    bl Alloc
    mr. r30, r3
    beq fn_8015061C_L_80150760
    lfs f1, lbl_806D8064(r2)
    li r4, 0x0
    lwz r5, 0x124(r31)
    li r7, 0x1
    fmr f2, f1
    lwz r6, 0x0(r29)
    fmr f3, f1
    bl TornadoEffect_Ctor
    fn_8015061C_L_80150760:
    stw r30, 0x150(r31)
    lfs f1, lbl_806D8064(r2)
    lwz r3, 0x150(r31)
    lfs f2, lbl_806D8068(r2)
    bl TireEffect_ResetSpin
    cmpwi r27, 0x0
    bne fn_8015061C_L_80150784
    lwz r0, 0x124(r31)
    stw r0, g_playerRenderObj(r13)
    fn_8015061C_L_80150784:
    addi r27, r27, 0x1
    addi r31, r31, 0x4
    cmpwi r27, 0xb
    addi r28, r28, 0x30
    addi r29, r29, 0xc
    blt fn_8015061C_L_801506E4
    b fn_8015061C_L_80150910
    fn_8015061C_L_801507A0:
    lwz r3, 0x1c(r31)
    cmplwi r3, 0x0
    beq fn_8015061C_L_801507B4
    li r4, 0x1
    bl CourseEnvironment_Dtor
    fn_8015061C_L_801507B4:
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x1c(r31)
    li r4, 0x0
    stw r0, g_raceCamera(r13)
    bl SetActiveCamera
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq fn_8015061C_L_801507F0
    beq fn_8015061C_L_801507F0
    lwz r12, 0x0(r3)
    li r4, 0x1
    lwz r12, 0x8(r12)
    mtctr r12
    bctrl
    fn_8015061C_L_801507F0:
    lwz r28, 0x24(r31)
    cmplwi r28, 0x0
    beq fn_8015061C_L_8015086C
    beq fn_8015061C_L_8015086C
    lis r3, 0x1
    lhz r4, 0x4(r28)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    extrwi. r0, r0, 8, 19
    beq fn_8015061C_L_80150824
    b fn_8015061C_L_80150834
    fn_8015061C_L_80150824:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r28)
    extrwi r0, r0, 8, 19
    fn_8015061C_L_80150834:
    cmpwi r0, 0x0
    beq fn_8015061C_L_8015086C
    cmplwi r28, 0x0
    beq fn_8015061C_L_8015086C
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r28)
    mr r3, r28
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    fn_8015061C_L_8015086C:
    li r0, 0x0
    stw r0, 0x20(r31)
    stw r0, 0x24(r31)
    b fn_8015061C_L_80150910
    fn_8015061C_L_8015087C:
    li r3, 0x20
    bl Alloc
    mr. r26, r3
    beq fn_8015061C_L_80150898
    addi r4, r30, 0x3a28
    li r5, 0x0
    bl __ct__9clCSModelFPvUc
    fn_8015061C_L_80150898:
    stw r26, 0x574(r31)
    lfs f1, lbl_806D8064(r2)
    lwz r3, 0x574(r31)
    lfs f2, lbl_806D8068(r2)
    bl fn_8013D738
    lwz r3, 0x574(r31)
    lfs f1, lbl_806D8064(r2)
    bl fn_8013D4B0
    b fn_8015061C_L_80150910
    fn_8015061C_L_801508BC:
    slwi r28, r26, 2
    add r27, r31, r28
    lwz r0, 0x3f0(r27)
    cmplwi r0, 0x0
    bne fn_8015061C_L_80150910
    addi r29, r30, 0x3554
    lwzx r0, r29, r28
    cmpwi r0, -0x1
    beq fn_8015061C_L_80150910
    li r3, 0x30
    bl Alloc
    mr. r26, r3
    beq fn_8015061C_L_80150900
    lwzx r4, r29, r28
    li r5, 0x1
    li r6, 0x0
    bl Sprite_InitWithAnim
    fn_8015061C_L_80150900:
    stw r26, 0x3f0(r27)
    add r3, r31, r28
    li r0, 0x1
    stw r0, 0x4b0(r3)
    fn_8015061C_L_80150910:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

extern "C" unsigned char IsDone__15clCSPartsSales2Fv(unsigned char *o) {
    return o[0x10];
}

static inline int RefDec(HsdObj *o) {
    int ret = o->ref == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    return o->ref-- == 0;
}

static inline void ObjUnref(HsdObj *o) {
    if (o == 0) {
        return;
    }
    if (RefDec(o)) {
        if (o != 0) {
            o->info->release(o);
            o->info->destroy(o);
        }
    }
}

extern "C" RaceScene *__dt__15clCSPartsSales2Fv(RaceScene *self, short flag) {
    if (self != 0) {
        int i;
        self->vt = __vt__15clCSPartsSales2;
        if (self->obj574 != 0) {
            delete self->obj574;
        }
        fn_8013DB9C();
        if (self->cardOn && self->cardSlot != -1 && clStream_IsPlaying(self->cardSlot)) {
            clStream_stop(self->cardSlot);
        }
        if (self->env != 0) {
            CourseEnvironment_Dtor(self->env, 1);
        }
        g_raceCamera = 0;
        SetActiveCamera(0, 0);
        if (self->camera != 0) {
            delete self->camera;
        }
        if (self->lights != 0) {
            ObjUnref(self->lights);
        }
        for (i = 0; i < 21; i++) {
            if (self->objs[i] != 0) {
                delete self->objs[i];
            }
            if (self->lists[i] != 0) {
                LObjList_Destroy(self->lists[i], 1);
            }
            if (self->models[i] != 0) {
                Object_DtorWithGXSync(self->models[i], 1);
            }
        }
        for (i = 0; i < 11; i++) {
            if (self->drivers[i] != 0) {
                KartDriver_Dtor(self->drivers[i], 1);
            }
            if (self->effects[i] != 0) {
                VisualEffectHolder_Dtor(self->effects[i], 1);
            }
        }
        for (i = 0; i < 48; i++) {
            if (self->sprites[i] != 0) {
                Sprite_Destroy(self->sprites[i], 1);
            }
        }
        SetCourseScene3D(0);
        ItemObjectManager_Reset();
        VfxSlotMgr_Shutdown();
        ClRomTable_PurgeAll();
        SceneDrawList_Reset();
        delete lbl_806D10AC;
        lbl_806D10AC = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        SetResourceLoadingFlag(0);
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Release__15clCSPartsSales2Fv(VObj *p) {
    delete p;
}

static inline void RaceDrawLogo(float alpha) {
    if (alpha <= 0.0f) {
        return;
    }
    {
        ResCtrl c;
        float h, w;
        w = lbl_806D7F58[0];
        h = lbl_806D7F58[1];
        c.mode = 2;
        c.SetSize(w, h);
        c.SetColor(0xFFFFFF00 | (unsigned char)(int)(255.0f * alpha));
        c.Show(0.5f * w + 99.0f, 0.5f * h + 309.0f, 1.0f);
        SpriteHandle_DrawOnce(&c, 6);
    }
}

#pragma use_lmw_stmw on
extern "C" void Draw__15clCSPartsSales2Fv(RaceScene *self) {
    int i;
    if (self->objs[self->mode] != 0) {
        SetCourseScene3D(self->objs[self->mode]);
        if (self->objs[self->mode]->Begin()) {
            unsigned char wave;
            clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(lbl_806D10AC));
            LObjList_ApplyForCObj(self->lists[self->mode]);
            if (Scene_8014E0C4_rodata_80366EF0[self->mode].transparent) {
                TransparentDraw_SortAndDispatch();
            }
            CObj_DebugVizPathFlush(self->objs[self->mode]);
            if (self->env != 0 && Scene_8014E0C4_rodata_80366EF0[self->mode].env) {
                CourseEnvironment_RenderObjects_Timed(self->env);
                Subsystem36c_DispatchPass2_Timed(self->env);
            }
            wave = 0;
            if (self->mode == 0x11) {
                wave = 1;
            }
            if (self->mode == 0x13) {
                wave = 1;
            }
            for (i = 0; i < 11; i++) {
                if (wave == 1) {
                    self->uv[i].u += 0.05f;
                    self->uv[i].v += 0.05f;
                    while (1.0f < self->uv[i].u) {
                        self->uv[i].u -= 1.0f;
                    }
                    while (1.0f < self->uv[i].v) {
                        self->uv[i].v -= 1.0f;
                    }
                }
                if (self->drivers[i] != 0 && self->active[i]) {
                    KartItem_FlushRenderIfReady(self->effects[i]);
                    KartDriver_RenderTimed(self->drivers[i], 2, 1);
                    KartItem_FlushPendingRender(self->effects[i]);
                    KartItem_DispatchEffectRenderByState(self->effects[i]);
                    KartDriver_RenderTimed(self->drivers[i], 3, 1);
                    KartItem_FlushPendingRender_v2(self->effects[i]);
                    if (wave == 1) {
                        fn_802BD6AC(self->uv[i].u, self->uv[i].v);
                    }
                    KartItem_DispatchEffectRenderByState(self->effects[i]);
                    KartDriver_RenderTimed(self->drivers[i], 4, 1);
                    KartItem_FlushPendingRender_v2(self->effects[i]);
                    if (wave == 1) {
                        fn_802BD6C0();
                    }
                    TornadoEffect_SubmitRender(self->effects[i]);
                }
            }
            if (self->mode < 0x14 || self->timer < 0xB4) {
                Object_RenderJObjTree(self->models[self->mode], 7);
            }
            ItemObjectManager_Render();
            DrawEffect_TickAndCull();
            clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(lbl_806D10AC));
            clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(lbl_806D10AC));
            self->objs[self->mode]->End();
            HSD_LObjDeleteCurrentAll(0);
        }
    }
    for (i = 0; i < 48; i++) {
        if (self->sprites[i] != 0 && self->spriteOn[i] == 2) {
            SpriteAnim_Draw(self->sprites[i]);
        }
    }
    if (isJapanese() == 1) {
        if (self->mode == 4) {
            if (self->timer >= 0xD2) {
                float a;
                float t = (float)self->timer - 210.0f;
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
        } else if (self->mode == 0x14) {
            if (self->timer >= 0x78) {
                float a;
                float t = (float)self->timer - 120.0f;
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
    if (self->mode == 0x14 && self->timer >= 0xAA) {
        float a;
        float t = (float)self->timer - 170.0f;
        if (t <= 3.0f) {
            a = 0.7f * (t / 3.0f);
        } else {
            a = 0.3f * ((t - 3.0f) / 3.0f) + 0.7f;
        }
        if (a >= 1.0f) {
            a = 1.0f;
        }
        Draw2D_SpriteAlpha(6, 0x2AFD, 0, 49.0f, 445.5f, a);
    }
    SpriteHandle_DrawSingleLayer(0);
    SpriteHandle_DrawSingleLayer(4);
    fn_8013D940(7);
    SpriteHandle_DrawSingleLayer(6);
}
#pragma use_lmw_stmw reset

struct CourseCamAnim {
    void *vt;
    void *cobj;
    char pad8[0x3084 - 0x8];
    unsigned char reset;
    float speed;
    float frame;
};

struct VfxVec {
    float x, y, z;
};

static inline unsigned char JObjMtxIsDirty(void *j) {
    if (j == 0) {
        __assert((char *)lbl_806D8134, 0x25D, (char *)lbl_806D813C);
    }
    unsigned int flags = *(unsigned int *)((char *)j + 0x14);
    unsigned char dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        dirty = 1;
    }
    return dirty;
}

static inline void JObjSetupMatrix(void *j) {
    if (j == 0) {
        __assert((char *)lbl_806D8134, 0x47C, (char *)lbl_806D813C);
    }
    if (j != 0) {
        if (JObjMtxIsDirty(j)) {
            HSD_JObjSetupMatrixSub(j);
        }
    }
}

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

#pragma use_lmw_stmw on
extern "C" void Update__15clCSPartsSales2Fv(RaceScene *self) {
    int i;
    VfxVec scissor;

    if (!self->done) {
        self->timer++;
    }
    if (Scene_8014E0C4_rodata_80366EF0[self->mode].time <= self->timer) {
        if (self->started == 0) {
            int next = self->mode + 1;
            if (next < 21) {
                self->mode = next;
                if (self->mode == 1) {
                    SetSyncTarget(3);
                }
                self->timer = 0;
                if (self->obj574 != 0) {
                    delete self->obj574;
                }
                self->obj574 = 0;
                {
                    int k = self->mode - 1;
                    if (self->objs[k] != 0) {
                        delete self->objs[k];
                    }
                    if (self->lists[k] != 0) {
                        LObjList_Destroy(self->lists[k], 1);
                    }
                    if (self->models[k] != 0) {
                        Object_DtorWithGXSync(self->models[k], 1);
                    }
                    self->objs[k] = 0;
                    self->lists[k] = 0;
                    self->models[k] = 0;
                }
            } else {
                self->done = 1;
            }
        } else {
            self->done = 1;
        }
    }
    {
        int st = PcbSyncTable_Ptr()[0x18];
        if (self->mode == 1 && (int)g_currentSceneState == 3) {
            if (*(unsigned char *)&g_pcbSyncReady && st == 2) {
                SetSyncTarget(4);
            } else if (st == 1) {
                SetSyncTarget(4);
            } else {
                return;
            }
        }
    }
    {
        int k = Scene_8014E0C4_rodata_80366EF0[self->mode].f10 * 3;
        fn_8002CFB8(lbl_806D7F70[k], lbl_806D7F70[k + 1], lbl_806D7F70[k + 2], 0);
    }
    {
        int next = self->mode + 1;
        if (next < 21 && Scene_8014E0C4_rodata_80366EF0[self->mode].time - 15 <= self->timer) {
            ((void (*)(RaceScene *, int))fn_801502AC)(self, next);
        }
    }
    if (Scene_8014E0C4_rodata_80366EF0[self->mode].id != -1) {
        if (self->objs[self->mode] != 0) {
            CamAnim_SetFrame((CourseCamAnim *)self->objs[self->mode], (float)self->timer);
            CamAnim_Tick((CourseCamAnim *)self->objs[self->mode]);
        }
        if (self->models[self->mode] != 0) {
            Object_SetField8_AndDirty(self->models[self->mode], (float)self->timer);
            clNormal3D_Exec(self->models[self->mode]);
        }
        SetCourseScene3D(self->objs[self->mode]);
        if (self->objs[self->mode] != 0 && self->camera != 0) {
            CObj_ApplyScissor(self->objs[self->mode], &scissor);
            SceneRender_SetViewportRect(self->camera, scissor.x, scissor.y, scissor.z, 0.0f, 1.0f, 0.0f);
        }
    }
    while (self->scriptIdx < self->scriptCount) {
        if (self->script[self->scriptIdx].start < self->mode) {
            self->scriptIdx++;
            continue;
        }
        if (self->mode < self->script[self->scriptIdx].start) {
            break;
        }
        if (self->script[self->scriptIdx].f4 < self->timer) {
            self->scriptIdx++;
            continue;
        }
        if (self->timer < self->script[self->scriptIdx].f4) {
            break;
        }
        switch (self->script[self->scriptIdx].type) {
        case 0: {
            int j;
            int idx = self->script[self->scriptIdx].arg;
            for (j = 0; j < 48; j++) {
                if (self->sprites[j] != 0 && j != idx) {
                    Sprite_Destroy(self->sprites[j], 1);
                    self->sprites[j] = 0;
                    self->spriteOn[j] = 3;
                }
            }
            if (self->sprites[idx] == 0) {
                if (lbl_80367284[idx] != -1) {
                    self->sprites[idx] = new SceneSprite(lbl_80367284[idx], 1, 0);
                    self->spriteOn[idx] = 1;
                }
            }
            if (self->spriteOn[idx] == 1) {
                self->spriteOn[idx] = 2;
            }
            break;
        }
        case 1: {
            void *eff = DrawEffect_SpawnByType((unsigned char)self->script[self->scriptIdx].arg);
            if (eff != 0) {
                VfxVec pos = *(const VfxVec *)&lbl_80367344;
                if (self->script[self->scriptIdx].joint != 0 && self->models[self->mode] != 0) {
                    void *jobj = ResolveJointByName(self->models[self->mode], (char *)self->script[self->scriptIdx].joint);
                    if (jobj != 0) {
                        JObjSetupMatrix(jobj);
                        Mtx44_GetTranslation_RowMajor(&pos, (char *)jobj + 0x44);
                        Vec3_Copy((char *)eff + 0x8C, &pos);
                    }
                }
                ((void (**)(void *))lbl_80419FB8)[self->script[self->scriptIdx].arg](eff);
            }
            break;
        }
        case 2:
            if (self->cardOn) {
                if (self->cardSlot != -1) {
                    if (clStream_IsPlaying(self->cardSlot)) {
                        clStream_stop(self->cardSlot);
                    }
                    self->cardSlot = -1;
                }
                if (ClSound_PlayBgmStream(self->script[self->scriptIdx].arg, 0)) {
                    clStream_setVolume(self->script[self->scriptIdx].arg, 100);
                    self->cardSlot = self->script[self->scriptIdx].arg;
                }
            }
            break;
        case 3:
            if (self->cardOn) {
                if (self->stream != -1) {
                    ClStream_Stop(self->stream);
                    self->stream = -1;
                }
                self->stream = ClStream_PlayMono(*(int *)((char *)fn_801B3A50(self->script[self->scriptIdx].arg) + 8), 0, 0);
                if (self->stream != -1) {
                    ClStream_SetVolume(self->stream, (((unsigned char *)lbl_80598A60)[0x31] & 0x7F) * 2);
                }
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            ((void (*)(RaceScene *, int, int))fn_8015061C)(self, self->script[self->scriptIdx].type, self->script[self->scriptIdx].arg);
            break;
        }
        self->scriptIdx++;
    }
    if (self->stream != -1 && !ClStream_IsActive(self->stream)) {
        ClStream_Stop(self->stream);
        self->stream = -1;
    }
    for (i = 0; i < 11; i++) {
        if (self->drivers[i] != 0) {
            ItemEffectBus_SnapshotAndFullReset(*(void **)((char *)self->drivers[i] + 0x304));
        }
    }
    {
        VfxVec from;
        VfxVec to;
        for (i = 0; i < 11; i++) {
            if (self->drivers[i] != 0) {
                void *jobj = 0;
                if (self->models[self->mode] != 0) {
                    jobj = ResolveJointByName(self->models[self->mode], (char *)Scene_8014E0C4_rodata_80367200[i].joint);
                }
                if (jobj != 0) {
                    float yaw0;
                    float yaw1;
                    float dist;
                    int col;
                    Mtx44_GetTranslation_RowMajor(&from, self->mtx[i]);
                    yaw0 = Mtx44_GetYawOfPosZ_Padded(self->mtx[i]);
                    JObjSetupMatrix(jobj);
                    PSMTXCopy((char *)jobj + 0x44, self->mtx[i]);
                    Mtx44_GetTranslation_RowMajor(&to, self->mtx[i]);
                    yaw1 = Mtx44_GetYawOfPosZ_Padded(self->mtx[i]);
                    dist = Vec3_DistanceSqrt(&from, &to);
                    RenderObj_ItemStateMachine_Timed(self->drivers[i], 0, BuildOrientationFromYaw(yaw1 - yaw0) / 0.017453289f / 90.0f, dist);
                    col = 0;
                    if (self->timer < Scene_8014E0C4_rodata_80366EF0[self->mode].fC) {
                        col = 0x20;
                    }
                    TornadoEffect_SetScalePairB0BC(self->effects[i], 0.0f, 1.0f);
                    TornadoEffect_SetFlagB4(self->effects[i], 0);
                    TornadoEffect_SetColorPairC8CC(self->effects[i], col, col);
                    TornadoEffect_Tick(self->effects[i], 0);
                    if (*(int *)((char *)self->drivers[i] + 0x1F8) == 10) {
                        KartDriver_TickAction_79268_AndSetSlot5aEulerZ(self->drivers[i], -Mtx44_GetPitchOfPosZ_Padded(KartDriver_GetJointByIdx(self->drivers[i], 0)));
                    }
                    self->active[i] = 1;
                } else {
                    self->active[i] = 0;
                    TornadoEffect_SetColorPairC8CC(self->effects[i], 0, 0);
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (self->drivers[i] != 0) {
            ItemEffectBus_TickTornadoCooldown(*(void **)((char *)self->drivers[i] + 0x304));
        }
    }
    if (self->objs[self->mode] != 0 && self->env != 0) {
        CourseEnvironment_UpdateAndCullZones_Timed(self->env);
    }
    {
        VfxVec eye = *(const VfxVec *)&lbl_80367350;
        VfxVec target = *(const VfxVec *)&lbl_8036735C;
        if (self->objs[self->mode] != 0) {
            CObj_LoadProjMatrix(self->objs[self->mode], &eye);
            CObj_ApplyScissor(self->objs[self->mode], &target);
        }
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
        SprSlot_ClearAll();
    }
    for (i = 0; i < 48; i++) {
        if (self->sprites[i] != 0 && self->spriteOn[i] == 2 && !Sprite_AdvanceAnim(self->sprites[i], 0.0165f) && self->mode != 20) {
            Sprite_Destroy(self->sprites[i], 1);
            self->sprites[i] = 0;
            self->spriteOn[i] = 3;
        }
    }
    if (self->obj574 != 0) {
        float x = 320.0f;
        float y = 240.0f;
        float s = 100.0f;
        float rot = 0.0f;
        if (self->mode == 16) {
            int t = self->timer;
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
        } else if (self->mode == 17) {
            int t = self->timer;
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
        fn_8013D660(self->obj574, x, y);
        fn_8013D634(self->obj574, 0.0f, -0.16f, 0.0f);
        fn_8013D59C(self->obj574, 0.0f, rot, 0.0f);
        fn_8013D608(self->obj574, s * lbl_806D8180, s * lbl_806D8180, s * lbl_806D8180);
        fn_8013D4B0(self->obj574, 1.0f);
        fn_8013D704(self->obj574);
        fn_8013DAC8(self->obj574, 7);
    }
}
#pragma use_lmw_stmw reset

struct RaceKartDesc {
    int character;
    const void *joint;
    unsigned char enabled;
    char pad9[3];
};

class RaceInputManager {
public:
    char data[0x37C];
    RaceInputManager();
};

class RaceCamera {
public:
    char data[0x2C];
    RaceCamera(float a, int w, float b, int h, void *lights);
};

class RaceDriver {
public:
    char data[0x384];
    RaceDriver();
};

class RaceTornado {
public:
    char data[0x154];
    RaceTornado(int a, RaceDriver *drv, int character, int b, float x, float y, float z);
};

class RaceSceneC : public SceneBase {
public:
    virtual void _keyRaceSceneC();
    RaceSceneC(unsigned char card, int mode);
    int started;
    int mode;
    int cardSlot;
    unsigned char flag10;
    unsigned char card;
    char pad12[2];
    int sel;
    int f18;
    RaceInputManager *input;
    RaceCamera *camera;
    void *lights;
    void *objs[21];
    void *lists[21];
    void *models[21];
    RaceDriver *drivers[11];
    RaceTornado *effects[11];
    float mtx[11][3][4];
    unsigned char active[11];
    char pad397;
    RaceUV uv[11];
    void *sprites[48];
    int spriteOn[48];
    int f570;
    void *f574;
    RaceScriptEntry *script;
    int scriptCount;
};

#pragma use_lmw_stmw on
RaceSceneC::RaceSceneC(unsigned char card, int mode) {
    char *scripts;
    int i;

    DrawManager_GetOrCreate();
    SpriteHandle_ResetAll();
    DMAChannelManager_Init();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
    switch (Backup_GetRegion()) {
    case 1:
        if (IsCardValid() == 1) {
            script = lbl_8048F5BC;
            scriptCount = 0x33;
        } else {
            script = lbl_8048F9B8;
            scriptCount = 0x2E;
        }
        break;
    case 2:
        script = lbl_8048F9B8;
        scriptCount = 0x2E;
        break;
    default:
        script = lbl_8048F1C0;
        scriptCount = 0x33;
        break;
    }
    if (mode < -1) {
        mode = -1;
    }
    if (mode > 20) {
        mode = 20;
    }
    cardSlot = -1;
    flag10 = 0;
    if (mode < 0) {
        started = 0;
        this->mode = 0;
    } else {
        started = 1;
        this->mode = mode;
    }
    f18 = 0;
    this->card = card;
    sel = -1;
    input = 0;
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
    g_cupId = 8;
    g_longRoundFlag = 1;
    g_courseVariantIdx = 0;
    input = new RaceInputManager;
    lights = HSD_LObjLoadDesc(GetCourseDataPtr());
    camera = new RaceCamera(lbl_806D80C0, 0x200, lbl_806D8184, 0x200, lights);
    SetActiveCamera(0, (int)camera);
    g_raceCamera = camera;
    for (i = 0; i < 11; i++) {
        drivers[i] = 0;
        effects[i] = 0;
        active[i] = 0;
        PSMTXIdentity(mtx[i]);
        uv[i].u = lbl_806D8064;
        uv[i].v = lbl_806D8064;
        if (Scene_8014E0C4_rodata_80367200[i].enabled) {
            drivers[i] = new RaceDriver;
            if (drivers[i] != 0) {
                KartDriver_Init(drivers[i], 0, Scene_8014E0C4_rodata_80367200[i].character, mtx[i], i, 0, 0);
            }
            effects[i] = new RaceTornado(0, drivers[i], Scene_8014E0C4_rodata_80367200[i].character, 1, lbl_806D8064, lbl_806D8064, lbl_806D8064);
            TireEffect_ResetSpin(effects[i], lbl_806D8064, lbl_806D8068);
            if (i == 0) {
                g_playerRenderObj = (unsigned int)drivers[i];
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
    ((void (*)(RaceSceneC *, int))fn_801502AC)(this, this->mode);
    FileLoader_Open(((void **)lbl_8041BC00)[0xBA4 / 4]);
    FileLoader_Open(((void **)lbl_8041BC00)[0xBB8 / 4]);
    for (i = 0; i < scriptCount; i++) {
        RaceScriptEntry *e = &script[i];
        int type = e->type;
        if (type == 4 || (unsigned int)(type - 5) <= 2 || type == 8) {
            if (e->start < this->mode) {
                ((void (*)(RaceSceneC *, int, int))fn_8015061C)(this, type, e->arg);
            }
        }
    }
    f570 = -1;
    f574 = 0;
    fn_8013DBF8();
}

#pragma use_lmw_stmw on
static inline void GXPosition2f32(float x, float y) {
    GXFIFO.f32 = x;
    GXFIFO.f32 = y;
}

static inline void GXTexCoord2f32(float s, float t) {
    GXFIFO.f32 = s;
    GXFIFO.f32 = t;
}

#pragma use_lmw_stmw on
extern "C" void DrawColoredQuad(int r, int g, int b, int a, float x, float y, float w, float h) {
    float proj[4][4];
    float view[3][4];

    GXSetZMode(0, 7, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    GXSetProjection(proj, 1);
    Vec3f eye = *(const Vec3f *)lbl_80366DE0;
    Vec3f up = *(const Vec3f *)lbl_80366DEC;
    Vec3f target = *(const Vec3f *)lbl_80366DF8;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColorB color = lbl_806DCF38;
    color.r = r;
    color.g = g;
    color.b = b;
    color.a = a;
    GXSetChanMatColor(4, color);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXBegin(0x80, 0, 4);
    GXPosition2f32(x, y);
    GXPosition2f32(x + w, y);
    GXPosition2f32(x + w, y + h);
    GXPosition2f32(x, y + h);
}
#pragma use_lmw_stmw reset
#pragma use_lmw_stmw reset

extern "C" void Release__14clCSPartsTitleFv(VObj *p) {
    delete p;
}

extern "C" Base *__dt__14clCSPartsTitleFv(Base *self, short flag) {
    if (self != 0) {
        self->vt = __vt__14clCSPartsTitle;
        if (((void **)self)[9] != 0) {
            Sprite_Destroy(((void **)self)[9], 1);
        }
        SpriteHandle_ResetAll();
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" unsigned char IsDone__14clCSPartsTitleFv(StateObj *o) {
    return o->state8 == 9;
}

extern "C" void Draw__14clCSPartsTitleFv(CreditPanel *self) {
    if (self->on) {
        if (self->sprite != 0) {
            SpriteAnim_Draw(self->sprite);
        }
        if (self->f4 != 0) {
            ResCtrl c;
            float w, h;
            w = lbl_806D7F58[0];
            h = lbl_806D7F58[1];
            c.mode = 2;
            c.SetSize(w, h);
            c.SetColor(0xFFFFFFFF);
            c.Show(0.5f * w + 98.0f, 0.5f * h + 309.0f, 1.0f);
            SpriteHandle_DrawOnce(&c, 6);
        }
        Draw2D_SpriteAlpha(6, 0x2AFD, 0, 49.0f, 445.5f, 1.0f);
        SpriteHandle_DrawAllLayersThunk2();
        SprSlot_ClearAll();
        SpriteHandle_DrawSingleLayer(0);
        if (self->alpha > 0.0f) {
            DrawColoredQuad(0, 0, 0, (int)(255.0f * self->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
}

extern "C" void Release__16clCSPartsRankingFv(VObj *p) {
    delete p;
}

extern "C" Base *__dt__16clCSPartsRankingFv(Base *self, short flag) {
    if (self != 0) {
        self->vt = __vt__16clCSPartsRanking;
        delete lbl_806D10AC;
        lbl_806D10AC = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

struct TaPanel {
    void *vt;
    int state;
    float t;
    float alpha;
    unsigned char started;
    char pad11[3];
    int course;
};

struct TaEntry {
    unsigned short name[6];
    signed char chr;
    unsigned char title;
    unsigned char variant;
};

static inline void TaDrawTitle(void *db, TaEntry *e, float x, float y) {
    if (db != 0) {
        const char *name = get_title_name(db, e->title, e->variant, e->chr, 0);
        if (name != 0) {
            if (isJapanese() == 1) {
                Draw2D_TextF1Scaled(0, name, x, y, 0.9f, 1.0f);
            } else {
                Draw2D_TextF1Scaled(0, name, x, y, 0.8f, 1.0f);
            }
        }
    }
}

#pragma use_lmw_stmw on
extern "C" void Update__16clCSPartsRankingFv(TaPanel *self) {
    float fade;
    float t;
    int i;
    const char *name;
    void *db;
    int course;
    float x0;
    float x1;
    float sx;
    int idL;
    int idR;
    float time;
    TaEntry *e;
    if (self->state == 9) {
        return;
    }
    course = self->course - 1;
    db = SINGLETON_INSTANCE(lbl_806D10A0);
    x0 = 0.0f;
    x1 = x0;
    if (self->t < 30.0f) {
        x0 = -640.0f + 640.0f * (self->t / 30.0f);
        x1 = 640.0f - 640.0f * (self->t / 30.0f);
    }
    idL = -1;
    idR = -1;
    switch (self->course) {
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
    Draw2D_Sprite(0, idL, 0, 256.0f, 240.0f);
    Draw2D_Sprite(0, idR, 0, 576.0f, 240.0f);
    Draw2D_Sprite(0, 0x865, 0, 320.0f, 45.0f);
    Draw2D_Sprite(0, course + 0x76C, 0, 110.0f + x0, 60.0f);
    if (isJapanese() == 1) {
        Draw2D_TextF1(0, (const char *)Scene_8014E0C4_rodata_803677B0, 318.0f + x1, 43.0f);
    } else {
        Draw2D_TextF1(0, (const char *)Scene_8014E0C4_rodata_803677C8, 318.0f + x1, 43.0f);
    }
    Draw2D_Sprite(0, 0x76A, 0, 320.0f + x0, 137.0f);
    Draw2D_Sprite(0, course * 2 + 0x750, 0, 144.0f + x0, 127.0f);
    Draw2D_Sprite(0, 0x769, 0, x0 + sx, 127.0f);
    Draw2D_Sprite(0, 0x75C, 0, 101.0f + x1, 157.0f);
    Draw2D_Sprite(0, 0x75D, 0, 101.0f + x1, 214.0f);
    Draw2D_Sprite(0, 0x76A, 0, 320.0f + x0, 317.0f);
    Draw2D_Sprite(0, course * 2 + 0x751, 0, 144.0f + x0, 307.0f);
    Draw2D_Sprite(0, 0x769, 0, x0 + sx, 307.0f);
    Draw2D_Sprite(0, 0x75C, 0, 101.0f + x1, 337.0f);
    Draw2D_Sprite(0, 0x75D, 0, 101.0f + x1, 394.0f);

    time = TaRecord_GetTime_Indexed(0, 1, self->course, 0, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, self->course, 0, 0);
    Draw2D_WTextF1(0, e->name, 68.0f + x1, 180.0f);
    Draw2D_Sprite(0, fn_8013BFCC(e->chr), 0, 209.0f + x1, 177.0f);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, Time_GetClockDigit(i, time) + 0x778, 0, 18.0f * (7 - i) + (255.0f + x1), 180.0f);
    }
    if (db != 0) {
        name = get_title_name(db, e->title, e->variant, e->chr, 0);
        if (name != 0) {
            if (isJapanese() == 1) {
                Draw2D_TextF1Scaled(0, name, 422.0f + x1, 184.0f, 0.9f, 1.0f);
            } else {
                Draw2D_TextF1Scaled(0, name, 422.0f + x1, 184.0f, 0.8f, 1.0f);
            }
        }
    }

    Draw2D_WTextF1(0, e->name, 68.0f + x1, 236.0f);
    Draw2D_Sprite(0, fn_8013BFCC(e->chr), 0, 209.0f + x1, 233.0f);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, Time_GetClockDigit(i, time) + 0x778, 0, 18.0f * (7 - i) + (255.0f + x1), 236.0f);
    }
    TaDrawTitle(db, e, 422.0f + x1, 240.0f);

    time = TaRecord_GetTime_Indexed(0, 1, self->course, 1, 0);
    e = TaRecord_GetEntry_Indexed(0, 1, self->course, 1, 0);
    Draw2D_WTextF1(0, e->name, 68.0f + x1, 360.0f);
    Draw2D_Sprite(0, fn_8013BFCC(e->chr), 0, 209.0f + x1, 357.0f);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, Time_GetClockDigit(i, time) + 0x778, 0, 18.0f * (7 - i) + (255.0f + x1), 360.0f);
    }
    TaDrawTitle(db, e, 422.0f + x1, 364.0f);

    time = TaRecord_GetTime_Indexed(0, 1, self->course, 1, 1);
    e = TaRecord_GetEntry_Indexed(0, 1, self->course, 1, 1);
    Draw2D_WTextF1(0, e->name, 68.0f + x1, 416.0f);
    Draw2D_Sprite(0, fn_8013BFCC(e->chr), 0, 209.0f + x1, 412.0f);
    for (i = 0; i < 8; i++) {
        Draw2D_Sprite(0, Time_GetClockDigit(i, time) + 0x778, 0, 18.0f * (7 - i) + (255.0f + x1), 416.0f);
    }
    TaDrawTitle(db, e, 422.0f + x1, 420.0f);

    if (!self->started) {
        self->started = 1;
    }
    fade = lbl_806D8060;
    t = self->t;
    if (t < fade) {
        self->alpha = Saturate_Double(1.0f - t / fade, 0.0f, 1.0f);
    } else if (t > 300.0f - fade) {
        self->alpha = Saturate_Double((t - (300.0f - fade)) / fade, 0.0f, 1.0f);
    } else {
        self->alpha = 0.0f;
    }
    if ((self->t += 1.0f) >= 300.0f) {
        self->state = 9;
    }
}
#pragma use_lmw_stmw reset

extern "C" unsigned char IsDone__16clCSPartsRankingFv(StateObj *o) {
    return o->state == 9;
}

extern "C" void Draw__16clCSPartsRankingFv(QuadFade *self) {
    if (self->on) {
        SpriteHandle_DrawSingleLayer(0);
        if (self->alpha > 0.0f) {
            DrawColoredQuad(0, 0, 0, (int)(255.0f * self->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
        }
    }
}

extern "C" void Release__14clCSPartsNamcoFv(VObj *p) {
    delete p;
}

extern "C" PalObj *__dt__14clCSPartsNamcoFv(PalObj *self, short flag) {
    if (self != 0) {
        self->vt = __vt__14clCSPartsNamco;
        if (self->pal != 0) {
            TEXReleasePalette(&self->pal);
        }
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        fn_8002CFB8(0, 0, 0, 0xFF);
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Update__14clCSPartsNamcoFv(FadeTimer *o) {
    if (o->state != 9) {
        if (o->t < 30.0f) {
            o->alpha = 255.0f * Saturate_Double(o->t / 30.0f, 0.0f, 1.0f);
        } else if (o->t >= 90.0f) {
            o->alpha = 255.0f * (1.0f - Saturate_Double((o->t - 90.0f) / 28.0f, 0.0f, 1.0f));
        } else {
            o->alpha = 0xFF;
        }
        o->t += 1.0f;
        if (o->t >= 120.0f) {
            o->state = 9;
        }
    }
}

extern "C" unsigned char IsDone__14clCSPartsNamcoFv(StateObj *o) {
    return o->state == 9;
}

extern "C" void Draw__14clCSPartsNamcoFv(TexFadePanel *self) {
    float proj[4][4];
    float view[3][4];

    fn_801F6804(self->tlut);
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, 7, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, 1);
    Vec3f eye = *(const Vec3f *)lbl_80366E28;
    Vec3f up = *(const Vec3f *)lbl_80366E34;
    Vec3f target = *(const Vec3f *)lbl_80366E40;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(0, 1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColorB color = {0xFF, 0xFF, 0xFF, self->alpha};
    GXSetChanMatColor(4, color);
    GXLoadTexObj(self->texObj, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXBegin(0x80, 0, 4);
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
    fn_801F6804(self->tlut);
}

extern "C" void Release__17clCSPartsNintendoFv(VObj *p) {
    delete p;
}

extern "C" PalObj *__dt__17clCSPartsNintendoFv(PalObj *self, short flag) {
    if (self != 0) {
        self->vt = __vt__17clCSPartsNintendo;
        if (self->pal != 0) {
            TEXReleasePalette(&self->pal);
        }
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Update__17clCSPartsNintendoFv(FadeTimer *o) {
    if (o->state != 9) {
        if (o->t < 30.0f) {
            o->alpha = 255.0f * Saturate_Double(o->t / 30.0f, 0.0f, 1.0f);
        } else if (o->t >= 90.0f) {
            o->alpha = 255.0f * (1.0f - Saturate_Double((o->t - 90.0f) / 28.0f, 0.0f, 1.0f));
        } else {
            o->alpha = 0xFF;
        }
        o->t += 1.0f;
        if (o->t >= 120.0f) {
            o->state = 9;
        }
    }
}

extern "C" unsigned char IsDone__17clCSPartsNintendoFv(StateObj *o) {
    return o->state == 9;
}

extern "C" void Draw__17clCSPartsNintendoFv(TexFadePanel *self) {
    float proj[4][4];
    float view[3][4];

    fn_801F6804(self->tlut);
    DrawColoredQuad(0xFF, 0xFF, 0xFF, 0xFF, 0.0f, 0.0f, 640.0f, 480.0f);
    GXSetZMode(0, 7, 1);
    GXSetZCompLoc(0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, -1.0f, 1.0f);
    GXSetScissor(0, 0, 640, 480);
    C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
    GXSetProjection(proj, 1);
    Vec3f eye = *(const Vec3f *)lbl_80366E04;
    Vec3f up = *(const Vec3f *)lbl_80366E10;
    Vec3f target = *(const Vec3f *)lbl_80366E1C;
    C_MTXLookAt(view, &eye, &up, &target);
    GXLoadPosMtxImm(view, 0);
    GXSetCurrentMtx(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetTevOp(0, 1);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXColorB color = {0xFF, 0xFF, 0xFF, self->alpha};
    GXSetChanMatColor(4, color);
    GXLoadTexObj(self->texObj, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxDesc(13, 1);
    GXSetVtxAttrFmt(0, 13, 1, 4, 0);
    GXBegin(0x80, 0, 4);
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
    GXSavedState_Restore(self->tlut);
}

extern "C" void Release__14clCSPartsSalesFv(VObj *p) {
    delete p;
}

extern "C" CourseScene *__dt__14clCSPartsSalesFv(CourseScene *self, short flag) {
    if (self != 0) {
        int i;
        self->vt = __vt__14clCSPartsSales;
        SetCourseScene3D(0);
        if (clStream_IsPlaying(0)) {
            clStream_stop(0);
        }
        for (i = 0; i < 6; i++) {
            VisualEffectHolder_Dtor(self->effects[i], 1);
            KartDriver_Dtor(self->drivers[i], 1);
        }
        ItemObjectManager_Reset();
        VfxSlotMgr_Shutdown();
        ClRomTable_PurgeAll();
        if (self->obj14 != 0) {
            Object_DtorWithGXSync(self->obj14, 1);
        }
        if (self->obj1A8 != 0) {
            delete self->obj1A8;
        }
        if (self->obj1AC != 0) {
            fn_80140810(self->obj1AC, 1);
        }
        if (self->pair != 0) {
            delete self->pair;
        }
        fn_801540E0((ObjListSetFull *)self->list, 1);
        __destroy_new_array(self->arr, dtor_800869D0);
        self->arr = 0;
        delete lbl_806D10AC;
        lbl_806D10AC = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        SetResourceLoadingFlag(0);
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

struct ObjNode {
    ObjNode *prev;
    ObjNode *next;
    unsigned int flags;
    int pad;
    void *obj;
};

struct ObjListSetFull {
    ListHead objs;
    ListHead models;
    SetSubList sub[2];
};

extern "C" void fn_801579F0(LIter *ret, void *list, LIter *pos);
extern "C" void fn_80157BE8(void *ret, void *list, void *pos);
extern "C" void fn_801F7CD8(void *obj, int flag);

static inline void ModelsDtor1(ListHead *l) {
    if (l != 0) {
        LIter r;
        LIter b;
        LIter e;
        LNode **a = &l->f4;
        e.n = (LNode *)a;
        b.n = a[1];
        fn_80157B38(&r, l, &b, &e);
    }
}
static inline void ModelsDtor2(ListHead *l) { if (l != 0) ModelsDtor1(l); }
static inline void ModelsDtor3(ListHead *l) { if (l != 0) ModelsDtor2(l); }
static inline void ObjsDtor1(ListHead *l) {
    if (l != 0) {
        LIter r;
        LIter b;
        LIter e;
        e.n = (LNode *)&l->f4;
        b.n = l->head;
        fn_80157940(&r, l, &b, &e);
    }
}
static inline void ObjsDtor2(ListHead *l) { if (l != 0) ObjsDtor1(l); }
static inline void ObjsDtor3(ListHead *l) { if (l != 0) ObjsDtor2(l); }
extern "C" ObjListSetFull *fn_801540E0(ObjListSetFull *o, short flag) {
    if (o != 0) {
        int i;
        ObjListSetFull *c;
        for (i = 0, c = o; i < 2; i++) {
            SetSubList *l = &c->sub[0];
            l->clear();
            c = (ObjListSetFull *)((char *)c + sizeof(SetSubList));
        }
        while ((unsigned int)o->models.count != 0) {
            ObjNode *n = (ObjNode *)o->models.head;
            if (n->obj != 0) {
                fn_801F7CD8(n->obj, 1);
            }
            {
                LIter p;
                LIter r;
                p.n = o->models.head;
                fn_80157BE8(&r, &o->models, &p);
            }
        }
        while ((unsigned int)o->objs.count != 0) {
            ObjNode *n = (ObjNode *)o->objs.head;
            void *obj = n->obj;
            if (obj != 0) {
                switch (n->flags >> 29) {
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
                    LObjList_Destroy(obj, 1);
                    break;
                default:
                    MemoryManager_TimedFree(obj);
                    break;
                }
            }
            {
                LIter p;
                LIter r;
                p.n = o->objs.head;
                fn_801579F0(&r, &o->objs, &p);
            }
        }
        __destroy_arr(o->sub, (void *)fn_8014E04C, 0xc, 2);
        ModelsDtor3(&o->models);
        ObjsDtor3(&o->objs);
        if (flag > 0) {
            MemoryManager_TimedFree(o);
        }
    }
    return o;
}

struct SprNodeBase {
    SprNodeBase *prev;
    SprNodeBase *next;
};

struct SprNode : SprNodeBase {
    unsigned int key;
    int ref;
    void *res;
};

struct SprList {
    unsigned int count;
    SprNodeBase end;
};

struct SprIter {
    SprNodeBase *n;
};

struct SprScene {
    char pad0[0xC];
    SprList cache;
    SprList layers[2];
    void Draw(unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a);
};

inline VObjPair::VObjPair() {
    int k;
    a = new PairObj(lbl_80367590, 0);
    b = new PairObj(lbl_8036759C, 0);
    started = 0;
    mode = 0;
    t = 0.0f;
    for (k = 0; k < 5; k++) {
        on[k] = 1;
        vel[k] = 0.0f;
        pos[k].x = lbl_80366E4C[k].x;
        pos[k].y = lbl_80366E4C[k].y;
    }
    aOn = 1;
    aPos = *(const PairPos *)&lbl_806D7F68;
    aVel = 0.0f;
}

#pragma use_lmw_stmw on
extern "C" void Update__14clCSPartsSalesFv(CourseScene *self) {
    void *jobj;
    int i;
    SprNodeBase *e;
    SprScene *spr;
    SprNodeBase *n2;

    if (self->state == 9) {
        return;
    }
    if (!self->bgmOn) {
        if (ClSound_PlayBgmStream(0, 0)) {
            self->bgmOn = 1;
        }
    }
    if (!self->active) {
        self->active = 1;
        self->keyIdx = 0;
        self->keyT = 0.0f;
    } else {
        self->keyT += 1.0f;
    }
    if (self->keyT >= lbl_80366E88[self->keyIdx].time) {
        if (self->keyIdx == 9) {
            self->keyT = lbl_80366E88[self->keyIdx].time - 1.0f;
        } else {
            self->keyIdx++;
            self->keyT = 0.0f;
        }
    }
    self->cam = (SceneCam *)fn_8014E028(self->list, lbl_80366E88[self->keyIdx].phase);
    self->lobjs = fn_8014E004(self->list, lbl_80366E88[self->keyIdx].phase);
    self->obj20 = fn_8014DD5C(self->list, lbl_80366E88[self->keyIdx].phase);
    if (self->cam != 0) {
        CamAnim_SetFrame((CourseCamAnim *)self->cam, self->keyT);
        CamAnim_Tick((CourseCamAnim *)self->cam);
    }
    if (self->obj20 != 0) {
        Object_SetField8_AndDirty(self->obj20, self->keyT);
        clNormal3D_Exec(self->obj20);
    }
    SetCourseScene3D(self->cam);
    for (i = 0; i < 6; i++) {
        self->jobjs[i] = ResolveJointByName(self->obj20, (char *)Scene_8014E0C4_data_8048F1A8[i]);
        jobj = self->jobjs[i];
        if (jobj != 0) {
            JObjSetupMatrix(jobj);
            PSMTXCopy((char *)jobj + 0x44, self->mtx[i]);
            if (self->hidden[i]) {
                TornadoEffect_ClearFlagC0AndSetC4(self->effects[i], 0.0f);
                self->hidden[i] = 0;
            }
        } else if (!self->hidden[i]) {
            self->mtx[i][1][3] = -800.0f;
            TornadoEffect_SetFlagC0(self->effects[i]);
            self->hidden[i] = 1;
        }
    }
    {
        unsigned int n;
        for (n = 0; n < 6; n++) {
            ItemEffectBus_SnapshotAndFullReset(*(void **)((char *)self->drivers[n] + 0x304));
        }
    }
    {
        const CourseItemEvent *ev;
        for (ev = lbl_80364BE0;; ev++) {
            if (ev->time < 0.0f) {
                break;
            }
            if (self->t == ev->time) {
                if (ev->set) {
                    ItemEffectBus_ApplyItemEventSet(*(void **)((char *)self->drivers[ev->kart] + 0x304), ev->item, 1);
                    TornadoEffect_ApplyItemVisual_Secondary(self->effects[ev->kart], ev->item, 1);
                    if (ev->item == 50) {
                        *(float *)((char *)*(void **)((char *)self->drivers[ev->kart] + 0x304) + 0x28) = 0.20943947f;
                    }
                } else {
                    ItemEffectBus_ApplyItemEventClear(*(void **)((char *)self->drivers[ev->kart] + 0x304), ev->item);
                    TornadoEffect_ApplyItemVisual_Primary(self->effects[ev->kart], ev->item);
                    if (ev->item == 50) {
                        *(float *)((char *)*(void **)((char *)self->drivers[ev->kart] + 0x304) + 0x28) = 0.0f;
                    }
                }
            }
        }
    }
    if (1080.0f == self->t) {
        TornadoEffect_SetFlagC0(self->effects[2]);
        TornadoEffect_SetFlagC0(self->effects[4]);
        TornadoEffect_SetFlagC0(self->effects[5]);
    }
    if (1234.0f == self->t) {
        TornadoEffect_ClearFlagC0AndSetC4(self->effects[2], 1.0f);
    }
    if (1243.0f == self->t) {
        TornadoEffect_ClearFlagC0AndSetC4(self->effects[5], 1.0f);
    }
    if (1270.0f == self->t) {
        TornadoEffect_ClearFlagC0AndSetC4(self->effects[4], 1.0f);
    }
    if (1560.0f == self->t) {
        self->color = 16;
        TireEffect_ResetSpin(self->effects[3], 1.0f, 1.0f);
        TireEffect_ResetSpin(self->effects[0], 1.0f, 1.0f);
    }
    for (i = 0; i < 6; i++) {
        RenderObj_ItemStateMachine_Timed(self->drivers[i], 0, 0.0f, 0.0f);
        TornadoEffect_Tick(self->effects[i], 0);
        if (self->jobjs[i] != 0) {
            TornadoEffect_SetColorPairC8CC(self->effects[i], self->color, self->color);
        } else {
            TornadoEffect_SetColorPairC8CC(self->effects[i], 0, 0);
        }
    }
    {
        unsigned int n;
        for (n = 0; n < 6; n++) {
            ItemEffectBus_TickTornadoCooldown(*(void **)((char *)self->drivers[n] + 0x304));
        }
    }
    for (i = 0; self->tracks[i].keys != 0; i++) {
        CourseSprKey *k = self->tracks[i].keys;
        if (!(self->t < k[0].time)) {
            int id = self->tracks[i].id;
            int flags = self->tracks[i].flags;
            int j;
            for (j = 1;; j++) {
                if (k[j].time < 0.0f) {
                    break;
                }
                if (!(self->t > k[j].time)) {
                    CourseSprKey *b = &k[j];
                    CourseSprKey *a = b - 1;
                    float f = (self->t - a->time) / (b->time - a->time);
                    fn_80154FB0((SprScene *)self->list, 0, id, flags,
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
    if (self->obj1A8 != 0) {
        self->obj1A8->vC();
    }
    if (self->t >= 440.0f && self->t <= 539.0f) {
        self->on1B0 = 1;
    } else {
        self->on1B0 = 0;
    }
    if (self->on1B0) {
        fn_80140344(self->obj1AC);
    }
    if (self->t >= 1710.0f) {
        if (self->pair == 0) {
            self->pair = new VObjPair;
        }
        if (self->pair != 0) {
            VObjPair *p;
            if (self->pair->mode == 0) {
                self->pair->mode = 1;
            }
            p = self->pair;
            if (!p->started) {
                p->started = 1;
            } else {
                p->t += 1.0f;
            }
            if (p->mode == 1) {
                int k;
                for (k = 0; k < 5; k++) {
                    if (p->on[k]) {
                        if (p->t < lbl_80366E74[k]) {
                            p->scale[k].x = 0.0f;
                            p->scale[k].y = 0.0f;
                        } else if (p->t < lbl_80366E74[k] + 10.0f) {
                            float s = 0.03f * Saturate_Double((p->t - lbl_80366E74[k]) / 3.0f, 0.0f, 1.0f);
                            p->scale[k].x = s;
                            p->scale[k].y = s;
                        } else {
                            p->vel[k] += 0.8f;
                            p->pos[k].y += p->vel[k];
                        }
                        if (p->pos[k].y > 500.0f) {
                            p->on[k] = 0;
                        }
                    }
                }
                if (p->aOn) {
                    if (p->t < 10.0f) {
                        float s = 0.055f * Saturate_Double(p->t / 3.0f, 0.0f, 1.0f);
                        p->aScale.x = s;
                        p->aScale.y = s;
                    } else {
                        p->aVel += 0.5f;
                        p->aPos.y += p->aVel;
                        p->aScale.y += 0.001f;
                    }
                    if (p->aPos.y > 500.0f) {
                        p->aOn = 0;
                    }
                }
            }
        }
    }
    if (self->t >= 1715.0f) {
        float a = Saturate_Double((self->t - 1715.0f) / 5.0f, 0.0f, 1.0f);
        switch (self->variant) {
        case 1:
            Draw2D_SpriteRGBA(0, 0x55, 0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            Draw2D_SpriteRGBA(0, 0x56, 0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            break;
        case 2:
            Draw2D_SpriteRGBA(0, 0x3A9, 0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            Draw2D_SpriteRGBA(0, 0x3AA, 0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            break;
        default:
            Draw2D_SpriteRGBA(0, 0x9C6, 0, 256.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            Draw2D_SpriteRGBA(0, 0x9C8, 0, 576.0f, 240.0f, 1.0f, 1.0f, 1.0f, a);
            Draw2D_SpriteRGBA(0, 0x582, 0, 576.0f, 130.0f, 1.0f, 1.0f, 1.0f, a);
            break;
        }
        fn_801F93EC(self->arr, 280.0f, 16.0f);
        fn_801F93D0(self->arr, 1.0f, 1.0f);
        fn_801F8A34(fn_801F8E58(), self->arr, 0);
        fn_801F93EC((char *)self->arr + 0x230, 280.0f, 32.0f);
        fn_801F93D0((char *)self->arr + 0x230, 1.0f, 1.0f);
        fn_801F8A34(fn_801F8E58(), (char *)self->arr + 0x230, 0);
    }
    {
        VfxVec eye;
        VfxVec target;
        CObj_LoadProjMatrix(self->cam, &eye);
        CObj_ApplyScissor(self->cam, &target);
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
    }
    GXDrawDone();
    {
        spr = (SprScene *)self->list;
        if (spr->cache.count != 0) {
            e = &spr->cache.end;
            n2 = spr->cache.end.next;
            while (n2 != e) {
                if (((SprNode *)n2)->ref > 0) {
                    ((SprNode *)n2)->ref = 0;
                } else {
                    SprIter pos;
                    SprIter ret;
                    if (((SprNode *)n2)->res != 0) {
                        fn_801F7CD8(((SprNode *)n2)->res, 1);
                    }
                    pos.n = n2;
                    fn_80157BE8(&ret, &spr->cache, &pos);
                    n2 = ret.n;
                    continue;
                }
                n2 = n2->next;
            }
        }
    }
    self->t += 1.0f;
    {
        const float fadeLen = lbl_806D8060;
        if (self->t > 2100.0f - fadeLen) {
            self->alpha = Saturate_Double((self->t - (2100.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
        } else {
            self->alpha = 0.0f;
        }
    }
    if (self->t >= 2100.0f) {
        self->state = 9;
    }
}
#pragma use_lmw_stmw reset


struct SprCacheVal {
    unsigned int key;
    int ref;
    void *res;
};

class SprRes {
public:
    void *p;
    SprRes(char *name);
};

struct SprDraw {
    char pad0[0x2C];
    int f2C;
    char pad30[0x98 - 0x30];
};

struct SprInst {
    void *res;
    SprDraw d;
    SprInst(void *r) {
        fn_801F7E98(&d);
        res = r;
    }
    ~SprInst();
};


static inline void SprCache_Insert(SprList *l, SprCacheVal *v) {
    SprIter ret;
    SprIter pos;
    pos.n = &l->end;
    fn_80157C60(&ret, l, &pos, v);
}

static inline void *SprCache_Get(SprList *cache, unsigned int key) {
    SprNodeBase *n;
    if (key >= 12) {
        return 0;
    }
    if (cache->count != 0) {
        for (n = cache->end.next; n != &cache->end; n = n->next) {
            if (((SprNode *)n)->key == key) {
                ((SprNode *)n)->ref++;
                return ((SprNode *)n)->res;
            }
        }
    }
    {
        SprCacheVal v;
        v.key = key;
        v.ref = 1;
        v.res = new SprRes((char *)Scene_8014E0C4_data_8048F178[key]);
        SprCache_Insert(cache, &v);
        return v.res;
    }
}

static inline void SprList_PushBack(SprList *l, SprInst *h) {
    SprIter ret;
    SprIter pos;
    pos.n = &l->end;
    fn_80157DE0(&ret, l, &pos, h);
}

#pragma defer_codegen on
SprInst::~SprInst() {}

#pragma use_lmw_stmw on
void SprScene::Draw(unsigned int layer, unsigned int id, unsigned int flags, float x, float y, float sx, float sy, float rot, float r, float g, float b, float a) {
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
    hw = sx * (0.5f * Scene_8014E0C4_rodata_803644D0[id].w);
    hh = sy * (0.5f * Scene_8014E0C4_rodata_803644D0[id].h);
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
    e = (SprEntry *)&Scene_8014E0C4_rodata_803644D0[id];
    res = SprCache_Get(&cache, e->key);
    if (res == 0) {
        return;
    }
    SprInst inst(res);
    G2DSprite_Init(res, &inst.d);
    G2DSprite_SelectTexture(inst.res, &inst.d, 0);
    SpriteTex_SetRect(&inst.d, e->name, 0, 0);
    ScrollState_SetXY(&inst.d, x, y, 1.0f);
    SpriteParams_SetScale(&inst.d, sx, sy);
    Spinner_SetAngle(&inst.d, rot);
    SpriteParams_SetRGBA(&inst.d, (int)(255.0f * r), (int)(255.0f * g), (int)(255.0f * b), (int)(255.0f * a));
    if (flags & 1) {
        SpriteParams_SetPos(&inst.d, 4, 1);
    }
    if (flags & 2) {
        inst.d.f2C = 1;
    }
    SprList_PushBack(&layers[layer], &inst);
}
#pragma use_lmw_stmw reset
#pragma defer_codegen off

extern "C" unsigned char IsDone__14clCSPartsSalesFv(StateObj *o) {
    return o->state8 == 9;
}

#pragma use_lmw_stmw on
extern "C" void Draw__14clCSPartsSalesFv(CourseScene *self) {
    if (self->active && self->cam->Begin()) {
        int j;
        LObjList_ApplyForCObj(self->lobjs);
        CObj_DebugVizPathFlush(self->cam);
        clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(lbl_806D10AC));
        Object_RenderJObjTree(self->obj14, 7);
        for (j = 0; j < 6; j++) {
            if (self->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(self->jobjs[j], 0x10);
                KartItem_DispatchEffectRenderByState(self->effects[j]);
                HSD_JObjDispAll(self->jobjs[j], 0, 7, 0);
                KartItem_FlushPendingRender_v2(self->effects[j]);
                TornadoEffect_SubmitRender(self->effects[j]);
                HSD_JObjSetFlagsAll(self->jobjs[j], 0x10);
            }
        }
        Object_RenderJObjTree(self->obj20, 7);
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(lbl_806D10AC));
        clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(lbl_806D10AC));
        if (self->obj1A8 != 0) {
            self->obj1A8->Draw();
        }
        self->cam->End();
    }
    if (self->on1B0) {
        fn_8014017C(self->obj1AC);
    }
    SpriteHandle_DrawSingleLayer(0);
    self->list->FlushAll();
    if (self->pair != 0) {
        self->pair->Draw();
    }
    if (self->alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * self->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
}
#pragma use_lmw_stmw reset

extern "C" Base *__dt__13clCSPartsKartFv(Base *self, short flag) {
    if (self != 0) {
        self->vt = __vt__13clCSPartsKart;
        VisualEffectHolder_Dtor(((void **)self)[4], 1);
        KartDriver_Dtor(((void **)self)[3], 1);
        __dt__18clItemBoxResponderFv(self, 0);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" int Respond__13clCSPartsKartFPfPfPf(char *o, float *a, float *b, float *c) {
    *a = *(float *)(o + 0x1C);
    *b = *(float *)(o + 0x2C);
    *c = *(float *)(o + 0x3C);
    return 1;
}

extern "C" void Release__16clCSPartsExplainFv(VObj *p) {
    delete p;
}

extern "C" CoursePanel *__dt__16clCSPartsExplainFv(CoursePanel *self, short flag) {
    if (self != 0) {
        int i;
        self->vt = __vt__16clCSPartsExplain;
        SetCourseScene3D(0);
        __dt__12HomingMarkerFv(self->obj48, 1);
        for (i = 0; i < 2; i++) {
            delete self->objs[i];
        }
        ItemObjectManager_Reset();
        VfxSlotMgr_Shutdown();
        ClRomTable_PurgeAll();
        if (self->obj14 != 0) {
            Object_DtorWithGXSync(self->obj14, 1);
        }
        fn_801540E0((ObjListSetFull *)self->obj4C, 1);
        delete lbl_806D10D0;
        lbl_806D10D0 = 0;
        fn_8013A6F8();
        delete lbl_806D10AC;
        lbl_806D10AC = 0;
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        SetResourceLoadingFlag(0);
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

static inline void VObjD_SetMtx(VObjD *o, void *m) {
    PSMTXCopy(m, o->mtx);
    o->pos[0] = o->mtx[0][3];
    o->pos[1] = o->mtx[1][3];
    o->pos[2] = o->mtx[2][3];
}

#define SPR ((SprScene *)self->obj4C)

static inline void CourseDraw(CoursePanel *self, unsigned int id, unsigned int flags, float x, float y, float a) {
    SPR->Draw(0, id, flags, x, y, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, a);
}

#pragma use_lmw_stmw on
extern "C" void Update__16clCSPartsExplainFv(CoursePanel *self) {
    int i;
    unsigned int n;
    void *jobj;
    SprNodeBase *e;
    SprScene *spr;
    SprNodeBase *n2;
    float t;
    float fade;
    float s;

    if (self->state == 9) {
        return;
    }
    if (!self->active) {
        self->active = 1;
    }
    if (self->t < 300.0f) {
        self->phase = 10;
        self->phaseT = self->t;
    } else if (self->t < 600.0f) {
        self->phase = 11;
        self->phaseT = self->t - 300.0f;
    } else {
        self->phase = 12;
        self->phaseT = self->t - 600.0f;
        if (self->phaseT >= 300.0f) {
            self->phaseT = 299.0f;
        }
    }
    self->cam = (SceneCam *)fn_8014E028(self->obj4C, self->phase);
    self->lobjs = fn_8014E004(self->obj4C, self->phase);
    self->obj20 = fn_8014DD5C(self->obj4C, self->phase);

    if (self->cam != 0) {
        CamAnim_SetFrame((CourseCamAnim *)self->cam, self->phaseT);
        CamAnim_Tick((CourseCamAnim *)self->cam);
    }
    if (self->obj20 != 0) {
        Object_SetField8_AndDirty(self->obj20, self->phaseT);
        clNormal3D_Exec(self->obj20);
    }
    SetCourseScene3D(self->cam);

    for (i = 0; i < 2; i++) {
        ItemEffectBus_SnapshotAndFullReset(*(void **)((char *)self->objs[i]->robj + 0x304));
        self->jobjs[i] = ResolveJointByName(self->obj20, ((char **)Scene_8014E0C4_data_806CF828)[i]);
        jobj = self->jobjs[i];
        if (jobj != 0) {
            JObjSetupMatrix(jobj);
            VObjD_SetMtx(self->objs[i], (char *)jobj + 0x44);
            if (self->hidden[i]) {
                TornadoEffect_ClearFlagC0AndSetC4(self->objs[i]->effect, 0.0f);
                TireEffect_ResetSpin(self->objs[i]->effect, 0.0f, 1.0f);
                self->hidden[i] = 0;
            }
        } else if (!self->hidden[i]) {
            float m[3][4];
            PSMTXTrans(m, 0.0f, -800.0f, 0.0f);
            VObjD_SetMtx(self->objs[i], m);
            TornadoEffect_SetFlagC0(self->objs[i]->effect);
            self->hidden[i] = 1;
        }
        RenderObj_ItemStateMachine_Timed(self->objs[i]->robj, 0, 0.0f, 0.0f);
        TornadoEffect_Tick(self->objs[i]->effect, 0);
        ItemEffectBus_TickTornadoCooldown(*(void **)((char *)self->objs[i]->robj + 0x304));
    }

    t = self->t;
    if (t >= 300.0f && t < 600.0f) {
        if (300.0f == t) {
            fn_80173B68(self->obj48, self->objs[1]->robj);
            fn_80173C34(self->obj48);
        }
        if (550.0f == self->t) {
            fn_80173BE8(self->obj48);
        }
        fn_801737F0(self->obj48);
    }

    t = self->t;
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
        if (self->mode == 1) {
            CourseDraw(self, 0x46, 0, 169.5f, 121.5f, fade);
            CourseDraw(self, 0x47, 0, 208.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 240.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 272.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 304.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 336.0f, 129.5f, fade);
            CourseDraw(self, 0x48, 0, 372.0f, 129.5f, fade);
            CourseDraw(self, 0x44, 0, 272.0f, 132.0f, fade);
            CourseDraw(self, 0x49, 0, 281.5f, 207.5f, fade);
            CourseDraw(self, 0x4A, 1, 313.0f, 239.0f, fade * s);
        } else {
            CourseDraw(self, 0x1C, 0, 169.5f, 121.5f, fade);
            CourseDraw(self, 0x1D, 0, 208.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 240.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 272.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 304.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 336.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 368.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 400.0f, 129.5f, fade);
            CourseDraw(self, 0x1E, 0, 436.0f, 129.5f, fade);
            CourseDraw(self, 0x1A, 0, 310.0f, 132.0f, fade);
            CourseDraw(self, 0x1F, 0, 281.5f, 207.5f, fade);
            CourseDraw(self, 0x20, 1, 313.0f, 239.0f, fade * s);
        }
    }

    t = self->t;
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
        if (self->mode == 1) {
            CourseDraw(self, 0x46, 0, 169.5f, 111.5f, fade);
            CourseDraw(self, 0x47, 0, 208.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 240.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 272.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 304.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 336.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 368.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 400.0f, 119.5f, fade);
            CourseDraw(self, 0x47, 0, 432.0f, 119.5f, fade);
            CourseDraw(self, 0x48, 0, 468.0f, 119.5f, fade);
            CourseDraw(self, 0x45, 0, 364.0f, 122.0f, fade);
            CourseDraw(self, n + 0x3E, 0, 213.0f, 121.0f, fade);
        } else {
            CourseDraw(self, 0x1C, 0, 169.5f, 111.5f, fade);
            CourseDraw(self, 0x1D, 0, 208.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 240.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 272.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 304.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 336.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 368.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 400.0f, 119.5f, fade);
            CourseDraw(self, 0x1D, 0, 432.0f, 119.5f, fade);
            CourseDraw(self, 0x1E, 0, 468.0f, 119.5f, fade);
            CourseDraw(self, 0x1B, 0, 364.0f, 122.0f, fade);
            CourseDraw(self, n + 0x14, 0, 213.0f, 121.0f, fade);
        }
    }

    t = self->t;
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
        if (self->mode == 1) {
            CourseDraw(self, 0x46, 0, 209.5f, 121.5f, fade);
            CourseDraw(self, 0x47, 0, 248.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 280.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 312.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 344.0f, 129.5f, fade);
            CourseDraw(self, 0x47, 0, 376.0f, 129.5f, fade);
            CourseDraw(self, 0x48, 0, 412.0f, 129.5f, fade);
            CourseDraw(self, 0x43, 0, 312.5f, 132.0f, fade);
            CourseDraw(self, 0x49, 0, 281.5f, 207.5f, fade);
            CourseDraw(self, 0x4A, 1, 313.0f, 239.0f, fade * s);
        } else {
            CourseDraw(self, 0x1C, 0, 209.5f, 121.5f, fade);
            CourseDraw(self, 0x1D, 0, 248.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 280.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 312.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 344.0f, 129.5f, fade);
            CourseDraw(self, 0x1D, 0, 376.0f, 129.5f, fade);
            CourseDraw(self, 0x1E, 0, 412.0f, 129.5f, fade);
            CourseDraw(self, 0x19, 0, 313.0f, 132.0f, fade);
            CourseDraw(self, 0x1F, 0, 281.5f, 207.5f, fade);
            CourseDraw(self, 0x20, 1, 313.0f, 239.0f, fade * s);
        }
    }

    if (self->mode == 1) {
        CourseDraw(self, 0x4B, 0, 506.0f, 400.0f, 1.0f);
        if (self->blink >= 30.0f) {
            CourseDraw(self, 0x4C, 0, 532.0f, 401.0f, 1.0f);
        }
    } else if (self->blink < 30.0f) {
        CourseDraw(self, 0x21, 0, 533.5f, 400.0f, 1.0f);
    } else {
        CourseDraw(self, 0x22, 0, 533.5f, 400.0f, 1.0f);
    }
    if ((self->blink += 1.0f) >= 60.0f) {
        self->blink = 0.0f;
    }

    if (self->t < 300.0f) {
        clItemBoxManager_Update(SINGLETON_INSTANCE(lbl_806D10D0));
    }
    if (self->t >= 600.0f) {
        fn_8013A534();
    }
    {
        VfxVec eye;
        VfxVec target;
        CObj_LoadProjMatrix(self->cam, &eye);
        CObj_ApplyScissor(self->cam, &target);
        ItemObjectManager_Update();
        VfxSlotMgr_Update(eye, target);
    }
    GXDrawDone();
    {
        spr = SPR;
        if (spr->cache.count != 0) {
            e = &spr->cache.end;
            n2 = spr->cache.end.next;
            while (n2 != e) {
                if (((SprNode *)n2)->ref > 0) {
                    ((SprNode *)n2)->ref = 0;
                } else {
                    SprIter pos;
                    SprIter ret;
                    if (((SprNode *)n2)->res != 0) {
                        fn_801F7CD8(((SprNode *)n2)->res, 1);
                    }
                    pos.n = n2;
                    fn_80157BE8(&ret, &spr->cache, &pos);
                    n2 = ret.n;
                    continue;
                }
                n2 = n2->next;
            }
        }
    }
    {
        const float fadeLen = lbl_806D8060;
        if (self->t < fadeLen) {
            self->alpha = Saturate_Double(1.0f - self->t / fadeLen, 0.0f, 1.0f);
        } else if (self->t > 900.0f - fadeLen) {
            self->alpha = Saturate_Double((self->t - (900.0f - fadeLen)) / fadeLen, 0.0f, 1.0f);
        } else {
            self->alpha = 0.0f;
        }
    }
    self->t += 1.0f;
    if (self->t >= 900.0f) {
        self->state = 9;
    }
}
#pragma use_lmw_stmw reset

extern "C" unsigned char IsDone__16clCSPartsExplainFv(StateObj *o) {
    return o->state == 9;
}

#pragma use_lmw_stmw on
extern "C" void Draw__16clCSPartsExplainFv(CoursePanel *self) {
    if (self->active && self->cam != 0) {
    if (self->cam->Begin()) {
        int j;
        LObjList_ApplyForCObj(self->lobjs);
        CObj_DebugVizPathFlush(self->cam);
        clDrawMan_Buckets_Reset(SINGLETON_INSTANCE(lbl_806D10AC));
        Object_RenderJObjTree(self->obj14, 7);
        for (j = 0; j < 2; j++) {
            if (self->jobjs[j] != 0) {
                HSD_JObjClearFlagsAll(self->jobjs[j], 0x10);
                KartItem_DispatchEffectRenderByState(self->objs[j]->effect);
                HSD_JObjDispAll(self->jobjs[j], 0, 7, 0);
                KartItem_FlushPendingRender_v2(self->objs[j]->effect);
                TornadoEffect_SubmitRender(self->objs[j]->effect);
                HSD_JObjSetFlagsAll(self->jobjs[j], 0x10);
            }
        }
        Object_RenderJObjTree(self->obj20, 7);
        ItemObjectManager_Render();
        DrawEffect_TickAndCull();
        clDrawMan_EndFrame_NoOp(SINGLETON_INSTANCE(lbl_806D10AC));
        clDrawMan_Buckets_Dispatch(SINGLETON_INSTANCE(lbl_806D10AC));
        if (self->t < 300.0f) {
            clItemBoxManager_Draw(SINGLETON_INSTANCE(lbl_806D10D0));
        }
        if (self->t >= 600.0f) {
            fn_80139810();
        }
        if (self->t >= 300.0f && self->t < 600.0f) {
            fn_801737CC(self->obj48);
        }
        self->cam->End();
    }
    self->obj4C->FlushAll();
    if (self->alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * self->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
    }
}
#pragma use_lmw_stmw reset

extern "C" void Release__15clCSPartsNamcamFv(VObj *p) {
    delete p;
}

extern "C" CamPanel *__dt__15clCSPartsNamcamFv(CamPanel *self, short flag) {
    if (self != 0) {
        NamCamObj *cam;
        self->vt = __vt__15clCSPartsNamcam;
        if (self->cam != 0) {
            cam = self->cam;
            if (GetVBlankFlag() && cam->active) {
                cam->active = 0;
                NamCam_End();
            }
            cam = self->cam;
            if (cam != 0) {
                MemoryManager_Free(cam->buf);
                if (GetVBlankFlag()) {
                    if (GetVBlankFlag() && cam->active) {
                        cam->active = 0;
                        NamCam_End();
                    }
                    cam->buf = 0;
                }
                MemoryManager_TimedFree(cam);
            }
        }
        SpriteHandle_ResetAll();
        clRom_PurgeAll();
        if (self != 0) {
            self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Update__15clCSPartsNamcamFv(NamCamPanel *self) {
    float x;
    float y1;
    float y2;
    float u;
    float fade;
    NamCamObj *cam;
    char info[4];
    void *handle;

    if (self->state == 9) {
        return;
    }
    if (self->scroll <= 149.0f) {
        x = 317.0f - 438.0f * (self->scroll / 149.0f);
    } else {
        x = 758.0f - 438.0f * ((self->scroll - 150.0f) / 149.0f);
    }
    u = self->scroll / 299.0f;
    y1 = 758.0f - 879.0f * u;
    y2 = 876.0f - 1120.0f * u;
    if (self->mode == 1) {
        Draw2D_Sprite(0, 0x72, 0, 320.0f, 240.0f);
        Draw2D_Sprite(0, 0x71, 1, x, 95.0f);
        Draw2D_Sprite(0, 0x71, 1, y1, 288.0f);
        Draw2D_SpriteRotated(0, 0x70, 0, y2, 411.0f, -1.570796f);
    } else {
        Draw2D_Sprite(0, 0x9, 0, 320.0f, 240.0f);
        Draw2D_Sprite(0, 0x8, 1, x, 95.0f);
        Draw2D_Sprite(0, 0x8, 1, y1, 288.0f);
        Draw2D_SpriteRotated(0, 0x7, 0, y2, 411.0f, -1.570796f);
    }
    Draw2D_SpriteScaled(1, 0x55C, 0, 320.0f, 144.0f, 0.75f, 0.75f);
    if (self->logo) {
        Draw2D_Sprite(1, 0x50D, 0, 320.0f, 160.0f);
    }
    cam = self->cam;
    if (cam != 0 && GetVBlankFlag() && cam->active) {
        if (NamCam_GetImageHandle(&handle, 0) == 1) {
            NamCam_LoadImage(handle, cam->buf, info);
            cam->loaded = 1;
        }
    }
    self->scroll += 1.0f;
    if (self->scroll >= 300.0f) {
        self->scroll = 0.0f;
    }
    fade = lbl_806D8060;
    switch (self->state) {
    case 0:
        self->t += 1.0f;
        if (self->t < fade) {
            self->alpha = Saturate_Double(1.0f - self->t / fade, 0.0f, 1.0f);
        } else {
            self->alpha = 0.0f;
        }
        if (self->t >= 600.0f) {
            SetSyncTarget(5);
            self->state = 1;
            self->t = 0.0f;
        }
        break;
    case 1:
        self->alpha = 0.0f;
        if (PcbSync_AllKartsInValidSelectState()) {
            self->state = 2;
            self->t = 0.0f;
        }
        break;
    case 2:
        self->t += 1.0f;
        self->alpha = Saturate_Double(self->t / fade, 0.0f, 1.0f);
        if (self->t >= fade) {
            self->state = 9;
        }
        break;
    }
}

extern "C" unsigned char IsDone__15clCSPartsNamcamFv(StateObj *o) {
    return o->state == 9;
}

extern "C" void Draw__15clCSPartsNamcamFv(FadeHolder2 *self) {
    SpriteHandle_DrawSingleLayer(0);
    if (self->fade != 0) {
        FlashFadeOverlay_Draw(self->fade, 145.0f, 20.0f, 465.0f, 260.0f, (float)lbl_80598A60[0x13], (float)lbl_80598A60[0x12]);
    }
    SpriteHandle_DrawSingleLayer(1);
    if (self->alpha > 0.0f) {
        DrawColoredQuad(0, 0, 0, (int)(255.0f * self->alpha), 0.0f, 0.0f, 640.0f, 480.0f);
    }
}

extern "C" void Draw__Q216clCSSceneAttract15clTaskInterfaceFv(void) {
}

extern "C" int IsDone__Q216clCSSceneAttract15clTaskInterfaceFv(void) {
    return 1;
}

extern "C" void Update__Q216clCSSceneAttract15clTaskInterfaceFv(void) {
}

extern "C" Base *__dt__Q216clCSSceneAttract15clTaskInterfaceFv(Base *self, short flag) {
    if (self != 0) {
        self->vt = __vt__Q216clCSSceneAttract15clTaskInterface;
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" void Release__Q216clCSSceneAttract15clTaskInterfaceFv(void) {
}

extern "C" void *fn_80157820(void *l) {
    fn_80157EA8(l);
    return l;
}

extern "C" ListHead *dtor_80157850(ListHead *self, short flag) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                LIter e;
                LIter b;
                LIter r;
                e.n = (LNode *)&self->f4;
                b.n = self->head;
                fn_80157B38(&r, self, &b, &e);
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

extern "C" ListHead *dtor_801578C8(ListHead *self, short flag) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                LIter e;
                LIter b;
                LIter r;
                e.n = (LNode *)&self->f4;
                b.n = self->head;
                fn_80157940(&r, self, &b, &e);
            }
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

