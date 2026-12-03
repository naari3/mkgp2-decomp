/*
 * csSceneCoinMilage.cpp (0x8021F088..0x80224ECC): clCSSceneCoinMilage, the
 * coin mileage scene after a race, and the menu nodes it draws.
 *
 * GC/2.6, -inline deferred,noauto -sym on: the definitions are in reverse
 * address order. Class tables, base lists and RTTI come from the compiler;
 * FadeTrack's constructor is the .text of its own header, hence last.
 */
#include <vector>
#include "game/types/PlayerData.h"
#include <memory>
/*
 * 0x8021F088..0x80224ECC: csSceneCoinMilage.cpp, clCSSceneCoinMilage
 * (__vt__9clCGameKP __vt__19clCSSceneCoinMilage, base clSceneInterface __vt__16clSceneInterface).
 *
 * After a race the scene rains coins, adds up the coins earned this game
 * into the coin mileage, then walks through every item the new mileage
 * unlocks and finally shows how many coins are left to the next one.
 *
 * The menu nodes it draws (nsMenuUtil::clMenuNode, __vt__9clCGameKP __vt__Q210nsMenuUtil10clMenuNode):
 * clGetCoinLine / clGetSumLine (one line of the coin breakdown),
 * clCoinPerfect (the "perfect" bonus) and clGetCoinSum (the mileage total).
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/InputState.h"

/* types/ResCtrl.h, spelled out here: this unit emits ResCtrl's inline
 * destructor inside its main .text, which CW only does for a class defined
 * in the source file itself (included from the header it gets its own
 * section), and copies the struct. Keep the fields in step with the header. */
