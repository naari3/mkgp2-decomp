#include "game/types/c_region.h"
C_REGION_BEGIN
/* --- owned .rodata 0x80360498..0x803604F8 (tools/own_data.py) --- */
#pragma force_active on
extern const int ResultFx_rodata_80360498[8][2] = { 2720, 2721, 2692, 2693, 2678, 2679, 2734, 2735, 2706, 2707, 2752, 2753, 2772, 2773, 2762, 2763 };
extern const int ResultFx_rodata_803604D8[8] = { 5286, 5284, 5283, 5287, 5285, 5288, 5290, 5289 };
#pragma force_active reset
/*
 * clCSPartsChallenge : clCSPartsInerface, the cup trophy part of the result
 * screen (0x8013EC58..0x8014017C). Built with -RTTI on -inline deferred: the
 * unit emits the base list, __vt__9clCGameKP, names and records of the class.
 */
C_REGION_END
#pragma cplusplus on

typedef float Mtx[3][4];
#include "game/types/Vec3f.h"
#include "game/types/TexMgr.h"

extern "C" {
extern unsigned int ConfettiField_rodata_80360520[];
extern int ResultFxScene_rodata_803606C4[];
extern int ResultFxScene_rodata_803606E4[][3];
extern int g_cupId;
extern const float lbl_806D77AC, lbl_806D77B0, lbl_806D77B8, lbl_806D7840, lbl_806D7860;
extern const float lbl_806D7868;
extern const float lbl_806D788C, lbl_806D7890, lbl_806D7894, lbl_806D7898;
extern void PreloadResource(int resId);
extern void ReleaseResource(int resId);
extern void SpriteAnimHandle_Destroy(void *h, int flag);
extern void SpriteHandle_Destroy(int h);
extern void SpriteGroup_CreateOrInit(void *out, const char *name, int mode, float a, float b);
extern void TexMgr_Init(void *self);
extern void TexMgr_SetTexture(void *self, const char *fmt, ...);
extern void TexMgr_Apply(void *self);
extern const char *GetTextureByIdAndLang(int id, int lang);
extern int fn_8013C198(int id, int lang);
extern void *OrthoCam_GetView(void);
extern void *PreviewLight_Get(void);
extern unsigned char fn_8013BC38(void *rt);
extern void PreviewLight_Apply(void *rt);
extern void fn_8013BBFC(void *rt);
extern void PreviewLight_Deactivate(void *rt);
extern void fn_8013BB9C(void *rt);
extern void OrthoCam_Release(void);
extern void PreviewLight_Release(void);
extern int OrthoCam_Acquire(void);
extern int PreviewLight_Acquire(void);
extern void HSD_StateSetCullMode(int mode);
extern void HSD_StateInitDirect(int a, int b);
extern void *HSD_CObjGetCurrent(void);
extern void HSD_CObjGetViewingMtx(void *cam, Mtx m);
extern void GXSetCurrentMtx(int id);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void GXLoadPosMtxImm(Mtx m, int id);
extern void GXBegin(int prim, int fmt, int n);
extern void *FUN_8003b120(unsigned long size);
extern void MemoryManager_Free(void *p);
extern void SpriteAnim_Draw(void *p);
extern void *TextRenderer_GetInstance(void);
extern void TextRenderer_Draw(void *p, void *tm, int n);
extern void MemoryManager_TimedFree(void *p);
extern void dtor_800869D0();
}


#include "game/types/InputPlayer.h"

struct ResCtrl {
    int resId;
    int field4, mode, pad_c;
    unsigned char flag, pad11[3];
    float x, y, z, width, height, field28, scaleX, scaleY;
    unsigned int colors[4];
    int tail[5];
    ResCtrl();
    ~ResCtrl() {}
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
};

