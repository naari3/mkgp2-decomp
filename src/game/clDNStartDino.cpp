#include "game/types/TrackKey.h"
#include "game/types/text_word.h"
/*
 * 0x80229998..0x8022ACE4: clDNStartDino (Dino Dino Jungle start gate).
 * The start gate model (or the challenge variant) with two fire-breathing
 * dinosaur heads: fire puffs spawn from the DNA_FIRE joints while the
 * player is near the gate, and a small ember emitter (Hinoko) follows them.
 * The TU owns .rodata 0x803D0DB0..0x803DA278 (the gate's animation data
 * tables plus strings, addressed off one hoisted base).
 *
 * A real class: the unit emits the base list, __vt__9clCGameKP, RTTI records and
 * names (-RTTI on -rostr -inline deferred,auto, so the members are written
 * in reverse address order). Was four units (DNStartDino.cpp, _hinoko,
 * _nm1, _tail) with an undefined Enable(int) as a dummy key.
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

typedef float Mtx[3][4];

#include "game/types/Vec3f.h"

struct HSD_JObj {
    char pad00[0x14];
    unsigned int flags;
    char pad18[0x38 - 0x18];
    Vec3f translate;
    Mtx mtx;
};

#include "game/types/clNormal3D.h"

#include "game/types/GXChannel.h"

#include "game/types/GateAnim.h"

#include "game/types/FirePuff.h"

#include "game/types/Ember.h"

struct KartRender;

extern "C" {
extern int g_cupId;
extern int g_gameMode;
extern float lbl_80495994[64];
extern float DNStartDino_tail_data_806D05D0;
extern float DNStartDino_tail_data_806D05D4;
extern float DNStartDino_tail_data_806D05D8;
extern float lbl_80495A94[48];
extern const float lbl_806DB508;
extern const float lbl_806DB50C;
extern const float lbl_806DB510;
extern const float lbl_806DB514;
extern const float lbl_806DB518;
extern const float lbl_806DB51C;
extern const float lbl_806DB520;
extern const float lbl_806DB524;
extern const float lbl_806DB528;
extern const float lbl_806DB52C;
extern const float lbl_806DB530;
extern const float lbl_806DB534;
extern const float lbl_806DB538;
extern const float lbl_806DB53C;
extern const float lbl_806DB540;
extern const float lbl_806DB544;
extern const float lbl_806DB548;
extern const float lbl_806DB54C;
extern const float lbl_806DB550;
extern const float lbl_806DB554;
extern const float lbl_806DB558;
extern const float lbl_806DB55C;
extern const float lbl_806DB560;
extern const float lbl_806DB564;
extern const float lbl_806DB568;
extern const float lbl_806DB56C;
extern const float lbl_806DB570;
extern const float lbl_806DB584;
extern const float lbl_806DB588;
extern const char lbl_806DB574[7];
extern const char lbl_806DB57C[5];
void __assert(const char *file, int line, const char *cond);
void DebugPrintf(const char *fmt, ...);
HSD_JObj *Archive_GetRootJObj(clNormal3D *m);
void *HSD_JObjGetDObj(HSD_JObj *jobj);
void HSD_JObjSetFlags(HSD_JObj *jobj, int flags);
void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
void JObjTree_SetMObjBufferPreset(HSD_JObj *jobj, int on);
void Object_SetColorAlphaOnly(clNormal3D *m, float alpha, int idx);
void Object_RenderJObjTree(clNormal3D *m, int flags);
void Object_SetJObjPositionX(clNormal3D *m, float v);
void Object_SetJObjPositionY(clNormal3D *m, float v);
void Object_SetJObjField40(clNormal3D *m, float v);
void clNormal3D_SetScale(clNormal3D *m, float t, int anim, float a, float b, float c);
void clNormal3D_Exec(clNormal3D *m);
void Object_DriveAnimMatrix(clNormal3D *m);
HSD_JObj *ResolveJointByName(clNormal3D *m, const char *name);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXMultVecSR(Mtx m, Vec3f *src, Vec3f *dst);
unsigned char IsRaceStarted(void);
void *GetCourseScene3D(void);
void CObj_LoadProjMatrix(void *cobj, Vec3f *pos);
unsigned char Cull_SphereVisible(Vec3f *pos, float radius);
int SoundMgr_SetPos(int id, Vec3f *pos);
int SoundMgr_Stop(int id);
}

struct Hinoko {
    unsigned char active;
    Vec3f pos[2];
    Vec3f dir[2];
    clNormal3D *model;
    HSD_JObj *joints[3];
    Ember embers[20];
    int cooldown;
    int rnd;

    Hinoko();
    ~Hinoko() {
        if (model) {
            delete model;
            model = 0;
        }
    }
    void SetPos(const Vec3f *p) {
        pos[0].x = p[0].x;
        pos[0].y = p[0].y;
        pos[0].z = p[0].z;
        pos[1].x = p[1].x;
        pos[1].y = p[1].y;
        pos[1].z = p[1].z;
    }
    void SetDir(const Vec3f *d) {
        dir[0].x = d[0].x;
        dir[0].y = d[0].y;
        dir[0].z = d[0].z;
        dir[1].x = d[1].x;
        dir[1].y = d[1].y;
        dir[1].z = d[1].z;
    }
    float Rand() {
        if (++rnd >= 64) {
            rnd = 0;
        }
        return lbl_80495994[rnd];
    }
    void Spawn();
    void Update();
};

#include "game/types/clMapEffectParts.h"

struct clDNStartDino : clMapEffectParts {
    clNormal3D *gate;
    GateAnim *anim;
    clNormal3D *unused;
    clNormal3D *fire;
    HSD_JObj *fireL;
    HSD_JObj *fireR;
    float f1C;
    Vec3f firePos[2];
    Vec3f fireDir[2];
    int rnd;
    unsigned char fireOn;
    int cooldown;
    unsigned char hideGate;
    unsigned char hideFire;
    int timer;
    FirePuff puffs[20];
    FirePuff *freePuffs[2];
    Hinoko *hinoko;
    int jointSet;
    unsigned char challenge;

    clDNStartDino(HSD_JObj *at);
    virtual ~clDNStartDino();
    virtual void Update();
    virtual void Draw();
    void SpawnFire();
    void Animate() {
        if (challenge == 1) {
            clNormal3D_Exec(gate);
        } else {
            anim->Update();
        }
        Object_DriveAnimMatrix(gate);
    }
};

extern const unsigned int DNStartDino_tail_rodata_803D0DB0[];
extern const unsigned int DNStartDino_tail_rodata_803D11B8[];
extern const TrackKey DNStartDino_tail_rodata_803D11DC[];
extern const TrackKey DNStartDino_tail_rodata_803D120C[];
extern const void *const DNStartDino_tail_rodata_803D123C[];
extern const TrackKey DNStartDino_tail_rodata_803D1260[];
extern const TrackKey DNStartDino_tail_rodata_803D12A0[];
extern const void *const DNStartDino_tail_rodata_803D1300[];
extern const TrackKey DNStartDino_tail_rodata_803D1324[];
extern const TrackKey DNStartDino_tail_rodata_803D1364[];
extern const void *const DNStartDino_tail_rodata_803D13C4[];
extern const TrackKey DNStartDino_tail_rodata_803D13E8[];
extern const void *const DNStartDino_tail_rodata_803D1448[];
extern const char lbl_803D146C[];
extern const char lbl_803D1484[];
extern const char lbl_803D149C[];
extern const char lbl_803D14B4[];
extern const void *const DNStartDino_tail_rodata_803D14CC[];
extern const char lbl_803D14F4[];
extern const char lbl_803D1508[];
extern const char lbl_803D1524[];
extern const char lbl_803D1540[];
extern const char lbl_803D155C[];
extern const char lbl_803D1578[];
extern const void *const DNStartDino_tail_rodata_803D1594[];
extern const void *const DNStartDino_tail_rodata_803D15B0[];
extern const TrackKey DNStartDino_tail_rodata_803D15C0[];
extern const void *const DNStartDino_tail_rodata_803D15D8[];
extern const TrackKey DNStartDino_tail_rodata_803D15FC[];
extern const void *const DNStartDino_tail_rodata_803D1614[];
extern const char lbl_803D1638[];
extern const char lbl_803D1650[];
extern const char lbl_803D1668[];
extern const char lbl_803D1680[];
extern const char lbl_803D1698[];
extern const char lbl_803D16B0[];
extern const char lbl_803D16C8[];
extern const char lbl_803D16DC[];
extern const char lbl_803D16F4[];
extern const char lbl_803D170C[];
extern const void *const DNStartDino_tail_rodata_803D1724[];
extern const char lbl_803D177C[];
extern const char lbl_803D1790[];
extern const char lbl_803D17AC[];
extern const char lbl_803D17C8[];
extern const char lbl_803D17E4[];
extern const char lbl_803D1800[];
extern const char lbl_803D181C[];
extern const char lbl_803D1838[];
extern const void *const DNStartDino_tail_rodata_803D1854[];
extern const void *const DNStartDino_tail_rodata_803D1878[];
extern const TrackKey DNStartDino_tail_rodata_803D1888[];
extern const void *const DNStartDino_tail_rodata_803D18C8[];
extern const char lbl_803D18EC[];
extern const char lbl_803D1904[];
extern const char lbl_803D191C[];
extern const char lbl_803D1934[];
extern const char lbl_803D194C[];
extern const char lbl_803D1964[];
extern const char lbl_803D197C[];
extern const char lbl_803D1994[];
extern const char lbl_803D19A8[];
extern const char lbl_803D19C0[];
extern const char lbl_803D19D8[];
extern const void *const DNStartDino_tail_rodata_803D19F0[];
extern const char lbl_803D1A50[];
extern const char lbl_803D1A64[];
extern const char lbl_803D1A80[];
extern const char lbl_803D1A9C[];
extern const char lbl_803D1AB8[];
extern const char lbl_803D1AD4[];
extern const char lbl_803D1AF0[];
extern const char lbl_803D1B0C[];
extern const char lbl_803D1B28[];
extern const char lbl_803D1B44[];
extern const char lbl_803D1B60[];
extern const char lbl_803D1B7C[];
extern const void *const DNStartDino_tail_rodata_803D1B98[];
extern const void *const DNStartDino_tail_rodata_803D1BCC[];
extern const TrackKey DNStartDino_tail_rodata_803D1BDC[];
extern const void *const DNStartDino_tail_rodata_803D1BF4[];
extern const TrackKey DNStartDino_tail_rodata_803D1C18[];
extern const void *const DNStartDino_tail_rodata_803D1C30[];
extern const TrackKey DNStartDino_tail_rodata_803D1C54[];
extern const void *const DNStartDino_tail_rodata_803D1C6C[];
extern const TrackKey DNStartDino_tail_rodata_803D1C90[];
extern const void *const DNStartDino_tail_rodata_803D1CA8[];
extern const TrackKey DNStartDino_tail_rodata_803D1CCC[];
extern const TrackKey DNStartDino_tail_rodata_803D1CEC[];
extern const void *const DNStartDino_tail_rodata_803D1D1C[];
extern const TrackKey DNStartDino_tail_rodata_803D1D40[];
extern const TrackKey DNStartDino_tail_rodata_803D1D60[];
extern const void *const DNStartDino_tail_rodata_803D1D90[];
extern const char lbl_803D1DB4[];
extern const char lbl_803D1DC8[];
extern const char lbl_803D1DDC[];
extern const char lbl_803D1DF0[];
extern const char lbl_803D1E04[];
extern const char lbl_803D1E18[];
extern const char lbl_803D1E2C[];
extern const char lbl_803D1E40[];
extern const char lbl_803D1E54[];
extern const void *const DNStartDino_tail_rodata_803D1E68[];
extern const TrackKey DNStartDino_tail_rodata_803D1EB8[];
extern const void *const DNStartDino_tail_rodata_803D1F18[];
extern const char lbl_803D1F3C[];
extern const void *const DNStartDino_tail_rodata_803D1F50[];
extern const char lbl_803D1F60[];
extern const void *const DNStartDino_tail_rodata_803D1F74[];
extern const TrackKey DNStartDino_tail_rodata_803D1F84[];
extern const TrackKey DNStartDino_tail_rodata_803D1FBC[];
extern const void *const DNStartDino_tail_rodata_803D1FF4[];
extern const TrackKey DNStartDino_tail_rodata_803D2018[];
extern const TrackKey DNStartDino_tail_rodata_803D2048[];
extern const void *const DNStartDino_tail_rodata_803D2078[];
extern const TrackKey DNStartDino_tail_rodata_803D209C[];
extern const TrackKey DNStartDino_tail_rodata_803D20D4[];
extern const void *const DNStartDino_tail_rodata_803D210C[];
extern const TrackKey DNStartDino_tail_rodata_803D2130[];
extern const TrackKey DNStartDino_tail_rodata_803D2168[];
extern const void *const DNStartDino_tail_rodata_803D21A0[];
extern const TrackKey DNStartDino_tail_rodata_803D21C4[];
extern const TrackKey DNStartDino_tail_rodata_803D21FC[];
extern const void *const DNStartDino_tail_rodata_803D2234[];
extern const TrackKey DNStartDino_tail_rodata_803D2258[];
extern const TrackKey DNStartDino_tail_rodata_803D2290[];
extern const void *const DNStartDino_tail_rodata_803D22C8[];
extern const TrackKey DNStartDino_tail_rodata_803D22EC[];
extern const void *const DNStartDino_tail_rodata_803D232C[];
extern const TrackKey DNStartDino_tail_rodata_803D2350[];
extern const void *const DNStartDino_tail_rodata_803D23C8[];
extern const TrackKey DNStartDino_tail_rodata_803D23EC[];
extern const TrackKey DNStartDino_tail_rodata_803D2424[];
extern const void *const DNStartDino_tail_rodata_803D245C[];
extern const TrackKey DNStartDino_tail_rodata_803D2480[];
extern const TrackKey DNStartDino_tail_rodata_803D24C0[];
extern const void *const DNStartDino_tail_rodata_803D2500[];
extern const char lbl_803D2524[];
extern const char lbl_803D253C[];
extern const char lbl_803D2550[];
extern const char lbl_803D2564[];
extern const char lbl_803D257C[];
extern const char lbl_803D2590[];
extern const char lbl_803D25A4[];
extern const char lbl_803D25B8[];
extern const char lbl_803D25D0[];
extern const char lbl_803D25EC[];
extern const char lbl_803D2604[];
extern const char lbl_803D261C[];
extern const char lbl_803D2634[];
extern const char lbl_803D2650[];
extern const char lbl_803D2668[];
extern const char lbl_803D2684[];
extern const char lbl_803D269C[];
extern const char lbl_803D26B8[];
extern const char lbl_803D26D0[];
extern const char lbl_803D26E8[];
extern const char lbl_803D2700[];
extern const char lbl_803D271C[];
extern const char lbl_803D2734[];
extern const void *const DNStartDino_tail_rodata_803D2750[];
extern const TrackKey DNStartDino_tail_rodata_803D2810[];
extern const void *const DNStartDino_tail_rodata_803D2878[];
extern const char lbl_803D289C[];
extern const char lbl_803D28B4[];
extern const char lbl_803D28C8[];
extern const char lbl_803D28DC[];
extern const char lbl_803D28F4[];
extern const char lbl_803D2908[];
extern const char lbl_803D291C[];
extern const char lbl_803D2930[];
extern const char lbl_803D2948[];
extern const char lbl_803D2964[];
extern const char lbl_803D2980[];
extern const char lbl_803D299C[];
extern const char lbl_803D29B4[];
extern const char lbl_803D29D0[];
extern const char lbl_803D29EC[];
extern const char lbl_803D2A08[];
extern const char lbl_803D2A20[];
extern const char lbl_803D2A3C[];
extern const char lbl_803D2A58[];
extern const char lbl_803D2A74[];
extern const char lbl_803D2A8C[];
extern const char lbl_803D2AA8[];
extern const char lbl_803D2AC4[];
extern const char lbl_803D2AE0[];
extern const char lbl_803D2AF8[];
extern const char lbl_803D2B14[];
extern const char lbl_803D2B30[];
extern const char lbl_803D2B4C[];
extern const char lbl_803D2B64[];
extern const char lbl_803D2B80[];
extern const char lbl_803D2B9C[];
extern const void *const DNStartDino_tail_rodata_803D2BB8[];
extern const TrackKey DNStartDino_tail_rodata_803D2CB8[];
extern const void *const DNStartDino_tail_rodata_803D2D28[];
extern const TrackKey DNStartDino_tail_rodata_803D2D4C[];
extern const void *const DNStartDino_tail_rodata_803D2DBC[];
extern const char lbl_803D2DE0[];
extern const char lbl_803D2DF8[];
extern const void *const DNStartDino_tail_rodata_803D2E10[];
extern const char lbl_803D2E28[];
extern const char lbl_803D2E3C[];
extern const void *const DNStartDino_tail_rodata_803D2E54[];
extern const void *const DNStartDino_tail_rodata_803D2E60[];
extern const TrackKey DNStartDino_tail_rodata_803D2E70[];
extern const void *const DNStartDino_tail_rodata_803D2E90[];
extern const TrackKey DNStartDino_tail_rodata_803D2EB4[];
extern const void *const DNStartDino_tail_rodata_803D2EDC[];
extern const TrackKey DNStartDino_tail_rodata_803D2F00[];
extern const void *const DNStartDino_tail_rodata_803D2F28[];
extern const TrackKey DNStartDino_tail_rodata_803D2F4C[];
extern const void *const DNStartDino_tail_rodata_803D2F74[];
extern const TrackKey DNStartDino_tail_rodata_803D2F98[];
extern const void *const DNStartDino_tail_rodata_803D2FC0[];
extern const TrackKey DNStartDino_tail_rodata_803D2FE4[];
extern const void *const DNStartDino_tail_rodata_803D300C[];
extern const char lbl_803D3030[];
extern const char lbl_803D3044[];
extern const char lbl_803D3058[];
extern const char lbl_803D306C[];
extern const char lbl_803D3080[];
extern const char lbl_803D3094[];
extern const void *const DNStartDino_tail_rodata_803D30A8[];
extern const TrackKey DNStartDino_tail_rodata_803D30E0[];
extern const TrackKey DNStartDino_tail_rodata_803D30F8[];
extern const void *const DNStartDino_tail_rodata_803D3110[];
extern const void *const DNStartDino_tail_rodata_803D3134[];
extern const TrackKey DNStartDino_tail_rodata_803D3158[];
extern const void *const DNStartDino_tail_rodata_803D3178[];
extern const char lbl_803D319C[];
extern const char lbl_803D31B0[];
extern const char lbl_803D31C4[];
extern const char lbl_803D31D8[];
extern const char lbl_803D31EC[];
extern const char lbl_803D3200[];
extern const char lbl_803D3214[];
extern const char lbl_803D3228[];
extern const char lbl_803D323C[];
extern const char lbl_803D3250[];
extern const char lbl_803D3264[];
extern const char lbl_803D3278[];
extern const void *const DNStartDino_tail_rodata_803D328C[];
extern const char lbl_803D32F4[];
extern const char lbl_803D3308[];
extern const char lbl_803D331C[];
extern const char lbl_803D3330[];
extern const char lbl_803D3344[];
extern const char lbl_803D3358[];
extern const char lbl_803D336C[];
extern const char lbl_803D3380[];
extern const char lbl_803D3394[];
extern const char lbl_803D33A8[];
extern const char lbl_803D33BC[];
extern const char lbl_803D33D0[];
extern const void *const DNStartDino_tail_rodata_803D33E4[];
extern const TrackKey DNStartDino_tail_rodata_803D344C[];
extern const void *const DNStartDino_tail_rodata_803D349C[];
extern const TrackKey DNStartDino_tail_rodata_803D34C0[];
extern const void *const DNStartDino_tail_rodata_803D3520[];
extern const TrackKey DNStartDino_tail_rodata_803D3544[];
extern const void *const DNStartDino_tail_rodata_803D35A4[];
extern const char lbl_803D35C8[];
extern const char lbl_803D35E4[];
extern const char lbl_803D3604[];
extern const void *const DNStartDino_tail_rodata_803D3624[];
extern const char lbl_803D3644[];
extern const char lbl_803D3660[];
extern const char lbl_803D3680[];
extern const void *const DNStartDino_tail_rodata_803D36A0[];
extern const TrackKey DNStartDino_tail_rodata_803D36C0[];
extern const void *const DNStartDino_tail_rodata_803D36D8[];
extern const TrackKey DNStartDino_tail_rodata_803D36FC[];
extern const void *const DNStartDino_tail_rodata_803D3714[];
extern const char lbl_803D3738[];
extern const char lbl_803D374C[];
extern const char lbl_803D3760[];
extern const char lbl_803D3774[];
extern const char lbl_803D3788[];
extern const char lbl_803D379C[];
extern const char lbl_803D37B0[];
extern const char lbl_803D37C4[];
extern const char lbl_803D37D8[];
extern const char lbl_803D37EC[];
extern const char lbl_803D3800[];
extern const char lbl_803D3814[];
extern const char lbl_803D3828[];
extern const void *const DNStartDino_tail_rodata_803D383C[];
extern const char lbl_803D38AC[];
extern const char lbl_803D38C0[];
extern const void *const DNStartDino_tail_rodata_803D38D8[];
extern const void *const DNStartDino_tail_rodata_803D38E4[];
extern const TrackKey DNStartDino_tail_rodata_803D38F4[];
extern const void *const DNStartDino_tail_rodata_803D3914[];
extern const TrackKey DNStartDino_tail_rodata_803D3938[];
extern const void *const DNStartDino_tail_rodata_803D3950[];
extern const TrackKey DNStartDino_tail_rodata_803D3974[];
extern const TrackKey DNStartDino_tail_rodata_803D39B4[];
extern const TrackKey DNStartDino_tail_rodata_803D39DC[];
extern const void *const DNStartDino_tail_rodata_803D3A04[];
extern const char lbl_803D3A28[];
extern const char lbl_803D3A40[];
extern const char lbl_803D3A58[];
extern const char lbl_803D3A70[];
extern const void *const DNStartDino_tail_rodata_803D3A88[];
extern const char lbl_803D3AB0[];
extern const TrackKey DNStartDino_tail_rodata_803D3ACC[];
extern const void *const DNStartDino_tail_rodata_803D3AFC[];
extern const TrackKey DNStartDino_tail_rodata_803D3B20[];
extern const void *const DNStartDino_tail_rodata_803D3B50[];
extern const TrackKey DNStartDino_tail_rodata_803D3B74[];
extern const void *const DNStartDino_tail_rodata_803D3B94[];
extern const TrackKey DNStartDino_tail_rodata_803D3BB8[];
extern const void *const DNStartDino_tail_rodata_803D3BD8[];
extern const TrackKey DNStartDino_tail_rodata_803D3BFC[];
extern const void *const DNStartDino_tail_rodata_803D3C7C[];
extern const char lbl_803D3CA0[];
extern const char lbl_803D3CB4[];
extern const char lbl_803D3CD0[];
extern const char lbl_803D3CEC[];
extern const char lbl_803D3D08[];
extern const char lbl_803D3D20[];
extern const void *const DNStartDino_tail_rodata_803D3D38[];
extern const TrackKey DNStartDino_tail_rodata_803D3D70[];
extern const TrackKey DNStartDino_tail_rodata_803D3DE0[];
extern const void *const DNStartDino_tail_rodata_803D3E00[];
extern const void *const DNStartDino_tail_rodata_803D3E6C[];
extern const TrackKey DNStartDino_tail_rodata_803D3E90[];
extern const TrackKey DNStartDino_tail_rodata_803D3EC0[];
extern const TrackKey DNStartDino_tail_rodata_803D3EE0[];
extern const void *const DNStartDino_tail_rodata_803D3F00[];
extern const void *const DNStartDino_tail_rodata_803D3F24[];
extern const TrackKey DNStartDino_tail_rodata_803D3F48[];
extern const void *const DNStartDino_tail_rodata_803D3F68[];
extern const TrackKey DNStartDino_tail_rodata_803D3F8C[];
extern const void *const DNStartDino_tail_rodata_803D3FCC[];
extern const TrackKey DNStartDino_tail_rodata_803D3FF0[];
extern const TrackKey DNStartDino_tail_rodata_803D4010[];
extern const void *const DNStartDino_tail_rodata_803D4050[];
extern const TrackKey DNStartDino_tail_rodata_803D4074[];
extern const TrackKey DNStartDino_tail_rodata_803D40B4[];
extern const void *const DNStartDino_tail_rodata_803D4114[];
extern const TrackKey DNStartDino_tail_rodata_803D4138[];
extern const TrackKey DNStartDino_tail_rodata_803D4158[];
extern const void *const DNStartDino_tail_rodata_803D4178[];
extern const TrackKey DNStartDino_tail_rodata_803D419C[];
extern const void *const DNStartDino_tail_rodata_803D41DC[];
extern const TrackKey DNStartDino_tail_rodata_803D4200[];
extern const TrackKey DNStartDino_tail_rodata_803D4220[];
extern const void *const DNStartDino_tail_rodata_803D4240[];
extern const TrackKey DNStartDino_tail_rodata_803D4264[];
extern const TrackKey DNStartDino_tail_rodata_803D4294[];
extern const TrackKey DNStartDino_tail_rodata_803D42C4[];
extern const TrackKey DNStartDino_tail_rodata_803D4314[];
extern const void *const DNStartDino_tail_rodata_803D4334[];
extern const TrackKey DNStartDino_tail_rodata_803D4358[];
extern const void *const DNStartDino_tail_rodata_803D4378[];
extern const TrackKey DNStartDino_tail_rodata_803D439C[];
extern const void *const DNStartDino_tail_rodata_803D43BC[];
extern const TrackKey DNStartDino_tail_rodata_803D43E0[];
extern const TrackKey DNStartDino_tail_rodata_803D4410[];
extern const TrackKey DNStartDino_tail_rodata_803D4440[];
extern const void *const DNStartDino_tail_rodata_803D4458[];
extern const char lbl_803D447C[];
extern const char lbl_803D4490[];
extern const char lbl_803D44A4[];
extern const char lbl_803D44B8[];
extern const char lbl_803D44CC[];
extern const char lbl_803D44E0[];
extern const char lbl_803D44F4[];
extern const char lbl_803D4508[];
extern const char lbl_803D451C[];
extern const char lbl_803D4530[];
extern const char lbl_803D4544[];
extern const char lbl_803D4558[];
extern const char lbl_803D456C[];
extern const char lbl_803D4580[];
extern const char lbl_803D459C[];
extern const void *const DNStartDino_tail_rodata_803D45B8[];
extern const char lbl_803D4638[];
extern const char lbl_803D4650[];
extern const char lbl_803D4670[];
extern const char lbl_803D4690[];
extern const char lbl_803D46B0[];
extern const char lbl_803D46D0[];
extern const char lbl_803D46F0[];
extern const char lbl_803D4710[];
extern const char lbl_803D4730[];
extern const char lbl_803D4750[];
extern const char lbl_803D4770[];
extern const char lbl_803D4790[];
extern const char lbl_803D47B0[];
extern const char lbl_803D47D0[];
extern const void *const DNStartDino_tail_rodata_803D47F0[];
extern const char lbl_803D482C[];
extern const char lbl_803D4848[];
extern const char lbl_803D486C[];
extern const void *const DNStartDino_tail_rodata_803D4890[];
extern const void *const DNStartDino_tail_rodata_803D48A0[];
extern const char lbl_803D48B8[];
extern const char lbl_803D48D0[];
extern const char lbl_803D48E8[];
extern const char lbl_803D4900[];
extern const char lbl_803D4918[];
extern const char lbl_803D4930[];
extern const char lbl_803D4948[];
extern const char lbl_803D4960[];
extern const char lbl_803D4980[];
extern const char lbl_803D4994[];
extern const void *const DNStartDino_tail_rodata_803D49A8[];
extern const TrackKey DNStartDino_tail_rodata_803D49D4[];
extern const void *const DNStartDino_tail_rodata_803D49F4[];
extern const TrackKey DNStartDino_tail_rodata_803D4A18[];
extern const void *const DNStartDino_tail_rodata_803D4A30[];
extern const TrackKey DNStartDino_tail_rodata_803D4A54[];
extern const void *const DNStartDino_tail_rodata_803D4A6C[];
extern const TrackKey DNStartDino_tail_rodata_803D4A90[];
extern const void *const DNStartDino_tail_rodata_803D4AA8[];
extern const char lbl_803D4ACC[];
extern const char lbl_803D4AE8[];
extern const char lbl_803D4B04[];
extern const char lbl_803D4B20[];
extern const char lbl_803D4B3C[];
extern const char lbl_803D4B58[];
extern const char lbl_803D4B74[];
extern const char lbl_803D4B90[];
extern const char lbl_803D4BAC[];
extern const char lbl_803D4BC8[];
extern const char lbl_803D4BE4[];
extern const char lbl_803D4C00[];
extern const char lbl_803D4C1C[];
extern const char lbl_803D4C34[];
extern const char lbl_803D4C4C[];
extern const char lbl_803D4C64[];
extern const char lbl_803D4C7C[];
extern const char lbl_803D4C94[];
extern const char lbl_803D4CAC[];
extern const char lbl_803D4CC4[];
extern const char lbl_803D4CDC[];
extern const char lbl_803D4CF4[];
extern const char lbl_803D4D0C[];
extern const char lbl_803D4D24[];
extern const char lbl_803D4D3C[];
extern const char lbl_803D4D54[];
extern const void *const DNStartDino_tail_rodata_803D4D6C[];
extern const TrackKey DNStartDino_tail_rodata_803D4E44[];
extern const void *const DNStartDino_tail_rodata_803D4E64[];
extern const TrackKey DNStartDino_tail_rodata_803D4E88[];
extern const void *const DNStartDino_tail_rodata_803D4EA8[];
extern const TrackKey DNStartDino_tail_rodata_803D4ECC[];
extern const void *const DNStartDino_tail_rodata_803D4F04[];
extern const TrackKey DNStartDino_tail_rodata_803D4F28[];
extern const void *const DNStartDino_tail_rodata_803D4F60[];
extern const TrackKey DNStartDino_tail_rodata_803D4F84[];
extern const void *const DNStartDino_tail_rodata_803D4FBC[];
extern const TrackKey DNStartDino_tail_rodata_803D4FE0[];
extern const void *const DNStartDino_tail_rodata_803D5018[];
extern const TrackKey DNStartDino_tail_rodata_803D503C[];
extern const void *const DNStartDino_tail_rodata_803D506C[];
extern const TrackKey DNStartDino_tail_rodata_803D5090[];
extern const void *const DNStartDino_tail_rodata_803D50C0[];
extern const TrackKey DNStartDino_tail_rodata_803D50E4[];
extern const void *const DNStartDino_tail_rodata_803D5104[];
extern const TrackKey DNStartDino_tail_rodata_803D5128[];
extern const void *const DNStartDino_tail_rodata_803D5150[];
extern const TrackKey DNStartDino_tail_rodata_803D5174[];
extern const void *const DNStartDino_tail_rodata_803D5194[];
extern const TrackKey DNStartDino_tail_rodata_803D51B8[];
extern const TrackKey DNStartDino_tail_rodata_803D51D0[];
extern const void *const DNStartDino_tail_rodata_803D51E8[];
extern const char lbl_803D520C[];
extern const char lbl_803D5228[];
extern const char lbl_803D5244[];
extern const char lbl_803D5260[];
extern const char lbl_803D527C[];
extern const char lbl_803D5298[];
extern const char lbl_803D52B4[];
extern const char lbl_803D52D0[];
extern const char lbl_803D52EC[];
extern const char lbl_803D5308[];
extern const char lbl_803D5324[];
extern const char lbl_803D533C[];
extern const void *const DNStartDino_tail_rodata_803D5350[];
extern const TrackKey DNStartDino_tail_rodata_803D53B8[];
extern const TrackKey DNStartDino_tail_rodata_803D53E0[];
extern const TrackKey DNStartDino_tail_rodata_803D5408[];
extern const void *const DNStartDino_tail_rodata_803D5430[];
extern const char lbl_803D5454[];
extern const char lbl_803D5470[];
extern const char lbl_803D548C[];
extern const char lbl_803D54A8[];
extern const char lbl_803D54C4[];
extern const char lbl_803D54E0[];
extern const char lbl_803D54FC[];
extern const char lbl_803D5518[];
extern const char lbl_803D5534[];
extern const char lbl_803D5550[];
extern const char lbl_803D556C[];
extern const char lbl_803D5584[];
extern const void *const DNStartDino_tail_rodata_803D5598[];
extern const TrackKey DNStartDino_tail_rodata_803D5600[];
extern const void *const DNStartDino_tail_rodata_803D56B0[];
extern const TrackKey DNStartDino_tail_rodata_803D56D4[];
extern const void *const DNStartDino_tail_rodata_803D5734[];
extern const TrackKey DNStartDino_tail_rodata_803D5758[];
extern const void *const DNStartDino_tail_rodata_803D57B8[];
extern const TrackKey DNStartDino_tail_rodata_803D57DC[];
extern const void *const DNStartDino_tail_rodata_803D583C[];
extern const char lbl_803D5860[];
extern const char lbl_803D5874[];
extern const char lbl_803D5888[];
extern const char lbl_803D589C[];
extern const void *const DNStartDino_tail_rodata_803D58B0[];
extern const char lbl_803D58D8[];
extern const char lbl_803D58E8[];
extern const char lbl_803D58F8[];
extern const char lbl_803D5908[];
extern const char lbl_803D5918[];
extern const char lbl_803D5928[];
extern const char lbl_803D5938[];
extern const char lbl_803D594C[];
extern const char lbl_803D5960[];
extern const char lbl_803D5970[];
extern const char lbl_803D5980[];
extern const char lbl_803D5990[];
extern const char lbl_803D59A4[];
extern const char lbl_803D59B4[];
extern const char lbl_803D59C4[];
extern const char lbl_803D59D4[];
extern const char lbl_803D59E4[];
extern const char lbl_803D59F4[];
extern const char lbl_803D5A04[];
extern const char lbl_803D5A14[];
extern const char lbl_803D5A24[];
extern const void *const lbl_803D5A34[];
extern const TrackKey DNStartDino_tail_rodata_803D5BB8[];
extern const TrackKey DNStartDino_tail_rodata_803D5C08[];
extern const TrackKey DNStartDino_tail_rodata_803D5C58[];
extern const TrackKey DNStartDino_tail_rodata_803D5CA8[];
extern const void *const DNStartDino_tail_rodata_803D5D20[];
extern const TrackKey DNStartDino_tail_rodata_803D5D44[];
extern const void *const DNStartDino_tail_rodata_803D5D64[];
extern const TrackKey DNStartDino_tail_rodata_803D5D88[];
extern const void *const DNStartDino_tail_rodata_803D5DA0[];
extern const char lbl_803D5DC4[];
extern const char lbl_803D5DD8[];
extern const char lbl_803D5DE4[];
extern const char lbl_803D5DF0[];
extern const void *const DNStartDino_tail_rodata_803D5DFC[];
extern const TrackKey DNStartDino_tail_rodata_803D5E24[];
extern const void *const DNStartDino_tail_rodata_803D5E54[];
extern const TrackKey DNStartDino_tail_rodata_803D5E78[];
extern const void *const DNStartDino_tail_rodata_803D5EA8[];
extern const TrackKey DNStartDino_tail_rodata_803D5ECC[];
extern const void *const DNStartDino_tail_rodata_803D5EFC[];
extern const TrackKey DNStartDino_tail_rodata_803D5F20[];
extern const void *const DNStartDino_tail_rodata_803D5F80[];
extern const TrackKey DNStartDino_tail_rodata_803D5FA4[];
extern const void *const DNStartDino_tail_rodata_803D5FF4[];
extern const TrackKey DNStartDino_tail_rodata_803D6018[];
extern const void *const DNStartDino_tail_rodata_803D6070[];
extern const TrackKey DNStartDino_tail_rodata_803D6094[];
extern const void *const DNStartDino_tail_rodata_803D60EC[];
extern const TrackKey DNStartDino_tail_rodata_803D6110[];
extern const void *const DNStartDino_tail_rodata_803D6170[];
extern const TrackKey DNStartDino_tail_rodata_803D6194[];
extern const TrackKey DNStartDino_tail_rodata_803D61EC[];
extern const void *const DNStartDino_tail_rodata_803D622C[];
extern const TrackKey DNStartDino_tail_rodata_803D6250[];
extern const void *const DNStartDino_tail_rodata_803D62B0[];
extern const TrackKey DNStartDino_tail_rodata_803D62D4[];
extern const void *const DNStartDino_tail_rodata_803D6304[];
extern const TrackKey DNStartDino_tail_rodata_803D6328[];
extern const void *const DNStartDino_tail_rodata_803D6358[];
extern const TrackKey DNStartDino_tail_rodata_803D637C[];
extern const TrackKey DNStartDino_tail_rodata_803D63AC[];
extern const void *const DNStartDino_tail_rodata_803D63DC[];
extern const TrackKey DNStartDino_tail_rodata_803D6400[];
extern const void *const DNStartDino_tail_rodata_803D6450[];
extern const TrackKey DNStartDino_tail_rodata_803D6474[];
extern const void *const DNStartDino_tail_rodata_803D6494[];
extern const char lbl_803D64B8[];
extern const char lbl_803D64CC[];
extern const char lbl_803D64E0[];
extern const char lbl_803D64F4[];
extern const char lbl_803D6508[];
extern const char lbl_803D651C[];
extern const char lbl_803D6530[];
extern const char lbl_803D6544[];
extern const char lbl_803D6558[];
extern const char lbl_803D656C[];
extern const char lbl_803D6580[];
extern const char lbl_803D6594[];
extern const char lbl_803D65A8[];
extern const char lbl_803D65BC[];
extern const char lbl_803D65D0[];
extern const char lbl_803D65E4[];
extern const char lbl_803D65F8[];
extern const char lbl_803D660C[];
extern const char lbl_803D6620[];
extern const char lbl_803D6634[];
extern const char lbl_803D6648[];
extern const char lbl_803D665C[];
extern const void *const DNStartDino_tail_rodata_803D6670[];
extern const char lbl_803D6728[];
extern const char lbl_803D6740[];
extern const char lbl_803D6758[];
extern const char lbl_803D6770[];
extern const void *const DNStartDino_tail_rodata_803D6788[];
extern const TrackKey DNStartDino_tail_rodata_803D6820[];
extern const void *const DNStartDino_tail_rodata_803D6850[];
extern const void *const DNStartDino_tail_rodata_803D68A4[];
extern const TrackKey DNStartDino_tail_rodata_803D68C8[];
extern const TrackKey DNStartDino_tail_rodata_803D68F8[];
extern const void *const DNStartDino_tail_rodata_803D6928[];
extern const TrackKey DNStartDino_tail_rodata_803D694C[];
extern const void *const DNStartDino_tail_rodata_803D69AC[];
extern const TrackKey DNStartDino_tail_rodata_803D69D0[];
extern const void *const DNStartDino_tail_rodata_803D6A00[];
extern const TrackKey DNStartDino_tail_rodata_803D6A24[];
extern const void *const DNStartDino_tail_rodata_803D6A54[];
extern const TrackKey DNStartDino_tail_rodata_803D6A78[];
extern const TrackKey DNStartDino_tail_rodata_803D6AA8[];
extern const void *const DNStartDino_tail_rodata_803D6AD8[];
extern const TrackKey DNStartDino_tail_rodata_803D6AFC[];
extern const void *const DNStartDino_tail_rodata_803D6B5C[];
extern const TrackKey DNStartDino_tail_rodata_803D6B80[];
extern const void *const DNStartDino_tail_rodata_803D6BA0[];
extern const char lbl_803D6BC4[];
extern const char lbl_803D6BD8[];
extern const char lbl_803D6BEC[];
extern const char lbl_803D6C00[];
extern const char lbl_803D6C14[];
extern const char lbl_803D6C28[];
extern const char lbl_803D6C3C[];
extern const char lbl_803D6C50[];
extern const char lbl_803D6C64[];
extern const char lbl_803D6C78[];
extern const char lbl_803D6C8C[];
extern const char lbl_803D6CA0[];
extern const void *const DNStartDino_tail_rodata_803D6CB4[];
extern const TrackKey DNStartDino_tail_rodata_803D6D8C[];
extern const void *const DNStartDino_tail_rodata_803D6DBC[];
extern const char lbl_803D6DE0[];
extern const char lbl_803D6DF8[];
extern const char lbl_803D6E10[];
extern const char lbl_803D6E28[];
extern const void *const DNStartDino_tail_rodata_803D6E40[];
extern const TrackKey DNStartDino_tail_rodata_803D6F18[];
extern const TrackKey DNStartDino_tail_rodata_803D7040[];
extern const TrackKey DNStartDino_tail_rodata_803D7168[];
extern const void *const DNStartDino_tail_rodata_803D7290[];
extern const TrackKey DNStartDino_tail_rodata_803D72B4[];
extern const void *const DNStartDino_tail_rodata_803D734C[];
extern const TrackKey DNStartDino_tail_rodata_803D7370[];
extern const void *const DNStartDino_tail_rodata_803D73E0[];
extern const TrackKey DNStartDino_tail_rodata_803D7404[];
extern const void *const DNStartDino_tail_rodata_803D7474[];
extern const TrackKey DNStartDino_tail_rodata_803D7498[];
extern const TrackKey DNStartDino_tail_rodata_803D74C8[];
extern const TrackKey DNStartDino_tail_rodata_803D74F8[];
extern const void *const DNStartDino_tail_rodata_803D7528[];
extern const TrackKey DNStartDino_tail_rodata_803D754C[];
extern const TrackKey DNStartDino_tail_rodata_803D757C[];
extern const void *const DNStartDino_tail_rodata_803D75AC[];
extern const TrackKey DNStartDino_tail_rodata_803D75D0[];
extern const void *const DNStartDino_tail_rodata_803D75F8[];
extern const TrackKey DNStartDino_tail_rodata_803D761C[];
extern const void *const DNStartDino_tail_rodata_803D7644[];
extern const char lbl_803D7668[];
extern const char lbl_803D767C[];
extern const char lbl_803D7690[];
extern const char lbl_803D76A4[];
extern const char lbl_803D76B8[];
extern const char lbl_803D76CC[];
extern const char lbl_803D76E0[];
extern const char lbl_803D76F4[];
extern const void *const DNStartDino_tail_rodata_803D7708[];
extern const TrackKey DNStartDino_tail_rodata_803D7750[];
extern const TrackKey DNStartDino_tail_rodata_803D7780[];
extern const void *const DNStartDino_tail_rodata_803D77B0[];
extern const TrackKey DNStartDino_tail_rodata_803D77D4[];
extern const void *const DNStartDino_tail_rodata_803D7804[];
extern const TrackKey DNStartDino_tail_rodata_803D7828[];
extern const TrackKey DNStartDino_tail_rodata_803D7858[];
extern const void *const DNStartDino_tail_rodata_803D7888[];
extern const TrackKey DNStartDino_tail_rodata_803D78AC[];
extern const void *const DNStartDino_tail_rodata_803D78DC[];
extern const TrackKey DNStartDino_tail_rodata_803D7900[];
extern const void *const DNStartDino_tail_rodata_803D7930[];
extern const TrackKey DNStartDino_tail_rodata_803D7954[];
extern const void *const DNStartDino_tail_rodata_803D7994[];
extern const TrackKey DNStartDino_tail_rodata_803D79B8[];
extern const void *const DNStartDino_tail_rodata_803D79E8[];
extern const TrackKey DNStartDino_tail_rodata_803D7A0C[];
extern const void *const DNStartDino_tail_rodata_803D7A3C[];
extern const TrackKey DNStartDino_tail_rodata_803D7A60[];
extern const void *const DNStartDino_tail_rodata_803D7A90[];
extern const TrackKey DNStartDino_tail_rodata_803D7AB4[];
extern const void *const DNStartDino_tail_rodata_803D7AE4[];
extern const TrackKey DNStartDino_tail_rodata_803D7B08[];
extern const void *const DNStartDino_tail_rodata_803D7B38[];
extern const TrackKey DNStartDino_tail_rodata_803D7B5C[];
extern const void *const DNStartDino_tail_rodata_803D7B8C[];
extern const TrackKey DNStartDino_tail_rodata_803D7BB0[];
extern const TrackKey DNStartDino_tail_rodata_803D7BE0[];
extern const TrackKey DNStartDino_tail_rodata_803D7C10[];
extern const void *const DNStartDino_tail_rodata_803D7C38[];
extern const TrackKey DNStartDino_tail_rodata_803D7C5C[];
extern const void *const DNStartDino_tail_rodata_803D7C8C[];
extern const TrackKey DNStartDino_tail_rodata_803D7CB0[];
extern const TrackKey DNStartDino_tail_rodata_803D7CD8[];
extern const void *const DNStartDino_tail_rodata_803D7D00[];
extern const TrackKey DNStartDino_tail_rodata_803D7D24[];
extern const TrackKey DNStartDino_tail_rodata_803D7D5C[];
extern const void *const DNStartDino_tail_rodata_803D7D84[];
extern const TrackKey DNStartDino_tail_rodata_803D7DA8[];
extern const void *const DNStartDino_tail_rodata_803D7DE0[];
extern const TrackKey DNStartDino_tail_rodata_803D7E04[];
extern const TrackKey DNStartDino_tail_rodata_803D7E34[];
extern const TrackKey DNStartDino_tail_rodata_803D7E64[];
extern const void *const DNStartDino_tail_rodata_803D7E8C[];
extern const TrackKey DNStartDino_tail_rodata_803D7EB0[];
extern const void *const DNStartDino_tail_rodata_803D7EF0[];
extern const TrackKey DNStartDino_tail_rodata_803D7F14[];
extern const void *const DNStartDino_tail_rodata_803D7F44[];
extern const TrackKey DNStartDino_tail_rodata_803D7F68[];
extern const void *const DNStartDino_tail_rodata_803D7F98[];
extern const TrackKey DNStartDino_tail_rodata_803D7FBC[];
extern const void *const DNStartDino_tail_rodata_803D7FEC[];
extern const TrackKey DNStartDino_tail_rodata_803D8010[];
extern const void *const DNStartDino_tail_rodata_803D8040[];
extern const TrackKey DNStartDino_tail_rodata_803D8064[];
extern const void *const DNStartDino_tail_rodata_803D809C[];
extern const TrackKey DNStartDino_tail_rodata_803D80C0[];
extern const void *const DNStartDino_tail_rodata_803D80F0[];
extern const char lbl_803D8114[];
extern const char lbl_803D8128[];
extern const char lbl_803D813C[];
extern const char lbl_803D8150[];
extern const char lbl_803D8164[];
extern const char lbl_803D8178[];
extern const char lbl_803D818C[];
extern const char lbl_803D81A0[];
extern const char lbl_803D81B4[];
extern const char lbl_803D81C8[];
extern const char lbl_803D81DC[];
extern const char lbl_803D81F0[];
extern const char lbl_803D8204[];
extern const char lbl_803D8218[];
extern const char lbl_803D822C[];
extern const char lbl_803D8240[];
extern const char lbl_803D8254[];
extern const char lbl_803D8268[];
extern const char lbl_803D827C[];
extern const char lbl_803D8290[];
extern const char lbl_803D82A4[];
extern const char lbl_803D82B8[];
extern const char lbl_803D82CC[];
extern const char lbl_803D82E0[];
extern const char lbl_803D82F4[];
extern const char lbl_803D8308[];
extern const void *const DNStartDino_tail_rodata_803D831C[];
extern const TrackKey DNStartDino_tail_rodata_803D83F4[];
extern const TrackKey DNStartDino_tail_rodata_803D8424[];
extern const TrackKey DNStartDino_tail_rodata_803D8454[];
extern const void *const DNStartDino_tail_rodata_803D8484[];
extern const TrackKey DNStartDino_tail_rodata_803D84A8[];
extern const void *const DNStartDino_tail_rodata_803D84D0[];
extern const TrackKey DNStartDino_tail_rodata_803D84F4[];
extern const TrackKey DNStartDino_tail_rodata_803D8544[];
extern const void *const DNStartDino_tail_rodata_803D858C[];
extern const TrackKey DNStartDino_tail_rodata_803D85B0[];
extern const void *const DNStartDino_tail_rodata_803D85E0[];
extern const TrackKey DNStartDino_tail_rodata_803D8604[];
extern const TrackKey DNStartDino_tail_rodata_803D864C[];
extern const void *const DNStartDino_tail_rodata_803D8694[];
extern const TrackKey DNStartDino_tail_rodata_803D86B8[];
extern const void *const DNStartDino_tail_rodata_803D86F0[];
extern const TrackKey DNStartDino_tail_rodata_803D8714[];
extern const TrackKey DNStartDino_tail_rodata_803D8774[];
extern const TrackKey DNStartDino_tail_rodata_803D87D4[];
extern const void *const DNStartDino_tail_rodata_803D8834[];
extern const TrackKey DNStartDino_tail_rodata_803D8858[];
extern const void *const DNStartDino_tail_rodata_803D88E0[];
extern const char lbl_803D8904[];
extern const char lbl_803D8918[];
extern const char lbl_803D892C[];
extern const char lbl_803D8940[];
extern const char lbl_803D8954[];
extern const char lbl_803D8968[];
extern const char lbl_803D897C[];
extern const char lbl_803D8990[];
extern const void *const DNStartDino_tail_rodata_803D89A4[];
extern const TrackKey DNStartDino_tail_rodata_803D89EC[];
extern const TrackKey DNStartDino_tail_rodata_803D8A1C[];
extern const void *const DNStartDino_tail_rodata_803D8A4C[];
extern const TrackKey DNStartDino_tail_rodata_803D8A70[];
extern const void *const DNStartDino_tail_rodata_803D8A98[];
extern const TrackKey DNStartDino_tail_rodata_803D8ABC[];
extern const void *const DNStartDino_tail_rodata_803D8B04[];
extern const TrackKey DNStartDino_tail_rodata_803D8B28[];
extern const void *const DNStartDino_tail_rodata_803D8B58[];
extern const TrackKey DNStartDino_tail_rodata_803D8B7C[];
extern const void *const DNStartDino_tail_rodata_803D8BC4[];
extern const TrackKey DNStartDino_tail_rodata_803D8BE8[];
extern const void *const DNStartDino_tail_rodata_803D8C20[];
extern const TrackKey DNStartDino_tail_rodata_803D8C44[];
extern const TrackKey DNStartDino_tail_rodata_803D8C9C[];
extern const TrackKey DNStartDino_tail_rodata_803D8CEC[];
extern const void *const DNStartDino_tail_rodata_803D8D3C[];
extern const TrackKey DNStartDino_tail_rodata_803D8D60[];
extern const void *const DNStartDino_tail_rodata_803D8DE0[];
extern const char lbl_803D8E04[];
extern const char lbl_803D8E18[];
extern const char lbl_803D8E2C[];
extern const char lbl_803D8E40[];
extern const char lbl_803D8E54[];
extern const char lbl_803D8E68[];
extern const char lbl_803D8E7C[];
extern const char lbl_803D8E90[];
extern const void *const DNStartDino_tail_rodata_803D8EA4[];
extern const TrackKey DNStartDino_tail_rodata_803D8EEC[];
extern const void *const DNStartDino_tail_rodata_803D8F04[];
extern const char lbl_803D8F28[];
extern const char lbl_803D8F34[];
extern const char lbl_803D8F44[];
extern const char lbl_803D8F54[];
extern const void *const DNStartDino_tail_rodata_803D8F64[];
extern const TrackKey DNStartDino_tail_rodata_803D8F8C[];
extern const void *const DNStartDino_tail_rodata_803D8FAC[];
extern const TrackKey DNStartDino_tail_rodata_803D8FD0[];
extern const void *const DNStartDino_tail_rodata_803D8FF0[];
extern const TrackKey DNStartDino_tail_rodata_803D9014[];
extern const void *const DNStartDino_tail_rodata_803D9034[];
extern const TrackKey DNStartDino_tail_rodata_803D9058[];
extern const void *const DNStartDino_tail_rodata_803D9078[];
extern const TrackKey DNStartDino_tail_rodata_803D909C[];
extern const void *const DNStartDino_tail_rodata_803D90BC[];
extern const TrackKey DNStartDino_tail_rodata_803D90E0[];
extern const void *const DNStartDino_tail_rodata_803D9100[];
extern const TrackKey DNStartDino_tail_rodata_803D9124[];
extern const void *const DNStartDino_tail_rodata_803D9144[];
extern const TrackKey DNStartDino_tail_rodata_803D9168[];
extern const void *const DNStartDino_tail_rodata_803D9188[];
extern const char lbl_803D91AC[];
extern const char lbl_803D91C4[];
extern const char lbl_803D91DC[];
extern const char lbl_803D91F4[];
extern const char lbl_803D920C[];
extern const char lbl_803D9224[];
extern const char lbl_803D923C[];
extern const char lbl_803D9254[];
extern const void *const DNStartDino_tail_rodata_803D926C[];
extern const TrackKey DNStartDino_tail_rodata_803D92B4[];
extern const TrackKey DNStartDino_tail_rodata_803D92F4[];
extern const void *const DNStartDino_tail_rodata_803D9334[];
extern const TrackKey DNStartDino_tail_rodata_803D9358[];
extern const void *const DNStartDino_tail_rodata_803D93D0[];
extern const TrackKey DNStartDino_tail_rodata_803D93F4[];
extern const TrackKey DNStartDino_tail_rodata_803D945C[];
extern const void *const DNStartDino_tail_rodata_803D9494[];
extern const TrackKey DNStartDino_tail_rodata_803D94B8[];
extern const TrackKey DNStartDino_tail_rodata_803D9528[];
extern const void *const DNStartDino_tail_rodata_803D9578[];
extern const TrackKey DNStartDino_tail_rodata_803D959C[];
extern const void *const DNStartDino_tail_rodata_803D9604[];
extern const TrackKey DNStartDino_tail_rodata_803D9628[];
extern const void *const DNStartDino_tail_rodata_803D9690[];
extern const TrackKey DNStartDino_tail_rodata_803D96B4[];
extern const void *const DNStartDino_tail_rodata_803D9704[];
extern const TrackKey DNStartDino_tail_rodata_803D9728[];
extern const void *const DNStartDino_tail_rodata_803D9778[];
extern const TrackKey DNStartDino_tail_rodata_803D979C[];
extern const void *const DNStartDino_tail_rodata_803D97DC[];
extern const char lbl_803D9800[];
extern const char lbl_803D9814[];
extern const char lbl_803D9828[];
extern const char lbl_803D983C[];
extern const char lbl_803D9850[];
extern const char lbl_803D9864[];
extern const char lbl_803D9878[];
extern const char lbl_803D988C[];
extern const char lbl_803D98A0[];
extern const void *const DNStartDino_tail_rodata_803D98B4[];
extern const TrackKey DNStartDino_tail_rodata_803D9904[];
extern const void *const DNStartDino_tail_rodata_803D9944[];
extern const TrackKey DNStartDino_tail_rodata_803D9968[];
extern const void *const DNStartDino_tail_rodata_803D99A0[];
extern const TrackKey DNStartDino_tail_rodata_803D99C4[];
extern const TrackKey DNStartDino_tail_rodata_803D9A1C[];
extern const void *const DNStartDino_tail_rodata_803D9A54[];
extern const TrackKey DNStartDino_tail_rodata_803D9A78[];
extern const void *const DNStartDino_tail_rodata_803D9AC0[];
extern const TrackKey DNStartDino_tail_rodata_803D9AE4[];
extern const void *const DNStartDino_tail_rodata_803D9B34[];
extern const TrackKey DNStartDino_tail_rodata_803D9B58[];
extern const void *const DNStartDino_tail_rodata_803D9BA8[];
extern const char lbl_803D9BCC[];
extern const char lbl_803D9BE0[];
extern const char lbl_803D9BF4[];
extern const char lbl_803D9C08[];
extern const char lbl_803D9C1C[];
extern const char lbl_803D9C30[];
extern const void *const DNStartDino_tail_rodata_803D9C44[];
extern const TrackKey DNStartDino_tail_rodata_803D9C7C[];
extern const void *const DNStartDino_tail_rodata_803D9C9C[];
extern const TrackKey DNStartDino_tail_rodata_803D9CC0[];
extern const void *const DNStartDino_tail_rodata_803D9CE0[];
extern const TrackKey DNStartDino_tail_rodata_803D9D04[];
extern const void *const DNStartDino_tail_rodata_803D9D24[];
extern const TrackKey DNStartDino_tail_rodata_803D9D48[];
extern const void *const DNStartDino_tail_rodata_803D9D68[];
extern const TrackKey DNStartDino_tail_rodata_803D9D8C[];
extern const void *const DNStartDino_tail_rodata_803D9DAC[];
extern const TrackKey DNStartDino_tail_rodata_803D9DD0[];
extern const void *const DNStartDino_tail_rodata_803D9DF0[];
extern const char lbl_803D9E14[];
extern const char lbl_803D9E2C[];
extern const char lbl_803D9E44[];
extern const char lbl_803D9E5C[];
extern const char lbl_803D9E74[];
extern const char lbl_803D9E8C[];
extern const char lbl_803D9EA4[];
extern const char lbl_803D9EBC[];
extern const void *const DNStartDino_tail_rodata_803D9ED4[];
extern const char lbl_803D9F1C[];
extern const char lbl_803D9F30[];
extern const char lbl_803D9F40[];
extern const char lbl_803D9F54[];
extern const char lbl_803D9F64[];
extern const char lbl_803D9F78[];
extern const char lbl_803D9F88[];
extern const char lbl_803D9F98[];
extern const char lbl_803D9FA8[];
extern const char lbl_803D9FB8[];
extern const void *const lbl_803D9FC8[];
extern const char lbl_803DA09C[];
extern const char lbl_803DA0AC[];
extern const void *const lbl_803DA0BC[];
extern const void *const lbl_803DA0CC[];
extern const char lbl_803DA0EC[];
extern const void *const lbl_803DA100[];
extern const float DNStartDino_tail_rodata_803DA120[];
extern const float lbl_803DA12C[];
extern const float lbl_803DA13C[];
extern const char lbl_806DB500[];

extern const unsigned int DNStartDino_tail_rodata_803D0DB0[258] = {0x3F800000, 0x3F333333, 0x3F666666, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42855556, 0x447A0000, 0x42855556, 0x44FA0000, 0x42855556, 0x453B8000, 0x42855556, 0x457A0000, 0x42855556, 0x459C4000, 0x42855556, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x43FA0000, 0x42A6AAAB, 0x447A0000, 0x42A6AAAB, 0x44FA0000, 0x42A6AAAB, 0x453B8000, 0x42A6AAAB, 0x457A0000, 0x42A6AAAB, 0x459C4000, 0x42A6AAAB, 0x00000000, 0x00000000, 0x00000000};
extern const unsigned int DNStartDino_tail_rodata_803D11B8[9] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D11DC[6] = { { 0, 0, 0.0f }, { 60, 0, -209.85f }, { 120, 0, 0.0f }, { 180, 0, 227.01f }, { 240, 0, 1.87f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D120C[6] = { { 0, 0, 0.0f }, { 60, 0, 62.72f }, { 120, 0, 0.0f }, { 180, 0, 62.72f }, { 240, 0, 0.52f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D123C[9] = {DNStartDino_tail_rodata_803D11DC, DNStartDino_tail_rodata_803D120C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1260[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D12A0[12] = { { 0, 0, 0.74f }, { 17, 0, 0.68f }, { 32, 0, 0.53f }, { 92, 0, -0.54f }, { 106, 0, -0.68f }, { 120, 0, -0.72f }, { 134, 0, -0.66f }, { 146, 0, -0.54f }, { 213, 0, 0.55f }, { 226, 0, 0.68f }, { 240, 0, 0.74f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1300[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1260, (const void *)0x00000000, DNStartDino_tail_rodata_803D12A0};
extern const TrackKey DNStartDino_tail_rodata_803D1324[8] = { { 0, 0, 1.0f }, { 10, 0, 0.99f }, { 99, 0, 0.82f }, { 120, 0, 0.8f }, { 140, 0, 0.82f }, { 222, 0, 0.98f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D1364[12] = { { 0, 0, -0.75f }, { 17, 0, -0.69f }, { 32, 0, -0.53f }, { 92, 0, 0.54f }, { 106, 0, 0.68f }, { 120, 0, 0.73f }, { 134, 0, 0.67f }, { 146, 0, 0.54f }, { 213, 0, -0.56f }, { 226, 0, -0.69f }, { 240, 0, -0.75f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D13C4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1324, (const void *)0x00000000, DNStartDino_tail_rodata_803D1364};
extern const TrackKey DNStartDino_tail_rodata_803D13E8[12] = { { 0, 0, -25.0f }, { 12, 0, -23.0f }, { 20, 0, -17.0f }, { 40, 0, 17.0f }, { 48, 0, 23.0f }, { 60, 0, 25.0f }, { 72, 0, 23.0f }, { 80, 0, 17.0f }, { 100, 0, -17.0f }, { 108, 0, -23.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1448[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D13E8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D146C[0x18] = "YIA_booB_a_boo_joint";
extern const char lbl_803D1484[0x18] = "YIA_booB_a_ef_a_joint";
extern const char lbl_803D149C[0x18] = "YIA_booB_a_ef_b_joint";
extern const char lbl_803D14B4[0x18] = "YIA_booB_a_ga_a_joint";
extern const void *const DNStartDino_tail_rodata_803D14CC[10] = {lbl_803D146C, DNStartDino_tail_rodata_803D123C, lbl_803D1484, DNStartDino_tail_rodata_803D1300, lbl_803D149C, DNStartDino_tail_rodata_803D13C4, lbl_803D14B4, DNStartDino_tail_rodata_803D1448, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D14F4[0x14] = "YIA_booB_a_ga_joint";
extern const char lbl_803D1508[0x1C] = "YIA_booB_a_ga_nullA_joint";
extern const char lbl_803D1524[0x1C] = "YIA_booB_a_ga_nullB_joint";
extern const char lbl_803D1540[0x1C] = "YIA_booB_a_ga_nullC_joint";
extern const char lbl_803D155C[0x1C] = "YIA_booB_a_ga_nullD_joint";
extern const char lbl_803D1578[0x1C] = "YIA_booB_a_ga_nullE_joint";
extern const void *const DNStartDino_tail_rodata_803D1594[7] = {lbl_803D14F4, lbl_803D1508, lbl_803D1524, lbl_803D1540, lbl_803D155C, lbl_803D1578, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D15B0[4] = {lbl_803D14F4, DNStartDino_tail_rodata_803D1594, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D15C0[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D15D8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D15C0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D15FC[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1614[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D15FC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D1638[0x18] = "YIA_booB_b_t_a_joint";
extern const char lbl_803D1650[0x18] = "YIA_booB_b_t_b_joint";
extern const char lbl_803D1668[0x18] = "YIA_booB_b_t_c_joint";
extern const char lbl_803D1680[0x18] = "YIA_booB_b_t_d_joint";
extern const char lbl_803D1698[0x18] = "YIA_booB_b_t_e_joint";
extern const char lbl_803D16B0[0x18] = "YIA_booB_b_t_f_joint";
extern const char lbl_803D16C8[0x14] = "YIA_booB_b_t_joint";
extern const char lbl_803D16DC[0x18] = "YIA_booB_b_ef_a_joint";
extern const char lbl_803D16F4[0x18] = "YIA_booB_b_ef_b_joint";
extern const char lbl_803D170C[0x18] = "YIA_booB_b_ga_a_joint";
extern const void *const DNStartDino_tail_rodata_803D1724[22] = {lbl_803D1638, DNStartDino_tail_rodata_803D15D8, lbl_803D1650, DNStartDino_tail_rodata_803D15D8, lbl_803D1668, DNStartDino_tail_rodata_803D15D8, lbl_803D1680, DNStartDino_tail_rodata_803D15D8, lbl_803D1698, DNStartDino_tail_rodata_803D15D8, lbl_803D16B0, DNStartDino_tail_rodata_803D15D8, lbl_803D16C8, DNStartDino_tail_rodata_803D1614, lbl_803D16DC, DNStartDino_tail_rodata_803D1300, lbl_803D16F4, DNStartDino_tail_rodata_803D13C4, lbl_803D170C, DNStartDino_tail_rodata_803D1448, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D177C[0x14] = "YIA_booB_b_ga_joint";
extern const char lbl_803D1790[0x1C] = "YIA_booB_b_ga_nullA_joint";
extern const char lbl_803D17AC[0x1C] = "YIA_booB_b_ga_nullB_joint";
extern const char lbl_803D17C8[0x1C] = "YIA_booB_b_ga_nullC_joint";
extern const char lbl_803D17E4[0x1C] = "YIA_booB_b_ga_nullD_joint";
extern const char lbl_803D1800[0x1C] = "YIA_booB_b_ga_nullE_joint";
extern const char lbl_803D181C[0x1C] = "YIA_booB_b_ga_nullF_joint";
extern const char lbl_803D1838[0x1C] = "YIA_booB_b_ga_nullG_joint";
extern const void *const DNStartDino_tail_rodata_803D1854[9] = {lbl_803D177C, lbl_803D1790, lbl_803D17AC, lbl_803D17C8, lbl_803D17E4, lbl_803D1800, lbl_803D181C, lbl_803D1838, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D1878[4] = {lbl_803D177C, DNStartDino_tail_rodata_803D1854, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1888[8] = { { 0, 0, 1.0f }, { 10, 0, 1.01f }, { 99, 0, 1.16f }, { 120, 0, 1.18f }, { 140, 0, 1.16f }, { 222, 0, 1.02f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D18C8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1888, (const void *)0x00000000, DNStartDino_tail_rodata_803D12A0};
extern const char lbl_803D18EC[0x18] = "YIA_booB_c_boo_joint";
extern const char lbl_803D1904[0x18] = "YIA_booB_c_t_a_joint";
extern const char lbl_803D191C[0x18] = "YIA_booB_c_t_b_joint";
extern const char lbl_803D1934[0x18] = "YIA_booB_c_t_c_joint";
extern const char lbl_803D194C[0x18] = "YIA_booB_c_t_d_joint";
extern const char lbl_803D1964[0x18] = "YIA_booB_c_t_e_joint";
extern const char lbl_803D197C[0x18] = "YIA_booB_c_t_f_joint";
extern const char lbl_803D1994[0x14] = "YIA_booB_c_t_joint";
extern const char lbl_803D19A8[0x18] = "YIA_booB_c_ef_a_joint";
extern const char lbl_803D19C0[0x18] = "YIA_booB_c_ef_b_joint";
extern const char lbl_803D19D8[0x18] = "YIA_booB_c_ga_a_joint";
extern const void *const DNStartDino_tail_rodata_803D19F0[24] = {lbl_803D18EC, DNStartDino_tail_rodata_803D123C, lbl_803D1904, DNStartDino_tail_rodata_803D15D8, lbl_803D191C, DNStartDino_tail_rodata_803D15D8, lbl_803D1934, DNStartDino_tail_rodata_803D15D8, lbl_803D194C, DNStartDino_tail_rodata_803D15D8, lbl_803D1964, DNStartDino_tail_rodata_803D15D8, lbl_803D197C, DNStartDino_tail_rodata_803D15D8, lbl_803D1994, DNStartDino_tail_rodata_803D1614, lbl_803D19A8, DNStartDino_tail_rodata_803D1300, lbl_803D19C0, DNStartDino_tail_rodata_803D18C8, lbl_803D19D8, DNStartDino_tail_rodata_803D1448, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D1A50[0x14] = "YIA_booB_c_ga_joint";
extern const char lbl_803D1A64[0x1C] = "YIA_booB_c_ga_nullA_joint";
extern const char lbl_803D1A80[0x1C] = "YIA_booB_c_ga_nullB_joint";
extern const char lbl_803D1A9C[0x1C] = "YIA_booB_c_ga_nullC_joint";
extern const char lbl_803D1AB8[0x1C] = "YIA_booB_c_ga_nullD_joint";
extern const char lbl_803D1AD4[0x1C] = "YIA_booB_c_ga_nullE_joint";
extern const char lbl_803D1AF0[0x1C] = "YIA_booB_c_ga_nullF_joint";
extern const char lbl_803D1B0C[0x1C] = "YIA_booB_c_ga_nullG_joint";
extern const char lbl_803D1B28[0x1C] = "YIA_booB_c_ga_nullH_joint";
extern const char lbl_803D1B44[0x1C] = "YIA_booB_c_ga_nullI_joint";
extern const char lbl_803D1B60[0x1C] = "YIA_booB_c_ga_nullJ_joint";
extern const char lbl_803D1B7C[0x1C] = "YIA_booB_c_ga_nullK_joint";
extern const void *const DNStartDino_tail_rodata_803D1B98[13] = {lbl_803D1A50, lbl_803D1A64, lbl_803D1A80, lbl_803D1A9C, lbl_803D1AB8, lbl_803D1AD4, lbl_803D1AF0, lbl_803D1B0C, lbl_803D1B28, lbl_803D1B44, lbl_803D1B60, lbl_803D1B7C, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D1BCC[4] = {lbl_803D1A50, DNStartDino_tail_rodata_803D1B98, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1BDC[3] = { { 0, 0, 50.0f }, { 360, 0, -670.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1BF4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1BDC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1C18[3] = { { 0, 0, 60.0f }, { 360, 0, 780.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1C30[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1C18, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1C54[3] = { { 0, 0, 0.0f }, { 240, 0, -360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1C6C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1C54, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1C90[3] = { { 0, 0, 0.0f }, { 240, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1CA8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1C90, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1CCC[4] = { { 0, 0, -15.0f }, { 120, 0, 15.0f }, { 240, 0, -15.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D1CEC[6] = { { 0, 0, 181.4f }, { 60, 0, 160.0f }, { 120, 0, 181.4f }, { 180, 0, 160.0f }, { 240, 0, 181.4f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1D1C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1CCC, (const void *)0x00000000, DNStartDino_tail_rodata_803D1CEC, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D1D40[4] = { { 0, 0, 15.0f }, { 120, 0, -15.0f }, { 240, 0, 15.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D1D60[6] = { { 0, 0, 112.81f }, { 60, 0, 105.0f }, { 120, 0, 112.81f }, { 180, 0, 105.0f }, { 240, 0, 112.81f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1D90[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1D40, (const void *)0x00000000, DNStartDino_tail_rodata_803D1D60, (const void *)0x00000000};
extern const char lbl_803D1DB4[0x14] = "YIA_cake_a_joint";
extern const char lbl_803D1DC8[0x14] = "YIA_cake_b_joint";
extern const char lbl_803D1DDC[0x14] = "YIA_cake_c_joint";
extern const char lbl_803D1DF0[0x14] = "YIA_cake_d_joint";
extern const char lbl_803D1E04[0x14] = "YIA_cake_e_joint";
extern const char lbl_803D1E18[0x14] = "YIA_cake_f_joint";
extern const char lbl_803D1E2C[0x14] = "YIA_cake_g_joint";
extern const char lbl_803D1E40[0x14] = "YIA_cake_h_joint";
extern const char lbl_803D1E54[0x14] = "YIA_cake_i_joint";
extern const void *const DNStartDino_tail_rodata_803D1E68[20] = {lbl_803D1DB4, DNStartDino_tail_rodata_803D1BF4, lbl_803D1DC8, DNStartDino_tail_rodata_803D1C30, lbl_803D1DDC, DNStartDino_tail_rodata_803D1C6C, lbl_803D1DF0, DNStartDino_tail_rodata_803D1CA8, lbl_803D1E04, DNStartDino_tail_rodata_803D1D1C, lbl_803D1E18, DNStartDino_tail_rodata_803D1D90, lbl_803D1E2C, DNStartDino_tail_rodata_803D1C6C, lbl_803D1E40, DNStartDino_tail_rodata_803D1CA8, lbl_803D1E54, DNStartDino_tail_rodata_803D1CA8, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D1EB8[12] = { { 0, 0, 10.0f }, { 40, 0, -10.0f }, { 45, 0, -8.0f }, { 50, 0, -10.0f }, { 55, 0, -9.0f }, { 60, 0, -10.0f }, { 100, 0, 10.0f }, { 105, 0, 8.0f }, { 110, 0, 10.0f }, { 115, 0, 9.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1F18[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1EB8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D1F3C[0x14] = "YIA_cakeB_a_joint";
extern const void *const DNStartDino_tail_rodata_803D1F50[4] = {lbl_803D1F3C, DNStartDino_tail_rodata_803D1F18, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D1F60[0x14] = "YIA_cakeB_b_joint";
extern const void *const DNStartDino_tail_rodata_803D1F74[4] = {lbl_803D1F60, DNStartDino_tail_rodata_803D1F18, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D1F84[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 1.18f }, { 38, 0, 1.0f }, { 43, 0, 1.1f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D1FBC[7] = { { 0, 0, 1.0f }, { 18, 0, 1.0f }, { 33, 0, 0.72f }, { 38, 0, 1.0f }, { 43, 0, 0.83f }, { 48, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D1FF4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D1F84, DNStartDino_tail_rodata_803D1FBC, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2018[6] = { { 0, 0, 1.0f }, { 15, 0, 1.18f }, { 20, 0, 1.0f }, { 25, 0, 1.1f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D2048[6] = { { 0, 0, 1.0f }, { 15, 0, 0.72f }, { 20, 0, 1.0f }, { 25, 0, 0.83f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2078[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2018, DNStartDino_tail_rodata_803D2048, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D209C[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 1.18f }, { 61, 0, 1.0f }, { 66, 0, 1.1f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D20D4[7] = { { 0, 0, 1.0f }, { 41, 0, 1.0f }, { 56, 0, 0.72f }, { 61, 0, 1.0f }, { 66, 0, 0.83f }, { 71, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D210C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D209C, DNStartDino_tail_rodata_803D20D4, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2130[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 1.18f }, { 106, 0, 1.0f }, { 111, 0, 1.1f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D2168[7] = { { 0, 0, 1.0f }, { 86, 0, 1.0f }, { 101, 0, 0.72f }, { 106, 0, 1.0f }, { 111, 0, 0.83f }, { 116, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D21A0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2130, DNStartDino_tail_rodata_803D2168, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D21C4[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 1.18f }, { 29, 0, 1.0f }, { 34, 0, 1.1f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D21FC[7] = { { 0, 0, 1.0f }, { 9, 0, 1.0f }, { 24, 0, 0.72f }, { 29, 0, 1.0f }, { 34, 0, 0.83f }, { 39, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2234[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D21C4, DNStartDino_tail_rodata_803D21FC, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2258[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 1.18f }, { 57, 0, 1.0f }, { 62, 0, 1.1f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D2290[7] = { { 0, 0, 1.0f }, { 37, 0, 1.0f }, { 52, 0, 0.72f }, { 57, 0, 1.0f }, { 62, 0, 0.83f }, { 67, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D22C8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2258, DNStartDino_tail_rodata_803D2290, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D22EC[8] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 27, 0, 0.82f }, { 32, 0, 0.96f }, { 40, 0, 1.0f }, { 41, 0, 0.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D232C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D22EC, DNStartDino_tail_rodata_803D22EC, DNStartDino_tail_rodata_803D22EC};
extern const TrackKey DNStartDino_tail_rodata_803D2350[15] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.08f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 0.99f }, { 97, 0, 1.01f }, { 104, 0, 0.99f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D23C8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2350, DNStartDino_tail_rodata_803D2350, DNStartDino_tail_rodata_803D2350};
extern const TrackKey DNStartDino_tail_rodata_803D23EC[7] = { { 0, 0, 1.0f }, { 10, 0, 1.48f }, { 16, 0, 1.7f }, { 20, 0, 0.63f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D2424[7] = { { 0, 0, 1.0f }, { 10, 0, 0.82f }, { 16, 0, 0.77f }, { 20, 0, 1.26f }, { 23, 0, 1.0f }, { 120, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D245C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D23EC, DNStartDino_tail_rodata_803D2424, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2480[8] = { { 0, 0, 60.0f }, { 20, 0, 60.0f }, { 23, 0, 114.74f }, { 25, 0, 132.14f }, { 29, 0, 138.3f }, { 110, 0, 138.3f }, { 120, 0, 60.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D24C0[8] = { { 0, 0, 0.0f }, { 20, 0, 0.0f }, { 23, 0, 0.0f }, { 25, 0, -14.73f }, { 29, 0, -18.72f }, { 110, 0, -18.72f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2500[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D2480, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D24C0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D2524[0x18] = "YIA_egg_a_mizu_joint";
extern const char lbl_803D253C[0x14] = "YIA_egg_a_ore_joint";
extern const char lbl_803D2550[0x14] = "YIA_egg_a_ki_joint";
extern const char lbl_803D2564[0x18] = "YIA_egg_a_pink_joint";
extern const char lbl_803D257C[0x14] = "YIA_egg_a_aka_joint";
extern const char lbl_803D2590[0x14] = "YIA_egg_a_gre_joint";
extern const char lbl_803D25A4[0x14] = "YIA_egg_a_ao_joint";
extern const char lbl_803D25B8[0x18] = "YIA_egg_a_ya_star_joint";
extern const char lbl_803D25D0[0x1C] = "YIA_egg_a_ya_yoshi_joint";
extern const char lbl_803D25EC[0x18] = "YIA_egg_a_ya_egg_joint";
extern const char lbl_803D2604[0x18] = "YIA_egg_a_ya_ao_s_joint";
extern const char lbl_803D261C[0x18] = "YIA_egg_a_yb_star_joint";
extern const char lbl_803D2634[0x1C] = "YIA_egg_a_yb_yoshi_joint";
extern const char lbl_803D2650[0x18] = "YIA_egg_a_yb_egg_joint";
extern const char lbl_803D2668[0x1C] = "YIA_egg_a_yb_egg_s_joint";
extern const char lbl_803D2684[0x18] = "YIA_egg_a_yc_star_joint";
extern const char lbl_803D269C[0x1C] = "YIA_egg_a_yc_yoshi_joint";
extern const char lbl_803D26B8[0x18] = "YIA_egg_a_yc_egg_joint";
extern const char lbl_803D26D0[0x18] = "YIA_egg_a_yc_s_joint";
extern const char lbl_803D26E8[0x18] = "YIA_egg_a_yd_star_joint";
extern const char lbl_803D2700[0x1C] = "YIA_egg_a_yd_yoshi_joint";
extern const char lbl_803D271C[0x18] = "YIA_egg_a_yd_egg_joint";
extern const char lbl_803D2734[0x1C] = "YIA_egg_a_yd_egg_s_joint";
extern const void *const DNStartDino_tail_rodata_803D2750[48] = {lbl_803D2524, DNStartDino_tail_rodata_803D1FF4, lbl_803D253C, DNStartDino_tail_rodata_803D2078, lbl_803D2550, DNStartDino_tail_rodata_803D2078, lbl_803D2564, DNStartDino_tail_rodata_803D210C, lbl_803D257C, DNStartDino_tail_rodata_803D21A0, lbl_803D2590, DNStartDino_tail_rodata_803D2234, lbl_803D25A4, DNStartDino_tail_rodata_803D22C8, lbl_803D25B8, DNStartDino_tail_rodata_803D232C, lbl_803D25D0, DNStartDino_tail_rodata_803D23C8, lbl_803D25EC, DNStartDino_tail_rodata_803D245C, lbl_803D2604, DNStartDino_tail_rodata_803D2500, lbl_803D261C, DNStartDino_tail_rodata_803D232C, lbl_803D2634, DNStartDino_tail_rodata_803D23C8, lbl_803D2650, DNStartDino_tail_rodata_803D245C, lbl_803D2668, DNStartDino_tail_rodata_803D2500, lbl_803D2684, DNStartDino_tail_rodata_803D232C, lbl_803D269C, DNStartDino_tail_rodata_803D23C8, lbl_803D26B8, DNStartDino_tail_rodata_803D245C, lbl_803D26D0, DNStartDino_tail_rodata_803D2500, lbl_803D26E8, DNStartDino_tail_rodata_803D232C, lbl_803D2700, DNStartDino_tail_rodata_803D23C8, lbl_803D271C, DNStartDino_tail_rodata_803D245C, lbl_803D2734, DNStartDino_tail_rodata_803D2500, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D2810[13] = { { 0, 0, 0.0f }, { 18, 0, 0.0f }, { 34, 0, 1.1f }, { 39, 0, 0.91f }, { 45, 0, 1.06f }, { 52, 0, 0.95f }, { 60, 0, 1.05f }, { 68, 0, 0.97f }, { 78, 0, 1.02f }, { 88, 0, 1.0f }, { 110, 0, 1.0f }, { 120, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2878[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2810, DNStartDino_tail_rodata_803D2810, DNStartDino_tail_rodata_803D2810};
extern const char lbl_803D289C[0x18] = "YIA_egg_b_mizu_joint";
extern const char lbl_803D28B4[0x14] = "YIA_egg_b_ore_joint";
extern const char lbl_803D28C8[0x14] = "YIA_egg_b_ki_joint";
extern const char lbl_803D28DC[0x18] = "YIA_egg_b_pink_joint";
extern const char lbl_803D28F4[0x14] = "YIA_egg_b_aka_joint";
extern const char lbl_803D2908[0x14] = "YIA_egg_b_gre_joint";
extern const char lbl_803D291C[0x14] = "YIA_egg_b_ao_joint";
extern const char lbl_803D2930[0x18] = "YIA_egg_b_la_star_joint";
extern const char lbl_803D2948[0x1C] = "YIA_egg_b_la_luigi_joint";
extern const char lbl_803D2964[0x1C] = "YIA_egg_b_la_egg_a_joint";
extern const char lbl_803D2980[0x1C] = "YIA_egg_b_la_egg_b_joint";
extern const char lbl_803D299C[0x18] = "YIA_egg_b_lb_star_joint";
extern const char lbl_803D29B4[0x1C] = "YIA_egg_b_lb_luigi_joint";
extern const char lbl_803D29D0[0x1C] = "YIA_egg_b_lb_egg_a_joint";
extern const char lbl_803D29EC[0x1C] = "YIA_egg_b_lb_egg_b_joint";
extern const char lbl_803D2A08[0x18] = "YIA_egg_b_lc_star_joint";
extern const char lbl_803D2A20[0x1C] = "YIA_egg_b_lc_luigi_joint";
extern const char lbl_803D2A3C[0x1C] = "YIA_egg_b_lc_egg_a_joint";
extern const char lbl_803D2A58[0x1C] = "YIA_egg_b_lc_egg_b_joint";
extern const char lbl_803D2A74[0x18] = "YIA_egg_b_ma_star_joint";
extern const char lbl_803D2A8C[0x1C] = "YIA_egg_b_ma_mario_joint";
extern const char lbl_803D2AA8[0x1C] = "YIA_egg_b_ma_egg_a_joint";
extern const char lbl_803D2AC4[0x1C] = "YIA_egg_b_ma_egg_b_joint";
extern const char lbl_803D2AE0[0x18] = "YIA_egg_b_mb_star_joint";
extern const char lbl_803D2AF8[0x1C] = "YIA_egg_b_mb_mario_joint";
extern const char lbl_803D2B14[0x1C] = "YIA_egg_b_mb_egg_a_joint";
extern const char lbl_803D2B30[0x1C] = "YIA_egg_b_mb_egg_b_joint";
extern const char lbl_803D2B4C[0x18] = "YIA_egg_b_mc_star_joint";
extern const char lbl_803D2B64[0x1C] = "YIA_egg_b_mc_mario_joint";
extern const char lbl_803D2B80[0x1C] = "YIA_egg_b_mc_egg_a_joint";
extern const char lbl_803D2B9C[0x1C] = "YIA_egg_b_mc_egg_b_joint";
extern const void *const DNStartDino_tail_rodata_803D2BB8[64] = {lbl_803D289C, DNStartDino_tail_rodata_803D1FF4, lbl_803D28B4, DNStartDino_tail_rodata_803D2078, lbl_803D28C8, DNStartDino_tail_rodata_803D2078, lbl_803D28DC, DNStartDino_tail_rodata_803D210C, lbl_803D28F4, DNStartDino_tail_rodata_803D21A0, lbl_803D2908, DNStartDino_tail_rodata_803D2234, lbl_803D291C, DNStartDino_tail_rodata_803D22C8, lbl_803D2930, DNStartDino_tail_rodata_803D232C, lbl_803D2948, DNStartDino_tail_rodata_803D2878, lbl_803D2964, DNStartDino_tail_rodata_803D245C, lbl_803D2980, DNStartDino_tail_rodata_803D2500, lbl_803D299C, DNStartDino_tail_rodata_803D232C, lbl_803D29B4, DNStartDino_tail_rodata_803D2878, lbl_803D29D0, DNStartDino_tail_rodata_803D245C, lbl_803D29EC, DNStartDino_tail_rodata_803D2500, lbl_803D2A08, DNStartDino_tail_rodata_803D232C, lbl_803D2A20, DNStartDino_tail_rodata_803D2878, lbl_803D2A3C, DNStartDino_tail_rodata_803D245C, lbl_803D2A58, DNStartDino_tail_rodata_803D2500, lbl_803D2A74, DNStartDino_tail_rodata_803D232C, lbl_803D2A8C, DNStartDino_tail_rodata_803D2878, lbl_803D2AA8, DNStartDino_tail_rodata_803D245C, lbl_803D2AC4, DNStartDino_tail_rodata_803D2500, lbl_803D2AE0, DNStartDino_tail_rodata_803D232C, lbl_803D2AF8, DNStartDino_tail_rodata_803D2878, lbl_803D2B14, DNStartDino_tail_rodata_803D245C, lbl_803D2B30, DNStartDino_tail_rodata_803D2500, lbl_803D2B4C, DNStartDino_tail_rodata_803D232C, lbl_803D2B64, DNStartDino_tail_rodata_803D2878, lbl_803D2B80, DNStartDino_tail_rodata_803D245C, lbl_803D2B9C, DNStartDino_tail_rodata_803D2500, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D2CB8[14] = { { 0, 0, 8.0f }, { 6, 0, 8.0f }, { 16, 0, 7.0f }, { 26, 0, 5.0f }, { 52, 0, -7.0f }, { 56, 0, -6.0f }, { 60, 0, -7.0f }, { 66, 0, -7.0f }, { 76, 0, -6.0f }, { 86, 0, -4.0f }, { 112, 0, 8.0f }, { 116, 0, 7.0f }, { 120, 0, 8.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2D28[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2CB8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2D4C[14] = { { 0, 0, -4.0f }, { 6, 0, -4.0f }, { 16, 0, -3.5f }, { 26, 0, -2.0f }, { 52, 0, 4.0f }, { 56, 0, 3.0f }, { 60, 0, 4.0f }, { 66, 0, 4.0f }, { 76, 0, 3.5f }, { 86, 0, 2.0f }, { 112, 0, -4.0f }, { 116, 0, -3.0f }, { 120, 0, -4.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2DBC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2D4C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D2DE0[0x18] = "YIA_eggB_ya_yoshi_joint";
extern const char lbl_803D2DF8[0x18] = "YIA_eggB_ya_te_joint";
extern const void *const DNStartDino_tail_rodata_803D2E10[6] = {lbl_803D2DE0, DNStartDino_tail_rodata_803D2D28, lbl_803D2DF8, DNStartDino_tail_rodata_803D2DBC, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D2E28[0x14] = "YIA_eggB_ya_joint";
extern const char lbl_803D2E3C[0x18] = "YIA_eggB_ya_null_joint";
extern const void *const DNStartDino_tail_rodata_803D2E54[3] = {lbl_803D2E28, lbl_803D2E3C, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D2E60[4] = {lbl_803D2E28, DNStartDino_tail_rodata_803D2E54, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2E70[4] = { { 0, 0, 0.0f }, { 260, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2E90[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2E70, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2EB4[5] = { { 0, 0, 0.0f }, { 230, 0, 0.0f }, { 330, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2EDC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2EB4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2F00[5] = { { 0, 0, 0.0f }, { 210, 0, 0.0f }, { 310, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2F28[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2F00, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2F4C[5] = { { 0, 0, 0.0f }, { 190, 0, 0.0f }, { 290, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2F74[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2F4C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2F98[5] = { { 0, 0, 0.0f }, { 170, 0, 0.0f }, { 270, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D2FC0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2F98, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D2FE4[5] = { { 0, 0, 0.0f }, { 150, 0, 0.0f }, { 250, 0, 360.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D300C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D2FE4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D3030[0x14] = "YIA_gear_a_joint";
extern const char lbl_803D3044[0x14] = "YIA_gear_b_joint";
extern const char lbl_803D3058[0x14] = "YIA_gear_c_joint";
extern const char lbl_803D306C[0x14] = "YIA_gear_d_joint";
extern const char lbl_803D3080[0x14] = "YIA_gear_e_joint";
extern const char lbl_803D3094[0x14] = "YIA_gear_f_joint";
extern const void *const DNStartDino_tail_rodata_803D30A8[14] = {lbl_803D3030, DNStartDino_tail_rodata_803D2E90, lbl_803D3044, DNStartDino_tail_rodata_803D2EDC, lbl_803D3058, DNStartDino_tail_rodata_803D2F28, lbl_803D306C, DNStartDino_tail_rodata_803D2F74, lbl_803D3080, DNStartDino_tail_rodata_803D2FC0, lbl_803D3094, DNStartDino_tail_rodata_803D300C, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D30E0[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D30F8[3] = { { 0, 0, 0.0f }, { 720, 0, -360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3110[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D30E0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D3134[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D30F8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3158[4] = { { 0, 0, 100.0f }, { 45, 0, 140.0f }, { 90, 0, 100.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3178[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3158, (const void *)0x00000000};
extern const char lbl_803D319C[0x14] = "YIA_gearB_a_a_joint";
extern const char lbl_803D31B0[0x14] = "YIA_gearB_a_b_joint";
extern const char lbl_803D31C4[0x14] = "YIA_gearB_a_c_joint";
extern const char lbl_803D31D8[0x14] = "YIA_gearB_a_d_joint";
extern const char lbl_803D31EC[0x14] = "YIA_gearB_a_e_joint";
extern const char lbl_803D3200[0x14] = "YIA_gearB_a_f_joint";
extern const char lbl_803D3214[0x14] = "YIA_gearB_a_g_joint";
extern const char lbl_803D3228[0x14] = "YIA_gearB_a_i_joint";
extern const char lbl_803D323C[0x14] = "YIA_gearB_a_j_joint";
extern const char lbl_803D3250[0x14] = "YIA_gearB_a_k_joint";
extern const char lbl_803D3264[0x14] = "YIA_gearB_a_l_joint";
extern const char lbl_803D3278[0x14] = "YIA_gearB_a_m_joint";
extern const void *const DNStartDino_tail_rodata_803D328C[26] = {lbl_803D319C, DNStartDino_tail_rodata_803D3134, lbl_803D31B0, DNStartDino_tail_rodata_803D3110, lbl_803D31C4, DNStartDino_tail_rodata_803D3110, lbl_803D31D8, DNStartDino_tail_rodata_803D3134, lbl_803D31EC, DNStartDino_tail_rodata_803D3110, lbl_803D3200, DNStartDino_tail_rodata_803D3134, lbl_803D3214, DNStartDino_tail_rodata_803D3134, lbl_803D3228, DNStartDino_tail_rodata_803D3134, lbl_803D323C, DNStartDino_tail_rodata_803D3110, lbl_803D3250, DNStartDino_tail_rodata_803D3110, lbl_803D3264, DNStartDino_tail_rodata_803D3178, lbl_803D3278, DNStartDino_tail_rodata_803D3134, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D32F4[0x14] = "YIA_gearB_b_a_joint";
extern const char lbl_803D3308[0x14] = "YIA_gearB_b_b_joint";
extern const char lbl_803D331C[0x14] = "YIA_gearB_b_c_joint";
extern const char lbl_803D3330[0x14] = "YIA_gearB_b_d_joint";
extern const char lbl_803D3344[0x14] = "YIA_gearB_b_e_joint";
extern const char lbl_803D3358[0x14] = "YIA_gearB_b_f_joint";
extern const char lbl_803D336C[0x14] = "YIA_gearB_b_g_joint";
extern const char lbl_803D3380[0x14] = "YIA_gearB_b_h_joint";
extern const char lbl_803D3394[0x14] = "YIA_gearB_b_i_joint";
extern const char lbl_803D33A8[0x14] = "YIA_gearB_b_j_joint";
extern const char lbl_803D33BC[0x14] = "YIA_gearB_b_k_joint";
extern const char lbl_803D33D0[0x14] = "YIA_gearB_b_l_joint";
extern const void *const DNStartDino_tail_rodata_803D33E4[26] = {lbl_803D32F4, DNStartDino_tail_rodata_803D3134, lbl_803D3308, DNStartDino_tail_rodata_803D3110, lbl_803D331C, DNStartDino_tail_rodata_803D3110, lbl_803D3330, DNStartDino_tail_rodata_803D3134, lbl_803D3344, DNStartDino_tail_rodata_803D3110, lbl_803D3358, DNStartDino_tail_rodata_803D3110, lbl_803D336C, DNStartDino_tail_rodata_803D3134, lbl_803D3380, DNStartDino_tail_rodata_803D3134, lbl_803D3394, DNStartDino_tail_rodata_803D3134, lbl_803D33A8, DNStartDino_tail_rodata_803D3110, lbl_803D33BC, DNStartDino_tail_rodata_803D3178, lbl_803D33D0, DNStartDino_tail_rodata_803D3134, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D344C[10] = { { 0, 0, 30.0f }, { 130, 0, -30.0f }, { 135, 0, -28.0f }, { 140, 0, -30.0f }, { 150, 0, -30.0f }, { 280, 0, 30.0f }, { 285, 0, 28.0f }, { 290, 0, 30.0f }, { 300, 0, 30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D349C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D344C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D34C0[12] = { { 0, 0, -20.0f }, { 20, 0, -19.0f }, { 39, 0, -16.0f }, { 110, 0, 15.0f }, { 130, 0, 19.0f }, { 150, 0, 20.0f }, { 170, 0, 19.0f }, { 189, 0, 15.0f }, { 260, 0, -15.0f }, { 280, 0, -19.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3520[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D34C0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3544[12] = { { 0, 0, 20.0f }, { 20, 0, 19.0f }, { 39, 0, 15.0f }, { 110, 0, -15.0f }, { 130, 0, -19.0f }, { 150, 0, -20.0f }, { 170, 0, -19.0f }, { 189, 0, -16.0f }, { 260, 0, 15.0f }, { 280, 0, 19.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D35A4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3544, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D35C8[0x1C] = "YIA_circus_b_yoshi_joint";
extern const char lbl_803D35E4[0x20] = "YIA_circus_b_balloon_a_joint";
extern const char lbl_803D3604[0x20] = "YIA_circus_b_balloon_b_joint";
extern const void *const DNStartDino_tail_rodata_803D3624[8] = {lbl_803D35C8, DNStartDino_tail_rodata_803D349C, lbl_803D35E4, DNStartDino_tail_rodata_803D3520, lbl_803D3604, DNStartDino_tail_rodata_803D35A4, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D3644[0x1C] = "YIA_circus_a_yoshi_joint";
extern const char lbl_803D3660[0x20] = "YIA_circus_a_balloon_a_joint";
extern const char lbl_803D3680[0x20] = "YIA_circus_a_balloon_b_joint";
extern const void *const DNStartDino_tail_rodata_803D36A0[8] = {lbl_803D3644, DNStartDino_tail_rodata_803D349C, lbl_803D3660, DNStartDino_tail_rodata_803D3520, lbl_803D3680, DNStartDino_tail_rodata_803D35A4, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D36C0[3] = { { 0, 0, 0.0f }, { 600, 0, 180.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D36D8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D36C0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D36FC[3] = { { 0, 0, 0.0f }, { 600, 0, -180.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3714[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D36FC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D3738[0x14] = "YIA_b_kanran_joint";
extern const char lbl_803D374C[0x14] = "YIA_kanran_a_joint";
extern const char lbl_803D3760[0x14] = "YIA_kanran_b_joint";
extern const char lbl_803D3774[0x14] = "YIA_kanran_c_joint";
extern const char lbl_803D3788[0x14] = "YIA_kanran_d_joint";
extern const char lbl_803D379C[0x14] = "YIA_kanran_e_joint";
extern const char lbl_803D37B0[0x14] = "YIA_kanran_f_joint";
extern const char lbl_803D37C4[0x14] = "YIA_kanran_g_joint";
extern const char lbl_803D37D8[0x14] = "YIA_kanran_h_joint";
extern const char lbl_803D37EC[0x14] = "YIA_kanran_i_joint";
extern const char lbl_803D3800[0x14] = "YIA_kanran_j_joint";
extern const char lbl_803D3814[0x14] = "YIA_kanran_k_joint";
extern const char lbl_803D3828[0x14] = "YIA_kanran_l_joint";
extern const void *const DNStartDino_tail_rodata_803D383C[28] = {lbl_803D3738, DNStartDino_tail_rodata_803D36D8, lbl_803D374C, DNStartDino_tail_rodata_803D3714, lbl_803D3760, DNStartDino_tail_rodata_803D3714, lbl_803D3774, DNStartDino_tail_rodata_803D3714, lbl_803D3788, DNStartDino_tail_rodata_803D3714, lbl_803D379C, DNStartDino_tail_rodata_803D3714, lbl_803D37B0, DNStartDino_tail_rodata_803D3714, lbl_803D37C4, DNStartDino_tail_rodata_803D3714, lbl_803D37D8, DNStartDino_tail_rodata_803D3714, lbl_803D37EC, DNStartDino_tail_rodata_803D3714, lbl_803D3800, DNStartDino_tail_rodata_803D3714, lbl_803D3814, DNStartDino_tail_rodata_803D3714, lbl_803D3828, DNStartDino_tail_rodata_803D3714, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D38AC[0x14] = "YIA_kanran_joint";
extern const char lbl_803D38C0[0x18] = "YIA_kanran_nullA_joint";
extern const void *const DNStartDino_tail_rodata_803D38D8[3] = {lbl_803D38AC, lbl_803D38C0, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D38E4[4] = {lbl_803D38AC, DNStartDino_tail_rodata_803D38D8, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D38F4[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3914[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D38F4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3938[3] = { { 0, 0, 0.0f }, { 300, 0, 720.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3950[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3938, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3974[8] = { { 0, 0, 30.0f }, { 70, 0, 30.0f }, { 86, 0, -117.3f }, { 102, 0, -487.8f }, { 120, 0, -1346.36f }, { 149, 0, -3004.0f }, { 150, 0, 30.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D39B4[5] = { { 0, 0, -1150.0f }, { 75, 0, 186.0f }, { 149, 0, 186.0f }, { 150, 0, -1150.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D39DC[5] = { { 0, 0, 0.0f }, { 70, 0, 0.0f }, { 140, 0, 40.0f }, { 150, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3A04[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D3974, DNStartDino_tail_rodata_803D39B4, DNStartDino_tail_rodata_803D39DC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D3A28[0x18] = "YIA_d_waterfall_a_joint";
extern const char lbl_803D3A40[0x18] = "YIA_waterfall_b_joint";
extern const char lbl_803D3A58[0x18] = "YIA_waterfall_c_joint";
extern const char lbl_803D3A70[0x18] = "YIA_waterfall_d_joint";
extern const void *const DNStartDino_tail_rodata_803D3A88[10] = {lbl_803D3A28, DNStartDino_tail_rodata_803D3A04, lbl_803D3A40, DNStartDino_tail_rodata_803D3950, lbl_803D3A58, DNStartDino_tail_rodata_803D3914, lbl_803D3A70, DNStartDino_tail_rodata_803D3914, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D3AB0[0x1C] = "YIA_c_waterfall_UV_joint";
extern const TrackKey DNStartDino_tail_rodata_803D3ACC[6] = { { 0, 0, -20.0f }, { 75, 0, 20.0f }, { 150, 0, -20.0f }, { 225, 0, 20.0f }, { 300, 0, -20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3AFC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3ACC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3B20[6] = { { 0, 0, 20.0f }, { 75, 0, -20.0f }, { 150, 0, 20.0f }, { 225, 0, -20.0f }, { 300, 0, 20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3B50[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3B20, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3B74[4] = { { 0, 0, 23.0f }, { 150, 0, 16.0f }, { 300, 0, 23.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3B94[9] = {DNStartDino_tail_rodata_803D3B74, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3BB8[4] = { { 0, 0, -8.0f }, { 158, 0, -0.8f }, { 300, 0, -8.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3BD8[9] = {DNStartDino_tail_rodata_803D3BB8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3BFC[16] = { { 0, 0, -60.0f }, { 17, 0, -57.67f }, { 34, 0, -49.88f }, { 48, 0, -37.58f }, { 101, 0, 37.93f }, { 114, 0, 50.49f }, { 131, 0, 57.69f }, { 150, 0, 60.0f }, { 169, 0, 57.32f }, { 185, 0, 49.39f }, { 201, 0, 34.06f }, { 250, 0, -38.2f }, { 263, 0, -50.27f }, { 280, 0, -57.66f }, { 300, 0, -60.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3C7C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3BFC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D3CA0[0x14] = "YIA_a_viking_joint";
extern const char lbl_803D3CB4[0x1C] = "YIA_b_viking_kamome_a_joint";
extern const char lbl_803D3CD0[0x1C] = "YIA_b_viking_kamome_b_joint";
extern const char lbl_803D3CEC[0x1C] = "YIA_b_viking_kamome_c_joint";
extern const char lbl_803D3D08[0x18] = "YIA_c_viking_nami_joint";
extern const char lbl_803D3D20[0x18] = "YIA_d_viking_nami_joint";
extern const void *const DNStartDino_tail_rodata_803D3D38[14] = {lbl_803D3CA0, DNStartDino_tail_rodata_803D3C7C, lbl_803D3CB4, DNStartDino_tail_rodata_803D3AFC, lbl_803D3CD0, DNStartDino_tail_rodata_803D3B50, lbl_803D3CEC, DNStartDino_tail_rodata_803D3AFC, lbl_803D3D08, DNStartDino_tail_rodata_803D3B94, lbl_803D3D20, DNStartDino_tail_rodata_803D3BD8, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D3D70[14] = { { 0, 0, 11.74f }, { 30, 0, -11.74f }, { 60, 0, 11.74f }, { 90, 0, -11.74f }, { 120, 0, 11.74f }, { 150, 0, -11.74f }, { 180, 0, 11.74f }, { 210, 0, -11.74f }, { 240, 0, 11.74f }, { 270, 0, -11.74f }, { 300, 0, 11.74f }, { 330, 0, -11.74f }, { 360, 0, 11.74f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D3DE0[4] = { { 0, 0, 1.0f }, { 10, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3E00[27] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3D70, (const void *)0x00000000, DNStartDino_tail_rodata_803D3DE0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D3E6C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3DE0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3E90[6] = { { 0, 0, 0.0f }, { 160, 0, 0.0f }, { 180, 0, 180.0f }, { 340, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D3EC0[4] = { { 0, 0, 1.0f }, { 30, 0, 1.3f }, { 60, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D3EE0[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3F00[9] = {DNStartDino_tail_rodata_803D3EE0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D3F24[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3DE0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3F48[4] = { { 0, 0, 274.0f }, { 180, 0, -282.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3F68[9] = {DNStartDino_tail_rodata_803D3F48, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3F8C[8] = { { 0, 0, 2.39f }, { 60, 0, -14.73f }, { 120, 0, 2.27f }, { 180, 0, -14.45f }, { 240, 0, 2.23f }, { 301, 0, -14.04f }, { 360, 0, 2.39f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D3FCC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3F8C, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D3FF0[4] = { { 0, 0, 274.0f }, { 180, 0, -340.04f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4010[8] = { { 0, 0, -136.45f }, { 19, 0, -15.0f }, { 160, 0, -15.0f }, { 180, 0, -136.45f }, { 199, 0, -17.0f }, { 339, 0, -14.0f }, { 360, 0, -136.45f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4050[9] = {DNStartDino_tail_rodata_803D3FF0, DNStartDino_tail_rodata_803D4010, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4074[8] = { { 0, 0, 274.0f }, { 5, 0, 272.0f }, { 175, 0, -346.0f }, { 180, 0, -347.49f }, { 185, 0, -346.0f }, { 355, 0, 275.0f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D40B4[12] = { { 0, 0, -344.02f }, { 31, 0, -119.0f }, { 64, 0, -155.0f }, { 126, 0, -155.0f }, { 151, 0, -127.0f }, { 180, 0, -371.0f }, { 211, 0, -119.0f }, { 244, 0, -155.0f }, { 306, 0, -155.0f }, { 331, 0, -127.0f }, { 360, 0, -344.02f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4114[9] = {DNStartDino_tail_rodata_803D4074, DNStartDino_tail_rodata_803D40B4, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4138[4] = { { 0, 0, -276.0f }, { 180, 0, 359.2f }, { 360, 0, -276.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4158[4] = { { 0, 0, -117.73f }, { 180, 0, -289.82f }, { 360, 0, -117.73f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4178[9] = {DNStartDino_tail_rodata_803D4138, DNStartDino_tail_rodata_803D4158, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D419C[8] = { { 0, 0, -556.14f }, { 12, 0, -550.0f }, { 34, 0, -162.0f }, { 168, 0, -114.95f }, { 311, 0, -184.0f }, { 329, 0, -572.0f }, { 360, 0, -556.14f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D41DC[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D419C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4200[4] = { { 0, 0, 274.0f }, { 180, 0, -347.49f }, { 360, 0, 274.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4220[4] = { { 0, 0, -137.28f }, { 180, 0, 51.71f }, { 360, 0, -137.28f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4240[9] = {DNStartDino_tail_rodata_803D4200, DNStartDino_tail_rodata_803D4220, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4264[6] = { { 0, 0, 135.03f }, { 90, 0, -171.25f }, { 180, 0, 135.03f }, { 270, 0, -171.25f }, { 360, 0, 135.03f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4294[6] = { { 0, 0, -152.36f }, { 90, 0, -77.78f }, { 180, 0, -152.36f }, { 270, 0, -76.71f }, { 360, 0, -152.36f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D42C4[10] = { { 0, 0, 0.0f }, { 81, 0, 0.0f }, { 91, 0, 180.0f }, { 170, 0, 180.0f }, { 180, 0, 0.0f }, { 261, 0, 0.0f }, { 271, 0, 180.0f }, { 350, 0, 180.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4314[4] = { { 0, 0, 1.0f }, { 15, 0, 1.3f }, { 30, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4334[9] = {DNStartDino_tail_rodata_803D4264, DNStartDino_tail_rodata_803D4294, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D42C4, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4314, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4358[4] = { { 0, 0, 156.18f }, { 180, 0, -198.07f }, { 360, 0, 156.18f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4378[9] = {DNStartDino_tail_rodata_803D4358, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3E90, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D3EC0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D439C[4] = { { 0, 0, 1.0f }, { 13, 0, 1.37f }, { 20, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D43BC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D439C, DNStartDino_tail_rodata_803D439C, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D43E0[6] = { { 0, 0, 1.0f }, { 13, 0, 0.59f }, { 20, 0, 1.37f }, { 33, 0, 0.75f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4410[6] = { { 0, 0, 1.0f }, { 13, 0, 2.49f }, { 20, 0, 0.53f }, { 33, 0, 1.79f }, { 40, 0, 1.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D4440[3] = { { 0, 0, 0.0f }, { 180, 0, 720.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4458[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4440, (const void *)0x00000000, DNStartDino_tail_rodata_803D43E0, DNStartDino_tail_rodata_803D4410, DNStartDino_tail_rodata_803D43E0};
extern const char lbl_803D447C[0x14] = "YIA_ghost_a_joint";
extern const char lbl_803D4490[0x14] = "YIA_ghost_b_joint";
extern const char lbl_803D44A4[0x14] = "YIA_ghost_c_joint";
extern const char lbl_803D44B8[0x14] = "YIA_ghost_d_joint";
extern const char lbl_803D44CC[0x14] = "YIA_ghost_e_joint";
extern const char lbl_803D44E0[0x14] = "YIA_ghost_f_joint";
extern const char lbl_803D44F4[0x14] = "YIA_ghost_g_joint";
extern const char lbl_803D4508[0x14] = "YIA_ghost_h_joint";
extern const char lbl_803D451C[0x14] = "YIA_ghost_i_joint";
extern const char lbl_803D4530[0x14] = "YIA_ghost_j_joint";
extern const char lbl_803D4544[0x14] = "YIA_ghost_k_joint";
extern const char lbl_803D4558[0x14] = "YIA_ghost_l_joint";
extern const char lbl_803D456C[0x14] = "YIA_ghost_m_joint";
extern const char lbl_803D4580[0x1C] = "YIA_ghost_candle_eff_joint";
extern const char lbl_803D459C[0x1C] = "YIA_ghost_candle_fire_joint";
extern const void *const DNStartDino_tail_rodata_803D45B8[32] = {lbl_803D447C, DNStartDino_tail_rodata_803D3E00, lbl_803D4490, DNStartDino_tail_rodata_803D3E6C, lbl_803D44A4, DNStartDino_tail_rodata_803D3F00, lbl_803D44B8, DNStartDino_tail_rodata_803D3F24, lbl_803D44CC, DNStartDino_tail_rodata_803D3F68, lbl_803D44E0, DNStartDino_tail_rodata_803D3FCC, lbl_803D44F4, DNStartDino_tail_rodata_803D4050, lbl_803D4508, DNStartDino_tail_rodata_803D4114, lbl_803D451C, DNStartDino_tail_rodata_803D4178, lbl_803D4530, DNStartDino_tail_rodata_803D41DC, lbl_803D4544, DNStartDino_tail_rodata_803D4240, lbl_803D4558, DNStartDino_tail_rodata_803D4334, lbl_803D456C, DNStartDino_tail_rodata_803D4378, lbl_803D4580, DNStartDino_tail_rodata_803D43BC, lbl_803D459C, DNStartDino_tail_rodata_803D4458, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D4638[0x18] = "YIA_ghost_candle_joint";
extern const char lbl_803D4650[0x20] = "YIA_ghost_candle_nullA_joint";
extern const char lbl_803D4670[0x20] = "YIA_ghost_candle_nullB_joint";
extern const char lbl_803D4690[0x20] = "YIA_ghost_candle_nullC_joint";
extern const char lbl_803D46B0[0x20] = "YIA_ghost_candle_nullD_joint";
extern const char lbl_803D46D0[0x20] = "YIA_ghost_candle_nullE_joint";
extern const char lbl_803D46F0[0x20] = "YIA_ghost_candle_nullF_joint";
extern const char lbl_803D4710[0x20] = "YIA_ghost_candle_nullG_joint";
extern const char lbl_803D4730[0x20] = "YIA_ghost_candle_nullH_joint";
extern const char lbl_803D4750[0x20] = "YIA_ghost_candle_nullI_joint";
extern const char lbl_803D4770[0x20] = "YIA_ghost_candle_nullJ_joint";
extern const char lbl_803D4790[0x20] = "YIA_ghost_candle_nullK_joint";
extern const char lbl_803D47B0[0x20] = "YIA_ghost_candle_nullL_joint";
extern const char lbl_803D47D0[0x20] = "YIA_ghost_candle_nullM_joint";
extern const void *const DNStartDino_tail_rodata_803D47F0[15] = {lbl_803D4638, lbl_803D4650, lbl_803D4670, lbl_803D4690, lbl_803D46B0, lbl_803D46D0, lbl_803D46F0, lbl_803D4710, lbl_803D4730, lbl_803D4750, lbl_803D4770, lbl_803D4790, lbl_803D47B0, lbl_803D47D0, (const void *)0x00000000};
extern const char lbl_803D482C[0x1C] = "YIA_ghost_chandelier_joint";
extern const char lbl_803D4848[0x24] = "YIA_ghost_chandelier_nullA_joint";
extern const char lbl_803D486C[0x24] = "YIA_ghost_chandelier_nullB_joint";
extern const void *const DNStartDino_tail_rodata_803D4890[4] = {lbl_803D482C, lbl_803D4848, lbl_803D486C, (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D48A0[6] = {lbl_803D4638, DNStartDino_tail_rodata_803D47F0, lbl_803D482C, DNStartDino_tail_rodata_803D4890, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D48B8[0x18] = "YIA_a_ghost_UV_joint";
extern const char lbl_803D48D0[0x18] = "YIA_ghost_fire_f_joint";
extern const char lbl_803D48E8[0x18] = "YIA_ghost_fire_e_joint";
extern const char lbl_803D4900[0x18] = "YIA_ghost_fire_d_joint";
extern const char lbl_803D4918[0x18] = "YIA_ghost_fire_c_joint";
extern const char lbl_803D4930[0x18] = "YIA_ghost_fire_b_joint";
extern const char lbl_803D4948[0x18] = "YIA_ghost_fire_a_joint";
extern const char lbl_803D4960[0x20] = "YIA_ghost_chandelier_a_joint";
extern const char lbl_803D4980[0x14] = "YIA_ghost_a_a_joint";
extern const char lbl_803D4994[0x14] = "YIA_ghost_a_b_joint";
extern const void *const DNStartDino_tail_rodata_803D49A8[11] = {lbl_803D48B8, lbl_803D48D0, lbl_803D48E8, lbl_803D4900, lbl_803D4918, lbl_803D4930, lbl_803D4948, lbl_803D4960, lbl_803D4980, lbl_803D4994, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D49D4[4] = { { 0, 0, 25.0f }, { 15, 0, -25.0f }, { 30, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D49F4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D49D4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4A18[3] = { { 0, 0, 0.0f }, { 360, 0, 1440.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4A30[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4A18, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4A54[3] = { { 0, 0, 0.0f }, { 360, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4A6C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4A54, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4A90[3] = { { 0, 0, 0.0f }, { 720, 0, 360.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4AA8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4A90, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D4ACC[0x1C] = "YIA_gondola_a_chara_joint";
extern const char lbl_803D4AE8[0x1C] = "YIA_gondola_b_chara_joint";
extern const char lbl_803D4B04[0x1C] = "YIA_gondola_c_chara_joint";
extern const char lbl_803D4B20[0x1C] = "YIA_gondola_d_chara_joint";
extern const char lbl_803D4B3C[0x1C] = "YIA_gondola_e_chara_joint";
extern const char lbl_803D4B58[0x1C] = "YIA_gondola_f_chara_joint";
extern const char lbl_803D4B74[0x1C] = "YIA_gondola_g_chara_joint";
extern const char lbl_803D4B90[0x1C] = "YIA_gondola_h_chara_joint";
extern const char lbl_803D4BAC[0x1C] = "YIA_gondola_i_chara_joint";
extern const char lbl_803D4BC8[0x1C] = "YIA_gondola_j_chara_joint";
extern const char lbl_803D4BE4[0x1C] = "YIA_gondola_k_chara_joint";
extern const char lbl_803D4C00[0x1C] = "YIA_gondola_l_chara_joint";
extern const char lbl_803D4C1C[0x18] = "YIA_gondola_a_egg_joint";
extern const char lbl_803D4C34[0x18] = "YIA_gondola_b_egg_joint";
extern const char lbl_803D4C4C[0x18] = "YIA_gondola_c_egg_joint";
extern const char lbl_803D4C64[0x18] = "YIA_gondola_d_egg_joint";
extern const char lbl_803D4C7C[0x18] = "YIA_gondola_e_egg_joint";
extern const char lbl_803D4C94[0x18] = "YIA_gondola_f_egg_joint";
extern const char lbl_803D4CAC[0x18] = "YIA_gondola_g_egg_joint";
extern const char lbl_803D4CC4[0x18] = "YIA_gondola_h_egg_joint";
extern const char lbl_803D4CDC[0x18] = "YIA_gondola_i_egg_joint";
extern const char lbl_803D4CF4[0x18] = "YIA_gondola_j_egg_joint";
extern const char lbl_803D4D0C[0x18] = "YIA_gondola_k_egg_joint";
extern const char lbl_803D4D24[0x18] = "YIA_gondola_l_egg_joint";
extern const char lbl_803D4D3C[0x18] = "YIA_gondola_star_joint";
extern const char lbl_803D4D54[0x18] = "YIA_gondola_kasa_joint";
extern const void *const DNStartDino_tail_rodata_803D4D6C[54] = {lbl_803D4ACC, DNStartDino_tail_rodata_803D49F4, lbl_803D4AE8, DNStartDino_tail_rodata_803D49F4, lbl_803D4B04, DNStartDino_tail_rodata_803D49F4, lbl_803D4B20, DNStartDino_tail_rodata_803D49F4, lbl_803D4B3C, DNStartDino_tail_rodata_803D49F4, lbl_803D4B58, DNStartDino_tail_rodata_803D49F4, lbl_803D4B74, DNStartDino_tail_rodata_803D49F4, lbl_803D4B90, DNStartDino_tail_rodata_803D49F4, lbl_803D4BAC, DNStartDino_tail_rodata_803D49F4, lbl_803D4BC8, DNStartDino_tail_rodata_803D49F4, lbl_803D4BE4, DNStartDino_tail_rodata_803D49F4, lbl_803D4C00, DNStartDino_tail_rodata_803D49F4, lbl_803D4C1C, DNStartDino_tail_rodata_803D4A30, lbl_803D4C34, DNStartDino_tail_rodata_803D4A30, lbl_803D4C4C, DNStartDino_tail_rodata_803D4A30, lbl_803D4C64, DNStartDino_tail_rodata_803D4A30, lbl_803D4C7C, DNStartDino_tail_rodata_803D4A30, lbl_803D4C94, DNStartDino_tail_rodata_803D4A30, lbl_803D4CAC, DNStartDino_tail_rodata_803D4A30, lbl_803D4CC4, DNStartDino_tail_rodata_803D4A30, lbl_803D4CDC, DNStartDino_tail_rodata_803D4A30, lbl_803D4CF4, DNStartDino_tail_rodata_803D4A30, lbl_803D4D0C, DNStartDino_tail_rodata_803D4A30, lbl_803D4D24, DNStartDino_tail_rodata_803D4A30, lbl_803D4D3C, DNStartDino_tail_rodata_803D4A6C, lbl_803D4D54, DNStartDino_tail_rodata_803D4AA8, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D4E44[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4E64[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4E44, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4E88[4] = { { 0, 0, -5.0f }, { 21, 0, 5.0f }, { 42, 0, -5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4EA8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4E88, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4ECC[7] = { { 0, 0, 7.19f }, { 27, 0, 40.0f }, { 28, 0, -0.74f }, { 34, 0, 0.79f }, { 39, 0, 4.01f }, { 42, 0, 7.19f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4F04[9] = {DNStartDino_tail_rodata_803D4ECC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4F28[7] = { { 0, 0, 2.41f }, { 7, 0, 2.89f }, { 27, 0, 2.24f }, { 28, 0, 0.6f }, { 36, 0, 2.03f }, { 42, 0, 2.41f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4F60[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4F28, DNStartDino_tail_rodata_803D4F28, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4F84[7] = { { 0, 0, 23.38f }, { 13, 0, 40.0f }, { 14, 0, -2.16f }, { 20, 0, -0.63f }, { 25, 0, 2.59f }, { 42, 0, 23.38f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D4FBC[9] = {DNStartDino_tail_rodata_803D4F84, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D4FE0[7] = { { 0, 0, 2.57f }, { 13, 0, 2.24f }, { 14, 0, 0.6f }, { 21, 0, 2.36f }, { 29, 0, 2.89f }, { 42, 0, 2.57f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5018[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D4FE0, DNStartDino_tail_rodata_803D4FE0, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D503C[6] = { { 0, 0, -1.62f }, { 7, 0, -0.08f }, { 12, 0, 3.13f }, { 41, 0, 40.0f }, { 42, 0, -1.62f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D506C[9] = {DNStartDino_tail_rodata_803D503C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5090[6] = { { 0, 0, 0.6f }, { 7, 0, 2.36f }, { 14, 0, 2.89f }, { 41, 0, 2.45f }, { 42, 0, 0.6f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D50C0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5090, DNStartDino_tail_rodata_803D5090, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D50E4[4] = { { 0, 0, 0.0f }, { 11, 0, -25.0f }, { 21, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5104[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D50E4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5128[5] = { { 0, 0, 0.75f }, { 1, 0, 1.1f }, { 13, 0, 0.58f }, { 14, 0, 0.75f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5150[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5128, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5174[4] = { { 0, 0, 5.0f }, { 21, 0, -5.0f }, { 42, 0, 5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5194[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5174, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D51B8[3] = { { 0, 0, 6059.06f }, { 420, 0, 9551.32f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D51D0[3] = { { 0, 0, 3585.2f }, { 420, 0, -19236.99f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D51E8[9] = {DNStartDino_tail_rodata_803D51B8, (const void *)0x00000000, DNStartDino_tail_rodata_803D51D0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D520C[0x1C] = "YIA_train_a_mini_a_joint";
extern const char lbl_803D5228[0x1C] = "YIA_train_a_mini_b_joint";
extern const char lbl_803D5244[0x1C] = "YIA_train_a_smoke_a_joint";
extern const char lbl_803D5260[0x1C] = "YIA_train_a_smoke_aa_joint";
extern const char lbl_803D527C[0x1C] = "YIA_train_a_smoke_b_joint";
extern const char lbl_803D5298[0x1C] = "YIA_train_a_smoke_bb_joint";
extern const char lbl_803D52B4[0x1C] = "YIA_train_a_smoke_c_joint";
extern const char lbl_803D52D0[0x1C] = "YIA_train_a_smoke_cc_joint";
extern const char lbl_803D52EC[0x1C] = "YIA_train_a_train_a_joint";
extern const char lbl_803D5308[0x1C] = "YIA_train_a_train_b_joint";
extern const char lbl_803D5324[0x18] = "YIA_train_a_train_joint";
extern const char lbl_803D533C[0x14] = "YIA_train_a_joint";
extern const void *const DNStartDino_tail_rodata_803D5350[26] = {lbl_803D520C, DNStartDino_tail_rodata_803D4E64, lbl_803D5228, DNStartDino_tail_rodata_803D4EA8, lbl_803D5244, DNStartDino_tail_rodata_803D4F04, lbl_803D5260, DNStartDino_tail_rodata_803D4F60, lbl_803D527C, DNStartDino_tail_rodata_803D4FBC, lbl_803D5298, DNStartDino_tail_rodata_803D5018, lbl_803D52B4, DNStartDino_tail_rodata_803D506C, lbl_803D52D0, DNStartDino_tail_rodata_803D50C0, lbl_803D52EC, DNStartDino_tail_rodata_803D5104, lbl_803D5308, DNStartDino_tail_rodata_803D5150, lbl_803D5324, DNStartDino_tail_rodata_803D5194, lbl_803D533C, DNStartDino_tail_rodata_803D51E8, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D53B8[5] = { { 0, 0, 4741.42f }, { 192, 0, -4623.19f }, { 360, 0, -12816.32f }, { 420, 0, -13071.54f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D53E0[5] = { { 0, 0, -23849.24f }, { 182, 0, -22426.24f }, { 311, 0, -15045.97f }, { 420, 0, -5436.3f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D5408[5] = { { 0, 0, 8.02f }, { 161, 0, 14.0f }, { 214, 0, 53.89f }, { 420, 0, 88.12f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5430[9] = {DNStartDino_tail_rodata_803D53B8, (const void *)0x00000000, DNStartDino_tail_rodata_803D53E0, (const void *)0x00000000, DNStartDino_tail_rodata_803D5408, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D5454[0x1C] = "YIA_train_b_mini_a_joint";
extern const char lbl_803D5470[0x1C] = "YIA_train_b_mini_b_joint";
extern const char lbl_803D548C[0x1C] = "YIA_train_b_smoke_a_joint";
extern const char lbl_803D54A8[0x1C] = "YIA_train_b_smoke_aa_joint";
extern const char lbl_803D54C4[0x1C] = "YIA_train_b_smoke_b_joint";
extern const char lbl_803D54E0[0x1C] = "YIA_train_b_smoke_bb_joint";
extern const char lbl_803D54FC[0x1C] = "YIA_train_b_smoke_c_joint";
extern const char lbl_803D5518[0x1C] = "YIA_train_b_smoke_cc_joint";
extern const char lbl_803D5534[0x1C] = "YIA_train_b_train_a_joint";
extern const char lbl_803D5550[0x1C] = "YIA_train_b_train_b_joint";
extern const char lbl_803D556C[0x18] = "YIA_train_b_train_joint";
extern const char lbl_803D5584[0x14] = "YIA_train_b_joint";
extern const void *const DNStartDino_tail_rodata_803D5598[26] = {lbl_803D5454, DNStartDino_tail_rodata_803D4E64, lbl_803D5470, DNStartDino_tail_rodata_803D4EA8, lbl_803D548C, DNStartDino_tail_rodata_803D4F04, lbl_803D54A8, DNStartDino_tail_rodata_803D4F60, lbl_803D54C4, DNStartDino_tail_rodata_803D4FBC, lbl_803D54E0, DNStartDino_tail_rodata_803D5018, lbl_803D54FC, DNStartDino_tail_rodata_803D506C, lbl_803D5518, DNStartDino_tail_rodata_803D50C0, lbl_803D5534, DNStartDino_tail_rodata_803D5104, lbl_803D5550, DNStartDino_tail_rodata_803D5150, lbl_803D556C, DNStartDino_tail_rodata_803D5194, lbl_803D5584, DNStartDino_tail_rodata_803D5430, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D5600[22] = { { 0, 0, 1488.01f }, { 11, 0, 1488.65f }, { 20, 0, 1490.15f }, { 42, 0, 1499.92f }, { 49, 0, 1501.41f }, { 60, 0, 1501.97f }, { 71, 0, 1501.55f }, { 78, 0, 1500.1f }, { 101, 0, 1490.19f }, { 110, 0, 1488.58f }, { 120, 0, 1488.01f }, { 130, 0, 1488.53f }, { 139, 0, 1489.87f }, { 162, 0, 1496.26f }, { 170, 0, 1497.48f }, { 180, 0, 1497.91f }, { 190, 0, 1497.48f }, { 198, 0, 1496.31f }, { 218, 0, 1490.24f }, { 228, 0, 1488.56f }, { 240, 0, 1488.01f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D56B0[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D5600, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D56D4[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5734[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D56D4, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5758[12] = { { 0, 0, 0.9f }, { 15, 0, 0.9f }, { 30, 0, 0.91f }, { 90, 0, 0.99f }, { 105, 0, 1.0f }, { 120, 0, 1.0f }, { 135, 0, 1.0f }, { 150, 0, 0.99f }, { 210, 0, 0.91f }, { 225, 0, 0.9f }, { 240, 0, 0.9f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D57B8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5758, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D57DC[12] = { { 0, 0, 1.0f }, { 15, 0, 1.0f }, { 30, 0, 0.99f }, { 90, 0, 0.91f }, { 105, 0, 0.9f }, { 120, 0, 0.9f }, { 135, 0, 0.9f }, { 150, 0, 0.91f }, { 210, 0, 0.99f }, { 225, 0, 1.0f }, { 240, 0, 1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D583C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D57DC, (const void *)0x00000000};
extern const char lbl_803D5860[0x14] = "YIA_startB_a_joint";
extern const char lbl_803D5874[0x14] = "YIA_startB_b_joint";
extern const char lbl_803D5888[0x14] = "YIA_startB_c_joint";
extern const char lbl_803D589C[0x14] = "YIA_startB_s_joint";
extern const void *const DNStartDino_tail_rodata_803D58B0[10] = {lbl_803D5860, DNStartDino_tail_rodata_803D583C, lbl_803D5874, DNStartDino_tail_rodata_803D57B8, lbl_803D5888, DNStartDino_tail_rodata_803D5734, lbl_803D589C, DNStartDino_tail_rodata_803D56B0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D58D8[0x10] = "YIA_booB_a.dat";
extern const char lbl_803D58E8[0x10] = "YIA_booB_b.dat";
extern const char lbl_803D58F8[0x10] = "YIA_booB_c.dat";
extern const char lbl_803D5908[0x10] = "YIA_cake.dat";
extern const char lbl_803D5918[0x10] = "YIA_cakeB_a.dat";
extern const char lbl_803D5928[0x10] = "YIA_cakeB_b.dat";
extern const char lbl_803D5938[0x14] = "YIA_circus_a.dat";
extern const char lbl_803D594C[0x14] = "YIA_circus_b.dat";
extern const char lbl_803D5960[0x10] = "YIA_egg_a.dat";
extern const char lbl_803D5970[0x10] = "YIA_egg_b.dat";
extern const char lbl_803D5980[0x10] = "YIA_eggB.dat";
extern const char lbl_803D5990[0x14] = "YIA_kanransya.dat";
extern const char lbl_803D59A4[0x10] = "YIA_ghost.dat";
extern const char lbl_803D59B4[0x10] = "YIA_gear.dat";
extern const char lbl_803D59C4[0x10] = "YIA_gearB_a.dat";
extern const char lbl_803D59D4[0x10] = "YIA_gearB_b.dat";
extern const char lbl_803D59E4[0x10] = "YIA_gondola.dat";
extern const char lbl_803D59F4[0x10] = "YIA_startB.dat";
extern const char lbl_803D5A04[0x10] = "YIA_train_a.dat";
extern const char lbl_803D5A14[0x10] = "YIA_train_b.dat";
extern const char lbl_803D5A24[0x10] = "YIA_viking.dat";
extern const void *const lbl_803D5A34[97] = {(const void *)TEXT_WORD('Y', 'I', 'A', '_'), (const void *)TEXT_WORD('w', 'a', 't', 'e'), (const void *)TEXT_WORD('r', 'f', 'a', 'l'), (const void *)TEXT_WORD('l', '.', 'd', 'a'), (const void *)TEXT_WORD('t', 0, 0, 0), lbl_803D58D8, DNStartDino_tail_rodata_803D14CC, DNStartDino_tail_rodata_803D15B0, (const void *)0x00000000, lbl_803D58E8, DNStartDino_tail_rodata_803D1724, DNStartDino_tail_rodata_803D1878, (const void *)0x00000000, lbl_803D58F8, DNStartDino_tail_rodata_803D19F0, DNStartDino_tail_rodata_803D1BCC, (const void *)0x00000000, lbl_803D5908, DNStartDino_tail_rodata_803D1E68, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5918, DNStartDino_tail_rodata_803D1F50, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5928, DNStartDino_tail_rodata_803D1F74, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5938, DNStartDino_tail_rodata_803D36A0, (const void *)0x00000000, (const void *)0x00000000, lbl_803D594C, DNStartDino_tail_rodata_803D3624, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5960, DNStartDino_tail_rodata_803D2750, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5970, DNStartDino_tail_rodata_803D2BB8, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5980, DNStartDino_tail_rodata_803D2E10, DNStartDino_tail_rodata_803D2E60, (const void *)0x00000000, lbl_803D5990, DNStartDino_tail_rodata_803D383C, DNStartDino_tail_rodata_803D38E4, (const void *)0x00000000, lbl_803D59A4, DNStartDino_tail_rodata_803D45B8, DNStartDino_tail_rodata_803D48A0, DNStartDino_tail_rodata_803D49A8, lbl_803D59B4, DNStartDino_tail_rodata_803D30A8, (const void *)0x00000000, (const void *)0x00000000, lbl_803D59C4, DNStartDino_tail_rodata_803D328C, (const void *)0x00000000, (const void *)0x00000000, lbl_803D59D4, DNStartDino_tail_rodata_803D33E4, (const void *)0x00000000, (const void *)0x00000000, lbl_803D59E4, DNStartDino_tail_rodata_803D4D6C, (const void *)0x00000000, (const void *)0x00000000, lbl_803D59F4, DNStartDino_tail_rodata_803D58B0, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5A04, DNStartDino_tail_rodata_803D5350, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5A14, DNStartDino_tail_rodata_803D5598, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5A24, DNStartDino_tail_rodata_803D3D38, (const void *)0x00000000, (const void *)0x00000000, lbl_803D5A34, DNStartDino_tail_rodata_803D3A88, (const void *)0x00000000, lbl_806DB500, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5BB8[10] = { { 0, 0, 2502.95f }, { 562, 0, 768.05f }, { 1125, 0, 616.48f }, { 1612, 0, 934.33f }, { 2250, 0, 2502.95f }, { 2737, 0, 4448.04f }, { 3225, 0, 4593.63f }, { 3787, 0, 3681.13f }, { 4500, 0, 2502.95f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D5C08[10] = { { 0, 0, 325.0f }, { 562, 0, 400.0f }, { 1125, 0, 325.0f }, { 1612, 0, 400.0f }, { 2250, 0, 325.0f }, { 2737, 0, 400.0f }, { 3225, 0, 325.0f }, { 3787, 0, 400.0f }, { 4500, 0, 325.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D5C58[10] = { { 0, 0, -7607.42f }, { 562, 0, -7386.14f }, { 1125, 0, -4045.66f }, { 1612, 0, -814.21f }, { 2250, 0, -1118.24f }, { 2737, 0, -1991.44f }, { 3225, 0, -4048.16f }, { 3787, 0, -6569.66f }, { 4500, 0, -7607.42f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D5CA8[15] = { { 0, 0, -90.0f }, { 300, 0, -90.0f }, { 562, 0, -39.77f }, { 725, 0, 0.0f }, { 1125, 0, 0.0f }, { 1425, 0, 0.0f }, { 1612, 0, 61.14f }, { 1950, 0, 110.5f }, { 2250, 0, 110.5f }, { 2550, 0, 110.5f }, { 2737, 0, 145.61f }, { 2925, 0, 180.0f }, { 3225, 0, 180.0f }, { 4500, 0, 270.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5D20[9] = {DNStartDino_tail_rodata_803D5BB8, DNStartDino_tail_rodata_803D5C08, DNStartDino_tail_rodata_803D5C58, (const void *)0x00000000, DNStartDino_tail_rodata_803D5CA8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5D44[4] = { { 0, 0, 20.0f }, { 125, 0, -20.0f }, { 250, 0, 20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5D64[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5D44, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5D88[3] = { { 0, 0, 0.0f }, { 4500, 0, 27000.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5DA0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5D88, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D5DC4[0x14] = "DNA_airship_a_joint";
extern const char lbl_803D5DD8[0xC] = "DNA_a_joint";
extern const char lbl_803D5DE4[0xC] = "DNA_b_joint";
extern const char lbl_803D5DF0[0xC] = "DNA_c_joint";
extern const void *const DNStartDino_tail_rodata_803D5DFC[10] = {lbl_803D5DC4, DNStartDino_tail_rodata_803D5D20, lbl_803D5DD8, DNStartDino_tail_rodata_803D5D64, lbl_803D5DE4, DNStartDino_tail_rodata_803D5DA0, lbl_803D5DF0, DNStartDino_tail_rodata_803D5DA0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D5E24[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5E54[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5E24, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5E78[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5EA8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5E78, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5ECC[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5EFC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5ECC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5F20[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5F80[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5F20, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D5FA4[10] = { { 0, 0, 0.0f }, { 30, 0, 6.0f }, { 60, 0, -20.0f }, { 140, 0, -25.0f }, { 220, 0, -20.0f }, { 240, 0, 0.0f }, { 260, 0, 6.0f }, { 285, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D5FF4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D5FA4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6018[11] = { { 0, 0, 0.0f }, { 30, 0, -8.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, 0.0f }, { 260, 0, 4.0f }, { 280, 0, 4.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6070[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6018, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6094[11] = { { 0, 0, 0.0f }, { 30, 0, -6.0f }, { 60, 0, 12.0f }, { 220, 0, 12.0f }, { 240, 0, -3.0f }, { 260, 0, 3.0f }, { 280, 0, 3.0f }, { 300, 0, -3.0f }, { 340, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D60EC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6094, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6110[12] = { { 0, 0, 3.0f }, { 30, 0, 0.0f }, { 100, 0, 28.0f }, { 120, 0, 32.0f }, { 140, 0, 16.0f }, { 180, 0, 32.0f }, { 220, 0, 32.0f }, { 270, 0, 0.0f }, { 300, 0, 0.0f }, { 330, 0, 6.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6170[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6110, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6194[11] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, 6.0f }, { 120, 0, 35.0f }, { 150, 0, 35.0f }, { 170, 0, 0.0f }, { 190, 0, 32.0f }, { 200, 0, 32.0f }, { 230, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D61EC[8] = { { 0, 0, -3.0f }, { 30, 0, 0.8f }, { 60, 0, -3.0f }, { 240, 0, -3.0f }, { 260, 0, 0.8f }, { 285, 0, -3.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D622C[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D61EC, (const void *)0x00000000, DNStartDino_tail_rodata_803D6194, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6250[12] = { { 0, 0, 0.0f }, { 30, 0, 0.0f }, { 90, 0, -40.0f }, { 120, 0, -10.0f }, { 150, 0, -10.0f }, { 170, 0, -36.0f }, { 190, 0, -12.0f }, { 210, 0, -36.0f }, { 220, 0, -36.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D62B0[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D61EC, (const void *)0x00000000, DNStartDino_tail_rodata_803D6250, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D62D4[6] = { { 0, 0, -1.0f }, { 120, 0, 0.0f }, { 180, 0, 3.0f }, { 240, 0, 0.0f }, { 360, 0, -1.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6304[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D62D4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6328[6] = { { 0, 0, -2.5f }, { 120, 0, 0.0f }, { 180, 0, 9.0f }, { 240, 0, 0.0f }, { 360, 0, -2.5f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6358[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6328, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D637C[6] = { { 0, 0, -7.0f }, { 120, 0, -6.0f }, { 180, 0, -3.0f }, { 240, 0, -6.0f }, { 360, 0, -7.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D63AC[6] = { { 0, 0, 9.0f }, { 120, 0, 16.0f }, { 180, 0, 16.0f }, { 240, 0, 9.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D63DC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D637C, DNStartDino_tail_rodata_803D63AC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6400[10] = { { 0, 0, 0.0f }, { 120, 0, 0.0f }, { 180, 0, 25.0f }, { 210, 0, 3.0f }, { 280, 0, 0.0f }, { 300, 0, 9.0f }, { 320, 0, 0.0f }, { 340, 0, 9.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6450[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6400, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6474[4] = { { 0, 0, 2.2f }, { 60, 0, 1.5f }, { 90, 0, 2.2f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6494[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6474, DNStartDino_tail_rodata_803D6474, (const void *)0x00000000};
extern const char lbl_803D64B8[0x14] = "DNA_dino_a1_a_joint";
extern const char lbl_803D64CC[0x14] = "DNA_dino_a1_b_joint";
extern const char lbl_803D64E0[0x14] = "DNA_dino_a1_c_joint";
extern const char lbl_803D64F4[0x14] = "DNA_dino_a1_d_joint";
extern const char lbl_803D6508[0x14] = "DNA_dino_a2_a_joint";
extern const char lbl_803D651C[0x14] = "DNA_dino_a2_b_joint";
extern const char lbl_803D6530[0x14] = "DNA_dino_a2_c_joint";
extern const char lbl_803D6544[0x14] = "DNA_dino_a2_d_joint";
extern const char lbl_803D6558[0x14] = "DNA_dino_a2_e_joint";
extern const char lbl_803D656C[0x14] = "DNA_dino_a2_f_joint";
extern const char lbl_803D6580[0x14] = "DNA_dino_a3_a_joint";
extern const char lbl_803D6594[0x14] = "DNA_dino_a3_b_joint";
extern const char lbl_803D65A8[0x14] = "DNA_dino_a3_c_joint";
extern const char lbl_803D65BC[0x14] = "DNA_dino_a3_d_joint";
extern const char lbl_803D65D0[0x14] = "DNA_dino_al_a_joint";
extern const char lbl_803D65E4[0x14] = "DNA_dino_al_b_joint";
extern const char lbl_803D65F8[0x14] = "DNA_dino_al_c_joint";
extern const char lbl_803D660C[0x14] = "DNA_dino_al_d_joint";
extern const char lbl_803D6620[0x14] = "DNA_dino_al_e_joint";
extern const char lbl_803D6634[0x14] = "DNA_dino_al_f_joint";
extern const char lbl_803D6648[0x14] = "DNA_dino_al_g_joint";
extern const char lbl_803D665C[0x14] = "DNA_dino_al_h_joint";
extern const void *const DNStartDino_tail_rodata_803D6670[46] = {lbl_803D64B8, DNStartDino_tail_rodata_803D5E54, lbl_803D64CC, DNStartDino_tail_rodata_803D5EA8, lbl_803D64E0, DNStartDino_tail_rodata_803D5EFC, lbl_803D64F4, DNStartDino_tail_rodata_803D5F80, lbl_803D6508, DNStartDino_tail_rodata_803D5FF4, lbl_803D651C, DNStartDino_tail_rodata_803D6070, lbl_803D6530, DNStartDino_tail_rodata_803D60EC, lbl_803D6544, DNStartDino_tail_rodata_803D6170, lbl_803D6558, DNStartDino_tail_rodata_803D622C, lbl_803D656C, DNStartDino_tail_rodata_803D62B0, lbl_803D6580, DNStartDino_tail_rodata_803D6304, lbl_803D6594, DNStartDino_tail_rodata_803D6358, lbl_803D65A8, DNStartDino_tail_rodata_803D63DC, lbl_803D65BC, DNStartDino_tail_rodata_803D6450, lbl_803D65D0, DNStartDino_tail_rodata_803D6494, lbl_803D65E4, DNStartDino_tail_rodata_803D6494, lbl_803D65F8, DNStartDino_tail_rodata_803D6494, lbl_803D660C, DNStartDino_tail_rodata_803D6494, lbl_803D6620, DNStartDino_tail_rodata_803D6494, lbl_803D6634, DNStartDino_tail_rodata_803D6494, lbl_803D6648, DNStartDino_tail_rodata_803D6494, lbl_803D665C, DNStartDino_tail_rodata_803D6494, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D6728[0x18] = "DNA_dino_alr_a_joint";
extern const char lbl_803D6740[0x18] = "DNA_dino_alr_b_joint";
extern const char lbl_803D6758[0x18] = "DNA_dino_alr_c_joint";
extern const char lbl_803D6770[0x18] = "DNA_dino_alr_d_joint";
extern const void *const DNStartDino_tail_rodata_803D6788[38] = {lbl_803D64B8, DNStartDino_tail_rodata_803D5E54, lbl_803D64CC, DNStartDino_tail_rodata_803D5EA8, lbl_803D64E0, DNStartDino_tail_rodata_803D5EFC, lbl_803D64F4, DNStartDino_tail_rodata_803D5F80, lbl_803D6508, DNStartDino_tail_rodata_803D5FF4, lbl_803D651C, DNStartDino_tail_rodata_803D6070, lbl_803D6530, DNStartDino_tail_rodata_803D60EC, lbl_803D6544, DNStartDino_tail_rodata_803D6170, lbl_803D6558, DNStartDino_tail_rodata_803D622C, lbl_803D656C, DNStartDino_tail_rodata_803D62B0, lbl_803D6580, DNStartDino_tail_rodata_803D6304, lbl_803D6594, DNStartDino_tail_rodata_803D6358, lbl_803D65A8, DNStartDino_tail_rodata_803D63DC, lbl_803D65BC, DNStartDino_tail_rodata_803D6450, lbl_803D6728, DNStartDino_tail_rodata_803D6494, lbl_803D6740, DNStartDino_tail_rodata_803D6494, lbl_803D6758, DNStartDino_tail_rodata_803D6494, lbl_803D6770, DNStartDino_tail_rodata_803D6494, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D6820[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6850[21] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6820, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x41100000, (const void *)HALF_WORDS(60, 0), (const void *)0x00000000, (const void *)HALF_WORDS(180, 0), (const void *)0xC0200000, (const void *)HALF_WORDS(300, 0), (const void *)0x00000000, (const void *)HALF_WORDS(360, 0), (const void *)0x41100000, (const void *)HALF_WORDS(-1, 0), (const void *)0x00000000};
extern const void *const DNStartDino_tail_rodata_803D68A4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6820, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D68C8[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D68F8[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6928[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D68C8, DNStartDino_tail_rodata_803D68F8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D694C[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D69AC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D694C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D69D0[6] = { { 0, 0, 3.0f }, { 60, 0, 0.0f }, { 180, 0, -1.0f }, { 300, 0, 0.0f }, { 360, 0, 3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6A00[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D69D0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6A24[6] = { { 0, 0, 9.0f }, { 60, 0, 0.0f }, { 180, 0, -2.5f }, { 300, 0, 0.0f }, { 360, 0, 9.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6A54[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6A24, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6A78[6] = { { 0, 0, -3.0f }, { 60, 0, -6.0f }, { 180, 0, -7.0f }, { 300, 0, -6.0f }, { 360, 0, -3.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D6AA8[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, 12.0f }, { 300, 0, 12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6AD8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6A78, DNStartDino_tail_rodata_803D6AA8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6AFC[12] = { { 0, 0, 25.0f }, { 30, 0, 3.0f }, { 100, 0, 0.0f }, { 120, 0, 9.0f }, { 140, 0, 0.0f }, { 160, 0, 9.0f }, { 180, 0, 0.0f }, { 200, 0, 9.0f }, { 220, 0, 0.0f }, { 300, 0, 0.0f }, { 360, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6B5C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6AFC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D6B80[4] = { { 0, 0, 4.4f }, { 60, 0, 2.4f }, { 90, 0, 4.4f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6BA0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D6B80, DNStartDino_tail_rodata_803D6B80, (const void *)0x00000000};
extern const char lbl_803D6BC4[0x14] = "DNA_dino_a4_a_joint";
extern const char lbl_803D6BD8[0x14] = "DNA_dino_a4_b_joint";
extern const char lbl_803D6BEC[0x14] = "DNA_dino_a4_c_joint";
extern const char lbl_803D6C00[0x14] = "DNA_dino_a4_d_joint";
extern const char lbl_803D6C14[0x14] = "DNA_dino_a5_a_joint";
extern const char lbl_803D6C28[0x14] = "DNA_dino_a5_b_joint";
extern const char lbl_803D6C3C[0x14] = "DNA_dino_a5_c_joint";
extern const char lbl_803D6C50[0x14] = "DNA_dino_a5_d_joint";
extern const char lbl_803D6C64[0x14] = "DNA_dino_as_a_joint";
extern const char lbl_803D6C78[0x14] = "DNA_dino_as_b_joint";
extern const char lbl_803D6C8C[0x14] = "DNA_dino_as_c_joint";
extern const char lbl_803D6CA0[0x14] = "DNA_dino_as_d_joint";
extern const void *const DNStartDino_tail_rodata_803D6CB4[54] = {lbl_803D64B8, DNStartDino_tail_rodata_803D5E54, lbl_803D64CC, DNStartDino_tail_rodata_803D5EA8, lbl_803D64E0, DNStartDino_tail_rodata_803D5EFC, lbl_803D64F4, DNStartDino_tail_rodata_803D5F80, lbl_803D6508, DNStartDino_tail_rodata_803D5FF4, lbl_803D651C, DNStartDino_tail_rodata_803D6070, lbl_803D6530, DNStartDino_tail_rodata_803D60EC, lbl_803D6544, DNStartDino_tail_rodata_803D6170, lbl_803D6558, DNStartDino_tail_rodata_803D622C, lbl_803D656C, DNStartDino_tail_rodata_803D62B0, lbl_803D6580, DNStartDino_tail_rodata_803D6304, lbl_803D6594, DNStartDino_tail_rodata_803D6358, lbl_803D65A8, DNStartDino_tail_rodata_803D63DC, lbl_803D65BC, DNStartDino_tail_rodata_803D6450, lbl_803D6BC4, DNStartDino_tail_rodata_803D6850, lbl_803D6BD8, DNStartDino_tail_rodata_803D68A4, lbl_803D6BEC, DNStartDino_tail_rodata_803D6928, lbl_803D6C00, DNStartDino_tail_rodata_803D69AC, lbl_803D6C14, DNStartDino_tail_rodata_803D6A00, lbl_803D6C28, DNStartDino_tail_rodata_803D6A54, lbl_803D6C3C, DNStartDino_tail_rodata_803D6AD8, lbl_803D6C50, DNStartDino_tail_rodata_803D6B5C, lbl_803D6C64, DNStartDino_tail_rodata_803D6BA0, lbl_803D6C78, DNStartDino_tail_rodata_803D6BA0, lbl_803D6C8C, DNStartDino_tail_rodata_803D6BA0, lbl_803D6CA0, DNStartDino_tail_rodata_803D6BA0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D6D8C[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 180, 0, -12.0f }, { 300, 0, -12.0f }, { 360, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D6DBC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D68C8, DNStartDino_tail_rodata_803D6D8C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D6DE0[0x18] = "DNA_dino_asr_a_joint";
extern const char lbl_803D6DF8[0x18] = "DNA_dino_asr_b_joint";
extern const char lbl_803D6E10[0x18] = "DNA_dino_asr_c_joint";
extern const char lbl_803D6E28[0x18] = "DNA_dino_asr_d_joint";
extern const void *const DNStartDino_tail_rodata_803D6E40[54] = {lbl_803D64B8, DNStartDino_tail_rodata_803D5E54, lbl_803D64CC, DNStartDino_tail_rodata_803D5EA8, lbl_803D64E0, DNStartDino_tail_rodata_803D5EFC, lbl_803D64F4, DNStartDino_tail_rodata_803D5F80, lbl_803D6508, DNStartDino_tail_rodata_803D5FF4, lbl_803D651C, DNStartDino_tail_rodata_803D6070, lbl_803D6530, DNStartDino_tail_rodata_803D60EC, lbl_803D6544, DNStartDino_tail_rodata_803D6170, lbl_803D6558, DNStartDino_tail_rodata_803D622C, lbl_803D656C, DNStartDino_tail_rodata_803D62B0, lbl_803D6580, DNStartDino_tail_rodata_803D6304, lbl_803D6594, DNStartDino_tail_rodata_803D6358, lbl_803D65A8, DNStartDino_tail_rodata_803D63DC, lbl_803D65BC, DNStartDino_tail_rodata_803D6450, lbl_803D6BC4, DNStartDino_tail_rodata_803D6850, lbl_803D6BD8, DNStartDino_tail_rodata_803D68A4, lbl_803D6BEC, DNStartDino_tail_rodata_803D6DBC, lbl_803D6C00, DNStartDino_tail_rodata_803D69AC, lbl_803D6C14, DNStartDino_tail_rodata_803D6A00, lbl_803D6C28, DNStartDino_tail_rodata_803D6A54, lbl_803D6C3C, DNStartDino_tail_rodata_803D6DBC, lbl_803D6C50, DNStartDino_tail_rodata_803D6B5C, lbl_803D6DE0, DNStartDino_tail_rodata_803D6BA0, lbl_803D6DF8, DNStartDino_tail_rodata_803D6BA0, lbl_803D6E10, DNStartDino_tail_rodata_803D6BA0, lbl_803D6E28, DNStartDino_tail_rodata_803D6BA0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D6F18[37] = { { 0, 0, 4881.12f }, { 60, 0, 4629.21f }, { 120, 0, 4336.29f }, { 180, 0, 4080.42f }, { 240, 0, 3974.32f }, { 300, 0, 3952.59f }, { 360, 0, 3745.03f }, { 420, 0, 3378.43f }, { 480, 0, 2936.68f }, { 540, 0, 2534.54f }, { 600, 0, 2138.3f }, { 660, 0, 1687.48f }, { 720, 0, 1235.7f }, { 780, 0, 799.54f }, { 840, 0, 550.14f }, { 900, 0, 600.9f }, { 960, 0, 1001.71f }, { 1020, 0, 1368.98f }, { 1080, 0, 1588.86f }, { 1140, 0, 1818.83f }, { 1200, 0, 2182.71f }, { 1260, 0, 2589.52f }, { 1320, 0, 3021.02f }, { 1380, 0, 3462.31f }, { 1440, 0, 3857.79f }, { 1500, 0, 4168.74f }, { 1560, 0, 4344.89f }, { 1620, 0, 4343.12f }, { 1680, 0, 4216.3f }, { 1740, 0, 4035.72f }, { 1800, 0, 3920.68f }, { 1860, 0, 4051.59f }, { 1920, 0, 4435.8f }, { 1980, 0, 4838.84f }, { 2040, 0, 4945.42f }, { 2070, 0, 4881.12f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7040[37] = { { 0, 0, 519.07f }, { 60, 0, 600.19f }, { 120, 0, 483.28f }, { 180, 0, 187.21f }, { 240, 0, 140.09f }, { 300, 0, 199.33f }, { 360, 0, 312.23f }, { 420, 0, 411.65f }, { 480, 0, 496.57f }, { 540, 0, 542.78f }, { 600, 0, 544.26f }, { 660, 0, 494.37f }, { 720, 0, 434.78f }, { 780, 0, 442.03f }, { 840, 0, 557.24f }, { 900, 0, 726.05f }, { 960, 0, 779.57f }, { 1020, 0, 681.24f }, { 1080, 0, 491.28f }, { 1140, 0, 229.14f }, { 1200, 0, 152.54f }, { 1260, 0, 241.24f }, { 1320, 0, 364.99f }, { 1380, 0, 466.76f }, { 1440, 0, 522.08f }, { 1500, 0, 548.7f }, { 1560, 0, 564.09f }, { 1620, 0, 576.61f }, { 1680, 0, 585.22f }, { 1740, 0, 589.37f }, { 1800, 0, 590.0f }, { 1860, 0, 590.0f }, { 1920, 0, 590.0f }, { 1980, 0, 589.69f }, { 2040, 0, 559.03f }, { 2070, 0, 519.07f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7168[37] = { { 0, 0, -2858.35f }, { 60, 0, -2490.12f }, { 120, 0, -2154.61f }, { 180, 0, -1788.43f }, { 240, 0, -1347.08f }, { 300, 0, -892.48f }, { 360, 0, -504.8f }, { 420, 0, -249.59f }, { 480, 0, -206.0f }, { 540, 0, -420.82f }, { 600, 0, -653.02f }, { 660, 0, -695.93f }, { 720, 0, -630.66f }, { 780, 0, -736.52f }, { 840, 0, -1094.95f }, { 900, 0, -1507.56f }, { 960, 0, -1658.21f }, { 1020, 0, -1420.48f }, { 1080, 0, -1065.17f }, { 1140, 0, -767.13f }, { 1200, 0, -508.77f }, { 1260, 0, -314.64f }, { 1320, 0, -218.54f }, { 1380, 0, -280.01f }, { 1440, 0, -504.95f }, { 1500, 0, -841.11f }, { 1560, 0, -1262.76f }, { 1620, 0, -1720.68f }, { 1680, 0, -2162.47f }, { 1740, 0, -2586.01f }, { 1800, 0, -3028.8f }, { 1860, 0, -3462.59f }, { 1920, 0, -3688.15f }, { 1980, 0, -3509.52f }, { 2040, 0, -3074.84f }, { 2070, 0, -2858.35f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7290[9] = {DNStartDino_tail_rodata_803D6F18, DNStartDino_tail_rodata_803D7040, DNStartDino_tail_rodata_803D7168, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D72B4[19] = { { 0, 0, -25.0f }, { 120, 0, -38.0f }, { 240, 0, -15.0f }, { 360, 0, -41.0f }, { 480, 0, -110.0f }, { 600, 0, -100.0f }, { 720, 0, -90.0f }, { 840, 0, -165.0f }, { 960, 0, -280.0f }, { 1080, 0, -333.0f }, { 1200, 0, -296.0f }, { 1320, 0, -275.0f }, { 1440, 0, -235.0f }, { 1560, 0, -190.0f }, { 1680, 0, -160.0f }, { 1800, 0, -172.0f }, { 1920, 0, -275.0f }, { 2070, 0, -385.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D734C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D72B4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7370[14] = { { 0, 0, 30.0f }, { 120, 0, 5.0f }, { 240, 0, -30.0f }, { 360, 0, 40.0f }, { 480, 0, 40.0f }, { 600, 0, -15.0f }, { 720, 0, 30.0f }, { 960, 0, 45.0f }, { 1080, 0, 0.0f }, { 1320, 0, -30.0f }, { 1680, 0, -25.0f }, { 1800, 0, 45.0f }, { 2070, 0, 30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D73E0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7370, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7404[14] = { { 0, 0, 20.0f }, { 240, 0, 3.0f }, { 360, 0, -6.0f }, { 480, 0, 0.0f }, { 600, 0, 6.0f }, { 720, 0, 9.0f }, { 840, 0, -15.0f }, { 960, 0, 6.0f }, { 1080, 0, 40.0f }, { 1260, 0, -3.0f }, { 1380, 0, -3.0f }, { 1560, 0, 0.0f }, { 1840, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7474[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7404, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7498[6] = { { 0, 0, -4.84f }, { 10, 0, -5.84f }, { 30, 0, 0.0f }, { 75, 0, 4.88f }, { 90, 0, -4.84f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D74C8[6] = { { 0, 0, 7.03f }, { 10, 0, 6.23f }, { 30, 0, 8.53f }, { 75, 0, 6.83f }, { 90, 0, 7.03f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D74F8[6] = { { 0, 0, -34.68f }, { 10, 0, -43.29f }, { 30, 0, 0.0f }, { 75, 0, 35.76f }, { 90, 0, -34.68f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7528[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7498, DNStartDino_tail_rodata_803D74C8, DNStartDino_tail_rodata_803D74F8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D754C[6] = { { 0, 0, -7.03f }, { 10, 0, -6.23f }, { 30, 0, -8.53f }, { 75, 0, -6.83f }, { 90, 0, -7.03f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D757C[6] = { { 0, 0, 34.68f }, { 10, 0, 43.29f }, { 30, 0, 0.0f }, { 75, 0, -35.76f }, { 90, 0, 34.68f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D75AC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7498, DNStartDino_tail_rodata_803D754C, DNStartDino_tail_rodata_803D757C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D75D0[5] = { { 0, 0, 4.0f }, { 20, 0, 5.0f }, { 75, 0, -5.0f }, { 90, 0, 4.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D75F8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D75D0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D761C[5] = { { 0, 0, -9.0f }, { 10, 0, -8.5f }, { 65, 0, 0.0f }, { 75, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7644[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D761C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D7668[0x14] = "DNA_dino_c_a_joint";
extern const char lbl_803D767C[0x14] = "DNA_dino_c_b_joint";
extern const char lbl_803D7690[0x14] = "DNA_dino_c_c_joint";
extern const char lbl_803D76A4[0x14] = "DNA_dino_c_d_joint";
extern const char lbl_803D76B8[0x14] = "DNA_dino_c_e_joint";
extern const char lbl_803D76CC[0x14] = "DNA_dino_c_f_joint";
extern const char lbl_803D76E0[0x14] = "DNA_dino_c_g_joint";
extern const char lbl_803D76F4[0x14] = "DNA_dino_c_h_joint";
extern const void *const DNStartDino_tail_rodata_803D7708[18] = {lbl_803D7668, DNStartDino_tail_rodata_803D7290, lbl_803D767C, DNStartDino_tail_rodata_803D734C, lbl_803D7690, DNStartDino_tail_rodata_803D73E0, lbl_803D76A4, DNStartDino_tail_rodata_803D7474, lbl_803D76B8, DNStartDino_tail_rodata_803D7528, lbl_803D76CC, DNStartDino_tail_rodata_803D75AC, lbl_803D76E0, DNStartDino_tail_rodata_803D75F8, lbl_803D76F4, DNStartDino_tail_rodata_803D7644, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D7750[6] = { { 0, 0, 3466.76f }, { 120, 0, 3410.02f }, { 240, 0, 3392.04f }, { 360, 0, 3449.63f }, { 480, 0, 3466.76f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7780[6] = { { 0, 0, -4794.62f }, { 120, 0, -4882.88f }, { 240, 0, -4790.65f }, { 360, 0, -4725.39f }, { 480, 0, -4794.62f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D77B0[9] = {DNStartDino_tail_rodata_803D7750, (const void *)0x00000000, DNStartDino_tail_rodata_803D7780, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D77D4[6] = { { 0, 0, -5.0f }, { 120, 0, -15.89f }, { 240, 0, -5.0f }, { 360, 0, -15.89f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7804[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D77D4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7828[6] = { { 0, 0, 33.0f }, { 120, 0, 35.0f }, { 240, 0, 33.0f }, { 360, 0, 35.0f }, { 480, 0, 33.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7858[6] = { { 0, 0, 5.0f }, { 120, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7888[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7828, DNStartDino_tail_rodata_803D7858, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D78AC[6] = { { 0, 0, 18.0f }, { 120, 0, 20.0f }, { 240, 0, 18.0f }, { 360, 0, 20.0f }, { 480, 0, 18.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D78DC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D78AC, DNStartDino_tail_rodata_803D7858, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7900[6] = { { 0, 0, -5.0f }, { 120, 0, 5.0f }, { 240, 0, 0.0f }, { 360, 0, -5.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7930[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7900, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7954[8] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, 15.0f }, { 180, 0, 3.0f }, { 240, 0, 3.0f }, { 330, 0, 15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7994[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7954, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D79B8[6] = { { 0, 0, 40.0f }, { 120, 0, 55.0f }, { 260, 0, 40.0f }, { 360, 0, 55.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D79E8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D79B8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7A0C[6] = { { 0, 0, -10.0f }, { 120, 0, 0.0f }, { 240, 0, -10.0f }, { 360, 0, 0.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7A3C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7A0C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7A60[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7A90[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7A60, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7AB4[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7AE4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7AB4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7B08[6] = { { 0, 0, -20.0f }, { 120, 0, 15.0f }, { 240, 0, -20.0f }, { 360, 0, 5.0f }, { 480, 0, -20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7B38[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7B08, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7B5C[6] = { { 0, 0, 15.0f }, { 120, 0, -20.0f }, { 240, 0, 20.0f }, { 360, 0, -30.0f }, { 480, 0, 15.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7B8C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7B5C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7BB0[6] = { { 0, 0, 1998.32f }, { 120, 0, 1931.52f }, { 240, 0, 1902.89f }, { 360, 0, 1980.32f }, { 480, 0, 1998.32f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7BE0[6] = { { 0, 0, -5454.22f }, { 120, 0, -5497.16f }, { 240, 0, -5382.65f }, { 360, 0, -5351.63f }, { 480, 0, -5454.22f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7C10[5] = { { 0, 0, 135.0f }, { 120, 0, 145.0f }, { 360, 0, 125.0f }, { 480, 0, 135.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7C38[9] = {DNStartDino_tail_rodata_803D7BB0, (const void *)0x00000000, DNStartDino_tail_rodata_803D7BE0, (const void *)0x00000000, DNStartDino_tail_rodata_803D7C10, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7C5C[6] = { { 0, 0, 0.0f }, { 120, 0, 15.0f }, { 240, 0, 5.0f }, { 360, 0, 10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7C8C[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D7C5C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7CB0[5] = { { 0, 0, 40.0f }, { 300, 0, 35.0f }, { 360, 0, 35.0f }, { 480, 0, 40.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7CD8[5] = { { 0, 0, -5.0f }, { 300, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7D00[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7CB0, DNStartDino_tail_rodata_803D7CD8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7D24[7] = { { 0, 0, 20.0f }, { 120, 0, 25.0f }, { 180, 0, 25.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7D5C[5] = { { 0, 0, -5.0f }, { 240, 0, 5.0f }, { 360, 0, 0.0f }, { 480, 0, -5.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7D84[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7D24, DNStartDino_tail_rodata_803D7D5C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7DA8[7] = { { 0, 0, 20.0f }, { 120, 0, 23.0f }, { 180, 0, 23.0f }, { 300, 0, 18.0f }, { 360, 0, 18.0f }, { 480, 0, 20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7DE0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7DA8, DNStartDino_tail_rodata_803D7D5C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7E04[6] = { { 0, 0, -75.0f }, { 120, 0, -75.0f }, { 240, 0, -55.0f }, { 360, 0, -55.0f }, { 480, 0, -75.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7E34[6] = { { 0, 0, -15.0f }, { 120, 0, 10.0f }, { 240, 0, 0.0f }, { 360, 0, 0.0f }, { 480, 0, -15.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D7E64[5] = { { 0, 0, 0.0f }, { 240, 0, 20.0f }, { 360, 0, -10.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7E8C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7E04, DNStartDino_tail_rodata_803D7E34, DNStartDino_tail_rodata_803D7E64, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7EB0[8] = { { 0, 0, 22.0f }, { 62, 0, 5.0f }, { 120, 0, 22.0f }, { 180, 0, 0.0f }, { 240, 0, 3.0f }, { 420, 0, 0.0f }, { 480, 0, 22.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7EF0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7EB0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7F14[6] = { { 0, 0, 55.0f }, { 120, 0, 45.0f }, { 240, 0, 55.0f }, { 360, 0, 40.0f }, { 480, 0, 55.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7F44[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7F14, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7F68[6] = { { 0, 0, 0.0f }, { 120, 0, -15.0f }, { 240, 0, 0.0f }, { 360, 0, -15.0f }, { 480, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7F98[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7F68, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D7FBC[6] = { { 0, 0, 10.0f }, { 120, 0, -10.0f }, { 240, 0, 10.0f }, { 360, 0, -10.0f }, { 480, 0, 10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D7FEC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D7FBC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8010[6] = { { 0, 0, -10.0f }, { 120, 0, 10.0f }, { 240, 0, -10.0f }, { 360, 0, 10.0f }, { 480, 0, -10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8040[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8010, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8064[7] = { { 0, 0, 25.0f }, { 30, 0, 30.0f }, { 120, 0, -10.0f }, { 240, 0, 5.0f }, { 390, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D809C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8064, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D80C0[6] = { { 0, 0, 25.0f }, { 120, 0, -15.0f }, { 240, 0, 10.0f }, { 360, 0, -20.0f }, { 480, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D80F0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D80C0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D8114[0x14] = "DNA_dino_d1_a_joint";
extern const char lbl_803D8128[0x14] = "DNA_dino_d1_b_joint";
extern const char lbl_803D813C[0x14] = "DNA_dino_d1_c_joint";
extern const char lbl_803D8150[0x14] = "DNA_dino_d1_d_joint";
extern const char lbl_803D8164[0x14] = "DNA_dino_d1_e_joint";
extern const char lbl_803D8178[0x14] = "DNA_dino_d1_f_joint";
extern const char lbl_803D818C[0x14] = "DNA_dino_d1_g_joint";
extern const char lbl_803D81A0[0x14] = "DNA_dino_d1_h_joint";
extern const char lbl_803D81B4[0x14] = "DNA_dino_d1_i_joint";
extern const char lbl_803D81C8[0x14] = "DNA_dino_d1_j_joint";
extern const char lbl_803D81DC[0x14] = "DNA_dino_d1_k_joint";
extern const char lbl_803D81F0[0x14] = "DNA_dino_d1_l_joint";
extern const char lbl_803D8204[0x14] = "DNA_dino_d1_m_joint";
extern const char lbl_803D8218[0x14] = "DNA_dino_d2_a_joint";
extern const char lbl_803D822C[0x14] = "DNA_dino_d2_b_joint";
extern const char lbl_803D8240[0x14] = "DNA_dino_d2_c_joint";
extern const char lbl_803D8254[0x14] = "DNA_dino_d2_d_joint";
extern const char lbl_803D8268[0x14] = "DNA_dino_d2_e_joint";
extern const char lbl_803D827C[0x14] = "DNA_dino_d2_f_joint";
extern const char lbl_803D8290[0x14] = "DNA_dino_d2_g_joint";
extern const char lbl_803D82A4[0x14] = "DNA_dino_d2_h_joint";
extern const char lbl_803D82B8[0x14] = "DNA_dino_d2_i_joint";
extern const char lbl_803D82CC[0x14] = "DNA_dino_d2_j_joint";
extern const char lbl_803D82E0[0x14] = "DNA_dino_d2_k_joint";
extern const char lbl_803D82F4[0x14] = "DNA_dino_d2_l_joint";
extern const char lbl_803D8308[0x14] = "DNA_dino_d2_m_joint";
extern const void *const DNStartDino_tail_rodata_803D831C[54] = {lbl_803D8114, DNStartDino_tail_rodata_803D77B0, lbl_803D8128, DNStartDino_tail_rodata_803D7804, lbl_803D813C, DNStartDino_tail_rodata_803D7888, lbl_803D8150, DNStartDino_tail_rodata_803D78DC, lbl_803D8164, DNStartDino_tail_rodata_803D78DC, lbl_803D8178, DNStartDino_tail_rodata_803D7930, lbl_803D818C, DNStartDino_tail_rodata_803D7994, lbl_803D81A0, DNStartDino_tail_rodata_803D79E8, lbl_803D81B4, DNStartDino_tail_rodata_803D7A3C, lbl_803D81C8, DNStartDino_tail_rodata_803D7A90, lbl_803D81DC, DNStartDino_tail_rodata_803D7AE4, lbl_803D81F0, DNStartDino_tail_rodata_803D7B38, lbl_803D8204, DNStartDino_tail_rodata_803D7B8C, lbl_803D8218, DNStartDino_tail_rodata_803D7C38, lbl_803D822C, DNStartDino_tail_rodata_803D7C8C, lbl_803D8240, DNStartDino_tail_rodata_803D7D00, lbl_803D8254, DNStartDino_tail_rodata_803D7D84, lbl_803D8268, DNStartDino_tail_rodata_803D7DE0, lbl_803D827C, DNStartDino_tail_rodata_803D7E8C, lbl_803D8290, DNStartDino_tail_rodata_803D7EF0, lbl_803D82A4, DNStartDino_tail_rodata_803D7F44, lbl_803D82B8, DNStartDino_tail_rodata_803D7F98, lbl_803D82CC, DNStartDino_tail_rodata_803D7FEC, lbl_803D82E0, DNStartDino_tail_rodata_803D8040, lbl_803D82F4, DNStartDino_tail_rodata_803D809C, lbl_803D8308, DNStartDino_tail_rodata_803D80F0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D83F4[6] = { { 0, 0, -70.0f }, { 60, 0, -65.0f }, { 120, 0, -55.0f }, { 360, 0, -72.0f }, { 420, 0, -70.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8424[6] = { { 0, 0, 12.0f }, { 60, 0, 12.0f }, { 120, 0, 20.0f }, { 360, 0, 14.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8454[6] = { { 0, 0, 12.0f }, { 60, 0, 20.0f }, { 120, 0, 15.0f }, { 360, 0, 15.0f }, { 420, 0, 12.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8484[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D83F4, DNStartDino_tail_rodata_803D8424, DNStartDino_tail_rodata_803D8454, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D84A8[5] = { { 0, 0, 20.0f }, { 60, 0, 30.0f }, { 360, 0, 25.0f }, { 420, 0, 20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D84D0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D84A8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D84F4[10] = { { 0, 0, 25.0f }, { 60, 0, -10.0f }, { 120, 0, -20.0f }, { 180, 0, -40.0f }, { 210, 0, -45.0f }, { 240, 0, -40.0f }, { 300, 0, -18.0f }, { 360, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8544[9] = { { 0, 0, 40.0f }, { 60, 0, 50.0f }, { 120, 0, 50.0f }, { 180, 0, 60.0f }, { 240, 0, 60.0f }, { 300, 0, 38.0f }, { 360, 0, 45.0f }, { 420, 0, 40.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D858C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D84F4, DNStartDino_tail_rodata_803D8544, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D85B0[6] = { { 0, 0, 15.0f }, { 180, 0, 30.0f }, { 210, 0, 30.0f }, { 360, 0, 20.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D85E0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D85B0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8604[9] = { { 0, 0, 15.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { 180, 0, -20.0f }, { 210, 0, -20.0f }, { 300, 0, -8.27f }, { 360, 0, -10.0f }, { 420, 0, 15.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D864C[9] = { { 0, 0, 30.0f }, { 60, 0, 30.0f }, { 120, 0, 25.0f }, { 180, 0, 45.0f }, { 210, 0, 45.0f }, { 300, 0, 30.0f }, { 360, 0, 33.0f }, { 420, 0, 30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8694[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8604, DNStartDino_tail_rodata_803D864C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D86B8[7] = { { 0, 0, 25.0f }, { 120, 0, 20.0f }, { 180, 0, -15.0f }, { 210, 0, -20.0f }, { 300, 0, 20.0f }, { 420, 0, 25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D86F0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D86B8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8714[12] = { { 0, 0, -40.0f }, { 60, 0, -18.7f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 285, 0, -24.15f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8774[12] = { { 0, 0, 60.0f }, { 60, 0, -7.66f }, { 120, 0, -3.33f }, { 180, 0, -20.0f }, { 210, 0, -30.0f }, { 225, 0, -28.79f }, { 240, 0, -12.44f }, { 285, 0, 4.76f }, { 300, 0, 10.0f }, { 360, 0, 30.0f }, { 420, 0, 60.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D87D4[12] = { { 0, 0, 0.0f }, { 60, 0, 69.12f }, { 120, 0, 52.29f }, { 180, 0, 65.0f }, { 210, 0, 75.0f }, { 225, 0, 76.26f }, { 240, 0, 80.0f }, { 285, 0, 58.48f }, { 300, 0, 50.0f }, { 360, 0, 15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8834[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8714, DNStartDino_tail_rodata_803D8774, DNStartDino_tail_rodata_803D87D4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8858[17] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 3.26f }, { 75, 0, 18.0f }, { 90, 0, 21.35f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D88E0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8858, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D8904[0x14] = "DNA_dino_f_a_joint";
extern const char lbl_803D8918[0x14] = "DNA_dino_f_b_joint";
extern const char lbl_803D892C[0x14] = "DNA_dino_f_c_joint";
extern const char lbl_803D8940[0x14] = "DNA_dino_f_d_joint";
extern const char lbl_803D8954[0x14] = "DNA_dino_f_e_joint";
extern const char lbl_803D8968[0x14] = "DNA_dino_f_f_joint";
extern const char lbl_803D897C[0x14] = "DNA_dino_f_g_joint";
extern const char lbl_803D8990[0x14] = "DNA_dino_f_h_joint";
extern const void *const DNStartDino_tail_rodata_803D89A4[18] = {lbl_803D8904, DNStartDino_tail_rodata_803D8484, lbl_803D8918, DNStartDino_tail_rodata_803D84D0, lbl_803D892C, DNStartDino_tail_rodata_803D858C, lbl_803D8940, DNStartDino_tail_rodata_803D85E0, lbl_803D8954, DNStartDino_tail_rodata_803D8694, lbl_803D8968, DNStartDino_tail_rodata_803D86F0, lbl_803D897C, DNStartDino_tail_rodata_803D8834, lbl_803D8990, DNStartDino_tail_rodata_803D88E0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D89EC[6] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 120, 0, -8.0f }, { 360, 0, -2.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8A1C[6] = { { 0, 0, -9.0f }, { 60, 0, -15.0f }, { 120, 0, -12.0f }, { 360, 0, -12.0f }, { 420, 0, -9.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8A4C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D83F4, DNStartDino_tail_rodata_803D89EC, DNStartDino_tail_rodata_803D8A1C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8A70[5] = { { 0, 0, -20.0f }, { 60, 0, -30.0f }, { 360, 0, -25.0f }, { 420, 0, -20.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8A98[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8A70, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8ABC[9] = { { 0, 0, -40.0f }, { 60, 0, -50.0f }, { 120, 0, -50.0f }, { 180, 0, -60.0f }, { 240, 0, -60.0f }, { 300, 0, -38.0f }, { 360, 0, -45.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8B04[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D84F4, DNStartDino_tail_rodata_803D8ABC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8B28[6] = { { 0, 0, -15.0f }, { 180, 0, -30.0f }, { 210, 0, -30.0f }, { 360, 0, -20.0f }, { 420, 0, -15.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8B58[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8B28, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8B7C[9] = { { 0, 0, -30.0f }, { 60, 0, -30.0f }, { 120, 0, -25.0f }, { 180, 0, -45.0f }, { 210, 0, -45.0f }, { 300, 0, -30.0f }, { 360, 0, -33.0f }, { 420, 0, -30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8BC4[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8604, DNStartDino_tail_rodata_803D8B7C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8BE8[7] = { { 0, 0, -25.0f }, { 120, 0, -20.0f }, { 180, 0, 15.0f }, { 210, 0, 20.0f }, { 300, 0, -20.0f }, { 420, 0, -25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8C20[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8BE8, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8C44[11] = { { 0, 0, -40.0f }, { 60, 0, -22.71f }, { 90, 0, -30.0f }, { 120, 0, -20.0f }, { 180, 0, -10.0f }, { 225, 0, -22.0f }, { 255, 0, -15.0f }, { 300, 0, -15.0f }, { 360, 0, -30.0f }, { 420, 0, -40.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8C9C[10] = { { 0, 0, -60.0f }, { 60, 0, 6.51f }, { 120, 0, -15.0f }, { 180, 0, 20.0f }, { 210, 0, 30.0f }, { 240, 0, 12.44f }, { 300, 0, -10.0f }, { 360, 0, -30.0f }, { 420, 0, -60.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D8CEC[10] = { { 0, 0, 0.0f }, { 60, 0, -61.1f }, { 120, 0, -50.0f }, { 180, 0, -65.0f }, { 210, 0, -75.0f }, { 240, 0, -80.0f }, { 300, 0, -65.47f }, { 360, 0, -15.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8D3C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8C44, DNStartDino_tail_rodata_803D8C9C, DNStartDino_tail_rodata_803D8CEC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8D60[16] = { { 0, 0, 0.0f }, { 15, 0, 3.0f }, { 30, 0, 0.0f }, { 45, 0, 15.0f }, { 60, 0, 13.0f }, { 75, 0, 18.0f }, { 120, 0, 0.0f }, { 210, 0, 3.0f }, { 225, 0, 0.0f }, { 240, 0, 15.0f }, { 255, 0, 13.0f }, { 270, 0, 18.0f }, { 360, 0, 0.0f }, { 375, 0, 3.0f }, { 420, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8DE0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8D60, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D8E04[0x14] = "DNA_dino_fr_a_joint";
extern const char lbl_803D8E18[0x14] = "DNA_dino_fr_b_joint";
extern const char lbl_803D8E2C[0x14] = "DNA_dino_fr_c_joint";
extern const char lbl_803D8E40[0x14] = "DNA_dino_fr_d_joint";
extern const char lbl_803D8E54[0x14] = "DNA_dino_fr_e_joint";
extern const char lbl_803D8E68[0x14] = "DNA_dino_fr_f_joint";
extern const char lbl_803D8E7C[0x14] = "DNA_dino_fr_g_joint";
extern const char lbl_803D8E90[0x14] = "DNA_dino_fr_h_joint";
extern const void *const DNStartDino_tail_rodata_803D8EA4[18] = {lbl_803D8E04, DNStartDino_tail_rodata_803D8A4C, lbl_803D8E18, DNStartDino_tail_rodata_803D8A98, lbl_803D8E2C, DNStartDino_tail_rodata_803D8B04, lbl_803D8E40, DNStartDino_tail_rodata_803D8B58, lbl_803D8E54, DNStartDino_tail_rodata_803D8BC4, lbl_803D8E68, DNStartDino_tail_rodata_803D8C20, lbl_803D8E7C, DNStartDino_tail_rodata_803D8D3C, lbl_803D8E90, DNStartDino_tail_rodata_803D8DE0, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D8EEC[3] = { { 0, 0, 0.0f }, { 60, 0, 1080.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8F04[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8EEC, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D8F28[0xC] = "DNA_y_joint";
extern const char lbl_803D8F34[0x10] = "DNA_y1_joint";
extern const char lbl_803D8F44[0x10] = "DNA_y2_joint";
extern const char lbl_803D8F54[0x10] = "DNA_y3_joint";
extern const void *const DNStartDino_tail_rodata_803D8F64[10] = {lbl_803D8F28, DNStartDino_tail_rodata_803D8F04, lbl_803D8F34, DNStartDino_tail_rodata_803D8F04, lbl_803D8F44, DNStartDino_tail_rodata_803D8F04, lbl_803D8F54, DNStartDino_tail_rodata_803D8F04, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D8F8C[4] = { { 0, 0, 15.0f }, { 180, 0, 105.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8FAC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8F8C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D8FD0[4] = { { 0, 0, 75.0f }, { 180, 0, -15.0f }, { 360, 0, 75.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D8FF0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D8FD0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9014[4] = { { 0, 0, -165.0f }, { 180, 0, -75.0f }, { 360, 0, -165.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9034[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9014, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9058[4] = { { 0, 0, -105.0f }, { 180, 0, -200.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9078[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9058, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D909C[4] = { { 0, 0, 15.0f }, { 180, 0, -75.0f }, { 360, 0, 15.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D90BC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D909C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D90E0[4] = { { 0, 0, -105.0f }, { 180, 0, -15.0f }, { 360, 0, -105.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9100[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D90E0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9124[4] = { { 0, 0, -155.0f }, { 180, 0, -260.0f }, { 360, 0, -155.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9144[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9124, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9168[4] = { { 0, 0, 70.0f }, { 180, 0, 165.0f }, { 360, 0, 70.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9188[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9168, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D91AC[0x18] = "DNA_slight_a_a_joint";
extern const char lbl_803D91C4[0x18] = "DNA_slight_a_b_joint";
extern const char lbl_803D91DC[0x18] = "DNA_slight_a_c_joint";
extern const char lbl_803D91F4[0x18] = "DNA_slight_a_d_joint";
extern const char lbl_803D920C[0x18] = "DNA_slight_a_e_joint";
extern const char lbl_803D9224[0x18] = "DNA_slight_a_f_joint";
extern const char lbl_803D923C[0x18] = "DNA_slight_a_g_joint";
extern const char lbl_803D9254[0x18] = "DNA_slight_a_h_joint";
extern const void *const DNStartDino_tail_rodata_803D926C[18] = {lbl_803D91AC, DNStartDino_tail_rodata_803D8FAC, lbl_803D91C4, DNStartDino_tail_rodata_803D8FF0, lbl_803D91DC, DNStartDino_tail_rodata_803D9034, lbl_803D91F4, DNStartDino_tail_rodata_803D9078, lbl_803D920C, DNStartDino_tail_rodata_803D90BC, lbl_803D9224, DNStartDino_tail_rodata_803D9100, lbl_803D923C, DNStartDino_tail_rodata_803D9144, lbl_803D9254, DNStartDino_tail_rodata_803D9188, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D92B4[8] = { { 0, 0, 3729.86f }, { 60, 0, 3796.36f }, { 70, 0, 3791.36f }, { 78, 0, 3793.36f }, { 280, 0, 3793.36f }, { 310, 0, 3796.36f }, { 340, 0, 3729.86f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D92F4[8] = { { 0, 0, -2699.58f }, { 60, 0, -2777.63f }, { 70, 0, -2772.63f }, { 78, 0, -2774.62f }, { 280, 0, -2774.63f }, { 310, 0, -2777.63f }, { 340, 0, -2699.58f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9334[9] = {DNStartDino_tail_rodata_803D92B4, (const void *)0x00000000, DNStartDino_tail_rodata_803D92F4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9358[15] = { { 0, 0, 12.0f }, { 30, 0, 12.0f }, { 60, 0, 14.0f }, { 90, 0, 0.0f }, { 110, 0, 0.0f }, { 130, 0, 12.0f }, { 175, 0, 13.0f }, { 220, 0, 12.0f }, { 240, 0, 9.0f }, { 250, 0, 9.0f }, { 270, 0, 11.5f }, { 280, 0, 12.0f }, { 310, 0, 13.5f }, { 340, 0, 12.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D93D0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9358, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D93F4[13] = { { 0, 0, 9.0f }, { 30, 0, 9.0f }, { 60, 0, 12.0f }, { 90, 0, 3.0f }, { 110, 0, 3.0f }, { 130, 0, 6.0f }, { 160, 0, 9.0f }, { 220, 0, 6.0f }, { 250, 0, 12.0f }, { 280, 0, 6.0f }, { 310, 0, 12.0f }, { 340, 0, 9.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D945C[7] = { { 0, 0, 6.0f }, { 130, 0, 6.0f }, { 160, 0, 6.0f }, { 210, 0, 0.0f }, { 240, 0, 0.0f }, { 280, 0, 6.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9494[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D93F4, DNStartDino_tail_rodata_803D945C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D94B8[14] = { { 0, 0, -23.0f }, { 30, 0, -23.0f }, { 60, 0, -19.0f }, { 90, 0, -26.0f }, { 110, 0, -26.0f }, { 130, 0, -23.0f }, { 160, 0, -30.0f }, { 190, 0, -28.0f }, { 220, 0, -24.0f }, { 250, 0, -20.0f }, { 280, 0, -23.0f }, { 310, 0, -12.0f }, { 340, 0, -23.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D9528[10] = { { 0, 0, 6.0f }, { 60, 0, 6.0f }, { 110, 0, 18.0f }, { 130, 0, 25.0f }, { 160, 0, 25.0f }, { 210, 0, -6.0f }, { 240, 0, -6.0f }, { 280, 0, 25.0f }, { 310, 0, 6.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9578[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D94B8, DNStartDino_tail_rodata_803D9528, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D959C[13] = { { 0, 0, -30.0f }, { 30, 0, -30.0f }, { 60, 0, -28.5f }, { 90, 0, -40.5f }, { 110, 0, -40.5f }, { 130, 0, -44.5f }, { 150, 0, -44.5f }, { 190, 0, -40.5f }, { 220, 0, -43.0f }, { 250, 0, -38.5f }, { 280, 0, -44.5f }, { 310, 0, -30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9604[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D959C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9628[13] = { { 0, 0, 3.0f }, { 30, 0, 3.0f }, { 60, 0, 0.0f }, { 90, 0, 24.0f }, { 110, 0, 24.0f }, { 130, 0, 32.0f }, { 150, 0, 32.0f }, { 190, 0, 24.0f }, { 220, 0, 29.0f }, { 250, 0, 20.0f }, { 280, 0, 32.0f }, { 310, 0, 3.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9690[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9628, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D96B4[10] = { { 0, 0, -19.0f }, { 40, 0, -19.0f }, { 70, 0, -3.0f }, { 100, 0, -24.0f }, { 130, 0, -19.0f }, { 175, 0, -16.0f }, { 220, 0, -19.0f }, { 250, 0, -8.0f }, { 280, 0, -19.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9704[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D96B4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9728[10] = { { 0, 0, -50.0f }, { 40, 0, -50.0f }, { 70, 0, -40.0f }, { 100, 0, -50.0f }, { 130, 0, -50.0f }, { 175, 0, -45.0f }, { 220, 0, -50.0f }, { 250, 0, -53.0f }, { 280, 0, -50.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9778[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9728, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D979C[8] = { { 0, 0, 0.0f }, { 20, 0, 20.0f }, { 40, 0, 20.0f }, { 60, 0, 0.0f }, { 310, 0, 0.0f }, { 325, 0, -10.0f }, { 340, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D97DC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D979C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D9800[0x14] = "DNA_dino_e_a_joint";
extern const char lbl_803D9814[0x14] = "DNA_dino_e_b_joint";
extern const char lbl_803D9828[0x14] = "DNA_dino_e_c_joint";
extern const char lbl_803D983C[0x14] = "DNA_dino_e_d_joint";
extern const char lbl_803D9850[0x14] = "DNA_dino_e_e_joint";
extern const char lbl_803D9864[0x14] = "DNA_dino_e_f_joint";
extern const char lbl_803D9878[0x14] = "DNA_dino_e_g_joint";
extern const char lbl_803D988C[0x14] = "DNA_dino_e_h_joint";
extern const char lbl_803D98A0[0x14] = "DNA_dino_e_i_joint";
extern const void *const DNStartDino_tail_rodata_803D98B4[20] = {lbl_803D9800, DNStartDino_tail_rodata_803D9334, lbl_803D9814, DNStartDino_tail_rodata_803D93D0, lbl_803D9828, DNStartDino_tail_rodata_803D9494, lbl_803D983C, DNStartDino_tail_rodata_803D9578, lbl_803D9850, DNStartDino_tail_rodata_803D9604, lbl_803D9864, DNStartDino_tail_rodata_803D9690, lbl_803D9878, DNStartDino_tail_rodata_803D9704, lbl_803D988C, DNStartDino_tail_rodata_803D9778, lbl_803D98A0, DNStartDino_tail_rodata_803D97DC, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D9904[8] = { { 0, 0, 362.0f }, { 30, 0, 231.0f }, { 45, 0, 241.0f }, { 60, 0, 231.0f }, { 220, 0, 231.0f }, { 240, 0, 226.0f }, { 270, 0, 362.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9944[9] = {(const void *)0x00000000, DNStartDino_tail_rodata_803D9904, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9968[7] = { { 0, 0, 45.0f }, { 60, 0, 45.0f }, { 100, 0, 48.0f }, { 140, 0, 45.0f }, { 180, 0, 42.0f }, { 220, 0, 45.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D99A0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9968, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D99C4[11] = { { 0, 0, 30.0f }, { 45, 0, 45.0f }, { 60, 0, 40.0f }, { 100, 0, 38.0f }, { 140, 0, 40.0f }, { 180, 0, 38.0f }, { 220, 0, 40.0f }, { 240, 0, 40.0f }, { 255, 0, 50.0f }, { 270, 0, 30.0f }, { -1, 0, 0.0f } };
extern const TrackKey DNStartDino_tail_rodata_803D9A1C[7] = { { 0, 0, 0.0f }, { 60, 0, 0.0f }, { 100, 0, 6.0f }, { 140, 0, 0.0f }, { 180, 0, -6.0f }, { 220, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9A54[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D99C4, DNStartDino_tail_rodata_803D9A1C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9A78[9] = { { 0, 0, -65.0f }, { 45, 0, -60.0f }, { 60, 0, -65.0f }, { 220, 0, -65.0f }, { 230, 0, -70.0f }, { 240, 0, -65.0f }, { 255, 0, -55.0f }, { 270, 0, -65.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9AC0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9A78, DNStartDino_tail_rodata_803D9A1C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9AE4[10] = { { 0, 0, -30.0f }, { 30, 0, -40.0f }, { 45, 0, -37.5f }, { 60, 0, -40.0f }, { 100, 0, -37.5f }, { 140, 0, -40.0f }, { 180, 0, -37.5f }, { 220, 0, -40.0f }, { 240, 0, -30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9B34[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9AE4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9B58[10] = { { 0, 0, 0.0f }, { 30, 0, 30.0f }, { 45, 0, 15.0f }, { 60, 0, 20.0f }, { 100, 0, 15.0f }, { 140, 0, 20.0f }, { 180, 0, 15.0f }, { 220, 0, 20.0f }, { 240, 0, 0.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9BA8[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9B58, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D9BCC[0x14] = "DNA_dino_er_a_joint";
extern const char lbl_803D9BE0[0x14] = "DNA_dino_er_b_joint";
extern const char lbl_803D9BF4[0x14] = "DNA_dino_er_c_joint";
extern const char lbl_803D9C08[0x14] = "DNA_dino_er_d_joint";
extern const char lbl_803D9C1C[0x14] = "DNA_dino_er_e_joint";
extern const char lbl_803D9C30[0x14] = "DNA_dino_er_f_joint";
extern const void *const DNStartDino_tail_rodata_803D9C44[14] = {lbl_803D9BCC, DNStartDino_tail_rodata_803D9944, lbl_803D9BE0, DNStartDino_tail_rodata_803D99A0, lbl_803D9BF4, DNStartDino_tail_rodata_803D9A54, lbl_803D9C08, DNStartDino_tail_rodata_803D9AC0, lbl_803D9C1C, DNStartDino_tail_rodata_803D9B34, lbl_803D9C30, DNStartDino_tail_rodata_803D9BA8, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const TrackKey DNStartDino_tail_rodata_803D9C7C[4] = { { 0, 0, 10.0f }, { 60, 0, 25.0f }, { 120, 0, 10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9C9C[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9C7C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9CC0[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9CE0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9CC0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9D04[4] = { { 0, 0, 1.5f }, { 25, 0, 1.0f }, { 40, 0, 1.5f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9D24[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9D04, DNStartDino_tail_rodata_803D9D04, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9D48[4] = { { 0, 0, -25.0f }, { 60, 0, -20.0f }, { 120, 0, -25.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9D68[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9D48, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9D8C[4] = { { 0, 0, -10.0f }, { 60, 0, -25.0f }, { 120, 0, -10.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9DAC[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9D8C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const TrackKey DNStartDino_tail_rodata_803D9DD0[4] = { { 0, 0, -30.0f }, { 60, 0, -35.0f }, { 120, 0, -30.0f }, { -1, 0, 0.0f } };
extern const void *const DNStartDino_tail_rodata_803D9DF0[9] = {(const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, DNStartDino_tail_rodata_803D9DD0, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803D9E14[0x18] = "DNA_sgate_la_a_joint";
extern const char lbl_803D9E2C[0x18] = "DNA_sgate_la_b_joint";
extern const char lbl_803D9E44[0x18] = "DNA_sgate_la_c_joint";
extern const char lbl_803D9E5C[0x18] = "DNA_sgate_la_d_joint";
extern const char lbl_803D9E74[0x18] = "DNA_sgate_ra_a_joint";
extern const char lbl_803D9E8C[0x18] = "DNA_sgate_ra_b_joint";
extern const char lbl_803D9EA4[0x18] = "DNA_sgate_ra_c_joint";
extern const char lbl_803D9EBC[0x18] = "DNA_sgate_ra_d_joint";
extern const void *const DNStartDino_tail_rodata_803D9ED4[18] = {lbl_803D9E14, DNStartDino_tail_rodata_803D9C9C, lbl_803D9E2C, DNStartDino_tail_rodata_803D9CE0, lbl_803D9E44, DNStartDino_tail_rodata_803D9D24, lbl_803D9E5C, DNStartDino_tail_rodata_803D9D68, lbl_803D9E74, DNStartDino_tail_rodata_803D9DAC, lbl_803D9E8C, DNStartDino_tail_rodata_803D9DF0, lbl_803D9EA4, DNStartDino_tail_rodata_803D9D24, lbl_803D9EBC, DNStartDino_tail_rodata_803D9D68, (const void *)0x00000000, DNStartDino_tail_rodata_803D11B8};
extern const char lbl_803D9F1C[0x14] = "DNA_airship_as.dat";
extern const char lbl_803D9F30[0x10] = "DNA_dino_al.dat";
extern const char lbl_803D9F40[0x14] = "DNA_dino_alr.dat";
extern const char lbl_803D9F54[0x10] = "DNA_dino_as.dat";
extern const char lbl_803D9F64[0x14] = "DNA_dino_asr.dat";
extern const char lbl_803D9F78[0x10] = "DNA_dino_c.dat";
extern const char lbl_803D9F88[0x10] = "DNA_dino_d.dat";
extern const char lbl_803D9F98[0x10] = "DNA_dino_f.dat";
extern const char lbl_803D9FA8[0x10] = "DNA_dino_fr.dat";
extern const char lbl_803D9FB8[0x10] = "DNA_Rlamp_a.dat";
extern const void *const lbl_803D9FC8[53] = {(const void *)TEXT_WORD('D', 'N', 'A', '_'), (const void *)TEXT_WORD('s', 'p', 'o', 't'), (const void *)TEXT_WORD('l', 'i', 'g', 'h'), (const void *)TEXT_WORD('t', '_', 'a', '.'), (const void *)TEXT_WORD('d', 'a', 't', 0), lbl_803D9F1C, DNStartDino_tail_rodata_803D5DFC, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F30, DNStartDino_tail_rodata_803D6670, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F40, DNStartDino_tail_rodata_803D6788, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F54, DNStartDino_tail_rodata_803D6CB4, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F64, DNStartDino_tail_rodata_803D6E40, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F78, DNStartDino_tail_rodata_803D7708, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F88, DNStartDino_tail_rodata_803D831C, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9F98, DNStartDino_tail_rodata_803D89A4, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9FA8, DNStartDino_tail_rodata_803D8EA4, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9FB8, DNStartDino_tail_rodata_803D8F64, (const void *)0x00000000, (const void *)0x00000000, lbl_803D9FC8, DNStartDino_tail_rodata_803D926C, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803DA09C[0x10] = "DNA_dino_e.dat";
extern const char lbl_803DA0AC[0x10] = "DNA_dino_er.dat";
extern const void *const lbl_803DA0BC[4] = {lbl_803DA09C, DNStartDino_tail_rodata_803D98B4, (const void *)0x00000000, (const void *)0x00000000};
extern const void *const lbl_803DA0CC[8] = {lbl_803DA0AC, DNStartDino_tail_rodata_803D9C44, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const char lbl_803DA0EC[0x14] = "DNA_startgate_a.dat";
extern const void *const lbl_803DA100[8] = {lbl_803DA0EC, DNStartDino_tail_rodata_803D9ED4, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000, (const void *)0x00000000};
extern const float DNStartDino_tail_rodata_803DA120[3] = {1.0f, 0.2f, 1.0f};
extern const float lbl_803DA12C[4] = {300.0f, -7900.0f, 1500.0f, -300.0f};
extern const float lbl_803DA13C[4] = {0.0f, -5400.0f, 1200.0f, -3500.0f};

Vec3f DNStartDino_tail_data_804EE0E0 = {30.0f * DNStartDino_tail_rodata_803DA120[0], 80.0f * DNStartDino_tail_rodata_803DA120[1], 0.0f};

static inline float JObjGetTranslationX(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB574, 0x3F1, lbl_806DB57C);
    }
    return jobj->translate.x;
}

static inline float JObjGetTranslationY(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB574, 0x3FD, lbl_806DB57C);
    }
    return jobj->translate.y;
}

static inline float JObjGetTranslationZ(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB574, 0x409, lbl_806DB57C);
    }
    return jobj->translate.z;
}

static inline unsigned char JObjMtxIsDirty(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB574, 0x25D, lbl_806DB57C);
    }
    unsigned int flags = jobj->flags;
    unsigned char dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        dirty = 1;
    }
    return dirty;
}

static inline void JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj == 0) {
        __assert(lbl_806DB574, 0x47C, lbl_806DB57C);
    }
    if (jobj != 0) {
        if (JObjMtxIsDirty(jobj)) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

static inline float (*JObjGetMtx(HSD_JObj *jobj))[4] {
    JObjSetupMatrix(jobj);
    return jobj->mtx;
}

static inline void SetEmberPosition(Ember *ember, const Vec3f *position, float velocityZ) {
    float half;
    float vx, vy, vz;
    float sx, sy, sz;
    float px, py, pz;
    half = lbl_806DB508;
    sx = DNStartDino_tail_data_804EE0E0.x;
    sy = DNStartDino_tail_data_804EE0E0.y;
    sz = DNStartDino_tail_data_804EE0E0.z;
    ember->vel.z = velocityZ;
    /* fakematch (register allocation): reloading each velocity component keeps
     * the scaled results in the scale vector's FPRs.
     * natural: read ember->vel directly. */
    const volatile Vec3f &velocity = ember->vel;
    vx = velocity.x;
    px = position->x;
    sx = vx * sx;
    ember->pos.x = half * sx + px;
    vy = velocity.y;
    py = position->y;
    sy = vy * sy;
    ember->pos.y = half * sy + py;
    vz = velocity.z;
    pz = position->z;
    sz = vz * sz;
    ember->pos.z = half * sz + pz;
}