struct ResCtrl {
    int resId;
    int pad_4, mode, textMode;
    unsigned char flag;
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    int tail0, tail1, tail2, tail3; /* not tail[4]: the unit copies a ResCtrl,
                                     * and an array member would go through __copy */
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

/* 0x30-byte animated sprite (dtor Sprite_Destroy). */
struct Sprite {
    int x0;
    int layer;
    int x8;
    float x;
    float y;
    float sx;
    float sy;
    char pad1C[4];
    float alpha;
    char pad24[0x30 - 0x24];
    Sprite(int res, int a, int b);
    ~Sprite();
    void SetAnimParam(int key, short value);
    void SetPos(float px, float py) { x = px; y = py; }
};

template <class T> struct Own {
    T *p;
    Own(T *q) : p(q) {}
    ~Own() throw() { delete p; }
};

template <class T> struct PtrVecData {
    int cap;
    int count;
    T *data;
    PtrVecData() : cap(0), count(0), data(0) {}
    ~PtrVecData() {
        if (data) {
            operator delete(data);
        }
    }
};

template <class T> struct PtrVecBase : PtrVecData<T> {
    PtrVecBase() {}
    ~PtrVecBase() {}
};

extern "C" {
void PtrVec_InsertFill(void *v, void *pos, int n, const void *val);
void **PtrVec_At(void *vec, int index);
}

template <class T> struct PtrVec : PtrVecBase<T> {
    PtrVec() {}
    ~PtrVec() {}
    T *begin() { return this->data; }
    T *end() { return this->data + this->count; }
    void push_back(const T &v) { PtrVec_InsertFill(this, end(), 1, &v); }
    T &at(int i) { return *(T *)PtrVec_At(this, i); }
};

/* 0x230-byte text sprite (ctor TexMgr_Init). */
struct TextSprite {
    char pad000[0x18];
    int visible;
    char pad01C[4];
    unsigned int color;
    char pad024[0x22C - 0x24];
    float spacing;
    TextSprite();
    ~TextSprite() {}
};

/* 0x230-byte text manager (ctor fn_80149214, dtor dtor_800869D0). */
struct TextManager {
    char pad000[0x18];
    int visible;
    char pad01C[0x4];
    unsigned int color;  /* RGBA */
    char pad024[0x22C - 0x24];
    float spacing;
    TextManager();
    ~TextManager();
};

/* 0x20-byte 3D model (ctor __ct__9clCSModelFPvUc). */
struct clCSModel {
    virtual ~clCSModel();
    virtual void Draw();
    char pad04[0x1C];
    clCSModel(const void *res, int flag);
};

/* 0x64-byte item model group (ctor __ct__16clCSOrgKartModelFiiUcUc). */
struct clCSOrgKartModel {
    virtual ~clCSOrgKartModel();
    char pad04[0x60];
    clCSOrgKartModel(int id, int a, int b, int c);
};

struct KartPose {
    float pos[3];
    float rot[3];
    float scale;
};

struct ItemPose {
    float x, y;
    float rot[3];
    float scale;
};

/* One unlockable item of the coin mileage table. */
struct MilageItem {
    int coins;
    int type;
    int id;
};

struct Int5 {
    int v[5];
};

struct ItemDisplay {
    int x0;
    int state;
    int mode;
};

extern "C" {
extern InputState *g_pInputState;
extern int g_gameMode;
extern int g_cupId;
extern int g_characterId;
extern PlayerData g_playerData;
extern void *g_flashFx;
extern const float lbl_806DB190;
extern const float lbl_806DB194;
extern const float lbl_806DB198;
extern const float lbl_806DB19C;
extern const float lbl_806DB1A0;
extern const float lbl_806DB1A4;
extern const float lbl_806DB1A8;
extern const float lbl_806DB1AC;
extern const float lbl_806DB1B0;
extern const float lbl_806DB1B4;
extern const float lbl_806DB1B8;
extern const float lbl_806DB1BC;
extern const float lbl_806DB1C0;
extern const float lbl_806DB1C4;
extern const float lbl_806DB1C8;
extern const float lbl_806DB1CC;
extern const float lbl_806DB1D0;
extern const float lbl_806DB1D4;
extern const float lbl_806DB1D8;
extern const float lbl_806DB1DC;
extern const float lbl_806DB1E0;
extern const float lbl_806DB1E4;
extern const float lbl_806DB1E8;
extern const float lbl_806DB1EC;
extern const float lbl_806DB1F0;
extern const float lbl_806DB1F4;
extern const float lbl_806DB1F8;
extern const float lbl_806DB1FC;
extern const float lbl_806DB200;
extern const float lbl_806DB204;
extern const float lbl_806DB208;
extern const float lbl_806DB20C;
extern const char lbl_806DB210[4];
extern const float lbl_806DB214;
extern const float lbl_806DB218;
extern const float lbl_806DB21C;
extern const char lbl_806DB220[4];
extern const float lbl_806DB224;
extern const float lbl_806DB228;
extern const float lbl_806DB22C;
extern const float lbl_806DB230;
extern const float lbl_806DB234;
extern const float lbl_806DB238;
extern const float lbl_806DB23C;
extern const float lbl_806DB240;
extern const float lbl_806DB244;
extern const float lbl_806DB248;
extern const float lbl_806DB24C;
extern const float lbl_806DB250;
extern const float lbl_806DB254;
extern const float lbl_806DB258;
extern const float lbl_806DB25C;
extern const float lbl_806DB260;
extern const float lbl_806DB264;
extern const float lbl_806DB270;
extern const float lbl_806DB274;
extern const float lbl_806DB278;
extern const float lbl_806DB27C;
extern const float lbl_806DB280;
extern const float lbl_806DB284;
extern const float lbl_806DB288;
extern const float lbl_806DB28C;
extern const float lbl_806DB290;
extern const float lbl_806DB294;
extern const float lbl_806DB298;
extern const float lbl_806DB29C;
extern const char lbl_806DB2A0[8];
extern const float lbl_806DB2A8;
extern const float lbl_806DB2AC;
extern const float lbl_806DB2B0;
extern const float lbl_806DB2B4;
extern const float lbl_806DB2B8;
extern const float lbl_806DB2BC;
extern const float lbl_806DB2C0;
extern const float lbl_806DB2C4;
extern const float lbl_806DB2C8;
extern const float lbl_806DB2CC;
extern const float lbl_806DB2D0;
extern const float lbl_806DB2D4;
extern const float lbl_806DB2D8;
extern const float lbl_806DB2DC;
extern const float lbl_806DB2E0;
extern const float lbl_806DB2E4;
extern const float lbl_806DB2E8;
extern const float lbl_806DB2EC;
extern const float lbl_806DB2F0;
extern const float lbl_806DB2F4;
extern const float lbl_806DB2F8;
extern const float lbl_806DB2FC;
extern const float lbl_806DB300;
extern const float lbl_806DB304;
extern const float lbl_806DB308;
extern const float lbl_806DB30C;
extern const float lbl_806DB310;
extern const float lbl_806DB314;
extern const float lbl_806DB318;
extern const float lbl_806DB31C;
int isJapanese(void);
int rand(void);
double cos(double x);
int sprintf(char *buf, const char *fmt, ...);
char *strcpy(char *dst, const char *src);
void DebugPrintf(const char *fmt, ...);
void SpriteHandle_DrawSingleLayer(int a);
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteHandle_DrawOnce(ResCtrl *r, int layer);
void ResCtrl_Clear(ResCtrl *r);
void ItemClass_GetColor(int id);
const char *Chara_GetName(int id, int lang);
void clCSModel_SetAlpha(clCSModel *m, float a);
void clCSModel_SetRotation(clCSModel *m, float x, float y, float z);
void clCSModel_SetScale(clCSModel *m, float x, float y, float z);
void clCSModel_SetPos(clCSModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(clCSModel *m, float x, float y);
void clCSModel_SetScreenScale(clCSModel *m, float a, float b);
void PreviewModel_Queue(clCSModel *m, int layer);
void PreviewModel_InitLists(void);
void SetRumbleOutput(int a, int b);
void DestroyRumbleController(void);
void ClSound_FadeOut(int id, int a);
unsigned char SpriteAnim_IsPlaying(Sprite *s);
void SpriteAnim_Sample(Sprite *s, int key, float *out);
void SpriteAnim_Draw(Sprite *s);
void SpriteAnim_Release(Sprite *s);
void SprSlot_ClearAll(void);
void Sprite_AdvanceAnim(Sprite *s, float step);
void Sprite_SetupAnim(Sprite *s, int a, int b, int c);
void Sprite_SetAnimTime(Sprite *s, float t);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *mgr, void *t, int layer);
void TexMgr_ApplyAlign(void *t);
void TexMgr_SetAlign(void *t, int mode);
void TexMgr_SetScale(void *t, float sx, float sy);
void TexMgr_SetPos(void *t, float x, float y);
void TexMgr_SetTexture(void *t, const char *s, ...);
void TexMgr_Apply(void *t);
const char *GetTextureByIdAndLang(int id, int lang);
ItemDisplay *ItemDisplay_GetOrCreate(void);
void ItemDisplay_Start(ItemDisplay *d, int id);
void ItemDisplay_Stop(ItemDisplay *d);
void ItemDisplay_Destroy(void);
void CardSession_Start(int a);
void CardSession_AbortForService(void);
int CardReward_PickForCategory(int chara);
int GetCoinMilageBeforeRace(void);
int GetExtraBattleBonus(void);
int GetBattleBonus(void);
int GetPositionBonus(void);
int GetWinBonus(void);
int GetBaseCoins(void);
int CoinMilestone_PopUnlocked(void);
void CheckEarnedCoinMilestones(PlayerData *pd);
short CoinTicket_GetAnimId(int a);
const char *CoinTicket_GetText(int id);
int CoinMilestone_GetChara(int id);
int CoinMilestone_GetTicket(int id);
int CoinMilestone_FindIndex(int coins);
MilageItem *CoinMilestone_Get(int index);
void FlashFx_Hide(void *fx);
void ObjGroup_SetAlpha(clCSOrgKartModel *m, float a);
void ObjGroup_SetColor(clCSOrgKartModel *m, float r, float g, float b, float a);
void ObjGroup_SetRotation(clCSOrgKartModel *m, float x, float y, float z);
void ObjGroup_SetScale(clCSOrgKartModel *m, float x, float y, float z);
void fn_8021A7BC(clCSOrgKartModel *m, float x, float y);
int fn_8023D710(int id);
const char *Item_GetLocalizedVariantText(int id, int idx);
const char *Item_GetLocalizedName(int id);
const void *ItemRes_LookupByKey_Thunk(int id);
int Item_GetDescriptorField8(int id);
int Item_GetDescriptorFieldC(int id);
short Item_GetDescriptorField0(int id, int a);
void SoundMgr_Play(int id);
void SetSyncTarget(int id);
unsigned char IsSyncReached(void);
void SetRumbleMode(int a, int b, int c);
void RumbleUpdate(void);
void InitRumbleController(int a);
unsigned char IsCardValid(void);
void AddCoinsFromExtraStage(void);
void CalcEarnedCoins(void);
int GetEarnedCoins(void);
int GetCoinCount(void);
int GetCoinMilage(PlayerData *pd);
void AddCoinMilage(PlayerData *pd, int coins);
}

KartPose *Item_GetDisplayXform(int id);

/* Coin mileage animation, display poses, and diagnostic resource pool. */
static const float kCoinAnimation[258] = {
    0.0f, 0.0f, 0.0f, 1.0f, 0.7f, 0.9f, 0.0f, 0.0f,
    500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f,
    4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f,
    5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f,
    2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f,
    0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f,
    3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f,
    500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f,
    4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f,
    5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f,
    2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f,
    0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f,
    3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f,
    500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f,
    4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f,
    1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f,
    5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f,
    2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f,
    0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f,
    3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f,
    500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f,
    4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f,
    5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f,
    2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f,
    0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f,
    3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f,
    500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f,
    4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f,
    1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f,
    5000.0f, 83.333336f,
};
static const float kOrigin[3] = {
    0.0f, 0.0f, 0.0f,
};
static const float kLineY[5] = {
    102.5f, 161.5f, 221.5f, 299.5f, 265.5f,
};
static const ItemPose kItemPoses[13] = {
    {335.0f, 272.0f, {28.0f, -31.0f, -12.0f}, 0.0125f},
    {340.0f, 281.0f, {30.0f, -40.0f, -14.0f}, 0.013f},
    {346.0f, 257.0f, {26.0f, -28.0f, -8.0f}, 0.014f},
    {335.0f, 265.0f, {26.0f, -30.0f, -12.0f}, 0.013f},
    {329.0f, 277.0f, {25.0f, -34.0f, -12.0f}, 0.016f},
    {327.0f, 295.0f, {30.0f, -35.0f, -14.0f}, 0.0155f},
    {318.0f, 300.0f, {27.0f, -35.0f, -12.0f}, 0.013f},
    {323.0f, 277.0f, {25.0f, -34.0f, -14.0f}, 0.016f},
    {323.0f, 289.0f, {25.0f, -32.0f, -12.0f}, 0.0145f},
    {332.0f, 280.0f, {29.0f, -36.0f, -14.0f}, 0.0125f},
    {324.0f, 279.0f, {25.0f, -28.0f, -10.0f}, 0.0145f},
    {322.0f, 284.0f, {29.0f, -30.0f, -14.0f}, 0.0125f},
    {347.0f, 273.0f, {25.0f, -34.0f, -12.0f}, 0.015f},
};
// Zero-valued aggregate defaults from the original resource pool.
static const int kCounters[5] = {
    0, 0, 0, 0, 0,
};
static const int kWork[16] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
static const int kDigits[4] = {
    0, 0, 0, 0,
};
static const float kDigitPositions[3][4] = {
    {268.5f, 213.5f, 158.5f, 103.5f},
    {360.5f, 305.5f, 250.5f, -100.0f},
    {375.0f, 328.0f, 286.0f, 244.0f},
};

static inline const ItemPose *ItemPoses() {
    return kItemPoses;
}

static inline InputState *GetInput() {
    return g_pInputState == 0 ? (InputState *)0 : g_pInputState;
}

static inline void SetInput(unsigned char en) {
    InputState *in = GetInput();
    in->enabled = en;
    in->held = 0;
    in->edge = 0;
}

static inline unsigned int PackColor(int r, int g, int b, int a) {
    return ((r & 0xFF) << 24) | ((g & 0xFF) << 16) | ((b & 0xFF) << 8) | (a & 0xFF);
}

#include "game/CoinMilageFadeTrack.h"

/* nsMenuUtil::clMenuNode */
namespace nsMenuUtil {
struct clMenuNode {
    virtual ~clMenuNode() { delete sprite; }
    virtual void Update();
    virtual void Draw();
    Sprite *sprite;
    int delay;
    FadeTrack tracks[5];
    unsigned char shown;
    unsigned char flush;
    unsigned char pad86[2]; /* tail padding, named so a derived class cannot use it */
    clMenuNode() : sprite(0), delay(0) {
        shown = 0;
        flush = 0;
        tracks[0].active = 0;
        tracks[1].active = 0;
        tracks[2].active = 0;
        tracks[3].active = 0;
        tracks[4].active = 0;
    }
    void Tick() {
        if (delay > 0) {
            delay--;
        } else {
            if (delay <= 0) {
                shown = 1;
            }
            for (int i = 0; i < 5; i++) {
                tracks[i].Step();
            }
            Update();
            if (sprite != 0) {
                if (tracks[0].active == 1) {
                    sprite->alpha = tracks[0].value;
                }
                if (tracks[1].active == 1) {
                    sprite->sx = tracks[1].value;
                }
                if (tracks[2].active == 1) {
                    sprite->sy = tracks[2].value;
                }
                if (tracks[3].active == 1) {
                    sprite->x = tracks[3].value;
                }
                if (tracks[4].active == 1) {
                    sprite->y = tracks[4].value;
                }
                Sprite_AdvanceAnim(sprite, lbl_806DB280);
            }
        }
    }
    void Render() {
        if (shown) {
            if (sprite != 0) {
                SpriteAnim_Draw(sprite);
            }
            Draw();
            if (flush == 1) {
                SpriteHandle_DrawAllLayersThunk2();
            }
        }
    }
};
}
typedef nsMenuUtil::clMenuNode FadeObj;

/* nsMenuUtil::clFilterNode: a full screen colour fill (__vt__9clCGameKP __vt__Q210nsMenuUtil12clFilterNode). */
namespace nsMenuUtil {
struct clFilterNode : FadeObj {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    int layer;
    clFilterNode() {
        r = 0;
        g = 0;
        b = 0;
        layer = 7;
    }
    ~clFilterNode() {}
    void Draw() {
        ResCtrl ctrl;
        ctrl.mode = 2;
        ctrl.width = lbl_806DB224;
        ctrl.height = lbl_806DB274;
        ctrl.Show(lbl_806DB1E8, lbl_806DB2AC, lbl_806DB194);
        ctrl.SetColor(PackColor(r, g, b, (unsigned char)(lbl_806DB24C * tracks[0].value)));
        SpriteHandle_DrawOnce(&ctrl, layer);
    }
};
}
typedef nsMenuUtil::clFilterNode FilterNode;

/* clGetCoinLine (0x4E8): one line of the coin breakdown. */
struct clGetCoinLine : FadeObj {
    int value;
    int add;
    clCSModel *model;
    float rot;
    std::auto_ptr<Sprite> spr;
    ResCtrl digits[3];
    ResCtrl glow[3];
    TextSprite text;
    int timer;
    int flashTimer;
    unsigned char flash;
    unsigned char pad4E5[3]; /* tail padding, named so a derived class cannot use it */
    void Update();
    clGetCoinLine(const char *label, int n, float y, clCSModel *m);
    ~clGetCoinLine() {}
    void Layout(float y);
    void Draw();
    void Bump(int n) {
        add = n;
        flash = 1;
        flashTimer = 0;
    }
};

/* clGetSumLine (0x548): the total line. */
struct clGetSumLine : clGetCoinLine {
    ~clGetSumLine();
    unsigned char perfect;
    ResCtrl label;
    std::auto_ptr<Sprite> bar;
    clGetSumLine(int n, unsigned char p, float y);
    void Draw();
};

/* clCoinPerfect (0x3C0): the "perfect" bonus label. */
struct clCoinPerfect : FadeObj {
    ~clCoinPerfect();
    TextSprite text;
    ResCtrl r[3];
    clCoinPerfect(int n) {
        tracks[0].Set(lbl_806DB190, lbl_806DB194, lbl_806DB1F8);
        r[0].resId = (short)(n % 10 + 0x14BA);
        r[0].Show(lbl_806DB1FC, lbl_806DB200, lbl_806DB194);
        r[0].scaleX = lbl_806DB204;
        r[0].scaleY = lbl_806DB204;
        r[2].resId = 0x14C9;
        r[2].Show(lbl_806DB208, lbl_806DB200, lbl_806DB194);
        r[2].scaleX = lbl_806DB20C;
        r[2].scaleY = lbl_806DB20C;
        TexMgr_SetTexture(&text, lbl_806DB210, GetTextureByIdAndLang(0x72, -1));
        text.visible = 1;
        TexMgr_SetScale(&text, lbl_806DB214, lbl_806DB214);
        TexMgr_SetPos(&text, lbl_806DB218, lbl_806DB200);
        TexMgr_SetAlign(&text, 2);
        TexMgr_ApplyAlign(&text);
        SoundMgr_Play(0x1B);
    }
    void Update();
    void Draw();
};

/* clGetCoinSum (0x6E8): the coin mileage total. */
struct clGetCoinSum : FadeObj {
    ~clGetCoinSum();
    int value;
    std::auto_ptr<Sprite> spr;
    ResCtrl r[2];
    ResCtrl digits[5];
    TextSprite text;
    ResCtrl glow[5];
    unsigned char flash;
    unsigned char done;
    int timer;
    clGetCoinSum();
    void Layout();
    void Update();
    void Draw();
    void Flash() {
        flash = 1;
        done = 0;
        timer = 0;
    }
};



/* Window that shows one unlocked item (0x1190). */
struct ItemWnd {
    int coins;
    int state;
    int timer;
    int sub;
    MilageItem *entry;
    int itemId;
    clCSModel *kart;
    clCSOrgKartModel *item;
    Sprite *spr[3];
    TextManager texts[7];
    ResCtrl label;
    int labelLayer;
    ResCtrl digits[4];
    ResCtrl fade;
    ItemWnd();
    ~ItemWnd() {
        for (int i = 0; i < 3; i++) {
            if (spr[i] != 0) {
                delete spr[i];
                spr[i] = 0;
            }
        }
        if (kart) {
            delete kart;
            kart = 0;
        }
        if (item) {
            delete item;
            item = 0;
        }
    }
    void Setup(int n, MilageItem *e);
    void Update();
    void Open();
    void ShowKart();
    void ShowItem();
    void ShowTicket();
    void ShowOther();
    void SetTextAlpha(unsigned int c) {
        digits[0].SetColor(c);
        digits[1].SetColor(c);
        digits[2].SetColor(c);
        digits[3].SetColor(c);
    }
    void Draw() {
        /* one counter for all three loops: its later ranges are split-off
           temps numbered below the loop pointers (regalloc_patterns 73) */
        int i;
        for (i = 0; i < 3; i++) {
            if (spr[i] != 0) {
                SpriteAnim_Draw(spr[i]);
            }
        }
        void *mgr = TextRenderer_GetInstance();
        for (i = 0; i < 7; i++) {
            TextRenderer_Draw(mgr, &texts[i], 5);
        }
        for (i = 0; i < 4; i++) {
            SpriteHandle_DrawOnce(&digits[i], 5);
        }
        SpriteHandle_DrawOnce(&label, labelLayer);
        SpriteHandle_DrawOnce(&fade, 3);
    }
};

/* "N more coins to the next item" window (0x1CC). */
struct NextWnd {
    Sprite *spr[2];
    ResCtrl back;
    ResCtrl label;
    ResCtrl digits[3];
    int value;
    int state;
    int timer;
    NextWnd();
    ~NextWnd() {
        for (int i = 0; i < 2; i++) {
            if (spr[i] != 0) {
                delete spr[i];
                spr[i] = 0;
            }
        }
    }
    void Start(int n);
    void Update();
    void Count();
    void SetDigitColor(unsigned int c) {
        digits[0].SetColor(c);
        digits[1].SetColor(c);
        digits[2].SetColor(c);
    }
    void Draw() {
        if (state != 0) {
            SpriteHandle_DrawOnce(&back, 3);
            SpriteHandle_DrawOnce(&label, 4);
            int i;
            for (i = 0; i < 3; i++) {
                SpriteHandle_DrawOnce(&digits[i], 5);
            }
            for (i = 0; i < 2; i++) {
                if (spr[i] != 0) {
                    SpriteAnim_Draw(spr[i]);
                }
            }
        }
    }
};

struct Coin {
    float x;
    float y;
    float z;
    float vy;
    float vx;
    float rot;
    float vrot;
    unsigned char bounced;
};

struct clSceneInterface {
    virtual ~clSceneInterface() {}
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char done;
    unsigned char pad5[3]; /* tail padding, named so a derived class cannot use it */
    clSceneInterface() : done(false) {}
};
typedef clSceneInterface SceneBase;

struct clCSSceneCoinMilage : SceneBase {
    Coin coins[30];
    int numCoins;
    clCSModel *model;
    int x3d0;
    int milage;
    int earned;
    int bonus1;
    int bonus2;
    int x3e4;
    int perfectCoins;
    unsigned char hasPerfect;
    unsigned char hasBonus1;
    unsigned char hasBonus2;
    int counter;
    int itemIndex;
    int state;
    int sub;
    int timer;
    int wait;
    int tick;
    clGetCoinSum *sum;
    ItemWnd *wnd;
    NextWnd *next;
    clGetCoinLine *lines[4];
    clCoinPerfect *perfect;
    std::vector<FadeObj *> nodes;
    void Draw();
    clCSSceneCoinMilage();
    ~clCSSceneCoinMilage();
    void Destroy();
    void Update();
    void StateNext();
    void StateItems();
    void StateSum();
    void StateLines();
    void StateCoins();
    int Total() {
        int n = earned;
        if (hasBonus1 == 1) {
            n += bonus1;
        }
        if (hasBonus2 == 1) {
            n += bonus2;
        }
        if (hasPerfect == 1) {
            n += perfectCoins;
        }
        return n;
    }
};


#include "game/singleton.h"



static inline void SetTicketText(ItemWnd *w, const char *name) {
    TexMgr_SetTexture(&w->texts[0], GetTextureByIdAndLang(0x5F, -1), name);
}

static inline void FormatItemNames(char *buf, int first, int second) {
    sprintf(buf, lbl_806DB2A0, Chara_GetName(first, -1), Chara_GetName(second, -1));
}

static inline void SetItemLabels(ItemWnd *w, unsigned int color) {
    w->label.SetColor(color);
    w->SetTextAlpha(color);
}

static inline void SetItemSprites(ItemWnd *w, float alpha) {
    w->spr[1]->alpha = alpha;
    w->spr[2]->alpha = alpha;
}

extern "C" clCSSceneCoinMilage *clCSSceneCoinMilage_Create(void);
void clGetCoinSum::Draw() {
        SpriteAnim_Draw(spr.get());
        if (isJapanese() == 0) {
            SpriteHandle_DrawOnce(&r[0], 1);
        } else {
            TextRenderer_Draw(TextRenderer_GetInstance(), &text, 1);
        }
        SpriteHandle_DrawOnce(&r[1], 1);
        for (int i = 0; i < 5; i++) {
            SpriteHandle_DrawOnce(&digits[i], 1);
            SpriteHandle_DrawOnce(&glow[i], 1);
        }
    }
void clGetCoinSum::Layout() {
    float px = tracks[3].value;
    float py = tracks[4].value;
    int n = 1;
    Int5 d = *(const Int5 *)kCounters;
    d.v[0] = value % 10;
    d.v[1] = value / 10 % 10;
    d.v[2] = value / 100 % 10;
    d.v[3] = value / 1000 % 10;
    d.v[4] = value / 10000 % 10;
    if (d.v[4] != 0) {
        n = 5;
    } else if (d.v[3] != 0) {
        n = 4;
    } else if (d.v[2] != 0) {
        n = 3;
    } else if (d.v[1] != 0) {
        n = 2;
    }
    float x = lbl_806DB200 + px;
    float y = lbl_806DB314 + py;
    for (int i = 0; i < 5; i++) {
        ResCtrl_Clear(&digits[i]);
        digits[i].Show(x, y, lbl_806DB194);
        digits[i].scaleX = lbl_806DB318;
        digits[i].scaleY = lbl_806DB318;
        digits[i].resId = i >= n ? 0x1ECD : d.v[i] + 0x14BA;
        x -= lbl_806DB31C;
    }
    if (flash == 1) {
        int a = 0;
        if (timer <= 20) {
            a = 0;
        } else if (timer <= 40) {
            a = (int)(lbl_806DB260 * ((timer - 20) / lbl_806DB288));
        } else if (timer <= 60) {
            a = (int)(lbl_806DB260 * (lbl_806DB194 - (timer - 40) / lbl_806DB288));
        }
        if (a > 0xFF) {
            a = 0xFF;
        }
        for (int i = 0; i < 5; i++) {
            glow[i] = digits[i];
            glow[i].mode = 3;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
        if (timer >= 110) {
            timer = 0;
            flash = 0;
            done = 1;
        }
    }
}
void clGetCoinSum::Update() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        if (isJapanese() == 0) {
            r[0].Show(x - lbl_806DB304, y - lbl_806DB308, lbl_806DB194);
        } else {
            TexMgr_SetPos(&text, x - lbl_806DB30C, y - lbl_806DB308);
        }
        r[1].Show(lbl_806DB310 + x, lbl_806DB314 + y, lbl_806DB194);
        Layout();
        spr->SetPos(tracks[3].value, tracks[4].value);
        Sprite_AdvanceAnim(spr.get(), lbl_806DB280);
        if (timer < 240) {
            timer++;
        }
    }
clGetCoinSum::~clGetCoinSum() {}
void clCoinPerfect::Draw() {
        TextRenderer_Draw(TextRenderer_GetInstance(), &text, 1);
        for (int i = 0; i < 3; i++) {
            SpriteHandle_DrawOnce(&r[i], 1);
        }
    }
void clCoinPerfect::Update() {
        int a = (int)(lbl_806DB24C * tracks[0].value);
        text.color = PackColor(0xE0, 0x20, 0x20, a);
        unsigned int c = PackColor(0xFF, 0x55, 0x55, a);
        r[0].SetColor(c);
        r[1].SetColor(c);
        r[2].SetColor(c);
    }
clCoinPerfect::~clCoinPerfect() {}
void clGetSumLine::Draw() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        clGetCoinLine::Draw();
        if (perfect) {
            bar->SetPos(x - lbl_806DB288, y - lbl_806DB2F4);
        } else {
            bar->SetPos(x - lbl_806DB288, y - lbl_806DB2F8);
        }
        SpriteAnim_Draw(bar.get());
        if (isJapanese() == 0) {
            label.Show(lbl_806DB2FC + x, y - lbl_806DB194, lbl_806DB194);
        } else {
            label.Show(lbl_806DB300 + x, y - lbl_806DB194, lbl_806DB194);
        }
        SpriteHandle_DrawOnce(&label, 1);
    }