extern "C" {
extern void fn_801678FC(int layer, float r, float g, float b, float a);
#ifdef __MWERKS__
extern void Draw2D_SpriteAlpha(int obj, int id, int flag, float x, float y, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteAlpha(int, int, float, float, float, int);
static inline void fn_801695E0_Reordered(int obj, int id, int flag, float x, float y, float a) { Draw2D_SpriteAlpha(obj, id, x, y, a, flag); }
#define Draw2D_SpriteAlpha fn_801695E0_Reordered
#endif
#ifdef __MWERKS__
extern void Draw2D_SpriteScaledRGBA(int obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteScaledRGBA(int, int, float, float, float, float, float, float, float, float, int);
static inline void fn_8016918C_Reordered(int obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a) { Draw2D_SpriteScaledRGBA(obj, id, x, y, sx, sy, r, g, b, a, flag); }
#define Draw2D_SpriteScaledRGBA fn_8016918C_Reordered
#endif
extern void SpriteHandle_DrawOnce(void *res, int n);
extern const char *Course_GetTexture(int cup, int line, int lang);
extern unsigned char IsCardValid(void);
extern int MiniGame_GetTimerValue(void);
extern const float *MiniGame_GetCourseData(void);
extern void TexMgr_SetPos(void *tm, float x, float y);
extern void TexMgr_SetAlign(void *tm, int on);
extern void TexMgr_SetScale(void *tm, float sx, float sy);
extern void TexMgr_ApplyAlign(void *tm);
extern int isJapanese(void);
extern int sprintf(char *buf, const char *fmt, ...);
extern unsigned long strlen(const char *s);
extern unsigned char fn_80192010(int id);
extern unsigned char clStream_IsPlaying(int id);
extern void ClSound_PlayBgmStream(int a, int b);
extern int fn_801932F8(void);
extern void clStream_setVolume(int a, int v);
extern void SpriteAnimParamBlock_Reload(void *p, int id);
extern void clMnPedalSprTask_Close(void *h);
extern void fn_8023F1C8(void *p);
extern void SoundMgr_Play(int id);
extern void SpriteAnimParamBlock_SetAnimParamCached(void *p, int id, int v);
extern void SpriteHandle_SetScale(int h, float sx, float sy);
extern void SpriteHandle_SetCornerAlpha(int h, int a);
extern void SpriteHandle_SetActiveFlag(int h, int f);
extern void clStream_fade(int a, int b);
extern unsigned char Sprite_AdvanceAnim(void *spr, float dt);
extern void SpriteHandle_RecomputeCull(int h);
extern void *GetInputManager(void);
extern InputPlayer *InputMgr_GetPlayer(void *, int);
extern void SetRumbleMode(unsigned int ch, unsigned int mode, int duration);
extern struct { char pad[0x20]; signed char f20; } lbl_80598A60;
extern const char lbl_806D77C4[4];
extern const char lbl_806D780C[7];
extern const char lbl_806D7824[5];
extern const float lbl_806D77A8, lbl_806D77B4, lbl_806D77BC, lbl_806D77C0, lbl_806D77C8, lbl_806D77CC;
extern const float lbl_806D77D0, lbl_806D77D4, lbl_806D77D8, lbl_806D77DC, lbl_806D77E0, lbl_806D77E4;
extern const float lbl_806D77E8, lbl_806D77EC, lbl_806D77F0, lbl_806D77F4, lbl_806D77F8, lbl_806D77FC;
extern const float lbl_806D7800, lbl_806D7804, lbl_806D7808, lbl_806D7814, lbl_806D7818, lbl_806D781C;
extern const float lbl_806D7820, lbl_806D782C, lbl_806D7830, lbl_806D7844, lbl_806D7848, lbl_806D784C;
extern const float lbl_806D7850, lbl_806D7854, lbl_806D7858, lbl_806D785C;
extern const float lbl_806DA870, lbl_806DA874;
}

/* Sprite group ids of the trophy and its two halves (ResultFxScene.c reads
 * them too). */
extern "C" {
int ResultFx_data_806CF688 = 126;
int ResultFx_data_806CF68C = 67;
int ResultFx_data_806CF690 = 335;
}

/* The result-screen parts base. Its non-inline virtuals are defined in
 * clCSPartsPedal.cpp (they are the key), so only its inline members are
 * emitted here, as weak copies that mwld drops. */
class clCSPartsInerface {
public:
    int obj;
    unsigned char active;
    float x;
    float y;
    float alpha;
    clCSPartsInerface() {
        obj = 0;
        active = 0;
        x = lbl_806D77B0;
        y = lbl_806D77B0;
        alpha = lbl_806D77AC;
    }
    virtual ~clCSPartsInerface() {}
    virtual void Start();
    virtual void M2();
    virtual void Update();
    virtual void Animate();
    virtual void Draw();
};

#include "game/types/Handle.h"

#include "game/types/HandleF.h"

extern "C" HandleF *clMnPedalSprTask_Create(int a, int obj, int b);

#include "game/types/SpriteRef.h"



/* The cup trophy shown on the result screen. */
class clCSPartsChallenge : public clCSPartsInerface {
public:
    int cup;
    int state;
    float t;
    float t2;
    HandleF *handle;
    void *anims[3];
    int sprite;
    unsigned char done;
    float t3;

    clCSPartsChallenge();
    virtual ~clCSPartsChallenge();
    virtual void Update();
    virtual void Animate();
    virtual void Draw();
    void DrawCaption(float a);
    void DrawTitle(float a);
};

/* Deferred unit: the definitions run from the last function in the binary
 * (the constructor) to the first (Draw). */
clCSPartsChallenge::clCSPartsChallenge() {
    int idx;

    cup = -1;
    state = 0;
    t = lbl_806D77B0;
    t2 = lbl_806D77B0;
    done = 0;
    t3 = lbl_806D77B0;
    cup = g_cupId;
    handle = 0;
    obj = 5;
    anims[0] = 0;
    anims[1] = 0;
    anims[2] = 0;
    idx = cup - 1;
    PreloadResource(ResultFx_rodata_803604D8[idx]);
    PreloadResource(ResultFx_rodata_80360498[idx][0]);
    PreloadResource(ResultFx_rodata_80360498[idx][1]);
    PreloadResource(0x14E5);
    PreloadResource(0x14F5);
    PreloadResource(0x1CDA);
    PreloadResource(0x1CDD);
    SpriteGroup_CreateOrInit(&anims[0], (const char *)&ResultFx_data_806CF688, 0, lbl_806D77B8, lbl_806D7840);
    SpriteGroup_CreateOrInit(&anims[2], (const char *)&ResultFx_data_806CF68C, 1, lbl_806D7860, lbl_806D7840);
    ((SpriteRef *)anims[2])->spr->t = lbl_806D77B0;
    sprite = 0;
    PreloadResource(0x14E5);
    PreloadResource(0x1CDA);
    {
        TexMgr tm;
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x55, -1), fn_8013C198(cup, -1));
        TexMgr_Apply(&tm);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x56, -1));
        TexMgr_Apply(&tm);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x57, -1));
        TexMgr_Apply(&tm);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x58, -1));
        TexMgr_Apply(&tm);
    }
}

