#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * clCSPartsConquer : clCSPartsInerface, the cup-conquered part of the result
 * screen (0x8014095C..0x80141450): trophy model zoom/spin, cup sprites and the
 * caption text. Built with -RTTI on: the unit emits the base list, __vt__9clCGameKP,
 * names and records of the class after its own data.
 *
 * The cup tables are file-static data of this unit: the scene ctor reaches
 * them through one pooled .rodata base (+0x2C/0x18C/0x1AC). The two zero
 * tables are not referenced by any code that survives in this unit.
 */
C_REGION_END
#pragma cplusplus on

typedef float Mtx[3][4];
struct SpritePos {
    float x, y;
    float rest[9];
};
#include "game/types/TexMgr.h"

extern "C" {
extern int g_cupId;
extern const float lbl_806D77AC, lbl_806D77B0, lbl_806D77B8, lbl_806D7840, lbl_806D7860;
extern const float lbl_806D788C, lbl_806D7890, lbl_806D7894, lbl_806D7898;
extern void ReleaseResource(int resId);
extern void SpriteAnimHandle_Destroy(void *h, int flag);
extern void SpriteGroup_CreateOrInit(void *out, const char *name, int mode, float a, float b);
extern void TexMgr_SetTexture(void *self, const char *fmt, ...);
extern const char *GetTextureByIdAndLang(int id, int lang);
extern int Cup_GetName(int id, int lang);
extern void SpriteAnim_Draw(void *p);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *p, void *tm, int n);
}

extern "C" {
extern void clCSModel_SetRotationY(void *h, float rot);
extern void clCSModel_SetScale(void *h, float sx, float sy, float sz);
extern void clCSModel_SetScreenPos(void *h, float x, float y);
extern void ClSound_FadeOut(int id, int on);
extern unsigned char SpriteAnim_IsPlaying(void *spr);
extern void SpriteAnim_Sample(void *spr, short id, struct SpritePos *out);


extern unsigned char PlayerData_AllCupsCleared3rd(void *data, int cc);
extern void clCSModel_SetColor(void *h, float sx, float sy, float sz, float a);
extern int g_ccClass;
extern int g_roundIndex;
extern struct PlayerDataView {
    unsigned char pad[0x1BA];
    unsigned char cupRank[4][8];
} g_playerData;
}

static const int s_unk_80360538[3] = {0, 0, 0};
static const float s_cupScale[8] = {0.03f, 0.03f, 0.026f, 0.03f, 0.03f, 0.03f, 0.03f, 0.03f};
static const int s_cupOrder[8] = {7, 1, 8, 2, 3, 4, 5, 6};
static const int s_unk_80360584[16] = {0};
static const char *s_trophyFiles[8][2] = {
    {"trpy_YI_A.dat", "trpy_YI_B.dat"},
    {"trpy_MR_A.dat", "trpy_MR_B.dat"},
    {"trpy_WS_A.dat", "trpy_WS_B.dat"},
    {"trpy_DK_A.dat", "trpy_DK_B.dat"},
    {"trpy_WA_A.dat", "trpy_WA_B.dat"},
    {"trpy_PA_A.dat", "trpy_PA_B.dat"},
    {"trpy_KP_A.dat", "trpy_KP_B.dat"},
    {"trpy_SP_A.dat", "trpy_SP_B.dat"},
};
static const int s_cupAnim[8] = {0x1529, 0x1521, 0x1527, 0x151B, 0x1519, 0x1523, 0x151F, 0x1525};
static const int s_cupParam[8][3] = {
    {0x1EA2, 0x1EAA, 0x1EB2}, {0x1EA3, 0x1EAB, 0x1EB3}, {0x1EA4, 0x1EAC, 0x1EB4}, {0x1EA5, 0x1EAD, 0x1EB5},
    {0x1EA6, 0x1EAE, 0x1EB6}, {0x1EA7, 0x1EAF, 0x1EB7}, {0x1EA8, 0x1EB0, 0x1EB8}, {0x1EA9, 0x1EB1, 0x1EB9},
};


#include "game/types/InputPlayer.h"

#include "game/types/ResCtrl.h"

extern "C" {
extern void TexMgr_SetPos(void *tm, float x, float y);
extern void TexMgr_SetAlign(void *tm, int on);
extern void TexMgr_ApplyAlign(void *tm);
extern unsigned char ClSound_IsActive(int id);
extern void SpriteAnimHandle_Flush(void *p);
extern void SoundMgr_Play(int id);
extern void SpriteAnimParamBlock_SetAnimParamCached(void *p, int id, int v);
extern unsigned char Sprite_AdvanceAnim(void *spr, float dt);
extern const float lbl_806D77A8, lbl_806D77B4, lbl_806D77BC, lbl_806D77C0, lbl_806D77C8, lbl_806D77CC;
extern const float lbl_806D77D0, lbl_806D77D4, lbl_806D77D8, lbl_806D77DC, lbl_806D77E0, lbl_806D77E4;
extern const float lbl_806D77E8, lbl_806D77EC, lbl_806D77F0, lbl_806D77F4, lbl_806D77F8, lbl_806D77FC;
extern const float lbl_806D7800, lbl_806D7804, lbl_806D7808, lbl_806D7814, lbl_806D7818, lbl_806D781C;
extern const float lbl_806D7820, lbl_806D782C, lbl_806D7830, lbl_806D7844, lbl_806D7848, lbl_806D784C;
extern const float lbl_806D7850, lbl_806D7854, lbl_806D7858, lbl_806D785C;
extern const float lbl_806DA870, lbl_806DA874;
}