clGetSumLine::~clGetSumLine() {}
void clGetCoinLine::Draw() {
        float x = tracks[3].value;
        float y = tracks[4].value;
        spr->SetPos(x, y);
        SpriteAnim_Draw(spr.get());
        SpriteHandle_DrawSingleLayer(1);
        if (model != 0) {
            clCSModel_SetScreenPos(model, x - lbl_806DB2E0, lbl_806DB2E4 + y);
            clCSModel_SetPos(model, lbl_806DB190, lbl_806DB190, lbl_806DB248);
            clCSModel_SetRotation(model, lbl_806DB190, lbl_806DB1D8 * rot, lbl_806DB190);
            clCSModel_SetScale(model, lbl_806DB2E8, lbl_806DB2E8, lbl_806DB2E8);
            model->Draw();
        }
        Layout(y);
        for (int i = 0; i < 3; i++) {
            SpriteHandle_DrawOnce(&digits[i], 1);
        }
        if (flash) {
            for (int i = 0; i < 3; i++) {
                SpriteHandle_DrawOnce(&glow[i], 1);
            }
        }
        void *mgr = TextRenderer_GetInstance();
        TexMgr_SetPos(&text, x - lbl_806DB2EC, y - lbl_806DB2F0);
        TextRenderer_Draw(mgr, &text, 1);
    }
