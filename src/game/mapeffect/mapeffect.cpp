/*
 * 0x801752C0..0x8017A52C: the course map effects. CreateMapEffect builds the
 * effect for the current cup; each course class fills a parts list with its
 * animated pieces (sounds, texture scrollers, reverb zones, traps) and spawns
 * static particle effects on marker joints. Every member function is defined
 * inline, so the constructors and the virtual methods are emitted as weak
 * copies after the factory, in the order the compiler first needs them; the
 * vtables, typeinfo and RTTI names fall out in the same order.
 * Built with `-sym on` like the original: the inline functions that come
 * from headers (YIState::Update in YIState.h, the course classes' weak
 * members) go to their header's .text after this file's, while the exception
 * table keeps generation order. PartsNode's constructor and Append are
 * defined here, so they stay in this file's .text.
 * Mangled names are bridged in tools/extab_user_renames.json.
 */

#include "game/DegToRad.h"
#include "game/SoundIds.h"
#include "game/types/DrawEffect.h"
#include "game/SceneFog.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/GameIds.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/clsound/ClSound.h"
#include "game/types/HSD_JObj.h"
struct clNormal3D;

#include "game/types/MoveTexDesc.h"
#include "game/types/ZoneVolume.h"

struct DrawEffect;

#include "game/Debug.h"
#include "game/clNormal3D.h"
#include "game/RaceSound.h"
#include "game/clGame.h"
#include "game/DrawEffectPool.h"

#include "game/speed_curves.h"
#include "game/unused_zero.h"
/* x, z corners of the quads whose crossing plays or stops the Yoshi Island
 * ambient sounds (YIState.h). */