#include "game/types/FxData.h"


#include "game/types/Handle.h"

#include "game/types/HandleF.h"


/* Four-byte sprite-group names kept as ints (the original data is a word). */
extern "C" {
int ResultFxScene_data_806CF6A8 = 122;
int ResultFxScene_data_806CF6AC = 443;
int ResultFxScene_data_806CF6B0 = 67;
int ResultFxScene_data_806CF6B4 = 66;
int ResultFxScene_data_806CF6B8 = 118;
}

#include "game/types/clCSPartsInerface.h"

#include "game/types/SpriteRef.h"

static inline float Lerp(float a, float b, float cur, float end) {
    return (b - a) * (cur / end) + a;
}

class clCSPartsConquer : public clCSPartsInerface {
public:
    int state;
    float t;
    int cupTextId;          /* cup + 0x9A4, never read */
    int slot;               /* the cup's place in s_cupOrder, -1 if none */
    unsigned char bgmStarted;
    Handle *handle;
    unsigned char cleared[8]; /* per slot: cup already cleared (shown won); this cup is 0 */
    int frameOn;            /* s_cupParam column of a won cup: 1, or 2 when all cups were cleared */
    int frameOff;           /* s_cupParam column of an empty slot (0) */
    TexMgr tm;
    void *anims[5];

    void Stop();
    virtual void Draw();
    virtual void Update();
    unsigned char IsDone();
    virtual ~clCSPartsConquer();
    clCSPartsConquer();
};

struct clCSModel : Handle {
    unsigned char body[0x1C];
    clCSModel(const char *name, int flag);
};

void clCSPartsConquer::Stop() {
    if (state >= 0 && state != 6 && state >= 2 && state < 4) {
        handle->Stop();
    }
}

void clCSPartsConquer::Draw() {
    int i;

    handle->Stop();
    for (i = 0; i < 5; i++) {
        if (anims[i]) {
            SpriteAnim_Draw(*(void **)anims[i]);
        }
    }
    TextRenderer_Draw(TextRenderer_GetInstance(), &tm, 4);
}

void clCSPartsConquer::Update() {
    SpritePos pos;
    float u;
    float s;
    float sc;
    int i;

    if (state < 0) {
        return;
    }
    ResCtrl rc;
    switch (state) {
    case 0:
        if (t <= 18.0f) {
            s = (t / 18.0f) * (1.1f * s_cupScale[slot]);
        } else {
            s = (t - 18.0f) * (0.1f * s_cupScale[slot]) / 4.0f + s_cupScale[slot];
        }
        clCSModel_SetScale(handle, s, s, s);
        u = t / 22.0f;
        tm.color = ((int)(255.0f * u) & 0xFF) | 0xE0E02000;
        ((SpriteRef *)anims[3])->spr->t = u;
        ((SpriteRef *)anims[4])->spr->t = u;
        if (22.0f == t) {
            state = 1;
            t = 0.0f;
        }
        break;
    case 1:
        clCSModel_SetRotationY(handle, 0.017453292f * (3.0f * t));
        if (t >= 360.0f) {
            state = 2;
            t = 0.0f;
        }
        break;
    case 2:
        SpriteAnim_Sample(*(void **)anims[1], s_cupParam[slot][frameOff], &pos);
        sc = (1.0f - t / 30.0f) * s_cupScale[slot];
        clCSModel_SetScreenPos(handle, Lerp(320.0f, pos.x, t, 30.0f), Lerp(300.0f, pos.y, t, 30.0f));
        clCSModel_SetScale(handle, sc, sc, sc);
        if (t >= 30.0f) {
            state = 3;
            t = 0.0f;
            SpriteGroup_CreateOrInit(&anims[2], (const char *)&ResultFxScene_data_806CF6B8, 0, pos.x, pos.y);
            SpriteAnimParamBlock_SetAnimParamCached(anims[2], 0x1EA2, s_cupParam[slot][frameOff]);
            SpriteAnimParamBlock_SetAnimParamCached(anims[2], 0x1EAA, s_cupParam[slot][frameOn]);
        }
        break;
    case 3:
        if (!SpriteAnim_IsPlaying(*(void **)anims[2])) {
            SpriteAnimParamBlock_SetAnimParamCached(anims[1], s_cupParam[slot][frameOff], s_cupParam[slot][frameOn]);
            t = 0.0f;
            state = 4;
            SpriteAnimHandle_Flush(anims[2]);
        }
        break;
    case 4:
        if (t > 70.0f) {
            u = 1.0f - (t - 70.0f) / 10.0f;
            ((SpriteRef *)anims[1])->spr->t = u;
            ((SpriteRef *)anims[0])->spr->t = u;
            ((SpriteRef *)anims[4])->spr->t = u;
            ((SpriteRef *)anims[3])->spr->t = u;
            tm.color = ((int)(255.0f * u) & 0xFF) | 0xE0E02000;
        }
        if (t >= 80.0f) {
            for (i = 0; i < 5; i++) {
                if (anims[i]) {
                    SpriteAnimHandle_Destroy(anims[i], 1);
                    anims[i] = 0;
                }
            }
            state = -1;
        }
        break;
    }
    if (!bgmStarted) {
        if (ClSound_IsActive(0x1F) == 1) {
            ClSound_FadeOut(0x1F, 1);
        }
        SoundMgr_Play(0x23);
        bgmStarted = 1;
    }
    t += 1.0f;
    for (int k = 0; k < 5; k++) {
        if (anims[k]) {
            Sprite_AdvanceAnim(*(void **)anims[k], 0.0165f);
        }
    }
}