void clGetCoinLine::Update() {
        rot += 3.0f;
        if (rot >= 360.0f) {
            rot -= 360.0f;
        }
        Sprite_AdvanceAnim(spr.get(), lbl_806DB280);
        if (timer < 80) {
            timer++;
        }
        if (timer == 70) {
            SoundMgr_Play(0x1B);
        }
        if (flash) {
            flashTimer++;
        }
    }
ItemWnd::ItemWnd()
    : state(0), timer(0), sub(0), entry(0), itemId(0), kart(0), item(0), labelLayer(5) {
    spr[0] = 0;
    spr[1] = 0;
    spr[2] = 0;
    spr[0] = new Sprite(0x192, 1, 0);
    spr[0]->SetPos(lbl_806DB1E8, lbl_806DB290);
    spr[0]->layer = 4;
    spr[0]->alpha = lbl_806DB190;
    label.resId = 0x1ECD;
    fade.mode = 2;
    fade.width = lbl_806DB224;
    fade.height = lbl_806DB274;
    fade.Show(lbl_806DB1E8, lbl_806DB2AC, lbl_806DB194);
    fade.SetColor(0);
    for (int i = 0; i < 3; i++) {
        texts[i].spacing = lbl_806DB2A8;
        texts[i].visible = 1;
        TexMgr_SetAlign(&texts[i], 1);
    }
    if (isJapanese() == 0) {
        TexMgr_SetPos(&texts[0], lbl_806DB1E8, lbl_806DB2C8);
        TexMgr_SetPos(&texts[1], lbl_806DB1E8, lbl_806DB2CC);
        TexMgr_SetPos(&texts[2], lbl_806DB1E8, lbl_806DB2D0);
    } else {
        TexMgr_SetPos(&texts[0], lbl_806DB2D4, lbl_806DB2C8);
        TexMgr_SetPos(&texts[1], lbl_806DB2D4, lbl_806DB2CC);
        TexMgr_SetPos(&texts[2], lbl_806DB2D4, lbl_806DB2D0);
    }
    texts[3].spacing = lbl_806DB2D8;
    texts[4].spacing = lbl_806DB2D8;
    texts[5].spacing = lbl_806DB2D8;
    texts[6].spacing = lbl_806DB2D8;
}
NextWnd::NextWnd() : value(0), state(0), timer(0) {
    spr[0] = 0;
    spr[1] = 0;
    spr[0] = new Sprite(0x12, 1, 0);
    spr[1] = new Sprite(0x149, 1, 0);
    spr[0]->alpha = lbl_806DB190;
    spr[1]->alpha = lbl_806DB190;
    spr[0]->layer = 4;
    spr[1]->layer = 5;
    spr[0]->SetPos(lbl_806DB1E8, lbl_806DB290);
    spr[1]->SetPos(lbl_806DB1E8, lbl_806DB2AC);
    spr[1]->SetAnimParam(0x1931, 0x1ECD);
    spr[1]->SetAnimParam(0x1932, 0x1ECD);
    back.mode = 2;
    back.width = lbl_806DB224;
    back.height = lbl_806DB274;
    back.Show(lbl_806DB1E8, lbl_806DB2AC, lbl_806DB194);
    back.SetColor(0);
    label.Show(lbl_806DB1E8, lbl_806DB290, lbl_806DB194);
    label.resId = 0x1E88;
    label.SetColor(0xFFFFFF00);
}
clCSSceneCoinMilage::clCSSceneCoinMilage()
    : numCoins(0), model(new clCSModel("mario_coin.dat", 1)), x3d0(0), perfectCoins(0), hasPerfect(0), hasBonus1(0),
      hasBonus2(0), counter(0), itemIndex(-1), state(0), sub(0), timer(0), wait(0), sum(0), wnd(0), next(0) {
    if (!IsCardValid()) {
        state = 8;
        done = 1;
        return;
    }
    if (g_cupId >= 9) {
        AddCoinsFromExtraStage();
    } else if (g_gameMode != 1) {
        CalcEarnedCoins();
    }
    CheckEarnedCoinMilestones(&g_playerData);
    AddCoinMilage(&g_playerData, GetEarnedCoins());
    SetInput(1);
    ItemDisplay_GetOrCreate();
    {
        ItemDisplay *d = ItemDisplay_GetOrCreate();
        d->mode = 2;
    }
    PreviewModel_InitLists();
    lines[0] = 0;
    lines[1] = 0;
    lines[2] = 0;
    lines[3] = 0;
    perfect = 0;
    for (int i = 0; i < 30; i++) {
        coins[i].x = (rand() % 6400) / lbl_806DB250;
        coins[i].y = lbl_806DB2B4;
        coins[i].z = (rand() % 500) / lbl_806DB2B8;
        coins[i].vy = lbl_806DB2C0 * (rand() % 300) + lbl_806DB2BC;
        coins[i].rot = rand() % 360;
        coins[i].bounced = 0;
        coins[i].vx = lbl_806DB190;
        float v = lbl_806DB2C0 * (rand() % 1600 - 800);
        if (v >= lbl_806DB190) {
            v += lbl_806DB194;
        } else {
            v -= lbl_806DB194;
        }
        coins[i].vrot = v;
    }
    int c = GetCoinMilageBeforeRace();
    counter = c;
    x3d0 = c;
    milage = GetCoinMilage(&g_playerData);
    perfectCoins = GetWinBonus();
    earned = GetBaseCoins();
    if (g_gameMode == 1) {
        bonus1 = GetBattleBonus();
        bonus2 = GetExtraBattleBonus();
    } else if (g_gameMode == 0) {
        bonus1 = GetPositionBonus();
        bonus2 = GetCoinCount();
    } else {
        bonus1 = GetPositionBonus();
        bonus2 = -1;
    }
    if (bonus1 >= 0) {
        hasBonus1 = 1;
    }
    if (bonus2 >= 0) {
        hasBonus2 = 1;
    }
    if (perfectCoins > 0) {
        hasPerfect = 1;
    }
    clCSModel_SetRotation(model, lbl_806DB1D8 * kOrigin[0], lbl_806DB1D8 * kOrigin[1], lbl_806DB1D8 * kOrigin[2]);
    clCSModel_SetScale(model, lbl_806DB2C4, lbl_806DB2C4, lbl_806DB2C4);
    clCSModel_SetAlpha(model, lbl_806DB194);
    clCSModel_SetScreenScale(model, lbl_806DB190, lbl_806DB194);
    FadeObj *fill = new FilterNode;
    fill->tracks[0].Set(lbl_806DB194, lbl_806DB190, lbl_806DB198);
    nodes.push_back(fill);
    itemIndex = CoinMilestone_FindIndex(x3d0);
    wnd = new ItemWnd;
    next = new NextWnd;
    TextSprite tmp;
    tmp.visible = 1;
    TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6C, -1));
    TexMgr_Apply(&tmp);
    TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x72, -1));
    TexMgr_Apply(&tmp);
    if (g_gameMode == 1) {
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x71, -1));
        TexMgr_Apply(&tmp);
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x70, -1));
        TexMgr_Apply(&tmp);
    } else {
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6E, -1));
        TexMgr_Apply(&tmp);
        TexMgr_SetTexture(&tmp, GetTextureByIdAndLang(0x6F, -1));
        TexMgr_Apply(&tmp);
    }
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    CardSession_AbortForService();
    CardSession_Start(0);
}
clCSSceneCoinMilage::~clCSSceneCoinMilage() {
    delete wnd;
    delete next;
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        delete *it;
    }
    delete model;
    SetInput(0);
    ItemDisplay_Destroy();
    FlashFx_Hide(g_flashFx);
    SetRumbleOutput(0, 0);
    DestroyRumbleController();
}
extern "C" clCSSceneCoinMilage *clCSSceneCoinMilage_Create(void) {
    return new clCSSceneCoinMilage;
}
void clCSSceneCoinMilage::Destroy() {
    delete this;
}
void ItemWnd::Open() {
    switch (sub) {
    case 0: {
        int a = (int)(lbl_806DB284 * (timer / lbl_806DB250));
        fade.SetColor((unsigned char)a);
        if (timer >= 10) {
            sub++;
            timer = 0;
            spr[0]->alpha = lbl_806DB194;
            spr[0]->sx = lbl_806DB190;
            spr[0]->sy = lbl_806DB190;
        }
        return;
    }
    case 1: {
        float f = timer / lbl_806DB294;
        float c = lbl_806DB194 - (float)cos(lbl_806DB1D8 * (lbl_806DB28C * f));
        c = c * c;
        spr[0]->sx = c;
        spr[0]->sy = c;
        spr[0]->alpha = f * f;
        if (timer >= 15) {
            sub = 0;
            timer = 0;
            state = 2;
            if (spr[2] != 0) {
                delete spr[2];
                spr[2] = 0;
            }
            spr[2] = new Sprite(0x14A, 1, 0);
            spr[2]->SetPos(lbl_806DB1E8, lbl_806DB2AC);
            spr[2]->layer = 5;
            spr[2]->alpha = lbl_806DB190;
            spr[2]->SetAnimParam(0x1931, 0x1ECD);
            spr[2]->SetAnimParam(0x1932, 0x1ECD);
            spr[2]->SetAnimParam(0x1933, 0x1ECD);
            spr[2]->SetAnimParam(0x1934, 0x1ECD);
            int d[4];
            struct Digits4 { int v[4]; };
            *(struct Digits4 *)d = *(const struct Digits4 *)kDigits;
            d[0] = coins % 10;
            d[1] = coins / 10 % 10;
            d[2] = coins / 100 % 10;
            d[3] = coins / 1000 % 10;
            if (d[3] == 0) {
                d[3] = -1;
            }
            if (d[2] == 0 && d[3] < 0) {
                d[2] = -1;
            }
            int row = 0;
            if (isJapanese() == 1) {
                if (d[3] < 0) {
                    row = 1;
                } else {
                    row = 2;
                }
            }
            const float *xs = kDigitPositions[row];
            for (int i = 0; i < 4; i++) {
                ResCtrl_Clear(&digits[i]);
                if (d[i] < 0) {
                    digits[i].resId = 0x1ECD;
                } else {
                    digits[i].resId = (short)(d[i] + 0x1931);
                }
                digits[i].Show(xs[i], lbl_806DB2B0, lbl_806DB194);
                digits[i].SetColor(0xFFFFFF00);
            }
        }
        break;
    }
    }
}
#pragma opt_propagation off
#pragma opt_lifetimes off
void ItemWnd::ShowItem() {
    float f = lbl_806DB190;
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0: {
        int a = Item_GetDescriptorField8(itemId);
        int b = Item_GetDescriptorFieldC(itemId);
        short ra = a >= 0 ? a + 0x17A3 : -1;
        short rb = b >= 0 ? b + 0x1E1D : -1;
        ItemClass_GetColor(a);
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x19F, 1, 0);
        spr[1]->SetPos(lbl_806DB298, lbl_806DB29C);
        spr[1]->SetAnimParam(0x1E1D, rb);
        spr[1]->SetAnimParam(0x17A4, ra);
        spr[1]->SetAnimParam(0x13B9, (short)Item_GetDescriptorField0(itemId, 0));
        spr[1]->layer = 5;
        spr[1]->alpha = lbl_806DB190;
        float pos[12];
        char buf[0x40]; // SpriteAnim_Sample writes a 0x30-byte sprite node record.
        SpriteAnim_Sample(spr[1], 0x1ECD, pos);
        TexMgr_SetPos(&texts[3], pos[0], pos[1]);
        SpriteAnim_Sample(spr[1], 0x1ECF, pos);
        TexMgr_SetPos(&texts[4], pos[0], pos[1]);
        SpriteAnim_Sample(spr[1], 0x1ED1, pos);
        TexMgr_SetPos(&texts[5], pos[0], pos[1]);
        SpriteAnim_Sample(spr[1], 0x1ED3, pos);
        TexMgr_SetPos(&texts[6], pos[0], pos[1]);
        TexMgr_SetTexture(&texts[3], Item_GetLocalizedName(itemId));
        TexMgr_SetTexture(&texts[4], Item_GetLocalizedVariantText(itemId, 0));
        TexMgr_SetTexture(&texts[5], Item_GetLocalizedVariantText(itemId, 1));
        TexMgr_SetTexture(&texts[6], Item_GetLocalizedVariantText(itemId, 2));
        struct Buf40 { char c[0x40]; };
        *(struct Buf40 *)buf = *(const struct Buf40 *)kWork;
        int kind = fn_8023D710(itemId);
        switch (kind) {
        case -1:
            break;
        case 0:
        case 1: {
            FormatItemNames(buf, 0, 1);
            break;
        }
        case 8:
        case 9: {
            FormatItemNames(buf, 8, 9);
            texts[1].spacing = lbl_806DB1F4;
            break;
        }
        default:
            strcpy(buf, Chara_GetName(kind, -1));
            break;
        }
        if (kind == -1) {
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x5E, -1));
        } else {
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x5D, -1), buf);
        }
        TexMgr_ApplyAlign(&texts[1]);
        spr[1]->SetAnimParam(0x1ECF, 0x1ECD);
        spr[1]->SetAnimParam(0x1ED1, 0x1ECD);
        spr[1]->SetAnimParam(0x1ED3, 0x1ECD);
        texts[3].color = 0xE0202000;
        texts[4].color = 0xFFFFFF00;
        texts[5].color = 0xFFFFFF00;
        texts[6].color = 0xFFFFFF00;
        ResCtrl_Clear(&label);
        label.resId = 0x1D5E;
        label.Show(lbl_806DB1CC, lbl_806DB290, lbl_806DB194);
        label.SetColor(0xFFFFFF00);
        labelLayer = 5;
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        unsigned int textColor, labelColor;
        labelColor = textColor = 0xFFFFFF00;
        float alpha = timer / lbl_806DB294;
        SetItemSprites(this, alpha);
        f = alpha;
        int a = (int)(lbl_806DB24C * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor |= a & 0xFF;
        textColor = (textColor & 0xFFFFFF00u) | (a & 0xFF);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(this, labelColor);
        if (timer >= 15) {
            spr[2]->alpha = lbl_806DB194;
            spr[1]->alpha = lbl_806DB194;
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        f = lbl_806DB194;
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        unsigned int textColor, labelColor;
        labelColor = textColor = 0xFFFFFF00;
        float alpha = lbl_806DB194 - timer / lbl_806DB250;
        SetItemSprites(this, alpha);
        f = alpha;
        int a = (int)(lbl_806DB24C * f);
        texts[3].color = PackColor(0xE0, 0x20, 0x20, a);
        labelColor |= a & 0xFF;
        textColor = (textColor & 0xFFFFFF00u) | (a & 0xFF);
        texts[4].color = textColor;
        texts[5].color = textColor;
        texts[6].color = textColor;
        SetItemLabels(this, labelColor);
        if (timer >= 10) {
            label.resId = -1;
            sub = 0;
            timer = 0;
            state = 3;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            TexMgr_SetTexture(&texts[0], lbl_806DB220);
            TexMgr_SetTexture(&texts[1], lbl_806DB220);
            TexMgr_SetTexture(&texts[2], lbl_806DB220);
            texts[1].spacing = lbl_806DB2A8;
        }
        break;
    }
    }
    if (kart != 0) {
        clCSModel_SetAlpha(kart, f);
        PreviewModel_Queue(kart, 5);
    }
}
#pragma opt_propagation on
#pragma opt_lifetimes on
void ItemWnd::ShowTicket() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        spr[1] = new Sprite(0x1B3, 1, 0);
        spr[1]->SetPos(lbl_806DB1E8, lbl_806DB1A4);
        spr[1]->SetAnimParam(0xC3F, (short)CoinTicket_GetAnimId(CoinMilestone_GetTicket(entry->id)));
        spr[1]->layer = 5;
        spr[1]->alpha = lbl_806DB190;
        SetTicketText(this, CoinTicket_GetText(entry->id));
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x60, -1));
        TexMgr_ApplyAlign(&texts[1]);
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        float f = timer / lbl_806DB294;
        spr[1]->alpha = f;
        spr[2]->alpha = f;
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
        if (timer >= 15) {
            spr[2]->alpha = lbl_806DB194;
            spr[1]->alpha = lbl_806DB194;
            SetTextAlpha(0xFFFFFFFF);
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        float f = lbl_806DB194 - timer / lbl_806DB250;
        spr[1]->alpha = f;
        spr[2]->alpha = f;
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
        if (timer >= 10) {
            state = 3;
            sub = 0;
            timer = 0;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            SetTextAlpha(0xFFFFFF00);
            TexMgr_SetTexture(&texts[0], lbl_806DB220);
            TexMgr_SetTexture(&texts[1], lbl_806DB220);
            TexMgr_SetTexture(&texts[2], lbl_806DB220);
        }
        break;
    }
    }
}
void ItemWnd::ShowOther() {
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0: {
        if (spr[1] != 0) {
            delete spr[1];
            spr[1] = 0;
        }
        ResCtrl_Clear(&label);
        const char *name = Chara_GetName(CoinMilestone_GetChara(entry->id), -1);
        if (entry->type == 3) {
            TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x61, -1), name);
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x62, -1));
            label.resId = 0x1ECD;
        } else {
            TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x63, -1), name);
            TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x64, -1));
            label.resId = 0x1D5C;
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
            spr[1] = new Sprite(0x21, 1, 0);
            spr[1]->SetPos(lbl_806DB1E8, lbl_806DB290);
            spr[1]->layer = 6;
            spr[1]->alpha = lbl_806DB194;
        }
        if (item != 0) {
            ObjGroup_SetColor(item, lbl_806DB194, lbl_806DB194, lbl_806DB194, lbl_806DB190);
        }
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_ApplyAlign(&texts[1]);
        label.SetColor(0xFFFFFF00);
        label.Show(lbl_806DB1E8, lbl_806DB290, lbl_806DB194);
        labelLayer = 6;
        sub++;
        timer = 0;
        break;
    }
    case 1: {
        float f = timer / lbl_806DB294;
        spr[2]->alpha = f;
        if (item != 0) {
            ObjGroup_SetAlpha(item, f);
        }
        SetTextAlpha(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
        if (timer >= 15) {
            spr[2]->alpha = lbl_806DB194;
            timer = 0;
            sub++;
            if (item != 0) {
                ObjGroup_SetAlpha(item, lbl_806DB194);
            }
        }
        break;
    }
    case 2: {
        float s = lbl_806DB194;
        float f = timer / lbl_806DB294;
        if (entry->type == 4) {
            s = s - lbl_806DB20C * f;
        }
        if (item != 0) {
            ObjGroup_SetColor(item, s, s, s, 1.0f);
        }
        label.SetColor(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            timer = 0;
            sub++;
        }
        break;
    }
    case 3:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 4: {
        float f = lbl_806DB194 - timer / lbl_806DB250;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (item != 0) {
            if (entry->type == 4) {
                ObjGroup_SetColor(item, lbl_806DB204, lbl_806DB204, lbl_806DB204, f);
            } else {
                ObjGroup_SetColor(item, lbl_806DB194, lbl_806DB194, lbl_806DB194, f);
            }
        }
        if (timer >= 10) {
            state = 3;
            sub = 0;
            label.SetColor(0xFFFFFF00);
            label.resId = 0x1ECD;
            TexMgr_SetTexture(&texts[0], lbl_806DB220);
            TexMgr_SetTexture(&texts[1], lbl_806DB220);
            TexMgr_SetTexture(&texts[2], lbl_806DB220);
            if (spr[1] != 0) {
                delete spr[1];
                spr[1] = 0;
            }
        }
        break;
    }
    }
    if (item != 0) {
        PreviewModel_Queue((clCSModel *)item, 5);
    }
}
void ItemWnd::ShowKart() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0:
        ResCtrl_Clear(&label);
        label.resId = 0x1D5D;
        label.SetColor(0xFFFFFF00);
        label.Show(lbl_806DB1E8, lbl_806DB290, lbl_806DB194);
        labelLayer = 5;
        TexMgr_SetTexture(&texts[0], GetTextureByIdAndLang(0x65, -1));
        TexMgr_ApplyAlign(&texts[0]);
        TexMgr_SetTexture(&texts[1], GetTextureByIdAndLang(0x66, -1));
        TexMgr_ApplyAlign(&texts[1]);
        sub++;
        timer = 0;
        break;
    case 1: {
        float f = timer / lbl_806DB294;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (timer >= 15) {
            label.SetColor(0xFFFFFFFF);
            spr[2]->alpha = lbl_806DB194;
            timer = 0;
            sub++;
        }
        break;
    }
    case 2:
        if (timer >= 200 || pressed) {
            sub++;
            timer = 0;
        }
        break;
    case 3: {
        float f = lbl_806DB194 - timer / lbl_806DB250;
        spr[2]->alpha = f;
        unsigned int c = PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f));
        label.SetColor(c);
        SetTextAlpha(c);
        if (timer >= 10) {
            state = 3;
            sub = 0;
            TexMgr_SetTexture(&texts[0], lbl_806DB220);
            TexMgr_SetTexture(&texts[1], lbl_806DB220);
            ResCtrl_Clear(&label);
            label.resId = 0x1ECD;
            label.SetColor(0xFFFFFF00);
        }
        break;
    }
    }
}
void ItemWnd::Update() {
    switch (state) {
    case 0:
        return;
    case 1:
        Open();
        break;
    case 2:
        switch (entry->type) {
        case 1:
            ShowItem();
            break;
        case 0:
            ShowTicket();
            break;
        case 3:
        case 4:
            ShowOther();
            break;
        case 2:
            ShowKart();
            break;
        }
        break;
    case 3:
        switch (sub) {
        case 0:
            sub++;
            timer = 0;
            if (spr[2] != 0) {
                delete spr[2];
                spr[2] = 0;
            }
            break;
        case 1: {
            float f = lbl_806DB194 - timer / lbl_806DB288;
            float a = lbl_806DB284 * (f * f);
            fade.SetColor((unsigned char)(int)a);
            spr[0]->alpha = f;
            float c = lbl_806DB194 - (float)cos(lbl_806DB1D8 * (lbl_806DB28C * f));
            c = c * c;
            spr[0]->sx = c;
            spr[0]->sy = c;
            if (timer >= 20) {
                sub = 0;
                timer = 0;
                state = 0;
            }
            break;
        }
        }
        break;
    }
    timer++;
    for (int i = 0; i < 3; i++) {
        if (spr[i] != 0) {
            Sprite_AdvanceAnim(spr[i], lbl_806DB280);
        }
    }
}
void NextWnd::Count() {
    bool pressed = GetInput()->held == 1;
    if (timer <= 10) {
        float f = timer / lbl_806DB250;
        spr[1]->alpha = f;
        SetDigitColor(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
    }
    if (timer > 10 && timer < 250 && pressed) {
        timer = 250;
    }
    if (timer >= 250 && timer >= 260) {
        float f = lbl_806DB194 - timer / lbl_806DB250;
        spr[1]->alpha = f;
        SetDigitColor(PackColor(0xFF, 0xFF, 0xFF, (int)(lbl_806DB24C * f)));
    }
    if (timer >= 260) {
        state = 4;
        timer = 0;
        Sprite_SetupAnim(spr[0], 0x11, 1, 0);
        spr[1]->alpha = lbl_806DB190;
        label.SetColor(0xFFFFFF00);
        SetDigitColor(0xFFFFFF00);
    }
}
void NextWnd::Update() {
    switch (state) {
    case 0:
        return;
    case 1: {
        int a = (int)(lbl_806DB284 * (timer / lbl_806DB250));
        back.SetColor((unsigned char)a);
        if (timer >= 10) {
            state = 2;
            timer = 0;
            Sprite_SetupAnim(spr[0], 0x12, 1, 0);
            spr[0]->alpha = lbl_806DB194;
        }
        break;
    }
    case 2:
        if (SpriteAnim_IsPlaying(spr[0]) == 0) {
            SpriteAnim_Release(spr[0]);
            state = 3;
            timer = 0;
            Sprite_SetAnimTime(spr[1], lbl_806DB190);
            spr[1]->alpha = lbl_806DB190;
            label.SetColor(0xFFFFFFFF);
        }
        break;
    case 3:
        Count();
        break;
    case 4:
        if (SpriteAnim_IsPlaying(spr[0]) == 0) {
            timer = 0;
            state = 5;
            spr[0]->alpha = lbl_806DB190;
        }
        break;
    case 5: {
        int a = (int)(lbl_806DB284 * (lbl_806DB194 - timer / lbl_806DB250));
        back.SetColor((unsigned char)a);
        if (timer >= 10) {
            state = 0;
            timer = 0;
        }
        break;
    }
    }
    timer++;
    for (int i = 0; i < 2; i++) {
        if (spr[i] != 0) {
            Sprite_AdvanceAnim(spr[i], lbl_806DB280);
        }
    }
}
void clCSSceneCoinMilage::Update() {
    switch (state) {
    case 0:
        if (timer == 30) {
            ItemDisplay_Start(ItemDisplay_GetOrCreate(), 0x1ADB);
        }
        if (ItemDisplay_GetOrCreate()->state == 2) {
            timer = 0;
            state = 1;
        }
        break;
    case 1:
        StateCoins();
        break;
    case 2:
        StateLines();
        break;
    case 3:
        StateSum();
        break;
    case 4:
        StateItems();
        break;
    case 5:
        StateNext();
        break;
    case 6:
        SetSyncTarget(0x2F);
        if (IsSyncReached() == 1) {
            timer = 0;
            wait = 0;
            state = 7;
        }
        break;
    case 7:
        if (timer == 90) {
            nodes.at(0)->tracks[0].Set(lbl_806DB190, lbl_806DB194, lbl_806DB198);
        }
        if (timer >= 120) {
            timer = 0;
            wait = 0;
            state = 8;
            done = 1;
            ItemDisplay_Stop(ItemDisplay_GetOrCreate());
            FlashFx_Hide(g_flashFx);
        }
        break;
    case 8:
        done = 1;
        break;
    }
    timer++;
    if (state == 4) {
        wnd->Update();
    }
    if (state == 5) {
        next->Update();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Tick();
    }
    if (GetInput()->held == 1) {
        SetRumbleMode(0, 1, 1);
    }
    RumbleUpdate();
}
void clCSSceneCoinMilage::Draw() {
    std::vector<FadeObj *>::iterator it;
    SpriteHandle_DrawAllLayersThunk2();
    SprSlot_ClearAll();
    if (state == 4) {
        wnd->Draw();
    }
    if (state == 5) {
        next->Draw();
    }
    for (it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Render();
    }
    if (state == 1) {
        for (int i = 0; i < numCoins; i++) {
            clCSModel_SetPos(model, 0.0f, 0.0f, coins[i].z);
            clCSModel_SetScreenPos(model, coins[i].x, coins[i].y);
            clCSModel_SetRotation(model, 0.0f, lbl_806DB1D8 * coins[i].rot, 0.0f);
            model->Draw();
        }
    }
}
void clCSSceneCoinMilage::StateCoins() {
    unsigned char end = 0;
    if (timer == 1) {
        SoundMgr_Play(0x72);
    }
    int landed = 0;
    for (int i = 0; i < numCoins; i++) {
        Coin *c = &coins[i];
        if (c->y >= lbl_806DB224) {
            landed++;
        } else {
            c->x += c->vx;
            c->y += c->vy;
            c->rot += c->vrot;
            c->vy += 0.8f;
            if (c->rot > 360.0f) {
                c->rot -= 360.0f;
            }
            if (c->rot < lbl_806DB190) {
                c->rot += 360.0f;
            }
            if (c->bounced == 0 && c->y >= lbl_806DB274) {
                c->bounced = 1;
                c->vy = lbl_806DB20C * -c->vy;
                c->vx = rand() % 2 ? lbl_806DB278 : lbl_806DB27C;
            }
        }
    }
    if (--wait < 0) {
        if (numCoins < 30) {
            numCoins++;
            wait = rand() % 2 + 2;
        } else {
            wait = 0;
            if (landed == 30) {
                end = 1;
            }
        }
    }
    if (GetInput()->held == 1) {
        end = 1;
    }
    if (end == 1) {
        ClSound_FadeOut(0x72, 1);
        timer = 0;
        sub = 0;
        wait = 0;
        state = 2;
        clCSModel_SetPos(model, lbl_806DB190, lbl_806DB190, lbl_806DB190);
        clCSModel_SetRotation(model, lbl_806DB190, lbl_806DB190, lbl_806DB190);
    }
}
void clGetCoinLine::Layout(float y) {
    int a = (int)(lbl_806DB24C * ((timer - 70) / lbl_806DB250));
    if (timer < 70) {
        a = 0;
    }
    for (int i = 0; i < 3; i++) {
        ResCtrl_Clear(&digits[i]);
        digits[i].scaleX = lbl_806DB1F0;
        digits[i].scaleY = lbl_806DB1F0;
        digits[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
    }
    int h = value / 100 % 10;
    digits[2].resId = h != 0 ? (short)(h + 0x14BA) : 0x1ECD;
    digits[2].Show(lbl_806DB254, y - lbl_806DB194, lbl_806DB194);
    int t = value / 10 % 10;
    unsigned char blank = 0;
    if (t == 0 && h == 0) {
        blank = 1;
    }
    digits[1].resId = !blank ? (short)(t + 0x14BA) : 0x1ECD;
    digits[1].Show(lbl_806DB258, y - lbl_806DB194, lbl_806DB194);
    digits[0].resId = (short)(value % 10 + 0x14BA);
    digits[0].Show(lbl_806DB1FC, y - lbl_806DB194, lbl_806DB194);
    if (flash == 1) {
        if (flashTimer < 12) {
            a = 0;
        } else if (flashTimer <= 19) {
            float f = (flashTimer - 12) / lbl_806DB25C;
            int v = (int)(lbl_806DB260 * f);
            if (v > 0xFF) {
                v = 0xFF;
            }
            a = v & 255;
            float s = lbl_806DB20C * f + lbl_806DB1F0;
            digits[0].scaleX = s;
            digits[0].scaleY = s;
            digits[1].scaleX = s;
            digits[1].scaleY = s;
            digits[2].scaleX = s;
            digits[2].scaleY = s;
        } else if (flashTimer <= 23) {
            a = 0xFF;
            digits[0].scaleX = lbl_806DB264;
            digits[0].scaleY = lbl_806DB264;
            digits[1].scaleX = lbl_806DB264;
            digits[1].scaleY = lbl_806DB264;
            digits[2].scaleX = lbl_806DB264;
            digits[2].scaleY = lbl_806DB264;
        } else if (flashTimer <= 30) {
            /* fakematch (permuter): natural code is
             *   float f = lbl_806DB194 - (flashTimer - 23) / lbl_806DB25C;
             *   int v = (int)(lbl_806DB260 * f);
             * the assignment inside the cast gives the target's float regs. */
            float f;
            int v = (int)(lbl_806DB260 * (f = lbl_806DB194 - (flashTimer - 23) / lbl_806DB25C));
            if (v > 0xFF) {
                v = 0xFF;
            }
            a = v & 255;
            float s = lbl_806DB1F8 * f + lbl_806DB1F0;
            digits[0].scaleX = s;
            digits[0].scaleY = s;
            digits[1].scaleX = s;
            digits[1].scaleY = s;
            digits[2].scaleX = s;
            digits[2].scaleY = s;
        }
        if (flashTimer == 19) {
            value += add;
            add = 0;
        }
        if (flashTimer >= 30) {
            flash = 0;
        }
        for (int i = 0; i < 3; i++) {
            glow[i] = digits[i];
            glow[i].mode = 3;
            glow[i].SetColor(PackColor(0xFF, 0xFF, 0xFF, a));
        }
    }
}
clGetCoinLine::clGetCoinLine(const char *label, int n, float y, clCSModel *m)
    : value(n), add(0), model(m), rot(lbl_806DB190), spr(new Sprite(0x13E, 1, 0)) {
    timer = 0;
    flashTimer = 0;
    flash = 0;
    tracks[4].Set(y, y, lbl_806DB1E0);
    tracks[3].Set(lbl_806DB23C, lbl_806DB21C, lbl_806DB1EC);
    spr->SetPos(lbl_806DB23C, y);
    spr->layer = 1;
    TexMgr_SetTexture(&text, label);
    text.visible = 1;
    TexMgr_SetPos(&text, lbl_806DB240, lbl_806DB244 + y);
    text.spacing = lbl_806DB248;
    Layout(y);
}
clGetSumLine::clGetSumLine(int n, unsigned char p, float y)
    : clGetCoinLine(lbl_806DB220, n, y, 0), perfect(p), bar(new Sprite(0x140, 1, 0)) {
    bar->SetPos(lbl_806DB224, lbl_806DB228);
    bar->layer = 1;
    ResCtrl_Clear(&label);
    label.resId = 0x16D7;
    if (isJapanese() == 0) {
        label.Show(lbl_806DB22C, lbl_806DB230, lbl_806DB194);
    } else {
        label.Show(lbl_806DB234, lbl_806DB238, lbl_806DB194);
    }
}
void clCSSceneCoinMilage::StateLines() {
    bool pressed = SINGLETON_INSTANCE(g_pInputState)->held == 1;
    switch (sub) {
    case 0:
        if (timer == 10) {
            lines[0] = new clGetCoinLine(GetTextureByIdAndLang(0x6C, -1), earned, kLineY[0], model);
            nodes.push_back((FadeObj *&)lines[0]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasPerfect == 1 ? 1 : 2;
        }
        break;
    case 1:
        if (timer == 1) {
            perfect = new clCoinPerfect(perfectCoins);
            nodes.push_back((FadeObj *&)perfect);
            lines[0]->Bump(perfectCoins);
        }
        if (timer == 75) {
            perfect->tracks[0].Set(lbl_806DB194, lbl_806DB190, lbl_806DB1F8);
        }
        if (timer >= 100) {
            timer = 0;
            sub++;
        }
        break;
    case 2:
        if (timer == 1) {
            if (hasBonus1 == 0) {
                timer = 0;
                sub = hasBonus2 == 1 ? 3 : 4;
                break;
            }
            const char *tex = g_gameMode == 1 ? GetTextureByIdAndLang(0x70, -1) : GetTextureByIdAndLang(0x6E, -1);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (timer >= 140) {
            timer = 0;
            sub = hasBonus2 == 1 ? 3 : 4;
        }
        break;
    case 3:
        if (timer == 1) {
            const char *tex = g_gameMode == 1 ? GetTextureByIdAndLang(0x71, -1) : GetTextureByIdAndLang(0x6F, -1);
            lines[2] = new clGetCoinLine(tex, bonus2, kLineY[2], model);
            lines[2]->rot = ((clGetCoinLine *)nodes.at(1))->rot;
            nodes.push_back((FadeObj *&)lines[2]);
        }
        if (timer >= 140) {
            timer = 0;
            sub++;
        }
        break;
    case 4:
        if (timer == 1) {
            int n = Total();
            lines[3] = new clGetSumLine(n, hasPerfect, kLineY[hasBonus2 == 1 ? 3 : 4]);
            nodes.push_back((FadeObj *&)lines[3]);
        }
        if (timer >= 140) {
            timer = 0;
            sub++;
        }
        break;
    case 5:
        if (timer >= 60 || pressed == 1) {
            timer = 0;
            wait = 0;
            sub = 0;
            state = 3;
        }
        return;
    }
    if (SINGLETON_INSTANCE(g_pInputState)->held == 1) {
        if (lines[0] == 0) {
            lines[0] = new clGetCoinLine(GetTextureByIdAndLang(0x6C, -1), earned, kLineY[0], model);
            nodes.push_back((FadeObj *&)lines[0]);
        }
        if (hasPerfect == 1) {
            if (perfect == 0) {
                lines[0]->Bump(perfectCoins);
            } else {
                perfect->tracks[0].Set(lbl_806DB190, lbl_806DB190, lbl_806DB194);
            }
        }
        if (hasBonus1 == 1 && lines[1] == 0) {
            const char *tex = g_gameMode == 1 ? GetTextureByIdAndLang(0x70, -1) : GetTextureByIdAndLang(0x6E, -1);
            lines[1] = new clGetCoinLine(tex, bonus1, kLineY[1], model);
            lines[1]->rot = lines[0]->rot;
            nodes.push_back((FadeObj *&)lines[1]);
        }
        if (hasBonus2 == 1 && lines[2] == 0) {
            const char *tex = g_gameMode == 1 ? GetTextureByIdAndLang(0x71, -1) : GetTextureByIdAndLang(0x6F, -1);
            lines[2] = new clGetCoinLine(tex, bonus2, kLineY[2], model);
            lines[2]->rot = lines[0]->rot;
            nodes.push_back((FadeObj *&)lines[2]);
        }
        if (lines[3] == 0) {
            int n = Total();
            lines[3] = new clGetSumLine(n, hasPerfect, kLineY[hasBonus2 == 1 ? 3 : 4]);
            nodes.push_back((FadeObj *&)lines[3]);
        }
        clGetCoinLine *l;
        int i;
        for (i = 0; i < 4; i++) {
            l = lines[i];
            if (l != 0) {
                l->tracks[3].Set(lbl_806DB21C, lbl_806DB21C, lbl_806DB1E0);
                l->timer = 80;
                l->value += l->add;
                l->add = 0;
                l->flash = 0;
            }
        }
        timer = 0;
        wait = 0;
        sub = 0;
        state = 3;
    }
}
clGetCoinSum::clGetCoinSum() : value(0), spr(new Sprite(0x13F, 1, 0)) {
    flash = 0;
    done = 0;
    timer = 0;
    spr->layer = 1;
    tracks[4].Set(lbl_806DB1DC, lbl_806DB1DC, lbl_806DB1E0);
    tracks[3].Set(lbl_806DB1E4, lbl_806DB1E8, lbl_806DB1EC);
    r[0].resId = 0x16D6;
    if (isJapanese() == 0) {
        r[1].resId = 0x16D8;
    } else {
        r[1].resId = 0x1924;
        r[1].scaleX = lbl_806DB1F0;
        r[1].scaleY = lbl_806DB1F0;
    }
    TexMgr_SetTexture(&text, "Total MARIO  COIN");
    text.visible = 1;
    text.spacing = lbl_806DB1F4;
    TexMgr_SetScale(&text, lbl_806DB1F0, lbl_806DB1F0);
    glow[0].resId = 0x1ECD;
    glow[1].resId = 0x1ECD;
    glow[2].resId = 0x1ECD;
    glow[3].resId = 0x1ECD;
    glow[4].resId = 0x1ECD;
}
void clCSSceneCoinMilage::StateSum() {
    bool pressed = GetInput()->held == 1;
    switch (sub) {
    case 0:
        sum = new clGetCoinSum;
        nodes.push_back((FadeObj *&)sum);
        timer = 0;
        sub++;
        break;
    case 1:
        if (timer >= 120 || pressed == 1) {
            sub++;
            timer = 0;
            wait = 11;
            tick = 0;
        }
        break;
    case 2:
        if (pressed) {
            timer = 0;
            counter = milage;
            sum->Flash();
            sub++;
        } else {
            if (++tick % 50 == 0) {
                if (wait > 4) {
                    wait--;
                }
            }
            if (timer >= wait) {
                timer = 0;
                SoundMgr_Play(0x19);
                if (++counter >= milage) {
                    counter = milage;
                    sum->Flash();
                    sub++;
                }
            }
        }
        break;
    case 3:
        if (sum->done == 1) {
            timer = 0;
            sub = 0;
            wait = 0;
            state = 4;
        }
        break;
    }
    sum->value = counter;
}
void ItemWnd::Setup(int n, MilageItem *e) {
    if (e != 0) {
        coins = n;
        entry = e;
        state = 1;
        timer = 0;
        sub = 0;
        if (e->type == 1) {
            itemId = CoinMilestone_PopUnlocked();
            if (itemId <= 0) {
                DebugPrintf("Get Item Scene Error!!, %s - %d\n", "csSceneCoinMilage.cpp", 950);
                state = 0;
                return;
            }
            KartPose *pose = Item_GetDisplayXform(itemId);
            if (kart) {
                delete kart;
                kart = 0;
            }
            kart = new clCSModel(ItemRes_LookupByKey_Thunk(itemId), 1);
            clCSModel_SetScreenScale(kart, lbl_806DB190, lbl_806DB194);
            clCSModel_SetScreenPos(kart, lbl_806DB1CC, lbl_806DB1D0);
            clCSModel_SetPos(kart, lbl_806DB1D4 * pose->pos[0], lbl_806DB1D4 * pose->pos[1], lbl_806DB1D4 * pose->pos[2]);
            clCSModel_SetRotation(kart, lbl_806DB1D8 * pose->rot[0], lbl_806DB1D8 * pose->rot[1], lbl_806DB1D8 * pose->rot[2]);
            float s = lbl_806DB1D4 * pose->scale;
            clCSModel_SetScale(kart, s, s, s);
            TextSprite tmp;
            tmp.visible = 0;
            TexMgr_SetTexture(&tmp, Item_GetLocalizedName(itemId));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 0));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 1));
            TexMgr_Apply(&tmp);
            TexMgr_SetTexture(&tmp, Item_GetLocalizedVariantText(itemId, 2));
            TexMgr_Apply(&tmp);
        } else if (e->type == 3 || e->type == 4) {
            int k = CoinMilestone_GetChara(entry->id);
            if (item) {
                delete item;
                item = 0;
            }
            item = new clCSOrgKartModel(k, 2, 0, 1);
            fn_8021A7BC(item, kItemPoses[k].x, kItemPoses[k].y);
            ObjGroup_SetRotation(item, lbl_806DB1D8 * kItemPoses[k].rot[0], lbl_806DB1D8 * kItemPoses[k].rot[1],
                        lbl_806DB1D8 * kItemPoses[k].rot[2]);
            ObjGroup_SetScale(item, kItemPoses[k].scale, kItemPoses[k].scale, kItemPoses[k].scale);
            ObjGroup_SetAlpha(item, lbl_806DB190);
        }
    }
}
void clCSSceneCoinMilage::StateItems() {
    if (wnd->state == 0) {
        unsigned char end = 0;
        if (itemIndex != CoinMilestone_FindIndex(milage)) {
            MilageItem *e = CoinMilestone_Get(itemIndex);
            if (e != 0) {
                wnd->Setup(e->coins, e);
                itemIndex++;
                SoundMgr_Play(0x22);
            } else {
                DebugPrintf("Can't get item struct.");
                end = 1;
            }
        } else {
            DebugPrintf("Have last item.");
            end = 1;
        }
        if (end == 1) {
            timer = 0;
            wait = 0;
            if (CoinMilestone_Get(CoinMilestone_FindIndex(milage)) == 0) {
                int s = 7;
                if (g_gameMode == 2) {
                    s = 6;
                }
                state = s;
            } else {
                state = 5;
            }
        }
    }
}
void NextWnd::Start(int n) {
    if (n > 0) {
        value = n;
        timer = 0;
        state = 1;
        for (int i = 0; i < 3; i++) {
            ResCtrl_Clear(&digits[i]);
            digits[i].SetColor(0xFFFFFF00);
        }
        digits[0].resId = value % 10 + 0x1931;
        digits[1].resId = value / 10 % 10 + 0x1931;
        digits[2].resId = value / 100 % 10 + 0x1931;
        if (value < 100) {
            if (isJapanese() == 0) {
                digits[0].Show(lbl_806DB19C, lbl_806DB1A0, lbl_806DB194);
                digits[1].Show(lbl_806DB1A4, lbl_806DB1A0, lbl_806DB194);
            } else {
                digits[0].Show(lbl_806DB1A8, lbl_806DB1AC, lbl_806DB194);
                digits[1].Show(lbl_806DB1B0, lbl_806DB1AC, lbl_806DB194);
            }
            ResCtrl_Clear(&digits[2]);
            digits[2].resId = 0x1ECD;
        } else if (isJapanese() == 0) {
            digits[0].Show(lbl_806DB1B4, lbl_806DB1A0, lbl_806DB194);
            digits[1].Show(lbl_806DB1B8, lbl_806DB1A0, lbl_806DB194);
            digits[2].Show(lbl_806DB1BC, lbl_806DB1A0, lbl_806DB194);
        } else {
            digits[0].Show(lbl_806DB1C0, lbl_806DB1AC, lbl_806DB194);
            digits[1].Show(lbl_806DB1C4, lbl_806DB1AC, lbl_806DB194);
            digits[2].Show(lbl_806DB1C8, lbl_806DB1AC, lbl_806DB194);
        }
    }
}
void clCSSceneCoinMilage::StateNext() {
    if (timer == 1) {
        int i = CoinMilestone_FindIndex(milage);
        if (i >= 0) {
            unsigned char found = 0;
            MilageItem *e;
            for (;;) {
                e = CoinMilestone_Get(i);
                if (e == 0) {
                    break;
                }
                if (e->type != 1) {
                    found = 1;
                    break;
                }
                if (CardReward_PickForCategory(g_characterId) > 0) {
                    found = 1;
                    break;
                }
                i++;
            }
            if (found == 1) {
                DebugPrintf("Next coin is %d, num : %d, afterCoin : %d\n", e->coins - milage, e->coins, milage);
                next->Start(e->coins - milage);
            }
        }
    }
    if (next->state == 0) {
        int s = 7;
        timer = 0;
        wait = 0;
        if (g_gameMode == 2) {
            s = 6;
        }
        state = s;
    }
}