extern const float kYIShortRoundSoundQuad[8] = {
    -3192.7f, -4877.9f, 1499.1f, -7294.8f,
    -1086.4f, -14322.7f, -5699.2f, -11342.9f,
};
extern const float kYILongTimerQuad[8] = {
    -598.0f, -6588.7f, 919.8f, -5959.7f,
    562.5f, -13816.3f, -1513.1f, -13018.7f,
};
extern const float kYILongLoopQuad[8] = {
    -1147.2f, -6112.4f, -2561.5f, -7052.4f,
    -6001.2f, -2236.0f, -4558.4f, -1272.3f,
};
static const MoveTexDesc sMoveTexMR[4] = {
    {"MR_highway_mr_neon_a_joint", 0.0f, 0.01f},
    {"MR_highway_Amr_neon_n_joint", 0.0f, 0.01f},
    {"MR_highway_Amr_neon_r_joint", 0.0f, 0.01f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexWC[7] = {
    {"WC_dcity_wc_neon_na_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_nb_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_nc_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_ra_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_rb_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_rc_joint", 0.0f, 0.015f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexWCC[7] = {
    {"WC_dcity_wc_neon_na_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_nb_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_nc_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_ra_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_rb_joint", 0.0f, 0.015f},
    {"WC_dcity_wc_neon_rc_joint", 0.0f, 0.015f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexKP[3] = {
    {"KP_castle_KP_yougan_taki_joint", 0.0f, -0.002f},
    {"KP_castle_KP_yougan_yuka_joint", 0.0f, -0.001f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexRB[9] = {
    {"RB_road_rb_neon_a_joint", 0.0f, 0.01f},
    {"RB_road_rb_neon_b_joint", 0.0f, 0.005f},
    {"RB_road_rb_neon_c_joint", 0.0f, 0.01f},
    {"RB_road_rb_neon_d_joint", 0.0f, 0.01f},
    {"RB_road_rb_neon_e_joint", 0.0005f, 0.0003f},
    {"RB_road_rb_hikari_joint", 0.0006f, -0.009f},
    {"RB_road_rb_taki_joint", 0.0f, 0.01f},
    {"RB_road_rb_mizu_joint", 0.0f, 0.01f},
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexYI[1] = {
    {0, 0.0f, 0.0f},
};
static const MoveTexDesc sMoveTexDN[4] = {
    {"DN_stadium_neon_na_joint", 0.0f, 0.01f},
    {"DN_stadium_neon_normal_joint", 0.0f, 0.005f},
    {"DN_stadium_neon_reverse_joint", 0.0f, 0.005f},
    {0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbMR[2] = {
    {{{-440.66653f, 0.0f, 2061.8633f}, {193.86661f, 0.0f, 1849.5967f}, {604.6672f, 0.0f, 1855.3306f}, {655.8669f, 0.0f, 2904.399f}}, 4, 0.0f, 0.0f},
    {{{594.4011f, 0.0f, 1855.3313f}, {912.93286f, 0.0f, 1796.9341f}, {1499.2003f, 0.0f, 1919.8633f}, {644.53436f, 0.0f, 2899.0674f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDKLong[4] = {
    {{{-4945.345f, 292.07117f, -2679.008f}, {-4644.5933f, 292.07117f, -3423.3953f}, {-2331.0068f, 292.07117f, -2488.6455f}, {-2631.7588f, 292.07117f, -1744.2585f}}, 4, 0.0f, 0.0f},
    {{{-5272.824f, 292.07117f, -1868.464f}, {-4934.612f, 292.07117f, -2705.5693f}, {-2785.778f, 292.07117f, -1837.3843f}, {-3123.9912f, 292.07117f, -1000.2788f}}, 4, 0.0f, 0.0f},
    {{{-795.0f, 0.0f, -644.0f}, {453.6f, 0.0f, -139.2f}, {243.6f, 0.0f, 379.8f}, {-1005.0f, 0.0f, -125.0f}}, 1, -5.0f, 0.0f},
    {{{453.6f, 0.0f, -139.2f}, {767.0f, 0.0f, -13.0f}, {557.0f, 0.0f, 506.0f}, {243.6f, 0.0f, 379.8f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbWC[4] = {
    {{{-1582.8002f, 0.0f, -5799.8623f}, {64.80003f, 0.0f, -5350.937f}, {-372.53305f, 0.0f, -4649.059f}, {-1588.9329f, 0.0f, -4664.393f}}, 4, 0.0f, 0.0f},
    {{{-1588.667f, 0.0f, -4676.3994f}, {-349.7335f, 0.0f, -4655.333f}, {-345.07028f, 0.0f, -4201.987f}, {-719.06696f, 0.0f, -3578.6555f}}, 4, 0.0f, 0.0f},
    {{{531.0598f, 0.0f, -3710.1084f}, {2090.923f, 0.0f, -2869.5876f}, {2078.6594f, 0.0f, -2188.6545f}, {258.5262f, 0.0f, -3213.8425f}}, 4, 0.0f, 0.0f},
    {{{1528.5275f, 0.0f, -2543.4536f}, {2006.1265f, 0.0f, -2320.6506f}, {1905.3264f, 0.0f, -1953.451f}, {1424.6598f, 0.0f, -2139.3162f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbWCLong[4] = {
    {{{122.52805f, 0.0f, -5266.7744f}, {-340.5391f, 0.0f, -4618.64f}, {-1375.7375f, 0.0f, -4656.7847f}, {-1364.0042f, 0.0f, -5631.461f}}, 4, 0.0f, 0.0f},
    {{{-329.2052f, 0.0f, -4639.439f}, {-390.40274f, 0.0f, -4159.3047f}, {-965.6064f, 0.0f, -3192.3801f}, {-1980.1388f, 0.0f, -4695.977f}}, 4, 0.0f, 0.0f},
    {{{485.59607f, 0.0f, -3673.588f}, {1802.1296f, 0.0f, -3506.922f}, {2187.0632f, 0.0f, -2321.055f}, {220.7962f, 0.0f, -3231.3215f}}, 4, 0.0f, 0.0f},
    {{{2658.5286f, 0.0f, -2692.7896f}, {3081.0588f, 0.0f, -2217.9905f}, {2736.2595f, 0.0f, -1902.9248f}, {2208.5264f, 0.0f, -2263.5918f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbPC[2] = {
    {{{-2430.3677f, 86.97583f, 233.1156f}, {-2429.2485f, 85.94009f, -153.1244f}, {-828.5376f, 73.99645f, -153.12175f}, {-828.537f, 74.00353f, 233.1183f}}, 4, 0.0f, 0.0f},
    {{{-3217.63f, 300.00308f, -6756.674f}, {-2729.6338f, 300.00067f, -5975.144f}, {-3330.5923f, 299.95767f, -5093.972f}, {-4497.9595f, 300.0454f, -5248.8867f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbPCLong[2] = {
    {{{-2429.2485f, 0.0f, -153.1244f}, {-668.5376f, 0.0f, -153.12175f}, {-668.537f, 0.0f, 233.1183f}, {-2430.3677f, 0.0f, 233.1156f}}, 4, 0.0f, 0.0f},
    {{{-3823.235f, 0.0f, -6935.0474f}, {-3407.638f, 0.0f, -6881.8047f}, {-3630.5923f, 0.0f, -5133.972f}, {-4047.9595f, 0.0f, -5188.8867f}}, 4, 0.0f, 0.0f},
};
static const ZoneSrc sReverbKP[6] = {
    {{{1038.0f, 0.0f, -1862.0f}, {1928.6f, 0.0f, -1862.0f}, {1928.6f, 0.0f, -1000.0f}, {1038.0f, 0.0f, -1000.0f}}, 0, 0.0f, 0.0f},
    {{{1302.0f, 0.0f, -1012.0f}, {1928.0f, 0.0f, -1012.0f}, {1928.0f, 0.0f, -138.0f}, {1302.0f, 0.0f, -138.0f}}, 0, 0.0f, 0.0f},
    {{{179.0f, 0.0f, -573.0f}, {1318.0f, 0.0f, -573.0f}, {1318.0f, 0.0f, -138.0f}, {179.0f, 0.0f, -138.0f}}, 0, 0.0f, 0.0f},
    {{{1258.0f, 0.0f, 263.0f}, {2244.0f, 0.0f, 263.0f}, {2244.0f, 0.0f, 2282.0f}, {1258.0f, 0.0f, 2282.0f}}, 0, 0.0f, 0.0f},
    {{{-1308.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, 74.0f}, {-1308.0f, 0.0f, 74.0f}}, 0, 0.0f, 0.0f},
    {{{-185.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -1472.0f}, {-185.0f, 0.0f, -1472.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbKPLong[4] = {
    {{{1652.0f, 0.0f, -4175.0f}, {2970.0f, 0.0f, -4607.0f}, {2970.0f, 0.0f, -3028.0f}, {2121.0f, 0.0f, -3449.0f}}, 4, 0.0f, 0.0f},
    {{{2074.0f, 0.0f, -1193.0f}, {2874.0f, 0.0f, -1804.0f}, {3098.0f, 0.0f, -1092.0f}, {2831.0f, 0.0f, -558.0f}}, 4, 0.0f, 0.0f},
    {{{-1308.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, -1176.0f}, {-975.0f, 0.0f, 74.0f}, {-1308.0f, 0.0f, 74.0f}}, 0, 0.0f, 0.0f},
    {{{-185.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -2001.0f}, {1049.0f, 0.0f, -1472.0f}, {-185.0f, 0.0f, -1472.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbRB[2] = {
    {{{4838.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -1217.0f}, {4838.0f, 0.0f, -1217.0f}}, 0, 0.0f, 0.0f},
    {{{4830.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 1731.0f}, {4830.0f, 0.0f, 1731.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbRBVariant2[3] = {
    {{{4838.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -2285.0f}, {5141.0f, 0.0f, -1217.0f}, {4838.0f, 0.0f, -1217.0f}}, 0, 0.0f, 0.0f},
    {{{4830.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 47.0f}, {5248.0f, 0.0f, 1731.0f}, {4830.0f, 0.0f, 1731.0f}}, 0, 0.0f, 0.0f},
    {{{-4238.0f, 0.0f, 3921.0f}, {-2669.0f, 0.0f, 3921.0f}, {-2669.0f, 0.0f, 6539.0f}, {-4238.0f, 0.0f, 6539.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbYI[2] = {
    {{{-3088.0f, 0.0f, -12129.2f}, {-1044.2f, 0.0f, -12129.2f}, {-1044.2f, 0.0f, -6845.1f}, {-3088.0f, 0.0f, -6845.1f}}, 0, 0.0f, 0.0f},
    {{{-3700.0f, 0.0f, -22000.0f}, {-800.0f, 0.0f, -22000.0f}, {-800.0f, 0.0f, -16235.6f}, {-3700.0f, 0.0f, -16235.6f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbYILong[3] = {
    {{{-715.4f, 0.0f, -12470.8f}, {370.0f, 0.0f, -12470.8f}, {370.0f, 0.0f, -7100.0f}, {-715.4f, 0.0f, -7100.0f}}, 0, 0.0f, 0.0f},
    {{{-7000.0f, 0.0f, -13547.0f}, {-2041.4f, 0.0f, -13547.0f}, {-2041.4f, 0.0f, -8494.7f}, {-7000.0f, 0.0f, -8494.7f}}, 0, 0.0f, 0.0f},
    {{{-2257.0f, 0.0f, -5797.5f}, {-2502.3f, 0.0f, -6003.9f}, {-4663.1f, 0.0f, -2510.0f}, {-4886.0f, 0.0f, -2667.2f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDN[1] = {
    {{{3500.0f, 0.0f, -7800.0f}, {4701.0f, 0.0f, -7800.0f}, {4701.0f, 0.0f, -5900.0f}, {3500.0f, 0.0f, -5900.0f}}, 0, 0.0f, 0.0f},
};
static const ZoneSrc sReverbDNLong[1] = {
    {{{3100.0f, 0.0f, -3600.0f}, {4300.0f, 0.0f, -3600.0f}, {4300.0f, 0.0f, -2000.0f}, {3100.0f, 0.0f, -2000.0f}}, 0, 0.0f, 0.0f},
};

#include "game/types/Vec.h"

#include "game/types/clMapEffectParts.h"

namespace {

struct clReverbCtrl : clMapEffectParts {
    ZoneVolume *vol;

    virtual ~clReverbCtrl();
    virtual void Update();
    virtual void Draw();

    clReverbCtrl(const ZoneSrc *desc, int n) {
        vol = 0;
        if (desc) {
            vol = new ZoneVolume(desc, n);
        }
    }
};

struct clMoveTex : clMapEffectParts {
    const MoveTexDesc *table;
    HSD_JObj **joints;
    int count;

    virtual ~clMoveTex();
    virtual void Update();

    clMoveTex(clNormal3D *root, const MoveTexDesc *t) {
        DebugPrintf(" CreateMapEffect : clMoveTex\n");
        table = t;
        joints = 0;
        count = 0;
        if (table && root) {
            for (;;) {
                if (!table[count].name) {
                    break;
                }
                count++;
            }
            if (count) {
                joints = new HSD_JObj *[count];
                for (int i = 0; i < count; i++) {
                    joints[i] = root->ResolveJointByName(table[i].name);
                }
            }
        }
    }
};

}

/* The effect classes the factory creates. */
#include "game/types/clRBShootingStar.h"
#include "game/types/clRBBubble.h"
#include "game/types/clRBSatellite.h"
#include "game/types/clLavaSplash.h"
#include "game/types/clKPSekizou.h"
#include "game/types/clKPCandle.h"
#include "game/types/clKPThunder.h"
#include "game/types/clKPChara.h"
#include "game/types/clKPTrap.h"
#include "game/types/clPCGrass.h"
#include "game/types/clPCFruit.h"
#include "game/types/clWCYukinko.h"
#include "game/types/clWCBlossom.h"
#include "game/types/clWCSnow.h"
#include "game/types/clPacnflower.h"
#include "game/types/clDKOstrich.h"
#include "game/types/clDKBirdB.h"
#include "game/types/clDKFallSound.h"
#include "game/types/clWater.h"
#include "game/types/clDKRain.h"
#include "game/types/clMRLightHouse.h"
#include "game/types/clSea.h"
#include "game/types/clRipple.h"
#include "game/types/clMRAirShip.h"
#include "game/types/clMRPukupuku.h"
#include "game/types/clDNFlash.h"
#include "game/types/clDNStartDino.h"
#include "game/types/clDNLensflare.h"
#include "game/types/clDNStartCamera.h"
#include "game/types/clDNBress.h"

#include "game/types/clKPBubble.h"
#include "game/types/clLensFlare.h"

#include "game/types/PartsNode.h"

#include "game/types/PartsList.h"

#include "game/types/ZoneVisibility.h"

#include "game/types/clMapEffect.h"

#include "game/types/clMapEffectDN.h"

#include "game/types/YIState.h"

#include "game/types/clMapEffectYI.h"

#include "game/types/clMapEffectRB.h"

#include "game/types/clMapEffectKP.h"

#include "game/types/clMapEffectPC.h"

#include "game/types/clMapEffectWC.h"

#include "game/types/clMapEffectDK.h"

#include "game/types/clMapEffectMR.h"

#include "game/types/clMapEffectWCC.h"

#include "game/types/clMapEffectKPC.h"

#include "game/types/clMapEffectPCC.h"

#include "game/types/clMapEffectDKC.h"
#include "game/JObjInline.h"

/* The three ground rectangles of Bowser's castle where the fog closes in
 * (clMapEffectKP::Update). */
inline ZoneVolume *NewKPZone() {
    static const ZoneSrc sKPZones[3] = {
        { { { -1420.0f, 0.0f, -2800.0f },
            { -1420.0f, 0.0f, -1164.0f },
            { -157.0f, 0.0f, -1164.0f },
            { -157.0f, 0.0f, -2800.0f } },
          0,
          0.0f,
          0.0f },
        { { { 607.0f, 0.0f, -3150.0f },
            { 607.0f, 0.0f, -1981.0f },
            { 1094.0f, 0.0f, -1981.0f },
            { 1094.0f, 0.0f, -3150.0f } },
          0,
          0.0f,
          0.0f },
        { { { 201.0f, 0.0f, 290.0f },
            { 201.0f, 0.0f, 555.0f },
            { 1235.0f, 0.0f, 555.0f },
            { 1235.0f, 0.0f, 290.0f } },
          0,
          0.0f,
          0.0f },
    };
    return new ZoneVolume(sKPZones, 3);
}

inline clMapEffectWCC::clMapEffectWCC(clNormal3D *root, int zones) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(4, 2, new clWCBlossom());
        parts->Add(0, 0, new clMoveTex(root, sMoveTexWCC));
    }
}

inline PartsNode::PartsNode(int kind, int prio, clMapEffectParts *parts) {
    this->kind = kind;
    this->prio = prio;
    this->parts = parts;
    done = 0;
    next = 0;
}

/* PartsNode::Append and PartsList::Add put parts at the end of the list;
 * 0 for no parts. */
inline int PartsNode::Append(int kind, int prio, clMapEffectParts *parts) {
    if (parts) {
        if (next) {
            next->Append(kind, prio, parts);
        } else {
            next = new PartsNode(kind, prio, parts);
        }
        return 1;
    }
    return 0;
}

inline int PartsList::Add(int kind, int prio, clMapEffectParts *parts) {
    if (!parts) {
        return 0;
    }
    if (head) {
        head->Append(kind, prio, parts);
    } else {
        head = new PartsNode(kind, prio, parts);
    }
    return 1;
}

/* Dino stadium: scrolling textures, the flashes, the starting dinosaur,
 * outside versus the lens flare and start camera, on the long round the
 * dinosaur's breath and water, the reverb, and a light blue fog. */
inline clMapEffectDN::clMapEffectDN(clNormal3D *root, int zones) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(0, 0, new clMoveTex(root, sMoveTexDN));
        parts->Add(2, 2, new clDNFlash(root->ResolveJointByName("DN_stadium_DNA_all_joint")));
        parts->Add(4, 2, new clDNStartDino(root->ResolveJointByName("DN_stadium_DNA_all_joint")));
        if (g_gameMode != GAMEMODE_VS) {
            parts->Add(0x10, 0x24, new clDNLensflare());
            parts->Add(0x20, 2, new clDNStartCamera(root->ResolveJointByName("DN_stadium_DNA_all_joint")));
        }
        if (g_longRoundFlag == 1 && g_cupId != CUP_DN_CHALLENGE) {
            parts->Add(1, 2, new clDNBress(root->ResolveJointByName("DN_stadium_DNA_all_joint")));
            parts->Add(0x10, 2, new clWater());
            parts->Add(0, 0, new clReverbCtrl(sReverbDNLong, 1));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbDN, 1));
        }
    }
    SceneFog_Create(0);
    SceneFog_SetType(2 /* GX_FOG_PERSP_LIN */);
    SceneFog_SetStart(1000.0f);
    SceneFog_SetEnd(15000.0f);
    SceneFog_SetColor(0xB9, 0xFF, 0xFF);
}

inline clMapEffectYI::clMapEffectYI(clNormal3D *root, int zones) {
    parts = 0;
    state = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(0, 0, new clMoveTex(root, sMoveTexYI));
    }
    if (g_longRoundFlag == 1) {
        parts->Add(0, 0, new clReverbCtrl(sReverbYILong, 3));
    } else {
        parts->Add(0, 0, new clReverbCtrl(sReverbYI, 2));
    }
    state = new YIState();
}

/* Rainbow road: shooting stars, bubbles, the satellite, scrolling textures
 * and the reverb; zones come in as the ZoneVisibility. */
inline clMapEffectRB::clMapEffectRB(clNormal3D *root, int zones) {
    parts = 0;
    zoneVis = 0;
    done = 0;
    parts = new PartsList();
    zoneVis = (ZoneVisibility *)zones;
    if (parts) {
        parts->Add(1, 1, new clRBShootingStar(root));
        parts->Add(2, 2, new clRBBubble(root));
        parts->Add(4, 0, new clRBSatellite(root->ResolveJointByName("RB_road_eisei_joint")));
        parts->Add(0, 0, new clMoveTex(root, sMoveTexRB));
        if (!g_longRoundFlag && g_courseVariantIdx == 2) {
            parts->Add(0, 0, new clReverbCtrl(sReverbRBVariant2, 3));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbRB, 2));
        }
    }
}

/* Bowser's castle: lava splashes, the statue, candles, thunder, fire
 * bubbles (told about the splashes), the Koopa troopers, the traps on
 * variants 1 and 2, the reverb, the sky joints, the zone tracker and fires
 * on the ruins' fire joints. Fog stays off until a zone turns it on. */
inline clMapEffectKP::clMapEffectKP(clNormal3D *root, int zones) {
    parts = 0;
    zone = 0;
    zoneFog = 0.0f;
    fragJoint = 0;
    fragPhase = 0.0f;
    zoneSe = 0;
    skydome = 0;
    skycloud = 0;
    skydomeYaw = 0.0f;
    skycloudYaw = 0.0f;
    introSe = 0;
    parts = new PartsList();
    if (parts) {
        clMapEffectParts *a;
        clMapEffectParts *b;

        parts->Add(1, 2, new clLavaSplash());
        parts->Add(2, 2, new clKPSekizou(root->ResolveJointByName("KP_castle_KP_sekizou_null_joint")));
        parts->Add(4, 2, new clKPCandle(root->ResolveJointByName("KP_castle_kp04_candle_joint")));
        parts->Add(8, 0x22, new clKPThunder(root->ResolveJointByName("KP_castle_kp021_thunder_joint")));
        parts->Add(0x10, 2, new clKPBubble(root->ResolveJointByName("KP_castle_KP_fb_null_joint")));
        parts->Add(0x20, 2, new clKPChara());
        switch (g_courseVariantIdx) {
        case 0:
            if (g_longRoundFlag) {
                break;
            } else if (g_gameMode) {
                break;
            }
            break;
        case 1:
            parts->Add(0x100, 2, new clKPTrap());
            break;
        case 2:
            if (!g_longRoundFlag) {
                parts->Add(0x100, 2, new clKPTrap());
            } else {
                parts->Add(0x100, 2, new clKPTrap());
            }
            break;
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexKP));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbKP, 6));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbKPLong, 4));
        }
        a = parts->Find(1);
        b = parts->Find(0x10);
        if (a && b) {
            ((clKPBubble *)b)->splash = (clLavaSplash *)a;
        }
    }
    fragJoint = root->ResolveJointByName("KP_castle_kp_frag_joint");
    skydome = root->ResolveJointByName("KP_castle_kp01_skydome_joint");
    skycloud = root->ResolveJointByName("KP_castle_kp03_skycloud_joint");
    zone = NewKPZone();
    {
        HSD_JObj *p = root->ResolveJointByName("KP_castle_Ef_M2_06_isekifire_joint");
        for (HSD_JObj *j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
            DrawEffect_SpawnWithMatrix(8 /* DRAWFX_ISEKI_FIRE */, HSD_JObjGetMtxPtr(j));
        }
    }
    SceneFog_Create(0);
    SceneFog_SetType(0 /* GX_FOG_NONE */);
    SceneFog_SetStart(65535.0f);
    SceneFog_SetEnd(65535.0f);
    SceneFog_SetColor(0xFF, 0x7F, 0);
    zoneFog = 0.0f;
}

inline clMapEffectParts *PartsList::Find(unsigned int kind) {
    return head ? head->Find(kind) : 0;
}

inline clMapEffectParts *PartsNode::Find(unsigned int kind) {
    if (this->kind == kind) {
        return parts;
    }
    return next ? next->Find(kind) : 0;
}

/* Pac-Man stage: the grass, on the long round the fruit, and the reverb. */
inline clMapEffectPC::clMapEffectPC(clNormal3D *root, int zones) {
    parts = 0;
    zoneVis = 0;
    parts = new PartsList();
    zoneVis = (ZoneVisibility *)zones;
    done = 0;
    if (parts) {
        parts->Add(4, 2, new clPCGrass());
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbPC, 2));
        } else {
            parts->Add(8, 1, new clPCFruit());
            parts->Add(0, 0, new clReverbCtrl(sReverbPCLong, 2));
        }
    }
}

/* Wario's colosseum: the yukinko and blossoms, snow on the long round,
 * scrolling textures and the reverb. */
inline clMapEffectWC::clMapEffectWC(clNormal3D *root, int zones) {
    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        parts->Add(1, 2, new clWCYukinko());
        parts->Add(4, 2, new clWCBlossom());
        if (g_longRoundFlag == 1) {
            parts->Add(2, 4, new clWCSnow());
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexWC));
        if (!g_longRoundFlag) {
            parts->Add(0, 0, new clReverbCtrl(sReverbWC, 4));
        } else {
            parts->Add(0, 0, new clReverbCtrl(sReverbWCLong, 4));
        }
    }
}

/* DK jungle: on the short round the Piranha Plants, ostriches and birds,
 * on the long round the waterfall sound; water, rain on variant 1, a grey
 * fog (3000 deep on variant 1, 10000 otherwise), and fires, mist and
 * smoke on their joints. */
inline clMapEffectDK::clMapEffectDK(clNormal3D *root, int zones) {
    parts = 0;
    seDelay = 0;
    volumeRand = 0;
    panRand = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        if (!g_longRoundFlag) {
            parts->Add(1, 2, new clPacnflower());
            parts->Add(2, 2, new clDKOstrich());
            parts->Add(4, 2, new clDKBirdB());
        } else {
            parts->Add(0x100, 0,
                       new clDKFallSound(root->ResolveJointByName("DK_jungle_Ef_M2_02_kiri_joint")));
            parts->Add(0, 0, new clReverbCtrl(sReverbDKLong, 4));
        }
        parts->Add(0x10, 2, new clWater());
        if (g_courseVariantIdx == 1) {
            parts->Add(0x20, 4, new clDKRain());
        }
    }
    switch (g_courseVariantIdx) {
    case 0:
        SceneFog_Create(0);
        SceneFog_SetType(2 /* GX_FOG_PERSP_LIN */);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(10000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    case 1:
        SceneFog_Create(0);
        SceneFog_SetType(2 /* GX_FOG_PERSP_LIN */);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(3000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    case 2:
        SceneFog_Create(0);
        SceneFog_SetType(2 /* GX_FOG_PERSP_LIN */);
        SceneFog_SetStart(0.0f);
        SceneFog_SetEnd(10000.0f);
        SceneFog_SetColor(0xC0, 0xC0, 0xC0);
        break;
    }
    HSD_JObj *j;

    HSD_JObj *p = root->ResolveJointByName("DK_jungle_Ef_M2_02_fire_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        (DrawEffect_SpawnWithMatrix(8 /* DRAWFX_ISEKI_FIRE */, HSD_JObjGetMtxPtr(j)))->SetVariant(0);
    }
    p = root->ResolveJointByName("DK_jungle_Ef_M2_02_fire_a_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        (DrawEffect_SpawnWithMatrix(8 /* DRAWFX_ISEKI_FIRE */, HSD_JObjGetMtxPtr(j)))->SetVariant(1);
    }
    p = root->ResolveJointByName("DK_jungle_Ef_M2_02_fire_b_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        (DrawEffect_SpawnWithMatrix(8 /* DRAWFX_ISEKI_FIRE */, HSD_JObjGetMtxPtr(j)))->SetVariant(2);
    }
    p = root->ResolveJointByName("DK_jungle_Ef_M2_02_kiri_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SpawnWithMatrix(7 /* DRAWFX_FOG */, HSD_JObjGetMtxPtr(j));
    }
    p = root->ResolveJointByName("DK_jungle_Ef_M2_08_noroshi_joint");
    for (j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
        DrawEffect_SpawnWithMatrix(10 /* DRAWFX_SMOKE_SMALL */, HSD_JObjGetMtxPtr(j));
    }
}

/* Mario highway: the sun's lens flare (variants 0 and 1) or the lighthouse
 * (2), the sea, ripples, the airship, on the long round the Piranha
 * Plants and the puffer fish, scrolling textures, the reverb and the
 * volcano's smoke. */
inline clMapEffectMR::clMapEffectMR(clNormal3D *root, int zones) {
    HSD_JObj *j;

    parts = 0;
    done = 0;
    parts = new PartsList();
    if (parts) {
        switch (g_courseVariantIdx) {
        case 0:
            parts->Add(4, 4,
                       new clLensFlare("halation.dat", root->ResolveJointByName("MR_highway_sun_joint"), 1.0f,
                                       1.0f));
            break;
        case 1:
            parts->Add(4, 4,
                       new clLensFlare("halation_tw.dat", root->ResolveJointByName("MR_highway_sun_joint"),
                                       1.0f, 1.0f));
            break;
        case 2:
            parts->Add(0x40, 2, new clMRLightHouse());
            break;
        }
        parts->Add(1, 2, new clSea());
        parts->Add(2, 2, new clRipple());
        parts->Add(0x20, 2, new clMRAirShip());
        if (g_longRoundFlag == 1) {
            parts->Add(8, 2, new clPacnflower());
            parts->Add(0x10, 2, new clMRPukupuku());
        }
        parts->Add(0, 0, new clMoveTex(root, sMoveTexMR));
        parts->Add(0, 0, new clReverbCtrl(sReverbMR, 2));
    }
    j = root->ResolveJointByName("MR_highway_volcano_joint");
    if (j) {
        DrawEffect_SpawnWithMatrix(0xB /* DRAWFX_SMOKE_LARGE */, HSD_JObjGetMtxPtr(j));
    }
}

inline clMapEffectMR::~clMapEffectMR() {
    if (parts) {
        delete parts;
    }
    if (done) {
        SoundMgr_Stop(SE_AMBIENCE_MR);
    }
}

inline PartsList::~PartsList() {
    if (head) {
        delete head;
    }
}

inline PartsNode::~PartsNode() {
    if (next) {
        delete next;
    }
    delete parts;
}

inline void clMapEffectMR::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_MR);
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(SE_AMBIENCE_MR, 1);
        done = 0;
    }
}

inline void PartsList::Update() {
    if (head) {
        head->Update();
    }
}

inline void PartsNode::Update() {
    done = 0;
    if (!(prio & 0x40)) {
        parts->Update();
        done = 1;
    }
    if (next) {
        next->Update();
    }
}

inline void clMapEffectMR::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline void PartsList::Draw(int mask) {
    if (head) {
        head->Draw(mask & 7);
    }
}

/* Draws the parts updated this frame whose prio has a bit of mask (0x20:
 * with the fog off), then the rest of the list. */
inline void PartsNode::Draw(int mask) {
    if (done && (prio & mask)) {
        if (prio & 0x20) {
            SceneFog_Disable();
            parts->Draw();
            SceneFog_Apply();
        } else {
            parts->Draw();
        }
        done = 0;
    }
    if (next) {
        next->Draw(mask);
    }
}

inline clMapEffectDK::~clMapEffectDK() {
    if (parts) {
        delete parts;
    }
    SceneFog_Release();
    if (SoundMgr_IsActive(SE_AMBIENCE_DK)) {
        SoundMgr_Stop(SE_AMBIENCE_DK);
    }
}

/* DK jungle: sound 0x27 plays at a random volume (64-127) and pan after a
 * random 60-1059 frame pause; the pause and the volume read the same
 * random entry, so a long pause always comes with a loud call. Sound 0x2C
 * plays before the race starts and fades out after. */
inline void clMapEffectDK::Update() {
    if (parts) {
        parts->Update();
    }
    if (seDelay > 0) {
        seDelay--;
    } else if (!SoundMgr_IsActive(SE_DK_RANDOM_AMBIENCE)) {
        seDelay = (int)(1000.0f * g_randTable64[volumeRand]) + 60;
        unsigned char vol = (int)(64.0f * g_randTable64[volumeRand]) + 64;
        unsigned char pan = 127.0f * g_randTable48[panRand];
        SoundMgr_PlaySE(SE_DK_RANDOM_AMBIENCE);
        SoundMgr_SetVolume(SE_DK_RANDOM_AMBIENCE, vol);
        SoundMgr_SetPan(SE_DK_RANDOM_AMBIENCE, pan);
        if (++volumeRand >= 0x40) {
            volumeRand = 0;
        }
        if (++panRand >= 0x30) {
            panRand = 0;
        }
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_DK);
            done = 1;
        }
    } else if (done == 1) {
        done = SoundMgr_FadeOut(SE_AMBIENCE_DK, 1);
        done = 0;
    }
}

inline void clMapEffectDK::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectWC::~clMapEffectWC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(SE_AMBIENCE_WC)) {
        SoundMgr_Stop(SE_AMBIENCE_WC);
    }
    if (SoundMgr_IsActive(SE_AMBIENCE_WC_START)) {
        SoundMgr_Stop(SE_AMBIENCE_WC_START);
    }
}

/* In time attack plays the start ambience once; otherwise plays the
 * ambience until the start and fades it out then. */
inline void clMapEffectWC::Update() {
    if (parts) {
        parts->Update();
    }
    if (g_gameMode == GAMEMODE_TA) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_WC_START);
        }
    } else if (!done) {
        if (!IsRaceStarted()) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_WC);
        }
    } else if (IsRaceStarted() && SoundMgr_IsActive(SE_AMBIENCE_WC)) {
        SoundMgr_FadeOut(SE_AMBIENCE_WC, 2);
        done = 0;
    }
}

inline void clMapEffectWC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectPC::~clMapEffectPC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(SE_AMBIENCE_PC)) {
        SoundMgr_Stop(SE_AMBIENCE_PC);
    }
    if (SoundMgr_IsActive(SE_AMBIENCE_PC_ZONE)) {
        SoundMgr_Stop(SE_AMBIENCE_PC_ZONE);
    }
}

/* Ambience until the start; the zone 0 ambience while in zone 0; parts 7
 * shown in zone 1 and part 8 in zone 0. */
inline void clMapEffectPC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_PC);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(SE_AMBIENCE_PC, 1);
        done = 0;
    }
    if (zoneVis) {
        if (zoneVis->cur == 0) {
            if (!SoundMgr_IsActive(SE_AMBIENCE_PC_ZONE)) {
                SoundMgr_PlaySE(SE_AMBIENCE_PC_ZONE);
            }
        } else if (SoundMgr_IsActive(SE_AMBIENCE_PC_ZONE) == 1) {
            SoundMgr_Stop(SE_AMBIENCE_PC_ZONE);
        }
    }
    if (parts) {
        if (zoneVis) {
            if (zoneVis->cur == 1) {
                parts->SetHidden(7, 0);
                parts->SetHidden(8, 1);
            } else if (zoneVis->cur == 0) {
                parts->SetHidden(7, 1);
                parts->SetHidden(8, 0);
            } else {
                parts->SetHidden(0xF, 0);
            }
        }
        parts->Update();
    }
}

inline void PartsList::SetHidden(int mask, unsigned char hide) {
    if (head) {
        head->SetHidden(mask, hide);
    }
}

/* Hides or shows every part in the list whose kind is in mask; bit 0x40 of
 * prio marks a part this hid. */
inline void PartsNode::SetHidden(int mask, unsigned char hide) {
    if (mask & kind) {
        if (hide) {
            if (!(prio & 0x40)) {
                parts->Enable(0);
                prio |= 0x40;
            }
        } else if (prio & 0x40) {
            parts->Enable(1);
            prio = prio & ~0x40;
        }
    }
    if (next) {
        next->SetHidden(mask, hide);
    }
}

inline void clMapEffectPC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

/* Frees the parts and the zone tracker, releases the fog and stops the fog
 * and start sounds. */
inline clMapEffectKP::~clMapEffectKP() {
    if (parts) {
        delete parts;
    }
    if (zone) {
        delete zone;
    }
    SceneFog_Release();
    if (zoneSe) {
        SoundMgr_Stop(SE_KP_FOG);
    }
    if (introSe) {
        SoundMgr_Stop(SE_AMBIENCE_KP);
    }
}

/* Bowser's castle: the fragments under fragJoint pulse (z scale the sine
 * of a phase stepping 30 degrees a frame, x scale shrinking by up to 0.2),
 * the sky dome and the clouds turn slowly, and while the camera is in the
 * zone the fog closes in (start 3000 to 100, end 10000 to 7000) and sound
 * SE_KP_FOG rises with it, over 60 frames each way. SE_AMBIENCE_KP plays
 * before the race starts and fades out after. */
inline void clMapEffectKP::Update() {
    if (parts) {
        parts->Update();
    }
    if (fragJoint) {
        fragPhase += 30.0f;
        if (fragPhase >= 360.0f) {
            fragPhase = 0.0f;
        }
        float s = LUT_Sin12Bit(fragPhase);
        float sx = 1.0f - 0.2f * (s < 0.0f ? -s : s);
        HSD_JObj *p = fragJoint;
        for (HSD_JObj *j = p == 0 ? 0 : p->child; j; j = j == 0 ? 0 : j->next) {
            HSD_JObjSetScaleZ(j, s);
            HSD_JObjSetScaleX(j, sx);
        }
    }
    if (skydome) {
        skydomeYaw += DEG_TO_RAD(1.0f) / 20.0f;
        if (skydomeYaw >= DEG_TO_RAD(360.0f)) {
            skydomeYaw -= DEG_TO_RAD(360.0f);
        }
        HSD_JObjSetRotationY(skydome, skydomeYaw);
    }
    if (skycloud) {
        skycloudYaw += DEG_TO_RAD(1.0f) / 30.0f;
        if (skycloudYaw >= DEG_TO_RAD(360.0f)) {
            skycloudYaw -= DEG_TO_RAD(360.0f);
        }
        HSD_JObjSetRotationY(skycloud, skycloudYaw);
    }
    if (GetCourseScene3D()) {
        Vec pos;

        GetCourseScene3D()->GetEyePosition(&pos);
        if (zone->Contains(&pos)) {
            zoneFog += 1.0f / 60.0f;
        } else {
            zoneFog -= 1.0f / 60.0f;
        }
        zoneFog = zoneFog < 0.0f ? 0.0f : (zoneFog > 1.0f ? 1.0f : zoneFog);
        if (zoneFog > 0.0f) {
            SceneFog_SetType(2 /* GX_FOG_PERSP_LIN */);
        } else {
            SceneFog_SetType(0 /* GX_FOG_NONE */);
        }
        SceneFog_SetStart(3000.0f - 2900.0f * zoneFog);
        SceneFog_SetEnd(10000.0f - 3000.0f * zoneFog);
        if (zoneFog > 0.0f) {
            unsigned char vol = 127.0f * zoneFog;

            if (!zoneSe) {
                zoneSe = SoundMgr_PlaySE(SE_KP_FOG);
            }
            SoundMgr_SetVolume(SE_KP_FOG, vol);
        } else if (zoneSe) {
            SoundMgr_Stop(SE_KP_FOG);
            zoneSe = 0;
        }
    }
    if (!IsRaceStarted()) {
        if (!introSe) {
            introSe = SoundMgr_PlaySE(SE_AMBIENCE_KP);
            introSe = 1;
        }
    } else if (introSe == 1) {
        introSe = SoundMgr_FadeOut(SE_AMBIENCE_KP, 1);
        introSe = 0;
    }
}

inline void clMapEffectKP::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectRB::~clMapEffectRB() {
    if (parts) {
        delete parts;
    }
}

/* Shows parts 5 in zone 0 and part 2 elsewhere; ambience until the start. */
inline void clMapEffectRB::Update() {
    if (parts) {
        if (zoneVis) {
            if (zoneVis->cur == 0) {
                parts->SetHidden(5, 0);
                parts->SetHidden(2, 1);
            } else {
                parts->SetHidden(5, 1);
                parts->SetHidden(2, 0);
            }
        }
        parts->Update();
    }
    if (!done) {
        if (!IsRaceStarted()) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_RB);
        }
    } else if (IsRaceStarted() && SoundMgr_IsActive(SE_AMBIENCE_RB)) {
        SoundMgr_FadeOut(SE_AMBIENCE_RB, 2);
        done = 0;
    }
}

inline void clMapEffectRB::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectYI::~clMapEffectYI() {
    if (parts) {
        delete parts;
    }
    if (state) {
        delete state;
    }
}

inline void clMapEffectYI::Update() {
    if (parts) {
        parts->Update();
    }
    if (state) {
        state->Update();
    }
}

inline void clMapEffectYI::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clReverbCtrl::~clReverbCtrl() {
    if (vol) {
        ClSound_SetReverb(0);
        delete vol;
        vol = 0;
    }
}

inline void clReverbCtrl::Update() {
    if (GetCourseScene3D() && vol) {
        Vec pos;

        GetCourseScene3D()->GetEyePosition(&pos);
        ClSound_SetReverb(vol->Contains(&pos));
    }
}

inline void clReverbCtrl::Draw() {
    if (vol) {
        vol->Draw();
    }
}

inline clMapEffectDN::~clMapEffectDN() {
    SceneFog_Release();
    if (parts) {
        delete parts;
    }
    if (done == 1) {
        done = SoundMgr_Stop(SE_AMBIENCE_DN);
    }
    if (SoundMgr_IsActive(SE_DN_UNUSED) == 1) {
        SoundMgr_Stop(SE_DN_UNUSED);
    }
}

/* The ambience at 73 % until the start, faded out then. */
inline void clMapEffectDN::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            SoundMgr_PlaySE(SE_AMBIENCE_DN);
            SoundMgr_SetVolumeScale(SE_AMBIENCE_DN, 0.73f);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(SE_AMBIENCE_DN, 1);
        done = 0;
    }
}

inline void clMapEffectDN::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMoveTex::~clMoveTex() {
    if (joints) {
        delete[] joints;
    }
    DebugPrintf(" DeleteMapEffect : clMoveTex\n");
}

inline void clMoveTex::Update() {
    for (int i = 0; i < count; i++) {
        if (joints[i]) {
            JObjTranslateDObjs(joints[i], table[i].u, table[i].v);
        }
    }
}

inline clMapEffectWCC::~clMapEffectWCC() {
    if (parts) {
        delete parts;
    }
    if (SoundMgr_IsActive(SE_AMBIENCE_WC_START)) {
        SoundMgr_Stop(SE_AMBIENCE_WC_START);
    }
}

inline void clMapEffectWCC::Update() {
    if (parts) {
        parts->Update();
    }
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_WC_START);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(SE_AMBIENCE_WC_START, 1);
    }
}

inline void clMapEffectWCC::Draw(int mask) {
    if (parts) {
        parts->Draw(mask);
    }
}

inline clMapEffectKPC::~clMapEffectKPC() {
    if (done) {
        SoundMgr_Stop(SE_AMBIENCE_KP);
    }
}

inline void clMapEffectKPC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            SoundMgr_PlaySE(SE_AMBIENCE_KP);
            done = 1;
        }
    } else if (done == 1) {
        SoundMgr_FadeOut(SE_AMBIENCE_KP, 1);
        done = 0;
    }
}

inline void clMapEffectKPC::Draw(int mask) {}

inline clMapEffectPCC::~clMapEffectPCC() {
    if (SoundMgr_IsActive(SE_AMBIENCE_PC_ZONE)) {
        SoundMgr_Stop(SE_AMBIENCE_PC_ZONE);
    }
}

inline void clMapEffectPCC::Update() {
    if (!IsRaceStarted()) {
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_PC_ZONE);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(SE_AMBIENCE_PC_ZONE, 1);
    }
}

inline void clMapEffectPCC::Draw(int mask) {}

inline clMapEffectDKC::~clMapEffectDKC() {
    SceneFog_Release();
    if (done) {
        SoundMgr_Stop(SE_AMBIENCE_DK);
    }
}

/* The DK challenge: before the start, the same random jungle calls as
 * clMapEffectDK::Update (sound 0x27) and sound 0x2C; 0x2C fades out once
 * the race starts. */
inline void clMapEffectDKC::Update() {
    if (!IsRaceStarted()) {
        if (wait > 0) {
            wait--;
        } else if (!SoundMgr_IsActive(SE_DK_RANDOM_AMBIENCE)) {
            wait = (int)(1000.0f * g_randTable64[volIdx]) + 60;
            unsigned char vol = (int)(64.0f * g_randTable64[volIdx]) + 64;
            unsigned char pan = 127.0f * g_randTable48[panIdx];
            SoundMgr_PlaySE(SE_DK_RANDOM_AMBIENCE);
            SoundMgr_SetVolume(SE_DK_RANDOM_AMBIENCE, vol);
            SoundMgr_SetPan(SE_DK_RANDOM_AMBIENCE, pan);
            if (++volIdx >= 0x40) {
                volIdx = 0;
            }
            if (++panIdx >= 0x30) {
                panIdx = 0;
            }
        }
        if (!done) {
            done = SoundMgr_PlaySE(SE_AMBIENCE_DK);
        }
    } else if (done == 1) {
        done = 0;
        SoundMgr_FadeOut(SE_AMBIENCE_DK, 1);
    }
}

/* zones: the course's ZoneVisibility (CourseEnvironment), passed as an int; the RB and PC effects keep it (zoneVis). */
extern "C" clMapEffect *clMapEffect_CreateForCup(clNormal3D *root, int zones) {
    if (!root) {
        return 0;
    }
    switch (g_cupId) {
    case CUP_MR:
        return new clMapEffectMR(root, zones);
    case CUP_DK:
        return new clMapEffectDK(root, zones);
    case CUP_WC:
        return new clMapEffectWC(root, zones);
    case CUP_PC:
        return new clMapEffectPC(root, zones);
    case CUP_KP:
        return new clMapEffectKP(root, zones);
    case CUP_RB:
        return new clMapEffectRB(root, zones);
    case CUP_YI:
        return new clMapEffectYI(root, zones);
    case CUP_DN:
        return new clMapEffectDN(root, zones);
    case CUP_DK_CHALLENGE:
        return new clMapEffectDKC();
    case CUP_WC_CHALLENGE:
        return new clMapEffectWCC(root, zones);
    case CUP_PC_CHALLENGE:
        return new clMapEffectPCC();
    case CUP_KP_CHALLENGE:
        return new clMapEffectKPC();
    case CUP_RB_CHALLENGE:
        return new clMapEffectRB(root, zones);
    case CUP_YI_CHALLENGE:
        return new clMapEffectYI(root, zones);
    case CUP_DN_CHALLENGE:
        return new clMapEffectDN(root, zones);
    }
    return 0;
}

inline void clMapEffectDKC::Draw(int mask) {}