unsigned char clCSPartsConquer::IsDone() {
    if (state < 0 || state == 6) {
        return 1;
    }
    return 0;
}

clCSPartsConquer::~clCSPartsConquer() {
    int i;

    if (handle) {
        delete handle;
    }
    for (i = 0; i < 8; i++) {
        ReleaseResource(s_cupAnim[i]);
        ReleaseResource(s_cupParam[i][0]);
        ReleaseResource(s_cupParam[i][1]);
    }
    for (int j = 0; j < 5; j++) {
        if (anims[j]) {
            SpriteAnimHandle_Destroy(anims[j], 1);
            anims[j] = 0;
        }
    }
}

clCSPartsConquer::clCSPartsConquer() {
    int cc;
    int cup;
    int special;
    int need;
    int i;

    state = -1;
    t = 0.0f;
    cupTextId = -1;
    slot = -1;
    cc = g_ccClass;
    cup = g_cupId;
    special = PlayerData_AllCupsCleared3rd(&g_playerData, cc) == 1 ? 1 : 0;
    if (g_roundIndex <= 3) {
        special = 0;
    }
    if (special == 1) {
        frameOff = 0;
        frameOn = 2;
    } else {
        frameOff = 0;
        frameOn = 1;
    }
    if (cup - 1 < 0 || cup - 1 >= 8) {
        return;
    }
    cupTextId = cup + 0x9A4;
    need = special == 1 ? 9 : 4;
    for (i = 0; i < 8; i++) {
        int c = s_cupOrder[i] - 1;
        cleared[i] = g_playerData.cupRank[cc][c] >= need;
        if (c == cup - 1) {
            slot = i;
        }
    }
    cleared[slot] = 0;
    if (slot < 0) {
        return;
    }
    handle = new clCSModel(s_trophyFiles[slot][special], 1);
    clCSModel_SetScreenPos(handle, 320.0f, 300.0f);
    clCSModel_SetScale(handle, 0.0f, 0.0f, 0.0f);
    clCSModel_SetColor(handle, 1.17f, 1.17f, 1.17f, 1.0f);
    state = 0;
    t = 0.0f;
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    anims[3] = 0;
    anims[4] = 0;
    SpriteGroup_CreateOrInit(&anims[0], (const char *)&ResultFxScene_data_806CF6A8, 0, 320.0f, 85.0f);
    SpriteGroup_CreateOrInit(&anims[1], (const char *)&ResultFxScene_data_806CF6AC, 0, 320.0f, 384.0f);
    SpriteGroup_CreateOrInit(&anims[3], (const char *)&ResultFxScene_data_806CF6B0, 1, 320.0f, 85.0f);
    SpriteGroup_CreateOrInit(&anims[4], (const char *)&ResultFxScene_data_806CF6B4, 1, 320.0f, 384.0f);
    SpriteAnimParamBlock_SetAnimParamCached(anims[0], 0x1529, s_cupAnim[slot]);
    ((SpriteRef *)anims[3])->spr->t = 0.0f;
    ((SpriteRef *)anims[4])->spr->t = 0.0f;
    {
        SpritePos pos;
        SpriteAnim_Sample(*(void **)anims[1], s_cupParam[slot][frameOff], &pos);
    }
    for (i = 0; i < 8; i++) {
        if (cleared[i] == 1) {
            SpriteAnimParamBlock_SetAnimParamCached(anims[1], s_cupParam[i][0], s_cupParam[i][frameOn]);
        }
    }
    tm.mode = 1;
    TexMgr_SetAlign(&tm, 1);
    tm.fade = -3.0f;
    tm.color = 0xE0E02000;
    TexMgr_SetPos(&tm, 320.0f, 326.0f);
    TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x5C, -1), Cup_GetName(g_cupId, -1));
    TexMgr_ApplyAlign(&tm);
    bgmStarted = 0;
}