static inline void DrawHinoko(Hinoko *h) {
    int c;
    int i;
    if (h->model && h->joints[0] && h->joints[1] && h->joints[2] && Cull_SphereVisible(h->pos, lbl_806DB540)) {
        for (c = 0; c < 3; c++) {
            Mtx em;
            GXChannel ch(h->joints[c], HSD_JObjGetDObj(h->joints[c]), 0x40000000, 1);
            for (i = 0; i < 20; i++) {
                if (h->embers[i].active && h->embers[i].color == c) {
                    PSMTXScale(em, h->embers[i].scale, h->embers[i].scale, h->embers[i].scale);
                    em[0][3] = h->embers[i].pos.x;
                    em[1][3] = h->embers[i].pos.y;
                    em[2][3] = h->embers[i].pos.z;
                    Object_SetColorAlphaOnly(h->model, h->embers[i].alpha, 0);
                    ch.PushTransform(em);
                }
            }
        }
    }
}

/* Members in reverse address order: -inline deferred generates them last to first. */
clDNStartDino::clDNStartDino(HSD_JObj *at) {
    gate = 0;
    anim = 0;
    unused = 0;
    fire = 0;
    f1C = lbl_806DB524;
    rnd = 0;
    fireOn = 0;
    cooldown = 0;
    hideGate = 0;
    hideFire = 0;
    timer = 0;
    challenge = 0;
    DebugPrintf(" CreateMapEffect : clDNStartDino\n");
    anim = new GateAnim;
    if (g_cupId >= 9) {
        challenge = 1;
        gate = new clNormal3D("DNA_startgate_challenge.dat", 0);
        anim->Load("DNA_startgate_challenge.dat", 0, gate, lbl_803DA100);
    } else {
        gate = new clNormal3D(lbl_803DA0EC, 0);
        anim->Load(lbl_803DA0EC, 0, gate, lbl_803DA100);
    }
    if (gate && at) {
        Object_SetJObjPositionX(gate, JObjGetTranslationX(at));
        Object_SetJObjPositionY(gate, JObjGetTranslationY(at));
        Object_SetJObjField40(gate, JObjGetTranslationZ(at));
    }
    clNormal3D_SetScale(gate, lbl_806DB524, 0, lbl_806DB534, lbl_806DB524, lbl_806DB524);
    if (gate) {
        fireL = ResolveJointByName(gate, "DNA_FIRE_L_joint");
        fireR = ResolveJointByName(gate, "DNA_FIRE_R_joint");
    }
    fire = new clNormal3D("koopa_fire.dat", 1);
    if (fire) {
        JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(fire), 1);
        HSD_JObjSetFlags(Archive_GetRootJObj(fire), 0x200);
    }
    for (int i = 0; i < 20; i++) {
        puffs[i].active = 0;
    }
    for (int i = 0; i < 2; i++) {
        firePos[i].x = firePos[i].y = firePos[i].z = lbl_806DB524;
        fireDir[i].x = fireDir[i].y = fireDir[i].z = lbl_806DB524;
        freePuffs[0] = 0;
    }
    hinoko = new Hinoko;
}