clCSPartsChallenge::~clCSPartsChallenge() {
    int i;

    if (handle) {
        handle->Stop();
    }
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            SpriteAnimHandle_Destroy(anims[i], 1);
            anims[i] = 0;
        }
    }
    SpriteHandle_Destroy(sprite);
    int idx = cup - 1;
    ReleaseResource(ResultFx_rodata_803604D8[idx]);
    ReleaseResource(ResultFx_rodata_80360498[idx][0]);
    ReleaseResource(ResultFx_rodata_80360498[idx][1]);
    ReleaseResource(0x14E5);
    ReleaseResource(0x14F5);
    ReleaseResource(0x1CDA);
    ReleaseResource(0x1CDD);
}

void clCSPartsChallenge::Update() {
    unsigned char pressed;
    int i;
    float u;

    if ((t2 += 1.0f) > 120.0f) {
        t2 = 0.0f;
    }
    pressed = 0;
    if (state == 1 || state == 6) {
        if (InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x100) ||
            InputMgr_GetPlayer(GetInputManager(), 0)->Pressed(0x2000)) {
            SetRumbleMode(0, 1, 1);
            pressed = 1;
        }
    }
    if (!fn_80192010(0x1F) && !clStream_IsPlaying(3) && state <= 6) {
        ClSound_PlayBgmStream(3, 0);
        clStream_setVolume(3, fn_801932F8());
    }
    switch (state) {
    case 0:
        u = t / 15.0f;
        done = (int)(128.0f * u);
        ((SpriteRef *)anims[2])->spr->t = u;
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
        }
        break;
    case 1:
        if (0.0f == t) {
            SpriteAnimParamBlock_Reload(anims[0], 0x1BC);
            if (handle) {
                handle->Stop();
            }
            handle = clMnPedalSprTask_Create(1, obj, 0);
            handle->SetXY(lbl_806DA870, lbl_806DA874);
        }
        if ((t += 1.0f) > 300.0f || pressed) {
            if (handle) {
                clMnPedalSprTask_Close(handle);
            }
            state++;
            t = 0.0f;
        }
        break;
    case 2:
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
            fn_8023F1C8(anims[0]);
            fn_8023F1C8(anims[2]);
        }
        break;
    case 3:
        if ((t += 1.0f) > 30.0f) {
            done = 0;
            state++;
            t = 0.0f;
            SpriteGroup_CreateOrInit(&anims[1], (const char *)&ResultFx_data_806CF690, 0, 320.0f, 240.0f);
            SoundMgr_Play(0x1A);
            int idx = cup - 1;
            SpriteAnimParamBlock_SetAnimParamCached(anims[1], 0xA9C, ResultFx_rodata_80360498[idx][0]);
            SpriteAnimParamBlock_SetAnimParamCached(anims[1], 0xA9D, ResultFx_rodata_80360498[idx][1]);
        }
        break;
    case 4:
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
            SpriteHandle_SetScale(sprite, 1.1f, 1.1f);
            SpriteHandle_SetCornerAlpha(sprite, 0);
            SpriteHandle_SetActiveFlag(sprite, 1);
        }
        break;
    case 5:
        u = t / 15.0f;
        SpriteHandle_SetScale(sprite, 0.1f * (1.0f - u) + 1.0f, 0.1f * (1.0f - u) + 1.0f);
        SpriteHandle_SetCornerAlpha(sprite, (int)(255.0f * u));
        if ((t += 1.0f) > 15.0f) {
            state++;
            t = 0.0f;
        }
        break;
    case 6:
        if (!(((unsigned)(-(int)handle | (int)handle)) >> 31)) {
            if (handle) {
                handle->Stop();
            }
            handle = clMnPedalSprTask_Create(1, obj, 0);
            handle->SetXY(lbl_806DA870, lbl_806DA874);
        }
        if ((t += 1.0f) > 600.0f || pressed) {
            clStream_fade(3, 5);
            if (handle) {
                clMnPedalSprTask_Close(handle);
            }
            state++;
            t = 0.0f;
            active = 1;
        }
        break;
    }
    t3 += 1.0f;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            Sprite_AdvanceAnim(*(void **)anims[i], 0.0165f);
        }
    }
    SpriteHandle_RecomputeCull(sprite);
}