clDNStartDino::~clDNStartDino() {
    SoundMgr_Stop(0x34);
    if (anim) {
        delete anim;
        anim = 0;
    }
    if (gate) {
        delete gate;
        gate = 0;
    }
    if (unused) {
        delete unused;
        unused = 0;
    }
    if (fire) {
        delete fire;
        fire = 0;
    }
    if (hinoko) {
        delete hinoko;
        hinoko = 0;
    }
    DebugPrintf(" DeleteMapEffect : clDNStartDino\n");
}

void clDNStartDino::Update() {
    Vec3f local;
    Vec3f eye9;
    Vec3f eye;
    if (gate == 0 || fire == 0) {
        return;
    }
    {
    if (!IsRaceStarted()) {
        hideGate = 0;
        hideFire = 1;
        Animate();
        return;
    }
    hideFire = 1;
    hideGate = 1;
    if (g_cupId >= 9) {
        CObj_LoadProjMatrix(GetCourseScene3D(), &eye9);
        float z = eye9.z;
        hideGate = 0;
        hideFire = 0;
        if (z >= lbl_806DB544) {
            if (jointSet != 0) {
                fireL = ResolveJointByName(gate, "DNA_FIRE_L_joint");
                fireR = ResolveJointByName(gate, "DNA_FIRE_R_joint");
            }
        } else if (jointSet != 1) {
            fireL = ResolveJointByName(gate, "DNA_FIRE_L_1_joint");
            fireR = ResolveJointByName(gate, "DNA_FIRE_R_1_joint");
        }
    } else {
        CObj_LoadProjMatrix(GetCourseScene3D(), &eye);
        if (eye.x >= lbl_803DA13C[0] && eye.x <= lbl_803DA13C[2]) {
            if (eye.z >= lbl_803DA13C[1] && eye.z <= lbl_803DA13C[3]) {
                hideFire = 0;
            }
            if (eye.z >= lbl_803DA12C[1] && eye.z <= lbl_803DA12C[3]) {
                hideGate = 0;
            }
        }
    }
    if (g_gameMode == 2) {
        Animate();
        return;
    }
    if (hideFire == 0) {
        if (fireOn == 0) {
            fireOn = 1;
            hinoko->active = 1;
        }
    } else if (fireOn != 0) {
        SoundMgr_Stop(0x34);
        fireOn = 0;
        hinoko->active = 0;
    }
    if (timer < 0) {
        SoundMgr_Stop(0x34);
        fireOn = 0;
        hinoko->active = 0;
    }
    if (fireOn == 1) {
        local.x = DNStartDino_tail_data_806D05D0;
        local.y = DNStartDino_tail_data_806D05D4;
        local.z = DNStartDino_tail_data_806D05D8;
        float (*mm)[4] = JObjGetMtx(fireL);
        PSMTXMultVecSR(mm, &local, &fireDir[0]);
        firePos[0].x = mm[0][3];
        firePos[0].y = mm[1][3];
        firePos[0].z = mm[2][3];
        mm = JObjGetMtx(fireR);
        PSMTXMultVecSR(mm, &local, &fireDir[1]);
        firePos[1].x = mm[0][3];
        firePos[1].y = mm[1][3];
        firePos[1].z = mm[2][3];
        SoundMgr_SetPos(0x34, firePos);
        hinoko->SetPos(firePos);
        hinoko->SetDir(fireDir);
    }
    int nfree = 0;
    for (int i = 0; i < 20; i++) {
        if (!puffs[i].active) {
            if (nfree < 2) {
                freePuffs[nfree++] = &puffs[i];
            }
        } else {
            FirePuff *p = &puffs[i];
            p->pos.x = p->vel.x * p->speed + p->pos.x;
            p->pos.y = p->vel.y * p->speed + p->pos.y;
            p->pos.z = p->vel.z * p->speed + p->pos.z;
            p->scale += p->dscale;
            p->vel.y += p->lift;
            p->speed -= lbl_806DB514;
            p->alpha -= p->fade;
            p->dscale *= lbl_806DB548;
            if (p->alpha <= lbl_806DB524) {
                p->active = 0;
            }
        }
    }
    if (hideFire == 0) {
        if (cooldown == 0 && fireOn == 1) {
            SpawnFire();
        }
        if (++timer > 180) {
            f1C = lbl_806DB524;
            timer = -125;
        }
        Animate();
    } else {
        if (timer < 0) {
            timer++;
        }
        if (timer > 0) {
            if (++timer > 180) {
                timer = 0;
            }
        }
    }
    if (cooldown != 0) {
        cooldown--;
    }
    hinoko->Update();
    }
}

void clDNStartDino::SpawnFire() {
    for (int i = 0; i < 2; i++) {
        FirePuff *p = freePuffs[i];
        if (p) {
            float n = lbl_806DB54C * (lbl_80495A94[rnd] - lbl_806DB508);
            p->vel.x = fireDir[i].x;
            p->vel.y = fireDir[i].y;
            p->vel.z = fireDir[i].z + n;
            p->pos.x = firePos[i].x;
            p->pos.y = firePos[i].y;
            p->pos.z = firePos[i].z;
            p->scale = lbl_806DB550;
            p->alpha = lbl_806DB534;
            p->lift = lbl_806DB530 * n;
            if (n < lbl_806DB524) {
                n = -n;
            }
            n = n / lbl_806DB54C;
            float s = lbl_806DB534 - n;
            if (lbl_80495A94[rnd] >= lbl_806DB558) {
                s = lbl_806DB554;
            }
            p->speed = lbl_806DB560 * s + lbl_806DB55C;
            p->dscale = lbl_806DB568 * n + lbl_806DB564;
            p->fade = lbl_806DB570 * n + lbl_806DB56C;
            p->active = 1;
            freePuffs[i] = 0;
        }
    }
    cooldown = 5;
    if (++rnd >= 48) {
        rnd = 0;
    }
}