void clCSPartsChallenge::DrawTitle(float a) {
    unsigned char alpha;
    unsigned int color;
    float k;
    void *ctx;
    float x;
    char buf[0x80];
    int len;

    Draw2D_SpriteScaledRGBA(obj, 0x14E5, 0, 320.0f, 373.0f, 1.25f, 1.0f, 1.0f,
                1.0f, 1.0f, a);
    Draw2D_SpriteAlpha(obj, 0x1CDA, 0, 320.0f, 266.0f, a);
    k = 0.0f;
    if (t3 >= 90.0f) {
        t3 = 0.0f;
    } else if (t3 >= 60.0f) {
        k = (t3 - 60.0f) / 15.0f;
        if (k > 1.0f) {
            k = 1.0f - (k - 1.0f);
        }
    }
    Draw2D_SpriteAlpha(obj, 0x1CDA, 2, 320.0f, 266.0f, k);
    ctx = TextRenderer_GetInstance();
    TexMgr tm;
    TexMgr_SetAlign(&tm, 1);
    TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x55, -1), fn_8013C198(cup, -1));
    tm.fade = -2.0f;
    TexMgr_SetPos(&tm, 320.0f, 340.0f);
    alpha = (int)(255.0f * a);
    color = alpha | 0xFFFFFF00;
    tm.SetColor(color);
    TexMgr_ApplyAlign(&tm);
    TextRenderer_Draw(ctx, &tm, obj);
    TexMgr_SetAlign(&tm, 0);
    TexMgr_ApplyAlign(&tm);
    tm.mode = 1;
    tm.fade = -3.0f;
    if (isJapanese() == 0) {
        sprintf(buf, lbl_806D780C, GetTextureByIdAndLang(0x56, -1), GetTextureByIdAndLang(0x57, -1),
                GetTextureByIdAndLang(0x58, -1));
        len = strlen(buf);
        x = 320.0f - 10.5f * (0.5f * (len - 1));
        TexMgr_SetPos(&tm, x, 377.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x56, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x56, -1));
        x += 10.5f * len;
        TexMgr_SetPos(&tm, x, 377.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x57, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x57, -1));
        x += 10.5f * len;
        TexMgr_SetPos(&tm, x, 377.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x58, -1));
        tm.color = color;
        TextRenderer_Draw(ctx, &tm, obj);
    } else {
        TexMgr_SetPos(&tm, 320.0f, 370.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x59, -1));
        tm.color = color;
        TexMgr_SetAlign(&tm, 1);
        TexMgr_ApplyAlign(&tm);
        TextRenderer_Draw(ctx, &tm, obj);
        TexMgr_SetAlign(&tm, 0);
        sprintf(buf, lbl_806D7824, GetTextureByIdAndLang(0x5A, -1), GetTextureByIdAndLang(0x5B, -1));
        len = strlen(buf);
        x = 320.0f - 15.5f * (0.5f * (len - 1));
        TexMgr_SetPos(&tm, x, 400.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x5A, -1));
        tm.color = color;
        TexMgr_ApplyAlign(&tm);
        TextRenderer_Draw(ctx, &tm, obj);
        len = strlen(GetTextureByIdAndLang(0x5A, -1));
        x += 15.5f * len;
        TexMgr_SetPos(&tm, x, 400.0f);
        TexMgr_SetTexture(&tm, GetTextureByIdAndLang(0x5B, -1));
        tm.color = alpha | 0xE0E02000;
        TextRenderer_Draw(ctx, &tm, obj);
    }
}