void clDNStartDino::Draw() {
    Mtx m;
    Hinoko *h;
    int c;
    int i;

    if (hideGate == 1) {
        return;
    }
    if (gate) {
        Object_RenderJObjTree(gate, 7);
    }
    if (hideFire == 1) {
        return;
    }
    if (fire) {
        GXChannel ch(Archive_GetRootJObj(fire), HSD_JObjGetDObj(Archive_GetRootJObj(fire)), 0x40000000, 1);
        for (i = 0; i < 20; i++) {
            if (puffs[i].active) {
                PSMTXScale(m, puffs[i].scale, puffs[i].scale, puffs[i].scale);
                m[0][3] = puffs[i].pos.x;
                m[1][3] = puffs[i].pos.y;
                m[2][3] = puffs[i].pos.z;
                Object_SetColorAlphaOnly(fire, puffs[i].alpha, 0);
                ch.PushTransform(m);
            }
        }
    }
    DrawHinoko(hinoko);
}

void Hinoko::Update() {
    if (model == 0) {
        return;
    }
    for (int i = 0; i < 20; i++) {
        Ember *e = &embers[i];
        if (e->active == 1) {
            e->pos.x += e->vel.x * e->speed * (lbl_806DB50C * Rand() + lbl_806DB508);
            e->pos.y += e->vel.y * e->speed + lbl_806DB510 * Rand();
            e->pos.z += e->vel.z * e->speed + (Rand() - lbl_806DB508);
            e->vel.x += e->accel.x;
            e->vel.y += e->accel.y;
            e->vel.z += e->accel.z;
            e->speed -= lbl_806DB514;
            e->scale += lbl_806DB518;
            e->alpha -= lbl_806DB51C;
            e->vel.y *= lbl_806DB520;
            if (e->alpha <= lbl_806DB524) {
                e->active = 0;
            }
        } else if (active == 1 && cooldown == 0) {
            Spawn();
        }
    }
    if (cooldown != 0) {
        cooldown--;
    }
}