void clCSPartsChallenge::DrawCaption(float a) {
    int alpha;
    float s;
    void *ctx;
    int n;
    float f;

    alpha = (int)(255.0f * a);
    ResCtrl rc;
    rc.resId = ResultFx_rodata_803604D8[cup - 1];
    rc.flag = 1;
    rc.x = 320.0f;
    rc.y = 238.0f;
    rc.z = 1.0f;
    rc.SetColor((unsigned char)alpha | 0xFFFFFF00);
    SpriteHandle_DrawOnce(&rc, 5);
    TexMgr t0;
    TexMgr t1;
    TexMgr t2;
    s = 0.1f * (1.0f - a) + 1.0f;
    if (lbl_80598A60.f20 == 0) {
        TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
        TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1));
        TexMgr_SetTexture(&t2, lbl_806D77C4);
        TexMgr_SetPos(&t0, 330.0f, 340.0f);
        TexMgr_SetPos(&t1, 330.0f, 374.0f);
        TexMgr_SetPos(&t2, 0.0f, 0.0f);
        t0.fade = -4.0f;
        t1.fade = -4.0f;
        t2.fade = -2.0f;
    } else if (IsCardValid() == 1) {
        TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
        TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1));
        TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1));
        TexMgr_SetPos(&t0, 335.0f, 330.0f);
        TexMgr_SetPos(&t1, 335.0f, 355.0f);
        TexMgr_SetPos(&t2, 335.0f, 380.0f);
        s *= 0.85f;
    } else {
        switch (g_cupId) {
        case 1:
        case 3:
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1));
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        case 4:
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1), MiniGame_GetTimerValue());
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1));
            break;
        case 2: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                n = ((const int *)cd)[1];
            } else {
                n = 15;
            }
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1), n);
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1));
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1), MiniGame_GetTimerValue());
            break;
        }
        case 7: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                f = cd[0];
            } else {
                f = 75.0f;
            }
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1), (int)f);
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1), MiniGame_GetTimerValue());
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1));
            break;
        }
        case 8: {
            const float *cd = MiniGame_GetCourseData();
            if (cd) {
                f = cd[0];
            } else {
                f = 70.0f;
            }
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1), (int)f);
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1));
            break;
        }
        case 5:
        case 6:
            TexMgr_SetTexture(&t0, Course_GetTexture(cup, 0, -1));
            TexMgr_SetTexture(&t1, Course_GetTexture(cup, 1, -1));
            TexMgr_SetTexture(&t2, Course_GetTexture(cup, 2, -1));
            break;
        }
        TexMgr_SetPos(&t0, 335.0f, 330.0f);
        TexMgr_SetPos(&t1, 335.0f, 355.0f);
        TexMgr_SetPos(&t2, 335.0f, 380.0f);
        s *= 0.85f;
    }
    ctx = TextRenderer_GetInstance();
    TexMgr_SetAlign(&t0, 1);
    TexMgr_SetScale(&t0, s, s);
    t0.color = (alpha & 0xFF) | 0xFFFFFF00;
    t0.mode = 1;
    TexMgr_ApplyAlign(&t0);
    TextRenderer_Draw(ctx, &t0, 5);
    TexMgr_SetAlign(&t1, 1);
    TexMgr_SetScale(&t1, s, s);
    t1.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    TexMgr_ApplyAlign(&t1);
    TextRenderer_Draw(ctx, &t1, 5);
    TexMgr_SetAlign(&t2, 1);
    TexMgr_SetScale(&t2, s, s);
    t2.SetColor((alpha & 0xFF) | 0xFFFFFF00);
    TexMgr_ApplyAlign(&t2);
    TextRenderer_Draw(ctx, &t2, 5);
}

void clCSPartsChallenge::Animate() {
    switch (state) {
    case 0:
        DrawTitle(t / 15.0f);
        break;
    case 1:
        DrawTitle(1.0f);
        break;
    case 2:
        DrawTitle(1.0f);
        fn_801678FC(7, 0.0f, 0.0f, 0.0f, t / 15.0f);
        break;
    case 3:
        fn_801678FC(7, 0.0f, 0.0f, 0.0f, 1.0f);
        break;
    case 4:
        fn_801678FC(7, 0.0f, 0.0f, 0.0f, 1.0f - t / 15.0f);
        break;
    case 5:
        DrawCaption(t / 15.0f);
        break;
    case 6:
        DrawCaption(1.0f);
        break;
    case 7:
        DrawCaption(1.0f);
        break;
    }
}

void clCSPartsChallenge::Draw() {
    int i;
    for (i = 0; i < 3; i++) {
        if (anims[i]) {
            SpriteAnim_Draw(*(void **)anims[i]);
        }
    }
}