void Hinoko::Spawn() {
    int k = 0;
    for (int i = 0; i < 2; i++) {
        for (; k < 20; k++) {
            if (embers[k].active != 1) {
                embers[k].active = 1;
                embers[k].vel.x = dir[i].x * (lbl_806DB50C * Rand() + lbl_806DB508);
                embers[k].vel.y = dir[i].y;
                float sample = Rand();
                float velocityZ = lbl_806DB50C;
                velocityZ = velocityZ * (sample - lbl_806DB508) + dir[i].z;
                SetEmberPosition(&embers[k], &pos[i], velocityZ);
                embers[k].color = lbl_806DB528 * Rand();
                embers[k].speed = lbl_806DB52C;
                embers[k].scale = lbl_806DB530;
                embers[k].alpha = lbl_806DB534;
                embers[k].accel.x = lbl_806DB524;
                embers[k].accel.y = lbl_806DB538 * Rand() - lbl_806DB53C;
                embers[k].accel.z = lbl_806DB530 * (Rand() - lbl_806DB508);
                break;
            }
        }
    }
    cooldown = 15;
}

/* Defined last, so generated first: its literals start the string pool ahead
 * of Update's. -inline deferred,auto inlines it into the constructor and the
 * linker drops the out-of-line copy. */
Hinoko::Hinoko() {
    active = 0;
    model = 0;
    cooldown = 0;
    rnd = 0;
    if (g_gameMode != 2) {
        model = new clNormal3D("ef_hinokos.dat", 1);
        joints[0] = ResolveJointByName(model, "_hinoko_o_joint");
        joints[1] = ResolveJointByName(model, "_hinoko_r_joint");
        joints[2] = ResolveJointByName(model, "_hinoko_y_joint");
        JObjTree_SetMObjBufferPreset(Archive_GetRootJObj(model), 1);
        HSD_JObjSetFlags(joints[0], 0x200);
        HSD_JObjSetFlags(joints[1], 0x200);
        HSD_JObjSetFlags(joints[2], 0x200);
        for (int i = 0; i < 2; i++) {
            pos[i].x = pos[i].y = pos[i].z = lbl_806DB524;
            dir[i].x = dir[i].y = dir[i].z = lbl_806DB524;
        }
        for (int i = 0; i < 20; i++) {
            embers[i].active = 0;
        }
    }
}
