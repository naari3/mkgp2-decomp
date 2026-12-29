/* RaceVoice.cpp, 0x801a1798..0x801b70ec: the race announcer (voice queue, lines
 * by event, the per-frame tick).
 *
 * Built with -inline deferred,auto: the functions stand in the reverse of
 * their address order, and the compiler decides per call whether the small
 * ones (VoiceQueue_Push, Voice_LookupCharacterLine, VoiceQueue_PushSimple,
 * RaceVoice_FindEntryByPlayer, ...) are expanded. In a function whose expanded
 * size passes the total limit it leaves them as calls. */
#include "game/VoiceIds.h"
#include "game/FlatAxes.h"
#include "game/types/math_fns.h"
#include "game/types/PathManager.h"
#include "game/car.h"
#include "game/os_time.h"
#include "game/clGame.h"
#include "game/GameIds.h"
#include "game/types/clCarObject.h"
#include "game/clstream/ClStream.h"
#include "game/types/VoiceItemMap.h"
#include "game/types/VoiceClip.h"
#include "game/speed_curves.h"
#include "game/types/PcbLinkSlot.h"
#include "game/PCBCheck.h"
#include "game/types/Vec.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/types/mtx_fns.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/VoiceQueueEntry.h"
#include "game/PathManager.h"
#include "game/ItemClassTable.h"
#include "game/ItemAlias.h"
#include "game/types/PlayerData.h"
#include "game/types/BackupData.h"
extern "C" {
static short g_charGoalVoices[14] = {
    VOICE_LIVE_S001, VOICE_LIVE_S002, VOICE_LIVE_S005, VOICE_LIVE_S003,
    VOICE_LIVE_S007, VOICE_LIVE_S008, VOICE_LIVE_S006, VOICE_LIVE_S004,
    VOICE_LIVE_S010, VOICE_LIVE_S011, VOICE_LIVE_S012, VOICE_LIVE_S009,
    VOICE_LIVE_S013, 0
};
static short g_characterVoices[14] = {
    VOICE_LIVE_C001, VOICE_LIVE_C002, VOICE_LIVE_C005, VOICE_LIVE_C003,
    VOICE_LIVE_C007, VOICE_LIVE_C008, VOICE_LIVE_C006, VOICE_LIVE_C004,
    VOICE_LIVE_C010, VOICE_LIVE_C011, VOICE_LIVE_C012, VOICE_LIVE_C009,
    VOICE_LIVE_C013, 0
};
static short g_charRaceStartVoiceTable[14] = {
    VOICE_LIVE_D001, VOICE_LIVE_D002, VOICE_LIVE_D005, VOICE_LIVE_D003,
    VOICE_LIVE_D007, VOICE_LIVE_D008, VOICE_LIVE_D006, VOICE_LIVE_D004,
    VOICE_LIVE_D010, VOICE_LIVE_D011, VOICE_LIVE_D012, VOICE_LIVE_D009,
    VOICE_LIVE_D013, 0
};
static short g_charGoalModeVoices[52] = {
    VOICE_LIVE_S101, VOICE_LIVE_S102, VOICE_LIVE_S105, VOICE_LIVE_S103,
    VOICE_LIVE_S107, VOICE_LIVE_S108, VOICE_LIVE_S106, VOICE_LIVE_S104,
    VOICE_LIVE_S110, VOICE_LIVE_S111, VOICE_LIVE_S112, VOICE_LIVE_S109,
    VOICE_LIVE_S113, VOICE_LIVE_S201, VOICE_LIVE_S202, VOICE_LIVE_S205,
    VOICE_LIVE_S203, VOICE_LIVE_S207, VOICE_LIVE_S208, VOICE_LIVE_S206,
    VOICE_LIVE_S204, VOICE_LIVE_S210, VOICE_LIVE_S211, VOICE_LIVE_S212,
    VOICE_LIVE_S209, VOICE_LIVE_S213, VOICE_LIVE_S301, VOICE_LIVE_S302,
    VOICE_LIVE_S305, VOICE_LIVE_S303, VOICE_LIVE_S307, VOICE_LIVE_S308,
    VOICE_LIVE_S306, VOICE_LIVE_S304, VOICE_LIVE_S310, VOICE_LIVE_S311,
    VOICE_LIVE_S312, VOICE_LIVE_S309, VOICE_LIVE_S313, VOICE_LIVE_S401,
    VOICE_LIVE_S402, VOICE_LIVE_S405, VOICE_LIVE_S403, VOICE_LIVE_S407,
    VOICE_LIVE_S408, VOICE_LIVE_S406, VOICE_LIVE_S404, VOICE_LIVE_S410,
    VOICE_LIVE_S411, VOICE_LIVE_S412, VOICE_LIVE_S409, VOICE_LIVE_S413
};
static short g_characterModeVoices[52] = {
    VOICE_LIVE_C101, VOICE_LIVE_C102, VOICE_LIVE_C105, VOICE_LIVE_C103,
    VOICE_LIVE_C107, VOICE_LIVE_C108, VOICE_LIVE_C106, VOICE_LIVE_C104,
    VOICE_LIVE_C110, VOICE_LIVE_C111, VOICE_LIVE_C112, VOICE_LIVE_C109,
    VOICE_LIVE_C113, VOICE_LIVE_C201, VOICE_LIVE_C202, VOICE_LIVE_C205,
    VOICE_LIVE_C203, VOICE_LIVE_C207, VOICE_LIVE_C208, VOICE_LIVE_C206,
    VOICE_LIVE_C204, VOICE_LIVE_C210, VOICE_LIVE_C211, VOICE_LIVE_C212,
    VOICE_LIVE_C209, VOICE_LIVE_C213, VOICE_LIVE_C301, VOICE_LIVE_C302,
    VOICE_LIVE_C305, VOICE_LIVE_C303, VOICE_LIVE_C307, VOICE_LIVE_C308,
    VOICE_LIVE_C306, VOICE_LIVE_C304, VOICE_LIVE_C310, VOICE_LIVE_C311,
    VOICE_LIVE_C312, VOICE_LIVE_C309, VOICE_LIVE_C313, VOICE_LIVE_C401,
    VOICE_LIVE_C402, VOICE_LIVE_C405, VOICE_LIVE_C403, VOICE_LIVE_C407,
    VOICE_LIVE_C408, VOICE_LIVE_C406, VOICE_LIVE_C404, VOICE_LIVE_C410,
    VOICE_LIVE_C411, VOICE_LIVE_C412, VOICE_LIVE_C409, VOICE_LIVE_C413
};
static short g_charRaceStartModeVoices[52] = {
    VOICE_LIVE_D101, VOICE_LIVE_D102, VOICE_LIVE_D105, VOICE_LIVE_D103,
    VOICE_LIVE_D107, VOICE_LIVE_D108, VOICE_LIVE_D106, VOICE_LIVE_D104,
    VOICE_LIVE_D110, VOICE_LIVE_D111, VOICE_LIVE_D112, VOICE_LIVE_D109,
    VOICE_LIVE_D113, VOICE_LIVE_D201, VOICE_LIVE_D202, VOICE_LIVE_D205,
    VOICE_LIVE_D203, VOICE_LIVE_D207, VOICE_LIVE_D208, VOICE_LIVE_D206,
    VOICE_LIVE_D204, VOICE_LIVE_D210, VOICE_LIVE_D211, VOICE_LIVE_D212,
    VOICE_LIVE_D209, VOICE_LIVE_D213, VOICE_LIVE_D301, VOICE_LIVE_D302,
    VOICE_LIVE_D305, VOICE_LIVE_D303, VOICE_LIVE_D307, VOICE_LIVE_D308,
    VOICE_LIVE_D306, VOICE_LIVE_D304, VOICE_LIVE_D310, VOICE_LIVE_D311,
    VOICE_LIVE_D312, VOICE_LIVE_D309, VOICE_LIVE_D313, VOICE_LIVE_D401,
    VOICE_LIVE_D402, VOICE_LIVE_D405, VOICE_LIVE_D403, VOICE_LIVE_D407,
    VOICE_LIVE_D408, VOICE_LIVE_D406, VOICE_LIVE_D404, VOICE_LIVE_D410,
    VOICE_LIVE_D411, VOICE_LIVE_D412, VOICE_LIVE_D409, VOICE_LIVE_D413
};
static float g_goalFanfareTriggerLines[512] = { 1768.47f, 537.839f, 910.367f, 450.83f, 2327.661f, -1688.69f, 1387.028f, -1583.92f, 1768.47f, 537.839f, 910.367f, 450.83f, 2004.455f, -3602.7f, 2018.97f, -4468.24f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, 1361.465f, -1259.66f, 707.6033f, -1133.38f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, -2499.69f, -1578.18f, -1970.73f, -2267.08f, 579.1944f, 267.1786f, 1246.058f, 692.1575f, -614.953f, -3039.62f, 174.8001f, -3069.16f, 579.1944f, 267.1786f, 1246.058f, 692.1575f, -614.953f, -3039.62f, 174.8001f, -3069.16f, -1718.41f, 937.3354f, -1715.02f, -283.698f, -372.723f, -5426.9f, -1293.21f, -4873.8f, 8439.728f, -6645.35f, 9035.791f, -5961.93f, -3173.68f, -1498.61f, -2889.98f, -415.478f, 232.5584f, 2564.441f, 467.9417f, 1890.747f, -40.7037f, -2174.74f, -566.872f, -2074.58f, 232.5584f, 2564.441f, 467.9417f, 1890.747f, -40.7037f, -2174.74f, -566.872f, -2074.58f, 3552.608f, -325.969f, 4304.057f, -314.441f, 2888.041f, -317.068f, 3629.11f, -323.818f, 3552.608f, -325.969f, 4304.057f, -314.441f, 2888.041f, -317.068f, 3629.11f, -323.818f, -1394.63f, -18747.8f, -1958.05f, -19267.4f, -926.751f, -7806.82f, -1506.46f, -7715.82f, -3079.45f, -8685.95f, -2619.22f, -9267.82f, -411.811f, -8151.07f, 435.6408f, -8133.84f, 2313.279f, -506.541f, 2089.377f, -1168.07f, 2465.689f, -8110.1f, 2437.364f, -7412.06f, 495.9469f, 371.7117f, 771.0945f, -561.351f, 3447.454f, -5925.11f, 2267.49f, -5963.47f, 2289.338f, -278.388f, 1357.019f, -439.24f, 2287.087f, -878.025f, 1340.654f, -872.309f, 1477.977f, -1086.33f, 1569.586f, -225.64f, 2039.702f, -3493.85f, 2901.47f, -3575.89f, 1307.852f, -167.173f, 642.7135f, -160.669f, 1307.852f, -167.173f, 642.7135f, -160.669f, 81.02992f, 212.7279f, 325.296f, -183.095f, -3424.34f, -1965.88f, -3122.19f, -2780.18f, 422.1387f, -586.08f, 1156.084f, -293.059f, -442.132f, -4376.9f, -143.52f, -5104.31f, 4146.43f, -2725.37f, 3120.056f, -2971.09f, -442.132f, -4376.9f, -143.52f, -5104.31f, -3382.3f, 1047.152f, -3328.33f, -197.575f, -507.264f, -6700.62f, -1518.9f, -6342.8f, 7893.967f, -5246.43f, 8799.753f, -5160.63f, -5191.15f, -888.452f, -4037.15f, -508.203f, 1453.551f, 1651.29f, 2121.119f, 1898.849f, 595.993f, -2113.38f, 578.8952f, -1400.16f, 1696.317f, 3138.992f, 1898.459f, 2522.139f, 595.993f, -2113.38f, 578.8952f, -1400.16f, -4251.7f, 5244.699f, -4236.56f, 5916.27f, -5109.94f, -1661.52f, -5115.71f, -2404.49f, -5108.88f, 3315.92f, -5090.44f, 2727.839f, -4198.52f, -16.0238f, -4218.51f, -737.213f, -2283.92f, -18182.8f, -2666.08f, -18844.9f, -1423.65f, -10693.5f, -2111.94f, -10358.0f, -4149.32f, -9338.81f, -3734.09f, -9933.46f, -311.693f, -9998.22f, 528.7855f, -10093.0f, 3436.173f, -854.175f, 3213.157f, -1516.43f, 3971.32f, -8053.58f, 3794.392f, -7383.35f, 2745.075f, 122.4011f, 2436.26f, -817.229f, 3552.8f, -5435.13f, 2463.34f, -4980.31f, 2287.087f, -878.025f, 1340.654f, -872.309f, 1768.47f, 537.839f, 910.367f, 450.83f, 2579.75f, -1945.77f, 2842.67f, -1939.67f, 2579.75f, -1945.77f, 2842.67f, -1939.67f, 1361.465f, -1259.66f, 707.6033f, -1133.38f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, -959.082f, -915.382f, -1142.53f, -456.645f, -4028.9f, -2309.89f, -4848.1f, -2601.32f, 878.6921f, -1208.36f, 1668.684f, -1202.45f, -1178.01f, -3631.78f, -613.541f, -4185.75f, 3112.141f, -1494.67f, 2122.698f, -1837.4f, -1178.01f, -3631.78f, -613.541f, -4185.75f, -5191.15f, -888.452f, -4037.15f, -508.203f, -2012.26f, -7718.03f, -1911.64f, -6662.13f, 7518.811f, -4332.61f, 8365.833f, -3857.38f, -3382.3f, 1047.152f, -3328.33f, -197.575f, 1454.335f, 925.94f, 1945.066f, 408.1282f, 2237.439f, -1122.5f, 1524.218f, -1105.68f, 3132.154f, 1820.31f, 2401.135f, 2248.334f, 582.4063f, -4297.33f, 1156.203f, -3674.28f, -3507.08f, 5742.808f, -4236.56f, 5916.27f, -5090.24f, -1038.67f, -5110.89f, -1788.98f, -4784.94f, 2519.878f, -4486.33f, 2022.656f, -4164.36f, 574.0964f, -4192.53f, 93.8864f, -2553.5f, -18130.8f, -3273.32f, -18220.0f, -2565.48f, -12370.9f, -3097.81f, -11820.0f, -5645.01f, -10269.5f, -5260.8f, -10898.3f, -265.719f, -12541.3f, -710.87f, -12282.9f, 4494.828f, -1304.81f, 4077.423f, -1862.79f, 5071.05f, -6115.7f, 4389.039f, -6132.64f, 5103.855f, -930.745f, 4275.844f, -1468.29f, 3849.692f, -4468.14f, 2717.474f, -4133.68f, -88.6484f, 2102.789f, 209.9257f, 1945.856f, -157.007f, -909.628f, 166.0061f, -909.628f, -88.6484f, 2102.789f, 209.9257f, 1945.856f, -157.007f, -909.628f, 166.0061f, -909.628f, -289.884f, 1746.578f, 194.6254f, 1535.0f, 163.4106f, -1634.0f, -274.662f, -1634.0f, -289.884f, 1746.578f, 194.6254f, 1535.0f, -701.134f, -1184.45f, -862.174f, -840.944f, -382.308f, 1208.842f, 142.5021f, 1208.842f, 111.553f, -2307.6f, -440.423f, -2307.6f, -382.308f, 1208.842f, 142.5021f, 1208.842f, 111.553f, -2307.6f, -440.423f, -2307.6f, -510.573f, -170.11f, -520.472f, 348.0672f, -138.233f, -3513.97f, -648.316f, -3638.31f, -4085.27f, -6283.7f, -3157.62f, -6204.83f, -1962.37f, -2567.07f, -2445.23f, -1988.6f, -6.149f, 1931.34f, -6.149f, 2349.86f, -1365.07f, -882.9f, -951.163f, -882.9f, -6.149f, 1931.34f, -6.149f, 2349.86f, -1365.07f, -247.41f, -951.163f, -211.129f, 4151.31f, 1983.777f, 3725.211f, 2985.777f, 4751.523f, -1775.71f, 5199.084f, -1775.71f, 4151.31f, 1983.777f, 3725.211f, 2985.777f, 4751.523f, -1775.71f, 5199.084f, -1775.71f, -1078.92f, -704.0f, 161.1272f, -704.0f, -1078.92f, -4822.44f, 161.1272f, -4822.44f, -1078.92f, -704.0f, 161.1272f, -704.0f, -1078.92f, -4822.44f, 161.1272f, -4822.44f, 815.8426f, -1950.77f, 377.1053f, -1950.77f, 425.9941f, -6208.62f, 795.9836f, -6208.62f, 815.8426f, -1950.77f, 377.1053f, -1950.77f, 425.9941f, -6208.62f, 795.9836f, -6208.62f };
static float g_voiceGoalTriggerLines[384] = { 1768.47f, 537.839f, 910.367f, 450.83f, 2327.661f, -1688.69f, 1387.028f, -1583.92f, 1768.47f, 537.839f, 910.367f, 450.83f, 2004.455f, -3602.7f, 2018.97f, -4468.24f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, 1361.465f, -1259.66f, 707.6033f, -1133.38f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, -2499.69f, -1578.18f, -1970.73f, -2267.08f, 579.1944f, 267.1786f, 1246.058f, 692.1575f, -614.953f, -3039.62f, 174.8001f, -3069.16f, 579.1944f, 267.1786f, 1246.058f, 692.1575f, -614.953f, -3039.62f, 174.8001f, -3069.16f, -1718.41f, 937.3354f, -1715.02f, -283.698f, -372.723f, -5426.9f, -1293.21f, -4873.8f, 8439.728f, -6645.35f, 9035.791f, -5961.93f, -3173.68f, -1498.61f, -2889.98f, -415.478f, 232.5584f, 2564.441f, 467.9417f, 1890.747f, -40.7037f, -2174.74f, -566.872f, -2074.58f, 232.5584f, 2564.441f, 467.9417f, 1890.747f, -40.7037f, -2174.74f, -566.872f, -2074.58f, 3552.608f, -325.969f, 4304.057f, -314.441f, 2888.041f, -317.068f, 3629.11f, -323.818f, 3552.608f, -325.969f, 4304.057f, -314.441f, 2888.041f, -317.068f, 3629.11f, -323.818f, -1394.63f, -18747.8f, -1958.05f, -19267.4f, -926.751f, -7806.82f, -1506.46f, -7715.82f, -3079.45f, -8685.95f, -2619.22f, -9267.82f, -411.811f, -8151.07f, 435.6408f, -8133.84f, 2313.279f, -506.541f, 2089.377f, -1168.07f, 2465.689f, -8110.1f, 2437.364f, -7412.06f, 495.9469f, 371.7117f, 771.0945f, -561.351f, 3447.454f, -5925.11f, 2267.49f, -5963.47f, 2289.338f, -278.388f, 1357.019f, -439.24f, 2287.087f, -878.025f, 1340.654f, -872.309f, 1477.977f, -1086.33f, 1569.586f, -225.64f, 2039.702f, -3493.85f, 2901.47f, -3575.89f, 1307.852f, -167.173f, 642.7135f, -160.669f, 1307.852f, -167.173f, 642.7135f, -160.669f, 81.02992f, 212.7279f, 325.296f, -183.095f, -3424.34f, -1965.88f, -3122.19f, -2780.18f, 422.1387f, -586.08f, 1156.084f, -293.059f, -442.132f, -4376.9f, -143.52f, -5104.31f, 4146.43f, -2725.37f, 3120.056f, -2971.09f, -442.132f, -4376.9f, -143.52f, -5104.31f, -3382.3f, 1047.152f, -3328.33f, -197.575f, -507.264f, -6700.62f, -1518.9f, -6342.8f, 7893.967f, -5246.43f, 8799.753f, -5160.63f, -5191.15f, -888.452f, -4037.15f, -508.203f, 1453.551f, 1651.29f, 2121.119f, 1898.849f, 595.993f, -2113.38f, 578.8952f, -1400.16f, 1696.317f, 3138.992f, 1898.459f, 2522.139f, 595.993f, -2113.38f, 578.8952f, -1400.16f, -4251.7f, 5244.699f, -4236.56f, 5916.27f, -5109.94f, -1661.52f, -5115.71f, -2404.49f, -5108.88f, 3315.92f, -5090.44f, 2727.839f, -4198.52f, -16.0238f, -4218.51f, -737.213f, -2283.92f, -18182.8f, -2666.08f, -18844.9f, -1423.65f, -10693.5f, -2111.94f, -10358.0f, -4149.32f, -9338.81f, -3734.09f, -9933.46f, -311.693f, -9998.22f, 528.7855f, -10093.0f, 3436.173f, -854.175f, 3213.157f, -1516.43f, 3971.32f, -8053.58f, 3794.392f, -7383.35f, 2745.075f, 122.4011f, 2436.26f, -817.229f, 3552.8f, -5435.13f, 2463.34f, -4980.31f, 2287.087f, -878.025f, 1340.654f, -872.309f, 1768.47f, 537.839f, 910.367f, 450.83f, 2579.75f, -1945.77f, 2842.67f, -1939.67f, 2579.75f, -1945.77f, 2842.67f, -1939.67f, 1361.465f, -1259.66f, 707.6033f, -1133.38f, 1310.126f, 681.0945f, 645.4159f, 656.3568f, -959.082f, -915.382f, -1142.53f, -456.645f, -4028.9f, -2309.89f, -4848.1f, -2601.32f, 878.6921f, -1208.36f, 1668.684f, -1202.45f, -1178.01f, -3631.78f, -613.541f, -4185.75f, 3112.141f, -1494.67f, 2122.698f, -1837.4f, -1178.01f, -3631.78f, -613.541f, -4185.75f, -5191.15f, -888.452f, -4037.15f, -508.203f, -2012.26f, -7718.03f, -1911.64f, -6662.13f, 7518.811f, -4332.61f, 8365.833f, -3857.38f, -3382.3f, 1047.152f, -3328.33f, -197.575f, 1454.335f, 925.94f, 1945.066f, 408.1282f, 2237.439f, -1122.5f, 1524.218f, -1105.68f, 3132.154f, 1820.31f, 2401.135f, 2248.334f, 582.4063f, -4297.33f, 1156.203f, -3674.28f, -3507.08f, 5742.808f, -4236.56f, 5916.27f, -5090.24f, -1038.67f, -5110.89f, -1788.98f, -4784.94f, 2519.878f, -4486.33f, 2022.656f, -4164.36f, 574.0964f, -4192.53f, 93.8864f, -2553.5f, -18130.8f, -3273.32f, -18220.0f, -2565.48f, -12370.9f, -3097.81f, -11820.0f, -5645.01f, -10269.5f, -5260.8f, -10898.3f, -265.719f, -12541.3f, -710.87f, -12282.9f, 4494.828f, -1304.81f, 4077.423f, -1862.79f, 5071.05f, -6115.7f, 4389.039f, -6132.64f, 5103.855f, -930.745f, 4275.844f, -1468.29f, 3849.692f, -4468.14f, 2717.474f, -4133.68f };
static float g_voiceGoalLines[128] = { -201.18f, -213.533f, 183.614f, -230.03398f, 153.282f, 1636.7032f, -284.2171f, 1636.4587f, -201.18f, -213.533f, 183.614f, -230.03398f, 153.282f, 1636.7032f, -284.2171f, 1636.4587f, -260.498f, -1407.86f, 322.4785f, -1417.255f, 1083.0388f, 721.842f, 588.741f, 670.6726f, -1779.859f, -1278.534f, -1478.817f, -1522.087f, 234.432f, 1257.713f, -265.4083f, 1283.768f, -185.34f, -3026.755f, 249.0038f, -3029.839f, -409.3689f, 1324.764f, 16.5604f, 1348.2292f, -185.34f, -3026.755f, 249.0038f, -3029.839f, -409.3689f, 1324.764f, 16.5604f, 1348.2292f, -45.821f, -3568.114f, -643.736f, -3793.785f, -1006.581f, -164.576f, -992.863f, 222.0674f, -2587.469f, -2887.962f, -2846.327f, -2383.6433f, 9641.412f, -6800.125f, 10143.142f, -6793.339f, -950.045f, -528.08f, -1393.861f, -519.7816f, 365.9475f, 1892.796f, 370.2835f, 2354.19f, -950.045f, -528.08f, -1393.861f, -519.7816f, -868.1425f, 1847.723f, -1145.4685f, 2264.767f, 5277.651f, -2485.5781f, 4683.555f, -2458.715f, 5328.101f, 1951.339f, 4731.27f, 1907.893f, 5277.651f, -2485.5781f, 4683.555f, -2458.715f, 5328.101f, 1951.339f, 4731.27f, 1907.893f, -1013.743f, -5897.129f, -594.02f, -6077.016f, -1207.396f, -604.267f, -762.916f, -289.1883f, 120.396f, -6000.453f, -302.7211f, -6198.421f, 339.724f, -417.486f, -93.6626f, -75.2166f, 429.451f, -6503.396f, 783.341f, -6505.9976f, 1903.332f, -1033.349f, 2066.085f, -646.1079f, 429.451f, -6503.396f, 783.341f, -6505.9976f, 3121.5415f, -933.835f, 3228.275f, -577.0184f };
static VoiceItemMap g_voiceItemMap[110] = {
    { ITEM_HAMMER_L, VOICE_LIVE_E084, -1 },
    { ITEM_HAMMER_M, VOICE_LIVE_E084, -1 },
    { ITEM_KINOKO_HAMMER, VOICE_LIVE_E085, -1 },
    { ITEM_PIKOPIKO_HAMMER, VOICE_LIVE_E087, -1 },
    { ITEM_PIKOPIKO_HAMMER_W, VOICE_LIVE_E087, -1 },
    { ITEM_10T_HAMMER, VOICE_LIVE_E082, -1 },
    { ITEM_MONSTER_HAMMER, VOICE_LIVE_E088, -1 },
    { ITEM_DENGEKI_STICK, VOICE_LIVE_E081, -1 },
    { ITEM_HARISEN, VOICE_LIVE_E083, -1 },
    { ITEM_FRYING_PAN, VOICE_LIVE_E086, -1 },
    { ITEM_TERESA, VOICE_LIVE_E002, VOICE_LIVE_G01 },
    { ITEM_HARISENBON, VOICE_LIVE_E003, VOICE_LIVE_G02 },
    { ITEM_JIGEN_BAKUDAN_SMALL, VOICE_LIVE_E019, -1 },
    { ITEM_JIGEN_BAKUDAN_BIG, VOICE_LIVE_E020, -1 },
    { ITEM_HANDLE_KIN, VOICE_LIVE_E022, -1 },
    { ITEM_MEMAI_KIN, VOICE_LIVE_E021, -1 },
    { ITEM_BANANA, VOICE_LIVE_E056, -1 },
    { ITEM_GOLD_BANANA, VOICE_LIVE_E080, -1 },
    { ITEM_JUMBO_BANANA, VOICE_LIVE_E065, -1 },
    { ITEM_BANANA_HOU_2_HIT, VOICE_LIVE_E013, -1 },
    { ITEM_DOKU_BANANA_HOU_2_HIT, VOICE_LIVE_E014, VOICE_LIVE_G09 },
    { ITEM_TARU, VOICE_LIVE_E041, -1 },
    { ITEM_GOROGOR_TAMAGO, VOICE_LIVE_E042, -1 },
    { ITEM_TARAI, VOICE_LIVE_E001, -1 },
    { ITEM_GOLD_TARAI, VOICE_LIVE_E029, -1 },
    { ITEM_DOSSUN, VOICE_LIVE_E067, -1 },
    { ITEM_ONCHI_SPEAKER, VOICE_LIVE_E010, VOICE_LIVE_G06 },
    { ITEM_MIDORI_KOURA, VOICE_LIVE_E030, -1 },
    { ITEM_BLACK_KOURA, VOICE_LIVE_E032, -1 },
    { ITEM_GOLD_KOURA, VOICE_LIVE_E055, -1 },
    { ITEM_ENRAKU, VOICE_LIVE_E060, VOICE_LIVE_G20 },
    { ITEM_KUPPA_NO_KOURA, VOICE_LIVE_E043, -1 },
    { ITEM_BLOCK_L, VOICE_LIVE_E070, -1 },
    { ITEM_BLOCK_M, VOICE_LIVE_E070, -1 },
    { ITEM_GABYOU, VOICE_LIVE_E057, VOICE_LIVE_G18 },
    { ITEM_DOKU_KINOKO, VOICE_LIVE_E046, -1 },
    { ITEM_GENKAKU_KINOKO, VOICE_LIVE_E072, -1 },
    { ITEM_KINOKO_HOU_2_HIT, VOICE_LIVE_E015, -1 },
    { ITEM_NEBANEBA_OIL, VOICE_LIVE_E058, VOICE_LIVE_G19 },
    { ITEM_NEBANEBA_OIL_HIT, VOICE_LIVE_E058, VOICE_LIVE_G19 },
    { ITEM_BOM_HEI, VOICE_LIVE_E068, -1 },
    { ITEM_WANWAN, VOICE_LIVE_E018, -1 },
    { ITEM_TATUMAKI, VOICE_LIVE_E031, -1 },
    { ITEM_TATUMAKI_HIT, VOICE_LIVE_E031, -1 },
    { ITEM_PIE, VOICE_LIVE_E054, -1 },
    { ITEM_ONARA, VOICE_LIVE_E069, -1 },
    { ITEM_RAKUGAKI_PEN, VOICE_LIVE_E012, VOICE_LIVE_G08 },
    { ITEM_PAKKUN_FLOWER, VOICE_LIVE_E073, -1 },
    { ITEM_PAKKUN_FLOWER_HIT, VOICE_LIVE_E073, -1 },
    { ITEM_KINOKO_NO_KONA, VOICE_LIVE_E071, -1 },
    { ITEM_JUMP_FUUIN_MISILE, VOICE_LIVE_E016, VOICE_LIVE_G10 },
    { ITEM_ONBORO_HANDLE, VOICE_LIVE_E006, VOICE_LIVE_G05 },
    { ITEM_DEKATIBI_TIYA, VOICE_LIVE_E005, VOICE_LIVE_G04 },
    { ITEM_KAKUKAKU_TIYA, VOICE_LIVE_E004, VOICE_LIVE_G03 },
    { ITEM_WARAI_BUKURO, VOICE_LIVE_E011, VOICE_LIVE_G07 },
    { ITEM_FIRE_BALL_M, VOICE_LIVE_E045, -1 },
    { ITEM_FIRE_BALL_L, VOICE_LIVE_E045, -1 },
    { ITEM_RARRY_X, VOICE_LIVE_E074, -1 },
    { ITEM_RARRY_X_HIT, VOICE_LIVE_E074, -1 },
    { ITEM_ENRAKU_HIT, VOICE_LIVE_E060, VOICE_LIVE_G20 },
    { ITEM_KINOKO_NO_KONA_HIT, VOICE_LIVE_E071, -1 },
    { ITEM_ONARA_HIT, VOICE_LIVE_E069, -1 },
    { ITEM_BIKUURI_BALL_HIT, VOICE_LIVE_E075, -1 },
    { ITEM_KANNSYAKU_DAMA, VOICE_LIVE_E059, -1 },
    { ITEM_PETIT_MONSTER, VOICE_LIVE_E050, -1 },
    { ITEM_BANANA_HOU_2, VOICE_LIVE_E013, -1 },
    { ITEM_DOKU_BANANA_HOU_2, VOICE_LIVE_E014, VOICE_LIVE_G09 },
    { ITEM_KINOKO_HOU_2, VOICE_LIVE_E015, -1 },
    { ITEM_KILLER_2, VOICE_LIVE_E053, -1 },
    { ITEM_KILLER_2_HIT, VOICE_LIVE_E053, -1 },
    { ITEM_RAI_UN, VOICE_LIVE_E008, -1 },
    { ITEM_YUKI_GUMO, VOICE_LIVE_E009, -1 },
    { ITEM_AMA_GUMO, VOICE_LIVE_E007, -1 },
    { ITEM_ITEM_FUUIN_MISILE, VOICE_LIVE_E017, VOICE_LIVE_G11 },
    { ITEM_HANAKUSO_BAKUDAN, VOICE_LIVE_E044, VOICE_LIVE_G16 },
    { ITEM_POOKA, VOICE_LIVE_E048, -1 },
    { ITEM_NAZO_NO_TAMAGO, VOICE_LIVE_E066, -1 },
    { ITEM_BIKUURI_BALL, VOICE_LIVE_E075, -1 },
    { ITEM_TRIPLE_SHELL, VOICE_LIVE_E033, -1 },
    { ITEM_TRIPLE_BANANA, VOICE_LIVE_E061, -1 },
    { ITEM_TRIPLE_PIE, VOICE_LIVE_E064, -1 },
    { ITEM_TRIPLE_TARAI, VOICE_LIVE_E034, -1 },
    { ITEM_TRIPLE_ENMAKU, VOICE_LIVE_E062, -1 },
    { ITEM_TRIPLE_TERESA, VOICE_LIVE_E035, VOICE_LIVE_G01 },
    { ITEM_TRIPLE_GABYOU, VOICE_LIVE_E063, -1 },
    { ITEM_TRIPLE_KAKUKAKU_TIYA, VOICE_LIVE_E036, VOICE_LIVE_G03 },
    { ITEM_TRIPLE_HARISENBON, VOICE_LIVE_E037, VOICE_LIVE_G02 },
    { ITEM_TRIPLE_RAKUGAKI_PEN, VOICE_LIVE_E038, VOICE_LIVE_G08 },
    { ITEM_TRIPLE_TATUMAKI, VOICE_LIVE_E039, -1 },
    { ITEM_TRIPLE_KURO_KOURA, VOICE_LIVE_E040, -1 },
    { ITEM_HIGE_MISSILE, VOICE_LIVE_E051, VOICE_LIVE_G17 },
    { ITEM_SPANNER, VOICE_LIVE_E089, -1 },
    { ITEM_NISE_MARIO_COIN, VOICE_LIVE_E078, VOICE_LIVE_G21 },
    { ITEM_UNIBO, VOICE_LIVE_E028, -1 },
    { ITEM_UNIBO_HIT, VOICE_LIVE_E028, -1 },
    { ITEM_DODEKA_ENPITU, VOICE_LIVE_E090, -1 },
    { ITEM_BAGUBAGUTI, VOICE_LIVE_E079, -1 },
    { ITEM_TIBIKKO_GUSURI, VOICE_LIVE_E027, -1 },
    { ITEM_KAMEN, VOICE_LIVE_E024, VOICE_LIVE_G13 },
    { ITEM_OJAMA_FRAME, VOICE_LIVE_E023, VOICE_LIVE_G12 },
    { ITEM_USA_MIMI, VOICE_LIVE_E025, VOICE_LIVE_G14 },
    { ITEM_NEZUMI_BAKUDAN, VOICE_LIVE_E077, -1 },
    { ITEM_BIKURI_HAKO, VOICE_LIVE_E076, -1 },
    { ITEM_GUNYA_GUMMI, VOICE_LIVE_E026, VOICE_LIVE_G15 },
    { ITEM_PUMP, VOICE_LIVE_E107, -1 },
    { ITEM_PUMP_HIT, VOICE_LIVE_E107, -1 },
    { ITEM_PRINCESS_BIRD, VOICE_LIVE_E047, -1 },
    { ITEM_BOSS_GARAGA, VOICE_LIVE_E049, -1 },
    { ITEM_MAME_DRINK, VOICE_LIVE_E052, -1 },
    { -1, -1, -1 } };
static float g_voiceMidRaceLines[64] = { 1513.771f, -765.106f, 1846.669f, -766.378f, 2600.11f, -2636.95f, 2933.008f, -2638.22f, 696.1717f, -241.489f, 1067.292f, -240.934f, -1880.87f, -1047.84f, -2004.88f, -796.566f, 1537.944f, -2329.95f, 2053.092f, -2342.32f, 3384.725f, -3132.9f, 3896.817f, -3060.55f, -4127.27f, -3961.02f, -3589.44f, -3977.87f, 7145.628f, -2856.37f, 7606.877f, -2847.26f, -534.448f, -313.593f, 40.6461f, -252.469f, 2421.138f, -922.672f, 2843.878f, -675.535f, -4231.98f, 133.9308f, -3808.65f, 143.2877f, -3932.68f, 1203.47f, -3793.16f, 1564.221f, -4204.87f, -13159.1f, -3639.53f, -13347.3f, -4324.41f, -14531.4f, -4021.85f, -14088.1f, 4416.588f, -3888.44f, 4798.145f, -3882.19f, 3391.91f, -3253.58f, 3575.005f, -3427.19f };
/* Two mid-race calls per checkpoint table row: the leader's laps left that
 * fires the call, and whether it uses a line. */
typedef struct MidRaceTrigger {
    signed char lapsLeft;
    unsigned char useLine;
} MidRaceTrigger;
static MidRaceTrigger g_voiceMidRaceTriggers[5][2] = {
    {{0, 1}, {1, 1}}, {{0, 1}, {1, 1}}, {{1, 0}, {2, 1}}, {{2, 0}, {4, 1}}, {{1, 1}, {4, 1}},
};

/* The three "behind you" phrases TickReactionCalls rotates through (ASSUMED
 * a file-scope constant: the target places it ahead of every float constant
 * of the file). */
typedef struct VoiceList3 { short v[3]; } VoiceList3;
VoiceClip g_voiceClipTable[642] = {
    { 0, { 0, 0, 0 }, 1.42f, "live_A01.dsp" },
    { 0, { 0, 0, 0 }, 1.46f, "live_A02.dsp" },
    { 0, { 0, 0, 0 }, 1.72f, "live_A03.dsp" },
    { 0, { 0, 0, 0 }, 1.52f, "live_A04.dsp" },
    { 0, { 0, 0, 0 }, 1.718f, "live_A05.dsp" },
    { 0, { 0, 0, 0 }, 1.49f, "live_A06.dsp" },
    { 0, { 0, 0, 0 }, 1.614f, "live_A07.dsp" },
    { 0, { 0, 0, 0 }, 1.568f, "live_A08.dsp" },
    { 0, { 0, 0, 0 }, 1.414f, "live_A09.dsp" },
    { 0, { 0, 0, 0 }, 1.508f, "live_A10.dsp" },
    { 0, { 0, 0, 0 }, 1.648f, "live_A11.dsp" },
    { 0, { 0, 0, 0 }, 1.788f, "live_A12.dsp" },
    { 0, { 0, 0, 0 }, 2.31f, "live_A13.dsp" },
    { 0, { 0, 0, 0 }, 2.402f, "live_A14.dsp" },
    { 0, { 0, 0, 0 }, 1.796f, "live_A15.dsp" },
    { 0, { 0, 0, 0 }, 1.906f, "live_A16.dsp" },
    { 0, { 0, 0, 0 }, 3.348f, "live_B01.dsp" },
    { 0, { 0, 0, 0 }, 2.876f, "live_B02.dsp" },
    { 0, { 0, 0, 0 }, 3.878f, "live_B03.dsp" },
    { 0, { 0, 0, 0 }, 3.734f, "live_B04.dsp" },
    { 0, { 0, 0, 0 }, 2.798f, "live_B05.dsp" },
    { 0, { 0, 0, 0 }, 2.782f, "live_B06.dsp" },
    { 0, { 0, 0, 0 }, 3.456f, "live_B07.dsp" },
    { 0, { 0, 0, 0 }, 4.098f, "live_B08.dsp" },
    { 0, { 0, 0, 0 }, 2.956f, "live_B09.dsp" },
    { 0, { 0, 0, 0 }, 2.648f, "live_B10.dsp" },
    { 0, { 0, 0, 0 }, 2.11f, "live_B11.dsp" },
    { 0, { 0, 0, 0 }, 3.008f, "live_B12.dsp" },
    { 0, { 0, 0, 0 }, 3.538f, "live_B13.dsp" },
    { 0, { 0, 0, 0 }, 3.592f, "live_B14.dsp" },
    { 0, { 0, 0, 0 }, 3.048f, "live_B15.dsp" },
    { 0, { 0, 0, 0 }, 3.71f, "live_B16.dsp" },
    { 0, { 0, 0, 0 }, 3.442f, "live_B17.dsp" },
    { 0, { 0, 0, 0 }, 2.984f, "live_B18.dsp" },
    { 0, { 0, 0, 0 }, 3.26f, "live_B19.dsp" },
    { 0, { 0, 0, 0 }, 3.732f, "live_B20.dsp" },
    { 0, { 0, 0, 0 }, 3.394f, "live_B21.dsp" },
    { 0, { 0, 0, 0 }, 3.256f, "live_B22.dsp" },
    { 0, { 0, 0, 0 }, 3.83f, "live_B23.dsp" },
    { 0, { 0, 0, 0 }, 2.94f, "live_B24.dsp" },
    { 0, { 0, 0, 0 }, 3.778f, "live_B25.dsp" },
    { 0, { 0, 0, 0 }, 3.924f, "live_B26.dsp" },
    { 0, { 0, 0, 0 }, 3.44f, "live_B27.dsp" },
    { 0, { 0, 0, 0 }, 3.278f, "live_B28.dsp" },
    { 0, { 0, 0, 0 }, 2.742f, "live_B29.dsp" },
    { 0, { 0, 0, 0 }, 3.836f, "live_B30.dsp" },
    { 0, { 0, 0, 0 }, 3.58f, "live_B31.dsp" },
    { 0, { 0, 0, 0 }, 3.04f, "live_B32.dsp" },
    { 0, { 0, 0, 0 }, 3.392f, "live_B35.dsp" },
    { 0, { 0, 0, 0 }, 4.052f, "live_B36.dsp" },
    { 0, { 0, 0, 0 }, 3.306f, "live_B33.dsp" },
    { 0, { 0, 0, 0 }, 3.68f, "live_B34.dsp" },
    { 0, { 0, 0, 0 }, 3.544f, "live_B37.dsp" },
    { 0, { 0, 0, 0 }, 2.698f, "live_B38.dsp" },
    { 0, { 0, 0, 0 }, 0.486f, "live_C001.dsp" },
    { 0, { 0, 0, 0 }, 0.608f, "live_C002.dsp" },
    { 0, { 0, 0, 0 }, 0.476f, "live_C003.dsp" },
    { 0, { 0, 0, 0 }, 0.556f, "live_C004.dsp" },
    { 0, { 0, 0, 0 }, 0.51f, "live_C005.dsp" },
    { 0, { 0, 0, 0 }, 0.718f, "live_C006.dsp" },
    { 0, { 0, 0, 0 }, 0.448f, "live_C007.dsp" },
    { 0, { 0, 0, 0 }, 0.534f, "live_C008.dsp" },
    { 0, { 0, 0, 0 }, 0.636f, "live_C009.dsp" },
    { 0, { 0, 0, 0 }, 0.612f, "live_C010.dsp" },
    { 0, { 0, 0, 0 }, 0.816f, "live_C011.dsp" },
    { 0, { 0, 0, 0 }, 0.516f, "live_C012.dsp" },
    { 0, { 0, 0, 0 }, 0.57f, "live_C013.dsp" },
    { 0, { 0, 0, 0 }, 0.926f, "live_C101.dsp" },
    { 0, { 0, 0, 0 }, 0.95f, "live_C102.dsp" },
    { 0, { 0, 0, 0 }, 0.896f, "live_C103.dsp" },
    { 0, { 0, 0, 0 }, 1.054f, "live_C104.dsp" },
    { 0, { 0, 0, 0 }, 0.88f, "live_C105.dsp" },
    { 0, { 0, 0, 0 }, 1.22f, "live_C106.dsp" },
    { 0, { 0, 0, 0 }, 0.982f, "live_C107.dsp" },
    { 0, { 0, 0, 0 }, 1.062f, "live_C108.dsp" },
    { 0, { 0, 0, 0 }, 1.1f, "live_C109.dsp" },
    { 0, { 0, 0, 0 }, 1.016f, "live_C110.dsp" },
    { 0, { 0, 0, 0 }, 1.36f, "live_C111.dsp" },
    { 0, { 0, 0, 0 }, 0.978f, "live_C112.dsp" },
    { 0, { 0, 0, 0 }, 0.928f, "live_C113.dsp" },
    { 0, { 0, 0, 0 }, 0.95f, "live_C201.dsp" },
    { 0, { 0, 0, 0 }, 1.0f, "live_C202.dsp" },
    { 0, { 0, 0, 0 }, 0.93f, "live_C203.dsp" },
    { 0, { 0, 0, 0 }, 1.05f, "live_C204.dsp" },
    { 0, { 0, 0, 0 }, 0.836f, "live_C205.dsp" },
    { 0, { 0, 0, 0 }, 1.162f, "live_C206.dsp" },
    { 0, { 0, 0, 0 }, 0.952f, "live_C207.dsp" },
    { 0, { 0, 0, 0 }, 0.948f, "live_C208.dsp" },
    { 0, { 0, 0, 0 }, 1.056f, "live_C209.dsp" },
    { 0, { 0, 0, 0 }, 0.874f, "live_C210.dsp" },
    { 0, { 0, 0, 0 }, 1.168f, "live_C211.dsp" },
    { 0, { 0, 0, 0 }, 1.098f, "live_C212.dsp" },
    { 0, { 0, 0, 0 }, 1.088f, "live_C213.dsp" },
    { 0, { 0, 0, 0 }, 1.054f, "live_C301.dsp" },
    { 0, { 0, 0, 0 }, 0.992f, "live_C302.dsp" },
    { 0, { 0, 0, 0 }, 1.098f, "live_C303.dsp" },
    { 0, { 0, 0, 0 }, 1.054f, "live_C304.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "live_C305.dsp" },
    { 0, { 0, 0, 0 }, 1.236f, "live_C306.dsp" },
    { 0, { 0, 0, 0 }, 0.94f, "live_C307.dsp" },
    { 0, { 0, 0, 0 }, 1.104f, "live_C308.dsp" },
    { 0, { 0, 0, 0 }, 1.164f, "live_C309.dsp" },
    { 0, { 0, 0, 0 }, 1.11f, "live_C310.dsp" },
    { 0, { 0, 0, 0 }, 1.25f, "live_C311.dsp" },
    { 0, { 0, 0, 0 }, 0.986f, "live_C312.dsp" },
    { 0, { 0, 0, 0 }, 1.012f, "live_C313.dsp" },
    { 0, { 0, 0, 0 }, 1.106f, "live_C401.dsp" },
    { 0, { 0, 0, 0 }, 1.058f, "live_C402.dsp" },
    { 0, { 0, 0, 0 }, 1.036f, "live_C403.dsp" },
    { 0, { 0, 0, 0 }, 1.104f, "live_C404.dsp" },
    { 0, { 0, 0, 0 }, 1.0f, "live_C405.dsp" },
    { 0, { 0, 0, 0 }, 1.31f, "live_C406.dsp" },
    { 0, { 0, 0, 0 }, 0.986f, "live_C407.dsp" },
    { 0, { 0, 0, 0 }, 1.092f, "live_C408.dsp" },
    { 0, { 0, 0, 0 }, 1.134f, "live_C409.dsp" },
    { 0, { 0, 0, 0 }, 0.992f, "live_C410.dsp" },
    { 0, { 0, 0, 0 }, 1.188f, "live_C411.dsp" },
    { 0, { 0, 0, 0 }, 1.018f, "live_C412.dsp" },
    { 0, { 0, 0, 0 }, 1.088f, "live_C413.dsp" },
    { 0, { 0, 0, 0 }, 0.886f, "live_D001.dsp" },
    { 0, { 0, 0, 0 }, 0.984f, "live_D002.dsp" },
    { 0, { 0, 0, 0 }, 0.796f, "live_D003.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "live_D004.dsp" },
    { 0, { 0, 0, 0 }, 0.84f, "live_D005.dsp" },
    { 0, { 0, 0, 0 }, 1.222f, "live_D006.dsp" },
    { 0, { 0, 0, 0 }, 0.818f, "live_D007.dsp" },
    { 0, { 0, 0, 0 }, 0.924f, "live_D008.dsp" },
    { 0, { 0, 0, 0 }, 1.06f, "live_D009.dsp" },
    { 0, { 0, 0, 0 }, 1.042f, "live_D010.dsp" },
    { 0, { 0, 0, 0 }, 1.306f, "live_D011.dsp" },
    { 0, { 0, 0, 0 }, 0.958f, "live_D012.dsp" },
    { 0, { 0, 0, 0 }, 0.988f, "live_D013.dsp" },
    { 0, { 0, 0, 0 }, 1.9f, "live_D101.dsp" },
    { 0, { 0, 0, 0 }, 2.044f, "live_D102.dsp" },
    { 0, { 0, 0, 0 }, 1.886f, "live_D103.dsp" },
    { 0, { 0, 0, 0 }, 2.094f, "live_D104.dsp" },
    { 0, { 0, 0, 0 }, 1.914f, "live_D105.dsp" },
    { 0, { 0, 0, 0 }, 2.316f, "live_D106.dsp" },
    { 0, { 0, 0, 0 }, 1.934f, "live_D107.dsp" },
    { 0, { 0, 0, 0 }, 2.066f, "live_D108.dsp" },
    { 0, { 0, 0, 0 }, 2.188f, "live_D109.dsp" },
    { 0, { 0, 0, 0 }, 2.138f, "live_D110.dsp" },
    { 0, { 0, 0, 0 }, 2.474f, "live_D111.dsp" },
    { 0, { 0, 0, 0 }, 2.128f, "live_D112.dsp" },
    { 0, { 0, 0, 0 }, 2.124f, "live_D113.dsp" },
    { 0, { 0, 0, 0 }, 1.818f, "live_D201.dsp" },
    { 0, { 0, 0, 0 }, 1.964f, "live_D202.dsp" },
    { 0, { 0, 0, 0 }, 1.806f, "live_D203.dsp" },
    { 0, { 0, 0, 0 }, 2.14f, "live_D204.dsp" },
    { 0, { 0, 0, 0 }, 1.834f, "live_D205.dsp" },
    { 0, { 0, 0, 0 }, 2.238f, "live_D206.dsp" },
    { 0, { 0, 0, 0 }, 1.854f, "live_D207.dsp" },
    { 0, { 0, 0, 0 }, 1.986f, "live_D208.dsp" },
    { 0, { 0, 0, 0 }, 2.11f, "live_D209.dsp" },
    { 0, { 0, 0, 0 }, 2.058f, "live_D210.dsp" },
    { 0, { 0, 0, 0 }, 2.394f, "live_D211.dsp" },
    { 0, { 0, 0, 0 }, 2.048f, "live_D212.dsp" },
    { 0, { 0, 0, 0 }, 2.044f, "live_D213.dsp" },
    { 0, { 0, 0, 0 }, 1.888f, "live_D301.dsp" },
    { 0, { 0, 0, 0 }, 2.03f, "live_D302.dsp" },
    { 0, { 0, 0, 0 }, 1.872f, "live_D303.dsp" },
    { 0, { 0, 0, 0 }, 2.08f, "live_D304.dsp" },
    { 0, { 0, 0, 0 }, 1.9f, "live_D305.dsp" },
    { 0, { 0, 0, 0 }, 2.302f, "live_D306.dsp" },
    { 0, { 0, 0, 0 }, 1.92f, "live_D307.dsp" },
    { 0, { 0, 0, 0 }, 2.052f, "live_D308.dsp" },
    { 0, { 0, 0, 0 }, 2.174f, "live_D309.dsp" },
    { 0, { 0, 0, 0 }, 2.124f, "live_D310.dsp" },
    { 0, { 0, 0, 0 }, 2.46f, "live_D311.dsp" },
    { 0, { 0, 0, 0 }, 2.114f, "live_D312.dsp" },
    { 0, { 0, 0, 0 }, 2.11f, "live_D313.dsp" },
    { 0, { 0, 0, 0 }, 1.862f, "live_D401.dsp" },
    { 0, { 0, 0, 0 }, 2.04f, "live_D402.dsp" },
    { 0, { 0, 0, 0 }, 1.846f, "live_D403.dsp" },
    { 0, { 0, 0, 0 }, 2.054f, "live_D404.dsp" },
    { 0, { 0, 0, 0 }, 1.876f, "live_D405.dsp" },
    { 0, { 0, 0, 0 }, 2.276f, "live_D406.dsp" },
    { 0, { 0, 0, 0 }, 1.894f, "live_D407.dsp" },
    { 0, { 0, 0, 0 }, 2.026f, "live_D408.dsp" },
    { 0, { 0, 0, 0 }, 2.148f, "live_D409.dsp" },
    { 0, { 0, 0, 0 }, 2.098f, "live_D410.dsp" },
    { 0, { 0, 0, 0 }, 2.434f, "live_D411.dsp" },
    { 0, { 0, 0, 0 }, 2.088f, "live_D412.dsp" },
    { 0, { 0, 0, 0 }, 2.084f, "live_D413.dsp" },
    { 0, { 0, 0, 0 }, 0.554f, "live_E001.dsp" },
    { 0, { 0, 0, 0 }, 0.568f, "live_E002.dsp" },
    { 0, { 0, 0, 0 }, 0.81f, "live_E003.dsp" },
    { 0, { 0, 0, 0 }, 0.844f, "live_E004.dsp" },
    { 0, { 0, 0, 0 }, 0.99f, "live_E005.dsp" },
    { 0, { 0, 0, 0 }, 0.882f, "live_E006.dsp" },
    { 0, { 0, 0, 0 }, 0.66f, "live_E007.dsp" },
    { 0, { 0, 0, 0 }, 0.838f, "live_E008.dsp" },
    { 0, { 0, 0, 0 }, 0.734f, "live_E009.dsp" },
    { 0, { 0, 0, 0 }, 0.996f, "live_E010.dsp" },
    { 0, { 0, 0, 0 }, 0.884f, "live_E011.dsp" },
    { 0, { 0, 0, 0 }, 0.762f, "live_E012.dsp" },
    { 0, { 0, 0, 0 }, 1.046f, "live_E013.dsp" },
    { 0, { 0, 0, 0 }, 1.146f, "live_E014.dsp" },
    { 0, { 0, 0, 0 }, 0.982f, "live_E015.dsp" },
    { 0, { 0, 0, 0 }, 0.89f, "live_E016.dsp" },
    { 0, { 0, 0, 0 }, 0.968f, "live_E017.dsp" },
    { 0, { 0, 0, 0 }, 0.632f, "live_E018.dsp" },
    { 0, { 0, 0, 0 }, 1.12f, "live_E019.dsp" },
    { 0, { 0, 0, 0 }, 1.04f, "live_E020.dsp" },
    { 0, { 0, 0, 0 }, 0.92f, "live_E021.dsp" },
    { 0, { 0, 0, 0 }, 0.95f, "live_E022.dsp" },
    { 0, { 0, 0, 0 }, 0.966f, "live_E023.dsp" },
    { 0, { 0, 0, 0 }, 0.514f, "live_E024.dsp" },
    { 0, { 0, 0, 0 }, 0.626f, "live_E025.dsp" },
    { 0, { 0, 0, 0 }, 0.69f, "live_E026.dsp" },
    { 0, { 0, 0, 0 }, 0.992f, "live_E027.dsp" },
    { 0, { 0, 0, 0 }, 0.638f, "live_E028.dsp" },
    { 0, { 0, 0, 0 }, 0.922f, "live_E029.dsp" },
    { 0, { 0, 0, 0 }, 0.89f, "live_E030.dsp" },
    { 0, { 0, 0, 0 }, 0.754f, "live_E031.dsp" },
    { 0, { 0, 0, 0 }, 0.912f, "live_E032.dsp" },
    { 0, { 0, 0, 0 }, 0.906f, "live_E033.dsp" },
    { 0, { 0, 0, 0 }, 0.89f, "live_E034.dsp" },
    { 0, { 0, 0, 0 }, 0.928f, "live_E035.dsp" },
    { 0, { 0, 0, 0 }, 1.01f, "live_E036.dsp" },
    { 0, { 0, 0, 0 }, 0.958f, "live_E037.dsp" },
    { 0, { 0, 0, 0 }, 1.016f, "live_E038.dsp" },
    { 0, { 0, 0, 0 }, 1.052f, "live_E039.dsp" },
    { 0, { 0, 0, 0 }, 1.052f, "live_E040.dsp" },
    { 0, { 0, 0, 0 }, 0.5f, "live_E041.dsp" },
    { 0, { 0, 0, 0 }, 1.056f, "live_E042.dsp" },
    { 0, { 0, 0, 0 }, 0.88f, "live_E043.dsp" },
    { 0, { 0, 0, 0 }, 0.884f, "live_E044.dsp" },
    { 0, { 0, 0, 0 }, 0.858f, "live_E045.dsp" },
    { 0, { 0, 0, 0 }, 0.816f, "live_E046.dsp" },
    { 0, { 0, 0, 0 }, 0.762f, "live_E047.dsp" },
    { 0, { 0, 0, 0 }, 0.592f, "live_E048.dsp" },
    { 0, { 0, 0, 0 }, 0.796f, "live_E049.dsp" },
    { 0, { 0, 0, 0 }, 0.896f, "live_E050.dsp" },
    { 0, { 0, 0, 0 }, 0.874f, "live_E051.dsp" },
    { 0, { 0, 0, 0 }, 0.844f, "live_E052.dsp" },
    { 0, { 0, 0, 0 }, 0.72f, "live_E053.dsp" },
    { 0, { 0, 0, 0 }, 0.484f, "live_E054.dsp" },
    { 0, { 0, 0, 0 }, 0.994f, "live_E055.dsp" },
    { 0, { 0, 0, 0 }, 0.682f, "live_E056.dsp" },
    { 0, { 0, 0, 0 }, 0.638f, "live_E057.dsp" },
    { 0, { 0, 0, 0 }, 1.0f, "live_E058.dsp" },
    { 0, { 0, 0, 0 }, 0.812f, "live_E059.dsp" },
    { 0, { 0, 0, 0 }, 0.69f, "live_E060.dsp" },
    { 0, { 0, 0, 0 }, 0.888f, "live_E061.dsp" },
    { 0, { 0, 0, 0 }, 1.01f, "live_E062.dsp" },
    { 0, { 0, 0, 0 }, 0.956f, "live_E063.dsp" },
    { 0, { 0, 0, 0 }, 0.848f, "live_E064.dsp" },
    { 0, { 0, 0, 0 }, 0.934f, "live_E065.dsp" },
    { 0, { 0, 0, 0 }, 0.898f, "live_E066.dsp" },
    { 0, { 0, 0, 0 }, 0.752f, "live_E067.dsp" },
    { 0, { 0, 0, 0 }, 0.718f, "live_E068.dsp" },
    { 0, { 0, 0, 0 }, 0.586f, "live_E069.dsp" },
    { 0, { 0, 0, 0 }, 0.754f, "live_E070.dsp" },
    { 0, { 0, 0, 0 }, 0.884f, "live_E071.dsp" },
    { 0, { 0, 0, 0 }, 0.91f, "live_E072.dsp" },
    { 0, { 0, 0, 0 }, 1.004f, "live_E073.dsp" },
    { 0, { 0, 0, 0 }, 0.886f, "live_E074.dsp" },
    { 0, { 0, 0, 0 }, 0.91f, "live_E075.dsp" },
    { 0, { 0, 0, 0 }, 0.838f, "live_E076.dsp" },
    { 0, { 0, 0, 0 }, 0.934f, "live_E077.dsp" },
    { 0, { 0, 0, 0 }, 1.132f, "live_E078.dsp" },
    { 0, { 0, 0, 0 }, 0.86f, "live_E079.dsp" },
    { 0, { 0, 0, 0 }, 1.01f, "live_E080.dsp" },
    { 0, { 0, 0, 0 }, 1.036f, "live_E081.dsp" },
    { 0, { 0, 0, 0 }, 1.074f, "live_E082.dsp" },
    { 0, { 0, 0, 0 }, 0.746f, "live_E083.dsp" },
    { 0, { 0, 0, 0 }, 0.72f, "live_E084.dsp" },
    { 0, { 0, 0, 0 }, 1.046f, "live_E085.dsp" },
    { 0, { 0, 0, 0 }, 0.79f, "live_E086.dsp" },
    { 0, { 0, 0, 0 }, 0.93f, "live_E087.dsp" },
    { 0, { 0, 0, 0 }, 1.048f, "live_E088.dsp" },
    { 0, { 0, 0, 0 }, 0.676f, "live_E089.dsp" },
    { 0, { 0, 0, 0 }, 1.116f, "live_E090.dsp" },
    { 0, { 0, 0, 0 }, 0.606f, "live_E107.dsp" },
    { 0, { 0, 0, 0 }, 0.778f, "live_F01.dsp" },
    { 0, { 0, 0, 0 }, 0.79f, "live_F02.dsp" },
    { 0, { 0, 0, 0 }, 0.764f, "live_F03.dsp" },
    { 0, { 0, 0, 0 }, 0.804f, "live_F04.dsp" },
    { 0, { 0, 0, 0 }, 0.792f, "live_F05.dsp" },
    { 0, { 0, 0, 0 }, 1.014f, "live_F06.dsp" },
    { 0, { 0, 0, 0 }, 2.154f, "live_G01.dsp" },
    { 0, { 0, 0, 0 }, 1.888f, "live_G02.dsp" },
    { 0, { 0, 0, 0 }, 1.632f, "live_G03.dsp" },
    { 0, { 0, 0, 0 }, 1.636f, "live_G04.dsp" },
    { 0, { 0, 0, 0 }, 1.514f, "live_G05.dsp" },
    { 0, { 0, 0, 0 }, 1.764f, "live_G06.dsp" },
    { 0, { 0, 0, 0 }, 2.55f, "live_G07.dsp" },
    { 0, { 0, 0, 0 }, 2.126f, "live_G08.dsp" },
    { 0, { 0, 0, 0 }, 2.694f, "live_G09.dsp" },
    { 0, { 0, 0, 0 }, 1.696f, "live_G10.dsp" },
    { 0, { 0, 0, 0 }, 1.676f, "live_G11.dsp" },
    { 0, { 0, 0, 0 }, 2.12f, "live_G12.dsp" },
    { 0, { 0, 0, 0 }, 2.08f, "live_G13.dsp" },
    { 0, { 0, 0, 0 }, 2.21f, "live_G14.dsp" },
    { 0, { 0, 0, 0 }, 2.678f, "live_G15.dsp" },
    { 0, { 0, 0, 0 }, 2.08f, "live_G16.dsp" },
    { 0, { 0, 0, 0 }, 1.808f, "live_G17.dsp" },
    { 0, { 0, 0, 0 }, 1.72f, "live_G18.dsp" },
    { 0, { 0, 0, 0 }, 2.946f, "live_G19.dsp" },
    { 0, { 0, 0, 0 }, 1.636f, "live_G20.dsp" },
    { 0, { 0, 0, 0 }, 2.418f, "live_G21.dsp" },
    { 0, { 0, 0, 0 }, 0.558f, "live_S001.dsp" },
    { 0, { 0, 0, 0 }, 0.844f, "live_S002.dsp" },
    { 0, { 0, 0, 0 }, 0.476f, "live_S003.dsp" },
    { 0, { 0, 0, 0 }, 0.616f, "live_S004.dsp" },
    { 0, { 0, 0, 0 }, 0.622f, "live_S005.dsp" },
    { 0, { 0, 0, 0 }, 0.886f, "live_S006.dsp" },
    { 0, { 0, 0, 0 }, 0.692f, "live_S007.dsp" },
    { 0, { 0, 0, 0 }, 0.7f, "live_S008.dsp" },
    { 0, { 0, 0, 0 }, 0.89f, "live_S009.dsp" },
    { 0, { 0, 0, 0 }, 0.672f, "live_S010.dsp" },
    { 0, { 0, 0, 0 }, 0.886f, "live_S011.dsp" },
    { 0, { 0, 0, 0 }, 0.73f, "live_S012.dsp" },
    { 0, { 0, 0, 0 }, 0.676f, "live_S013.dsp" },
    { 0, { 0, 0, 0 }, 1.04f, "live_S101.dsp" },
    { 0, { 0, 0, 0 }, 1.05f, "live_S102.dsp" },
    { 0, { 0, 0, 0 }, 1.138f, "live_S103.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "live_S104.dsp" },
    { 0, { 0, 0, 0 }, 1.026f, "live_S105.dsp" },
    { 0, { 0, 0, 0 }, 1.264f, "live_S106.dsp" },
    { 0, { 0, 0, 0 }, 0.96f, "live_S107.dsp" },
    { 0, { 0, 0, 0 }, 1.24f, "live_S108.dsp" },
    { 0, { 0, 0, 0 }, 1.202f, "live_S109.dsp" },
    { 0, { 0, 0, 0 }, 1.142f, "live_S110.dsp" },
    { 0, { 0, 0, 0 }, 1.25f, "live_S111.dsp" },
    { 0, { 0, 0, 0 }, 1.016f, "live_S112.dsp" },
    { 0, { 0, 0, 0 }, 1.224f, "live_S113.dsp" },
    { 0, { 0, 0, 0 }, 0.96f, "live_S201.dsp" },
    { 0, { 0, 0, 0 }, 1.058f, "live_S202.dsp" },
    { 0, { 0, 0, 0 }, 0.98f, "live_S203.dsp" },
    { 0, { 0, 0, 0 }, 1.038f, "live_S204.dsp" },
    { 0, { 0, 0, 0 }, 0.96f, "live_S205.dsp" },
    { 0, { 0, 0, 0 }, 1.26f, "live_S206.dsp" },
    { 0, { 0, 0, 0 }, 0.892f, "live_S207.dsp" },
    { 0, { 0, 0, 0 }, 0.966f, "live_S208.dsp" },
    { 0, { 0, 0, 0 }, 1.096f, "live_S209.dsp" },
    { 0, { 0, 0, 0 }, 1.004f, "live_S210.dsp" },
    { 0, { 0, 0, 0 }, 1.184f, "live_S211.dsp" },
    { 0, { 0, 0, 0 }, 1.04f, "live_S212.dsp" },
    { 0, { 0, 0, 0 }, 1.022f, "live_S213.dsp" },
    { 0, { 0, 0, 0 }, 0.994f, "live_S301.dsp" },
    { 0, { 0, 0, 0 }, 1.192f, "live_S302.dsp" },
    { 0, { 0, 0, 0 }, 1.076f, "live_S303.dsp" },
    { 0, { 0, 0, 0 }, 1.004f, "live_S304.dsp" },
    { 0, { 0, 0, 0 }, 1.058f, "live_S305.dsp" },
    { 0, { 0, 0, 0 }, 1.308f, "live_S306.dsp" },
    { 0, { 0, 0, 0 }, 0.976f, "live_S307.dsp" },
    { 0, { 0, 0, 0 }, 1.094f, "live_S308.dsp" },
    { 0, { 0, 0, 0 }, 1.148f, "live_S309.dsp" },
    { 0, { 0, 0, 0 }, 1.12f, "live_S310.dsp" },
    { 0, { 0, 0, 0 }, 1.36f, "live_S311.dsp" },
    { 0, { 0, 0, 0 }, 1.07f, "live_S312.dsp" },
    { 0, { 0, 0, 0 }, 1.068f, "live_S313.dsp" },
    { 0, { 0, 0, 0 }, 0.978f, "live_S401.dsp" },
    { 0, { 0, 0, 0 }, 1.188f, "live_S402.dsp" },
    { 0, { 0, 0, 0 }, 1.078f, "live_S403.dsp" },
    { 0, { 0, 0, 0 }, 1.05f, "live_S404.dsp" },
    { 0, { 0, 0, 0 }, 1.008f, "live_S405.dsp" },
    { 0, { 0, 0, 0 }, 1.396f, "live_S406.dsp" },
    { 0, { 0, 0, 0 }, 1.066f, "live_S407.dsp" },
    { 0, { 0, 0, 0 }, 1.184f, "live_S408.dsp" },
    { 0, { 0, 0, 0 }, 1.49f, "live_S409.dsp" },
    { 0, { 0, 0, 0 }, 1.054f, "live_S410.dsp" },
    { 0, { 0, 0, 0 }, 1.242f, "live_S411.dsp" },
    { 0, { 0, 0, 0 }, 0.998f, "live_S412.dsp" },
    { 0, { 0, 0, 0 }, 1.08f, "live_S413.dsp" },
    { 0, { 0, 0, 0 }, 1.24f, "live_X001.dsp" },
    { 0, { 0, 0, 0 }, 1.966f, "live_X002.dsp" },
    { 0, { 0, 0, 0 }, 3.02f, "live_X003.dsp" },
    { 0, { 0, 0, 0 }, 3.514f, "live_X004.dsp" },
    { 0, { 0, 0, 0 }, 3.68f, "live_X005.dsp" },
    { 0, { 0, 0, 0 }, 3.38f, "live_X006.dsp" },
    { 0, { 0, 0, 0 }, 2.832f, "live_X007.dsp" },
    { 0, { 0, 0, 0 }, 2.54f, "live_X008.dsp" },
    { 0, { 0, 0, 0 }, 2.992f, "live_X009.dsp" },
    { 0, { 0, 0, 0 }, 3.0f, "live_X010.dsp" },
    { 0, { 0, 0, 0 }, 1.1f, "live_X011.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "live_X012.dsp" },
    { 0, { 0, 0, 0 }, 0.834f, "live_X013.dsp" },
    { 0, { 0, 0, 0 }, 0.836f, "live_X014.dsp" },
    { 0, { 0, 0, 0 }, 2.898f, "live_X015.dsp" },
    { 0, { 0, 0, 0 }, 2.896f, "live_X016.dsp" },
    { 0, { 0, 0, 0 }, 1.362f, "live_X017.dsp" },
    { 0, { 0, 0, 0 }, 3.058f, "live_X018.dsp" },
    { 0, { 0, 0, 0 }, 1.898f, "live_X019.dsp" },
    { 0, { 0, 0, 0 }, 3.258f, "live_X020.dsp" },
    { 0, { 0, 0, 0 }, 3.276f, "live_X021.dsp" },
    { 0, { 0, 0, 0 }, 2.414f, "live_X022.dsp" },
    { 0, { 0, 0, 0 }, 3.092f, "live_X023.dsp" },
    { 0, { 0, 0, 0 }, 2.558f, "live_X024.dsp" },
    { 0, { 0, 0, 0 }, 1.918f, "live_X025.dsp" },
    { 0, { 0, 0, 0 }, 0.678f, "live_X026.dsp" },
    { 0, { 0, 0, 0 }, 1.308f, "live_Z001.dsp" },
    { 0, { 0, 0, 0 }, 1.502f, "live_Z002.dsp" },
    { 0, { 0, 0, 0 }, 2.196f, "live_Z003.dsp" },
    { 0, { 0, 0, 0 }, 1.06f, "live_Z009.dsp" },
    { 0, { 0, 0, 0 }, 0.904f, "live_Z011.dsp" },
    { 0, { 0, 0, 0 }, 0.0f, "live_Z013.dsp" },
    { 0, { 0, 0, 0 }, 2.61f, "live_Z015.dsp" },
    { 0, { 0, 0, 0 }, 1.248f, "live_Z016.dsp" },
    { 0, { 0, 0, 0 }, 0.964f, "live_Z017.dsp" },
    { 0, { 0, 0, 0 }, 1.326f, "live_Z018.dsp" },
    { 0, { 0, 0, 0 }, 1.318f, "live_Z019.dsp" },
    { 0, { 0, 0, 0 }, 1.204f, "live_Z020.dsp" },
    { 0, { 0, 0, 0 }, 2.088f, "live_Z021.dsp" },
    { 0, { 0, 0, 0 }, 1.024f, "live_Z022.dsp" },
    { 0, { 0, 0, 0 }, 3.072f, "live_Z023.dsp" },
    { 0, { 0, 0, 0 }, 2.282f, "live_Z025.dsp" },
    { 0, { 0, 0, 0 }, 2.562f, "live_Z026.dsp" },
    { 0, { 0, 0, 0 }, 3.762f, "live_Z027.dsp" },
    { 0, { 0, 0, 0 }, 1.352f, "live_Z028.dsp" },
    { 0, { 0, 0, 0 }, 1.968f, "live_Z029.dsp" },
    { 0, { 0, 0, 0 }, 0.0f, "live_Z030.dsp" },
    { 0, { 0, 0, 0 }, 1.93f, "live_Z031.dsp" },
    { 0, { 0, 0, 0 }, 4.244f, "live_Z032.dsp" },
    { 0, { 0, 0, 0 }, 1.658f, "live_Z033.dsp" },
    { 0, { 0, 0, 0 }, 1.2f, "live_Z034.dsp" },
    { 0, { 0, 0, 0 }, 1.57f, "live_Z035.dsp" },
    { 0, { 0, 0, 0 }, 1.316f, "live_Z037.dsp" },
    { 0, { 0, 0, 0 }, 2.112f, "live_Z038.dsp" },
    { 0, { 0, 0, 0 }, 1.876f, "live_Z039.dsp" },
    { 0, { 0, 0, 0 }, 1.118f, "live_Z040.dsp" },
    { 0, { 0, 0, 0 }, 2.076f, "live_Z041.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "live_Z042.dsp" },
    { 0, { 0, 0, 0 }, 1.298f, "live_Z043.dsp" },
    { 0, { 0, 0, 0 }, 1.5f, "live_Z044.dsp" },
    { 0, { 0, 0, 0 }, 1.84f, "live_Z045.dsp" },
    { 0, { 0, 0, 0 }, 0.908f, "live_Z046.dsp" },
    { 0, { 0, 0, 0 }, 1.71f, "live_Z047.dsp" },
    { 0, { 0, 0, 0 }, 1.04f, "live_Z048.dsp" },
    { 0, { 0, 0, 0 }, 1.19f, "live_Z049.dsp" },
    { 0, { 0, 0, 0 }, 2.436f, "live_Z050.dsp" },
    { 0, { 0, 0, 0 }, 1.742f, "live_Z052.dsp" },
    { 0, { 0, 0, 0 }, 1.68f, "live_Z053.dsp" },
    { 0, { 0, 0, 0 }, 1.24f, "live_Z054.dsp" },
    { 0, { 0, 0, 0 }, 1.138f, "live_Z055.dsp" },
    { 0, { 0, 0, 0 }, 0.814f, "live_Z056.dsp" },
    { 0, { 0, 0, 0 }, 1.422f, "live_Z057.dsp" },
    { 0, { 0, 0, 0 }, 0.892f, "live_Z058.dsp" },
    { 0, { 0, 0, 0 }, 3.096f, "live_Z060.dsp" },
    { 0, { 0, 0, 0 }, 1.312f, "live_Z061.dsp" },
    { 0, { 0, 0, 0 }, 1.658f, "live_Z062.dsp" },
    { 0, { 0, 0, 0 }, 2.224f, "live_Z063.dsp" },
    { 0, { 0, 0, 0 }, 2.31f, "live_Z064.dsp" },
    { 0, { 0, 0, 0 }, 2.428f, "live_Z065.dsp" },
    { 0, { 0, 0, 0 }, 2.922f, "live_Z067.dsp" },
    { 0, { 0, 0, 0 }, 2.796f, "live_Z068.dsp" },
    { 0, { 0, 0, 0 }, 1.78f, "live_Z069.dsp" },
    { 0, { 0, 0, 0 }, 1.668f, "live_Z070.dsp" },
    { 0, { 0, 0, 0 }, 2.238f, "live_Z071.dsp" },
    { 0, { 0, 0, 0 }, 1.772f, "live_Z072.dsp" },
    { 0, { 0, 0, 0 }, 1.084f, "live_Z073.dsp" },
    { 0, { 0, 0, 0 }, 0.698f, "live_Z077.dsp" },
    { 0, { 0, 0, 0 }, 1.05f, "live_Z078.dsp" },
    { 0, { 0, 0, 0 }, 0.996f, "live_Z079.dsp" },
    { 0, { 0, 0, 0 }, 0.572f, "live_Z080.dsp" },
    { 0, { 0, 0, 0 }, 0.92f, "live_Z083.dsp" },
    { 0, { 0, 0, 0 }, 1.624f, "live_Z084.dsp" },
    { 0, { 0, 0, 0 }, 1.04f, "live_Z085.dsp" },
    { 0, { 0, 0, 0 }, 2.118f, "live_Z086.dsp" },
    { 0, { 0, 0, 0 }, 0.742f, "live_Z087.dsp" },
    { 0, { 0, 0, 0 }, 2.746f, "live_Z088.dsp" },
    { 0, { 0, 0, 0 }, 1.556f, "live_Z089.dsp" },
    { 0, { 0, 0, 0 }, 1.43f, "live_Z091.dsp" },
    { 0, { 0, 0, 0 }, 1.342f, "live_Z092.dsp" },
    { 0, { 0, 0, 0 }, 1.358f, "live_Z093.dsp" },
    { 0, { 0, 0, 0 }, 1.096f, "live_Z094.dsp" },
    { 0, { 0, 0, 0 }, 0.85f, "live_Z097.dsp" },
    { 0, { 0, 0, 0 }, 0.882f, "live_Z098.dsp" },
    { 0, { 0, 0, 0 }, 0.684f, "live_Z100.dsp" },
    { 0, { 0, 0, 0 }, 1.066f, "live_Z101.dsp" },
    { 0, { 0, 0, 0 }, 1.13f, "live_Z102.dsp" },
    { 0, { 0, 0, 0 }, 0.784f, "live_Z103.dsp" },
    { 0, { 0, 0, 0 }, 0.824f, "live_Z104.dsp" },
    { 0, { 0, 0, 0 }, 1.606f, "live_Z105.dsp" },
    { 0, { 0, 0, 0 }, 0.774f, "live_Z106.dsp" },
    { 0, { 0, 0, 0 }, 0.762f, "live_Z107.dsp" },
    { 0, { 0, 0, 0 }, 2.49f, "live_Z108.dsp" },
    { 0, { 0, 0, 0 }, 3.202f, "live_Z109.dsp" },
    { 0, { 0, 0, 0 }, 1.246f, "live_Z110.dsp" },
    { 0, { 0, 0, 0 }, 1.302f, "live_Z111.dsp" },
    { 0, { 0, 0, 0 }, 1.112f, "live_Z114.dsp" },
    { 0, { 0, 0, 0 }, 1.478f, "live_Z115.dsp" },
    { 0, { 0, 0, 0 }, 1.278f, "live_Z116.dsp" },
    { 0, { 0, 0, 0 }, 2.586f, "live_Z117.dsp" },
    { 0, { 0, 0, 0 }, 1.092f, "live_Z118.dsp" },
    { 0, { 0, 0, 0 }, 1.314f, "live_Z119.dsp" },
    { 0, { 0, 0, 0 }, 0.738f, "live_Z120.dsp" },
    { 0, { 0, 0, 0 }, 0.972f, "live_Z121.dsp" },
    { 0, { 0, 0, 0 }, 2.782f, "live_Z122.dsp" },
    { 0, { 0, 0, 0 }, 2.264f, "live_Z123.dsp" },
    { 0, { 0, 0, 0 }, 1.406f, "live_Z124.dsp" },
    { 0, { 0, 0, 0 }, 0.988f, "live_Z125.dsp" },
    { 0, { 0, 0, 0 }, 0.908f, "live_Z126.dsp" },
    { 0, { 0, 0, 0 }, 0.836f, "live_Z128.dsp" },
    { 0, { 0, 0, 0 }, 0.846f, "live_Z129.dsp" },
    { 0, { 0, 0, 0 }, 0.94f, "live_Z130.dsp" },
    { 0, { 0, 0, 0 }, 1.016f, "live_Z131.dsp" },
    { 0, { 0, 0, 0 }, 0.854f, "live_Z132.dsp" },
    { 0, { 0, 0, 0 }, 1.172f, "live_Z133.dsp" },
    { 0, { 0, 0, 0 }, 1.468f, "live_Z134.dsp" },
    { 0, { 0, 0, 0 }, 1.238f, "live_Z135.dsp" },
    { 0, { 0, 0, 0 }, 1.746f, "live_Z136.dsp" },
    { 0, { 0, 0, 0 }, 1.11f, "live_Z137.dsp" },
    { 0, { 0, 0, 0 }, 1.042f, "live_Z138.dsp" },
    { 0, { 0, 0, 0 }, 1.916f, "live_Z139.dsp" },
    { 0, { 0, 0, 0 }, 2.854f, "live_Z140.dsp" },
    { 0, { 0, 0, 0 }, 2.866f, "live_Z141.dsp" },
    { 0, { 0, 0, 0 }, 1.51f, "live_Z142.dsp" },
    { 0, { 0, 0, 0 }, 1.218f, "live_Z143.dsp" },
    { 0, { 0, 0, 0 }, 1.122f, "live_Z144.dsp" },
    { 0, { 0, 0, 0 }, 1.522f, "live_Z145.dsp" },
    { 0, { 0, 0, 0 }, 1.318f, "live_Z146.dsp" },
    { 0, { 0, 0, 0 }, 1.122f, "live_Z147.dsp" },
    { 0, { 0, 0, 0 }, 1.744f, "live_Z148.dsp" },
    { 0, { 0, 0, 0 }, 0.938f, "live_Z149.dsp" },
    { 0, { 0, 0, 0 }, 1.108f, "live_Z150.dsp" },
    { 0, { 0, 0, 0 }, 1.892f, "live_Z151.dsp" },
    { 0, { 0, 0, 0 }, 1.718f, "live_Z152.dsp" },
    { 0, { 0, 0, 0 }, 1.09f, "live_Z153.dsp" },
    { 0, { 0, 0, 0 }, 1.288f, "live_Z154.dsp" },
    { 0, { 0, 0, 0 }, 1.222f, "live_Z155.dsp" },
    { 0, { 0, 0, 0 }, 1.146f, "live_Z156.dsp" },
    { 0, { 0, 0, 0 }, 1.308f, "live_Z157.dsp" },
    { 0, { 0, 0, 0 }, 1.658f, "live_Z158.dsp" },
    { 0, { 0, 0, 0 }, 1.03f, "live_Z159.dsp" },
    { 0, { 0, 0, 0 }, 1.388f, "live_Z160.dsp" },
    { 0, { 0, 0, 0 }, 1.55f, "live_Z161.dsp" },
    { 0, { 0, 0, 0 }, 2.048f, "live_Z162.dsp" },
    { 0, { 0, 0, 0 }, 2.086f, "live_Z163.dsp" },
    { 0, { 0, 0, 0 }, 1.854f, "live_Z164.dsp" },
    { 0, { 0, 0, 0 }, 0.64f, "live_Z166.dsp" },
    { 0, { 0, 0, 0 }, 2.026f, "live_Z167.dsp" },
    { 0, { 0, 0, 0 }, 1.118f, "live_Z168.dsp" },
    { 0, { 0, 0, 0 }, 1.69f, "live_Z169.dsp" },
    { 0, { 0, 0, 0 }, 1.524f, "live_Z170.dsp" },
    { 0, { 0, 0, 0 }, 0.956f, "live_Z171.dsp" },
    { 0, { 0, 0, 0 }, 1.318f, "live_Z172.dsp" },
    { 0, { 0, 0, 0 }, 1.33f, "live_Z173.dsp" },
    { 0, { 0, 0, 0 }, 1.032f, "live_Z174.dsp" },
    { 0, { 0, 0, 0 }, 1.726f, "live_Z175.dsp" },
    { 0, { 0, 0, 0 }, 1.352f, "live_Z176.dsp" },
    { 0, { 0, 0, 0 }, 1.308f, "live_Z177.dsp" },
    { 0, { 0, 0, 0 }, 1.568f, "live_Z178.dsp" },
    { 0, { 0, 0, 0 }, 1.49f, "live_Z179.dsp" },
    { 0, { 0, 0, 0 }, 1.348f, "live_Z180.dsp" },
    { 0, { 0, 0, 0 }, 1.012f, "live_Z181.dsp" },
    { 0, { 0, 0, 0 }, 1.206f, "live_Z182.dsp" },
    { 0, { 0, 0, 0 }, 0.996f, "live_Z183.dsp" },
    { 0, { 0, 0, 0 }, 0.996f, "live_Z184.dsp" },
    { 0, { 0, 0, 0 }, 1.022f, "live_Z185.dsp" },
    { 0, { 0, 0, 0 }, 1.054f, "live_Z186.dsp" },
    { 0, { 0, 0, 0 }, 1.02f, "live_Z187.dsp" },
    { 0, { 0, 0, 0 }, 0.83f, "live_Z188.dsp" },
    { 0, { 0, 0, 0 }, 0.778f, "live_Z189.dsp" },
    { 0, { 0, 0, 0 }, 1.05f, "live_Z190.dsp" },
    { 0, { 0, 0, 0 }, 0.956f, "live_Z191.dsp" },
    { 0, { 0, 0, 0 }, 1.068f, "live_Z192.dsp" },
    { 0, { 0, 0, 0 }, 1.002f, "live_Z193.dsp" },
    { 0, { 0, 0, 0 }, 0.918f, "live_Z194.dsp" },
    { 0, { 0, 0, 0 }, 0.78f, "live_Z195.dsp" },
    { 0, { 0, 0, 0 }, 0.964f, "live_Z196.dsp" },
    { 0, { 0, 0, 0 }, 0.794f, "live_Z197.dsp" },
    { 0, { 0, 0, 0 }, 0.98f, "live_Z198.dsp" },
    { 0, { 0, 0, 0 }, 2.108f, "live_Z199.dsp" },
    { 0, { 0, 0, 0 }, 1.964f, "live_Z200.dsp" },
    { 0, { 0, 0, 0 }, 1.682f, "live_Z201.dsp" },
    { 0, { 0, 0, 0 }, 0.608f, "live_Z202.dsp" },
    { 0, { 0, 0, 0 }, 2.528f, "live_Z203.dsp" },
    { 0, { 0, 0, 0 }, 2.11f, "live_Z204.dsp" },
    { 0, { 0, 0, 0 }, 1.824f, "live_Z205.dsp" },
    { 0, { 0, 0, 0 }, 1.848f, "live_Z206.dsp" },
    { 0, { 0, 0, 0 }, 2.544f, "live_Z207.dsp" },
    { 0, { 0, 0, 0 }, 2.178f, "live_Z208.dsp" },
    { 0, { 0, 0, 0 }, 1.874f, "live_Z209.dsp" },
    { 0, { 0, 0, 0 }, 0.928f, "live_Z210.dsp" },
    { 0, { 0, 0, 0 }, 1.168f, "live_Z211.dsp" },
    { 0, { 0, 0, 0 }, 3.266f, "live_Z212.dsp" },
    { 0, { 0, 0, 0 }, 3.074f, "live_Z213.dsp" },
    { 0, { 0, 0, 0 }, 2.7f, "live_Z214.dsp" },
    { 0, { 0, 0, 0 }, 3.17f, "live_Z215.dsp" },
    { 0, { 0, 0, 0 }, 1.568f, "live_Z216.dsp" },
    { 0, { 0, 0, 0 }, 3.026f, "live_Z217.dsp" },
    { 0, { 0, 0, 0 }, 3.068f, "live_Z218.dsp" },
    { 0, { 0, 0, 0 }, 0.656f, "live_Z219.dsp" },
    { 0, { 0, 0, 0 }, 1.562f, "live_Z220.dsp" },
    { 0, { 0, 0, 0 }, 2.654f, "live_Z221.dsp" },
    { 0, { 0, 0, 0 }, 2.108f, "live_Z222.dsp" },
    { 0, { 0, 0, 0 }, 0.924f, "live_Z223.dsp" },
    { 0, { 0, 0, 0 }, 3.35f, "live_Z224.dsp" },
    { 0, { 0, 0, 0 }, 2.086f, "live_Z225.dsp" },
    { 0, { 0, 0, 0 }, 3.62f, "live_Z226.dsp" },
    { 0, { 0, 0, 0 }, 3.816f, "live_Z227.dsp" },
    { 0, { 0, 0, 0 }, 4.514f, "live_Z228.dsp" },
    { 0, { 0, 0, 0 }, 3.704f, "live_Z229.dsp" },
    { 0, { 0, 0, 0 }, 1.028f, "live_Z230.dsp" },
    { 0, { 0, 0, 0 }, 1.356f, "live_Z231.dsp" },
    { 0, { 0, 0, 0 }, 1.336f, "live_Z232.dsp" },
    { 0, { 0, 0, 0 }, 1.206f, "live_Z233.dsp" },
    { 0, { 0, 0, 0 }, 1.114f, "live_Z234.dsp" },
    { 0, { 0, 0, 0 }, 1.372f, "live_Z235.dsp" },
    { 0, { 0, 0, 0 }, 0.69f, "live_Z236.dsp" },
    { 0, { 0, 0, 0 }, 0.766f, "live_Z237.dsp" },
    { 0, { 0, 0, 0 }, 1.31f, "live_Z238.dsp" },
    { 0, { 0, 0, 0 }, 1.404f, "live_Z239.dsp" },
    { 0, { 0, 0, 0 }, 1.588f, "live_Z240.dsp" },
    { 0, { 0, 0, 0 }, 1.228f, "live_Z241.dsp" },
    { 0, { 0, 0, 0 }, 1.36f, "live_Z242.dsp" },
    { 0, { 0, 0, 0 }, 3.022f, "live_Z243.dsp" },
    { 0, { 0, 0, 0 }, 2.058f, "live_Z244.dsp" },
    { 0, { 0, 0, 0 }, 3.386f, "live_Z245.dsp" },
    { 0, { 0, 0, 0 }, 1.082f, "live_Z246.dsp" },
    { 0, { 0, 0, 0 }, 1.12f, "live_Z247.dsp" },
    { 0, { 0, 0, 0 }, 1.998f, "live_Z248.dsp" },
    { 0, { 0, 0, 0 }, 2.082f, "live_Z249.dsp" },
    { 0, { 0, 0, 0 }, 1.206f, "live_Z250.dsp" },
    { 0, { 0, 0, 0 }, 1.726f, "live_Z251.dsp" },
    { 0, { 0, 0, 0 }, 1.558f, "live_Z252.dsp" },
    { 0, { 0, 0, 0 }, 1.542f, "live_Z253.dsp" },
    { 0, { 0, 0, 0 }, 2.852f, "live_Z254.dsp" },
    { 0, { 0, 0, 0 }, 1.864f, "live_Z255.dsp" },
    { 0, { 0, 0, 0 }, 1.314f, "live_Z256.dsp" },
    { 0, { 0, 0, 0 }, 1.754f, "live_Z257.dsp" },
    { 0, { 0, 0, 0 }, 1.828f, "live_Z258.dsp" },
    { 0, { 0, 0, 0 }, 1.892f, "CAM01.dsp" },
    { 0, { 0, 0, 0 }, 1.108f, "CAM02.dsp" },
    { 0, { 0, 0, 0 }, 1.08f, "CAM03.dsp" },
    { 0, { 0, 0, 0 }, 1.006f, "CAM04.dsp" },
    { 0, { 0, 0, 0 }, 0.878f, "CAM05.dsp" },
    { 0, { 0, 0, 0 }, 0.458f, "CAM06.dsp" },
    { 0, { 0, 0, 0 }, 0.362f, "CAM07.dsp" },
    { 0, { 0, 0, 0 }, 0.402f, "CAM08.dsp" },
    { 0, { 0, 0, 0 }, 0.582f, "DEMO01.dsp" },
    { 0, { 0, 0, 0 }, 0.662f, "DEMO02.dsp" },
    { 0, { 0, 0, 0 }, 1.15f, "DEMO03.dsp" },
    { 0, { 0, 0, 0 }, 1.474f, "DEMO04.dsp" },
    { 0, { 0, 0, 0 }, 1.926f, "DEMO05.dsp" },
    { 0, { 0, 0, 0 }, 2.706f, "DEMO06.dsp" },
    { 0, { 0, 0, 0 }, 0.328f, "muon_05.dsp" },
    { 0, { 0, 0, 0 }, 0.228f, "muon_08.dsp" },
    { 0, { 0, 0, 0 }, 0.632f, "muon_10.dsp" },
};
/* A long cup's lap lines, four floats each; `last` ends the table
 * (VoiceSystem_Init points g_voiceCupLongRoundTable at one of them). */
typedef struct RaceVoiceCourseLine {
    unsigned char last;
    unsigned char pad1[3];
    float line[4];
} RaceVoiceCourseLine;
RaceVoiceCourseLine g_voiceLinesCup2Long[1] = {
    { 1, { 0, 0, 0 }, -4334.237f, -2244.156f, -4552.057f, -2280.315f }
};
RaceVoiceCourseLine g_voiceLinesCup4Long[6] = {
    { 0, { 0, 0, 0 }, 9249.821f, -915.042f, 9342.719f, -1694.73f },
    { 0, { 0, 0, 0 }, 7958.363f, -2071.808f, 7979.029f, -1293.819f },
    { 0, { 0, 0, 0 }, 8258.91f, -3109.238f, 7602.627f, -3530.044f },
    { 0, { 0, 0, 0 }, 7458.406f, -4485.454f, 8028.405f, -3953.708f },
    { 0, { 0, 0, 0 }, 9497.257f, -5492.166f, 8943.071f, -6041.803f },
    { 1, { 0, 0, 0 }, 9132.899f, -7055.892f, 9617.947f, -6444.214f }
};
RaceVoiceCourseLine g_voiceLinesCup5Long[2] = {
    { 0, { 0, 0, 0 }, 3168.483f, -2379.038f, 2652.162f, -2444.631f },
    { 1, { 0, 0, 0 }, 3193.017f, 1594.263f, 2671.193f, 1605.02f }
};
RaceVoiceCourseLine g_voiceLinesCup6Long[2] = {
    { 0, { 0, 0, 0 }, 2954.319f, -1229.039f, 3427.166f, -877.367f },
    { 1, { 0, 0, 0 }, 3524.14f, 753.554f, 4051.371f, 764.221f }
};

/* v lies between 0 and den (either sign): the segment parameter v/den is in [0, 1]. */
#define WITHIN_SPAN(v, den) (((den) > 0.0f && 0.0f <= (v) && (v) <= (den)) || ((den) < 0.0f && (den) <= (v) && (v) <= 0.0f))

typedef struct Seg {
    float x1;
    float z1;
    float x2;
    float z2;
} Seg;
#ifdef __MWERKS__
#include "MSL_C/cstdint"
#else
#include <stddef.h>
#include <stdint.h>
#endif

/* RaceEntry::state: what the kart's item last did (Item.cpp's wall test, and
 * the RaceVoice_OnItem* calls the items make for each ITEMCOLL result). */
enum RaceVoiceEvent {
    RACEVOICE_NONE = 0,
    RACEVOICE_WALL = 1,      /* its item hit a wall */
    RACEVOICE_HIT = 2,       /* its item hit a kart (ITEMCOLL_HIT) */
    RACEVOICE_HIT_BY = 3,    /* the kart that item hit */
    RACEVOICE_BLOCKED = 5,   /* ITEMCOLL_BLOCKED */
    RACEVOICE_DEFLECTED = 6, /* ITEMCOLL_DEFLECTED */
    RACEVOICE_HELD = 7       /* ITEMCOLL_HELD */
};

/* RaceEntry::itemClass: the kind of item, which selects the line said at
 * the goal (VOICE_LIVE_Z183 to Z185) for the first three. */
enum VoiceItemClass {
    VOICEITEM_NONE = 0,
    VOICEITEM_THROWN = 1,
    VOICEITEM_DROPPED = 2, /* pies and dropped items */
    VOICEITEM_SWUNG = 3,   /* hammers, the pan, the stick, the punch ... */
    VOICEITEM_OTHER = 5
};

/* 3 seconds; in the signed byte it is stored as -76 and still takes 180
 * steps down to 0. */
enum { OVERTAKE_CALL_FRAMES = 180 };

typedef struct RaceEntry {
    unsigned char present; /* 0x00 */
    unsigned char silent; /* 0x01 */
    unsigned char unused02[0x2]; /* cleared with the entry, never read */
    int lastItem; /* 0x04: the item the kart used last (RaceVoice_OnItemUse), -1 none */
    int itemClass; /* 0x08: enum VoiceItemClass of the item last used */
    int state; /* 0x0C: enum RaceVoiceEvent, the kart's last item event */
    KartDriver *driver; /* 0x10 */
    unsigned char pad14[0x14];
    int homingTarget; /* 0x28: race slot of the kart this entry's homing item locked on to */
    unsigned char pad2C[0x4];
    unsigned char active; /* 0x30 */
    unsigned char participant; /* 0x31 */
    signed char lapsLeft; /* 0x32: total laps minus the kart's lap, at least -1 */
    signed char rank; /* 0x33: the kart's rank, 0 = leader */
    signed char pending; /* 0x34: OVERTAKE_CALL_FRAMES down to 0 */
    signed char hits; /* 0x35 */
    signed char previousRank; /* 0x36 */
    int32_t id; /* 0x38: the RaceSlotType the kart was made for (0-3 the race karts, 6 a CPU
                 * kart); MWCC converts its long to int in voice lookups. */
    int character; /* 0x3C */
    clCarObject *car; /* 0x40 */
    KartDriver *kart; /* 0x44 */
    float lastX, lastZ; /* 0x48 */
    int distance; /* 0x50 */
    unsigned char overtaken; /* 0x54 */
    unsigned char pad55[0x3];
    long long lastTime; /* 0x58 */
    KartDriver *rival; /* 0x60 */
    unsigned char announced; /* 0x64 */
    unsigned char pad65[0x3];
} RaceEntry;

extern RaceEntry g_raceEntryArray[8];

typedef long long OSTime;
int g_countdownVoiceId = -1;
int g_currentVoiceStreamHandle = -1;
int g_vsHostVoiceId = -1;
int g_currentVoiceDispatchId = -1;
int g_currentVoiceSubId = -1;
int g_voiceFinalLapCheckpoint = -1;
int g_voiceMidRaceCheckpoint = -1;
int g_voiceLeaderLapsLeft = -1;
int g_voiceLeaderEntry = -1;
short g_itemCallItem = -1;
unsigned char g_voiceBoostCallPlayed = 1;
int g_currentRaceEventPlayer = -1;
extern OSTime g_voiceLastTime;
/* defined further down in this file, with its other zero data */
extern VoiceQueueEntry g_voiceQueue[64];
extern int g_voiceQueueHead;
extern unsigned char g_voiceQueueMuted;
extern int g_voiceQueueTail;

extern int g_currentVoiceDispatchId;
extern signed char g_itemCallAttacker, g_itemCallAttackerRank;
/* g_voiceCallState: the announcer call RaceVoice_Update ticks each frame. */
enum VoiceCallState {
    VOICECALL_NONE = 0,
    VOICECALL_ITEM_ATTACK = 7,          /* RaceVoice_TickItemAttackCall */
    VOICECALL_COUNTDOWN = 8,            /* RaceVoice_TickCountdownCall */
    VOICECALL_HIT = 14,                 /* RaceVoice_TickHitCall */
    VOICECALL_CHILD_HIT = 15,           /* RaceVoice_TickChildHitCall */
    VOICECALL_ITEM_USE_AFTER_CLIP = 110, /* RaceVoice_TickItemUseCall once the item clip has played */
    VOICECALL_ITEM_USE = 111            /* RaceVoice_TickItemUseCall at once */
};
extern signed char g_voiceCallState;

extern signed char g_itemCallTarget, g_itemCallTargetRank;

extern int g_itemCallAttackerDistance;
extern unsigned int g_voiceTickCounter;

extern OSTime g_voiceCallStateTime;

extern int g_voiceTopParticipantEntry;
extern int g_goalFanfareVariant, g_goalFanfarePlayerIndex;
extern int g_voiceLeaderEntry, g_goalTriggerPlayerIndex;
extern unsigned char g_goalFanfareSubState;
extern OSTime g_goalFanfareStartTime;

extern int g_currentVoiceStreamHandle;
extern signed char g_goalFanfarePhase;
extern int g_goalFanfarePlayerId;
extern OSTime g_goalFanfarePhaseTime, g_goalCloseCallTime;

extern RaceVoiceCourseLine *g_voiceCupLongRoundTable;
extern OSTime g_voiceTickTime;
extern OSTime g_voiceRivalNearWindowStart;
extern signed char g_voiceRivalNearCount;
extern unsigned char g_voiceRivalNearFlags[8];
extern unsigned char g_voicePhraseRotation;
extern unsigned char g_voiceLeaderGoalCalled;
extern unsigned char g_voiceBoostCallPlayed;
extern signed char g_coinStreakCount;

/* The kart a dimension bomb is stuck to (JigenBakudanItem) and the frames
 * left on the bomb's timer, -1 for none; RaceVoice_SetSpeaker keeps the
 * bomb that goes off first. RaceVoice_TickCountdownCall announces it. */
typedef struct VoiceSpeaker {
    int bombTimer;
    KartDriver *kart;
    unsigned char shielded; /* the hit was blocked, deflected or held: no follow-up line */
    unsigned char pad09[7];
} VoiceSpeaker;
VoiceQueueEntry g_voiceQueue[64];
VoiceSpeaker g_voiceSpeaker;
RaceEntry g_raceEntryArray[8];
extern int g_currentVoiceSubId;

extern unsigned char g_raceAnnouncerDone;
extern int g_voiceLeaderLapsLeft, g_goalTriggerCheckpoint;
extern OSTime g_voiceStreamStartTime, g_voiceStreamLastPollTime;

extern int g_voiceMidRaceIndex;
extern int g_voiceMidRaceCheckpoint;

extern unsigned char g_voiceFinalLapPlayed;
extern int g_voiceFinalLapCheckpoint;

extern unsigned char g_voiceFirstLapCallDone;
extern int g_voiceFirstLapCount;

extern unsigned char g_voiceOpeningCallDone;
extern OSTime g_voiceOpeningTime;

extern int g_currentRaceEventPlayer;
extern OSTime g_raceEventStartTime;
extern OSTime g_lastRaceEventVoiceTime;
extern OSTime g_raceEventRepeatTime;

extern unsigned char g_voiceGoalTriggered;
RaceEntry *g_voiceRankEntries[8];

extern unsigned char g_voiceSystemInitDone;

extern unsigned char g_goalFanfareTriggered;
extern signed char g_itemCallTauntPlayed;

extern short g_itemCallItem;

extern OSTime g_coinStreakLastTime;

extern int g_voiceTotalLaps;

extern int g_voiceStreamVolume;

extern float g_itemCallVoiceLength;

extern unsigned char g_voiceRaceStartLatched;
extern int g_vsHostVoiceId, g_countdownVoiceId;
extern OSTime g_voiceStreamTime;

extern unsigned char g_voiceSpareFlag;
extern float g_voiceSoundOptionLevel;

/* The voice system's zero data (.sbss 0x806D16F0..0x806D17F0): .sbss
 * definitions are emitted last first, so they stand here highest address
 * first. */
int g_voiceStreamVolume;
OSTime g_voiceStreamTime;
OSTime g_voiceStreamStartTime;
OSTime g_voiceStreamLastPollTime;
int g_goalFanfareVariant;
OSTime g_voiceLastTime;
OSTime g_voiceTickTime;
OSTime g_voiceRivalNearWindowStart;
signed char g_voiceRivalNearCount;
unsigned char g_voiceRivalNearFlags[8];
int g_voiceQueueHead;
int g_voiceQueueTail;
int g_voiceTotalLaps;
int g_goalTriggerCheckpoint;
int g_voiceTopParticipantEntry;
unsigned char g_voicePhraseRotation;
RaceVoiceCourseLine *g_voiceCupLongRoundTable;
unsigned int g_voiceTickCounter;
unsigned char g_voiceRaceStartLatched;
unsigned char g_voiceSystemInitDone;
unsigned char g_voiceOpeningCallDone;
unsigned char g_voiceFirstLapCallDone;
unsigned char g_voiceLeaderGoalCalled;
int g_voiceFirstLapCount;
unsigned char g_voiceFinalLapPlayed;
int g_voiceMidRaceIndex;
unsigned char g_raceAnnouncerDone;
unsigned char g_goalFanfareSubState;
unsigned char g_voiceQueueMuted;
signed char g_voiceCallState;
signed char g_itemCallTauntPlayed;
signed char g_itemCallAttacker;
signed char g_itemCallTarget;
signed char g_itemCallAttackerRank;
int g_itemCallAttackerDistance;
signed char g_itemCallTargetRank;
OSTime g_voiceCallStateTime;
float g_itemCallVoiceLength;
unsigned char g_goalFanfareTriggered;
unsigned char g_voiceGoalTriggered;
unsigned char g_voiceSpareFlag;
signed char g_coinStreakCount;
float g_voiceSoundOptionLevel;
OSTime g_coinStreakLastTime;
OSTime g_voiceOpeningTime;
OSTime g_goalFanfareStartTime;
PathManager *g_raceRankingPathObject;
signed char g_goalFanfarePhase;
int g_goalFanfarePlayerIndex;
int g_goalTriggerPlayerIndex;
int g_goalFanfarePlayerId;
OSTime g_raceEventStartTime;
OSTime g_lastRaceEventVoiceTime;
OSTime g_raceEventRepeatTime;
OSTime g_goalFanfarePhaseTime;
OSTime g_goalCloseCallTime;

/* Puts one line at the end of the queue; the caller has checked for room. */
static void VoiceQueue_Append(short id, short priority, unsigned char samePriorityOnly) {
    g_voiceQueue[g_voiceQueueHead].id = id;
    g_voiceQueue[g_voiceQueueHead].priority = priority;
    g_voiceQueue[g_voiceQueueHead].samePriorityOnly = samePriorityOnly;
    g_voiceQueueHead++;
}

/* ---- the unit's functions ---- */
#include "game/voice/RaceVoice.h"
/* The rest, which no other file calls; some are called above their
 * definitions. */
short RaceVoice_SingleItemOf(short item);
float RaceVoice_KartDistanceAhead(KartDriver *self, KartDriver *other);
float RaceVoice_KartDistanceBehind(KartDriver *self, KartDriver *other);
unsigned char RaceVoice_EntryCrossedSegment(float *line, RaceEntry *entry);
RaceEntry *RaceVoice_FindEntryByPlayer(int player);
void RaceVoice_TickChildHitCall(void);
void RaceVoice_TickHitCall(void);
void RaceVoice_TickItemUseCall(void);
static int VoiceCallTimedOut(void);
void RaceVoice_TickItemAttackCall(void);
void RaceVoice_TickGoalFanfare(void);
void RaceVoice_TickFinalStretchCall(void);
void RaceVoice_TickReactionCalls(void);
void RaceVoice_TickCountdownCall(void);
unsigned char RaceVoice_TickLeaderCall(void);
void RaceVoice_TickMidRaceCall(void);
void RaceVoice_TickFinalLapCall(void);
void RaceVoice_TickFirstLapCall(void);
void RaceVoice_TickOpeningCall(void);
unsigned char VoiceEvent_PushRace(void);
unsigned char RaceVoice_CheckGoalTrigger(void);
void RaceVoice_PushVsCourseIntro(void);
void RaceVoice_PushGpCourseIntro(void);
void VoiceIntro_PushRaceStart(void);
short Voice_LookupCharacterLine(int character, int player, short variant);
float VoiceQueue_GetRemainingSeconds(void);
int VoiceQueue_PushSimple(short id, short priority);
unsigned char VoiceQueue_Push(short id, short priority, unsigned char samePriorityOnly, unsigned char flush);
int VoiceClip_WrapId(int id);
int RaceVoice_OnSuperStarUse(int kart);

/* Empties the voice queue. */
static void ResetVoiceQueue(void) {
    for (int i = 0; i < 64; i++) {
        g_voiceQueue[i].id = 0;
        g_voiceQueue[i].priority = -1;
        g_voiceQueue[i].samePriorityOnly = 0;
    }
    g_voiceQueueHead = 0;
    g_voiceQueueTail = 0;
    g_voiceLastTime = OSGetTime();
}
/* The priority test of VoiceQueue_Push against the last line queued (see
 * there); with flush, a last line that loses empties the queue. */
static unsigned char VoiceQueue_CanPush(short priority, unsigned char flush) {
    if (priority > 0 && g_voiceQueueHead != 0) {
        VoiceQueueEntry *last = &g_voiceQueue[g_voiceQueueHead - 1];
        if (last->samePriorityOnly) {
            if (last->priority != priority) {
                return 0;
            }
        } else {
            if (last->priority < priority) {
                return 0;
            }
            if (last->priority > priority && flush) {
                ResetVoiceQueue();
            }
        }
    }
    return 1;
}
/* 1 when a line of this priority waits in the queue. */
static unsigned char RaceVoice_Queued(short priority) {
    for (int i = g_voiceQueueTail; i < g_voiceQueueHead; i++) {
        if (g_voiceQueue[i].priority == priority) {
            return 1;
        }
    }
    return 0;
}
/* The clip that names finishing place rank (0-5, from VOICE_LIVE_F01); other ranks get
 * the first place one. */
static short RankVoice(int rank) {
    if (rank >= 0 && rank <= 5) {
        return rank + VOICE_LIVE_F01;
    }
    return VOICE_LIVE_F01;
}
/* The announcer's line naming a character (g_characterVoices),
 * VOICE_LIVE_C101 for none. */
static short SelectCharacter(int character) {
    short *table = g_characterVoices;
    short voice = VOICE_LIVE_C101;
    if (character > -1 && character < CHARA_COUNT) {
        if (g_gameMode == GAMEMODE_VS) {
            voice = table[character];
        } else {
            voice = table[character];
        }
    }
    return voice;
}
static float *GetGoalLine(void) {
    return &g_voiceGoalLines[(g_cupId - 1) * 16 + g_longRoundFlag * 8 + g_reverseRoundFlag * 4];
}
/* 1 when clip id waits in the queue. */
static unsigned char RaceEvent_Queued(short id) {
    for (int i = g_voiceQueueTail; i < g_voiceQueueHead; i++) {
        if (g_voiceQueue[i].id == id) {
            return 1;
        }
    }
    return 0;
}

static int CourseVoiceId(int base, int round) {
    return base + round;
}
/* The voice clip an item is announced with (g_voiceItemMap, ended by item
 * -1): the response clip or the attack clip; -1 when the item has none. */
static short ItemVoice(int item, int response) {
    for (int i = 0; g_voiceItemMap[i].item != -1; i++) {
        if (item == g_voiceItemMap[i].item) {
            if (response) {
                return g_voiceItemMap[i].response;
            }
            return g_voiceItemMap[i].attack;
        }
    }
    return -1;
}
/* The same lookup continuing from the caller's cursor, which it leaves at
 * the entry found (the callers test with ItemVoice first and then queue
 * the clip through this one; with ItemVoice in both places the object
 * differs). */
static short ItemVoiceWalk(VoiceItemMap *&map, int item, int response) {
    for (int i = 0; map->item != -1; map++, i++) {
        if (item == map->item) {
            if (response) {
                return g_voiceItemMap[i].response;
            }
            return g_voiceItemMap[i].attack;
        }
    }
    return -1;
}

/* Stops the clip that plays; StopVoice also forgets which one it was. */
static void StopCurrentVoice(void) {
    if (g_currentVoiceStreamHandle != -1) {
        ClStream_Stop(g_currentVoiceStreamHandle);
    }
    g_currentVoiceStreamHandle = -1;
    g_voiceStreamStartTime = 0;
    g_voiceStreamLastPollTime = 0;
}

static short ItemVoiceCharacterForEntry(const RaceEntry *entry) {
    return Voice_LookupCharacterLine(entry->character, entry->id, 1);
}
/* Records that kart used item and returns its entry. */
static RaceEntry *MarkItemEntry(int kart, int item) {
    RaceEntry *active;
    (active = &g_raceEntryArray[kart])->present = 1;
    active->lastItem = item;
    return active;
}
static void StopVoice(void) {
    if (g_currentVoiceStreamHandle != -1) {
        ClStream_Stop(g_currentVoiceStreamHandle);
    }
    g_countdownVoiceId = -1;
    g_currentVoiceStreamHandle = -1;
    g_voiceStreamStartTime = 0;
    g_voiceStreamLastPollTime = 0;
}
/* The clip at the front of the queue, -1 when it is empty. */
static short QueuePeek(void) {
    if (g_voiceQueueTail >= g_voiceQueueHead) {
        return -1;
    }
    return g_voiceQueue[g_voiceQueueTail].id;
}
/* Drops the clip at the front; an emptied queue starts over at 0 and notes
 * the time. */
static void QueuePop(void) {
    if (g_voiceQueueTail < g_voiceQueueHead) {
        g_voiceQueueTail++;
    }
    if (g_voiceQueueTail >= g_voiceQueueHead) {
        g_voiceQueueHead = 0;
        g_voiceQueueTail = 0;
        g_voiceLastTime = OSGetTime();
    }
}
static signed char RankOf(const RaceEntry *entry) {
    return entry->rank;
}
/* RaceVoice_FindEntryByPlayer(0) with the caller's table pointer; the call
 * itself reads the array through another register. */
static RaceEntry *FindLeader(RaceEntry *entries) {
    for (int i = 0; i < 8; i++) {
        if (entries[i].id != -1 && entries[i].rank == 0) {
            return &g_raceEntryArray[i];
        }
    }
    return 0;
}
/* Starts the goal fanfare (mutes the queue) when the fanfare player
 * finishes (variant 0) or, in versus, when the leader finishes while that
 * player is not first (variant 1). Returns 1 once muted, else 0. */
static unsigned char CheckGoalFanfare(RaceEntry *entries) {
    if (g_voiceQueueMuted) {
        return 1;
    }
    if (!g_raceEntryArray[g_goalFanfarePlayerIndex].kart->IsGoalReached()) {
        if (g_gameMode == GAMEMODE_VS && g_raceEntryArray[g_goalFanfarePlayerIndex].rank != 0) {
            if (FindLeader(entries)->kart->IsGoalReached()) {
                g_voiceQueueMuted = 1;
                g_goalFanfareStartTime = OSGetTime();
                g_goalFanfareSubState = 0;
                g_currentVoiceSubId = -1;
                g_goalFanfareVariant = 1;
            }
        }
        return 0;
    } else {
        g_voiceQueueMuted = 1;
        g_goalFanfareStartTime = OSGetTime();
        g_goalFanfareSubState = 0;
        g_currentVoiceSubId = -1;
        g_goalFanfareVariant = 0;
        return 0;
    }
}
/* 1 once the leader, on the last lap, crosses the course's goal fanfare line
 * (by class, cup, long or short and reverse course); the first time it ends
 * any call under way. */
static unsigned char CheckGoalLine(void) {
    if (g_goalFanfareTriggered) {
        return 1;
    }
    if (g_voiceLeaderLapsLeft != g_goalTriggerCheckpoint) {
        return 0;
    }
    if (!RaceVoice_EntryCrossedSegment(
            &(&g_goalFanfareTriggerLines[g_ccClass * 128])[(g_cupId - 1) * 16 + g_longRoundFlag * 8 +
                                                           g_reverseRoundFlag * 4],
            &g_raceEntryArray[g_voiceLeaderEntry])) {
        return 0;
    }
    g_goalFanfareTriggered = 1;
    g_currentVoiceSubId = -1;
    g_goalFanfareVariant = 0;
    g_voiceCallState = VOICECALL_NONE;
    return 1;
}

/* Resets the queue and the call state for a new race. Returns 1, or 0 when
 * it already ran. */
int VoiceSystem_Init(void) {
    if (g_voiceSystemInitDone == 1) {
        return 0;
    }
    ResetVoiceQueue();
    OSTime now = OSGetTime();
    int cup = g_cupId;
    g_voiceStreamStartTime = 0;
    g_voiceStreamLastPollTime = 0;
    g_goalFanfareVariant = 0;
    g_voiceFirstLapCount = 0;
    g_voiceMidRaceIndex = 0;
    g_voiceCallState = VOICECALL_NONE;
    g_itemCallTauntPlayed = 0;
    g_itemCallItem = -1;
    g_itemCallAttacker = 0;
    g_itemCallTarget = 0;
    g_itemCallAttackerRank = 0;
    g_itemCallTargetRank = 0;
    g_raceRankingPathObject = 0;
    g_voiceSpeaker.kart = 0;
    g_coinStreakCount = 0;
    g_voiceRivalNearCount = 0;
    g_goalTriggerCheckpoint = 1;
    g_voiceTotalLaps = 2;
    g_voiceFinalLapCheckpoint = -1;
    g_voiceMidRaceCheckpoint = -1;
    g_voiceLeaderLapsLeft = -1;
    g_voiceLeaderEntry = -1;
    g_voiceTopParticipantEntry = -1;
    g_countdownVoiceId = -1;
    g_currentVoiceStreamHandle = -1;
    g_currentVoiceDispatchId = -1;
    g_currentVoiceSubId = -1;
    g_currentRaceEventPlayer = -1;
    g_vsHostVoiceId = -1;
    g_voiceStreamVolume = g_playerData.live ? 255 : 0;
    g_voiceSpeaker.bombTimer = -1;
    g_itemCallAttackerDistance = 0;
    g_itemCallVoiceLength = 0.0f;
    g_voiceTickTime = now;
    g_voiceRivalNearWindowStart = now;
    g_raceEventStartTime = now;
    g_lastRaceEventVoiceTime = now;
    g_raceEventRepeatTime = now;
    g_voiceStreamTime = now;
    g_coinStreakLastTime = now;
    g_voiceCallStateTime = now;
    g_voiceSpeaker.shielded = 0;
    g_voiceSystemInitDone = 1;
    g_voiceRaceStartLatched = 0;
    g_voiceBoostCallPlayed = 0;
    g_voiceOpeningCallDone = 0;
    g_voiceFirstLapCallDone = 0;
    g_voiceLeaderGoalCalled = 0;
    g_voiceFinalLapPlayed = 0;
    g_raceAnnouncerDone = 0;
    g_goalFanfareSubState = 0;
    g_voiceQueueMuted = 0;
    g_goalFanfareTriggered = 0;
    g_voiceGoalTriggered = 0;
    g_voiceSpareFlag = 0;
    g_goalFanfarePhase = 0;
    g_voicePhraseRotation = now;
    g_voiceTickCounter = (int)now;
    g_voiceSoundOptionLevel = (float)(g_backupData.sound.soundOption * 2);
    g_voiceCupLongRoundTable = 0;
    if (cup == CUP_DK && g_longRoundFlag == 1) {
        g_voiceCupLongRoundTable = g_voiceLinesCup2Long;
    }
    if (cup == CUP_PC && g_longRoundFlag == 1) {
        g_voiceCupLongRoundTable = g_voiceLinesCup4Long;
    }
    if (cup == CUP_KP && g_longRoundFlag == 1) {
        g_voiceCupLongRoundTable = g_voiceLinesCup5Long;
    }
    if (cup == CUP_RB && g_longRoundFlag == 1) {
        g_voiceCupLongRoundTable = g_voiceLinesCup6Long;
    }
    for (int i = 0; i < 8; i++) {
        RaceEntry *entry = g_raceEntryArray + i;
        entry->id = -1;
        entry->character = -1;
        entry->itemClass = VOICEITEM_NONE;
        entry->state = RACEVOICE_NONE;
        entry->lapsLeft = 0;
        entry->car = 0;
        entry->kart = 0;
        entry->homingTarget = 0;
        entry->driver = 0;
        entry->rival = 0;
        entry->pending = OVERTAKE_CALL_FRAMES;
        entry->rank = -1;
        entry->lastItem = -1;
        entry->hits = 0;
        entry->distance = 0;
        g_voiceRivalNearFlags[i] = 0;
        entry->previousRank = entry->rank;
        entry->lastTime = now;
        entry->active = 0;
        entry->participant = 0;
        entry->overtaken = 0;
        entry->silent = 0;
        entry->present = 0;
        entry->unused02[1] = 0;
        entry->unused02[0] = 0;
        entry->announced = 0;
    }
    {
        for (int j = 0; j < 0x282; j++) {
            g_voiceClipTable[j].playCount = 0;
        }
    }
    return 1;
}

/* Stops the announcer at the end of the race. Always returns 0. */
int VoiceSystem_Shutdown(void) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    StopVoice();
    ResetVoiceQueue();
    g_voiceSystemInitDone = 0;
    return 0;
}

/* The announcer's frame (clGameSingle / clGameBattle): refreshes each kart's
 * laps left, rank and gap to the kart ahead, runs the call for the current
 * state (opening, laps, items, hits, goal), and plays the next queued voice
 * when the stream is free. Returns 0 before VoiceSystem_Init, else 1. */
int RaceVoice_Update(void) {
    RaceEntry *entry;
    int scalar, minRank, minIndex;
    int i;
    if (!g_voiceRaceStartLatched) {
        if (IsRaceStarted()) {
            g_voiceRaceStartLatched = 1;
        }
        g_voiceTickTime = OSGetTime();
    }
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    g_voiceTickCounter++;
    g_voiceLeaderLapsLeft = -1;
    g_voiceLeaderEntry = -1;
    RaceEntry *entries = g_raceEntryArray;
    scalar = g_voiceTotalLaps;
    minRank = 10;
    minIndex = -1;
    entry = entries;
    for (i = 0; i < 8; entry++, i++) {
        if (entry->id != -1) {
            entry->lapsLeft = scalar - entry->kart->lap;
            entry->rank = entry->kart->rank;
            if (entry->lapsLeft < -1) {
                entry->lapsLeft = -1;
            }
            if (entry->rank < minRank && entry->participant) {
                minRank = entry->rank;
                minIndex = i;
            }
            if (entry->rank == 0) {
                g_voiceLeaderLapsLeft = entry->lapsLeft;
                g_voiceLeaderEntry = i;
            }
        }
    }
    if (g_gameMode == GAMEMODE_VS && g_currentVoiceSubId == -1) {
        g_voiceTopParticipantEntry = minIndex;
    }
    if (g_raceRankingPathObject) {
        for (i = 0, entry = entries; i < 8; entry++, i++) {
            if (entry->id != -1 && entry->rank != 0) {
                for (int j = 0; j < 8; j++) {
                    if (entries[j].id != -1 && entries[j].rank == RankOf(entry) - 1) {
                        entry->distance = g_raceRankingPathObject->CompareKartProgress(
                            g_raceEntryArray[j].kart->participantIndex, entry->kart->participantIndex);
                        if (entry->rank != entry->previousRank) {
                            entry->hits = 0;
                            entry->previousRank = entry->rank;
                        }
                        switch (entry->hits) {
                        case 0:
                            if (entry->distance >= 6) {
                                entry->hits++;
                            }
                            break;
                        case 1:
                            if (entry->distance <= 4) {
                                entry->hits++;
                            }
                            break;
                        default:
                            if (++entry->hits > 18) {
                                entry->hits = 0;
                            }
                            break;
                        }
                        break;
                    }
                }
            } else {
                entry->distance = 0;
                entry->hits = 0;
            }
        }
    }
    if (!RaceVoice_TickLeaderCall()) {
        if (!VoiceEvent_PushRace()) {
            if (g_voiceCallState != VOICECALL_NONE) {
                if (g_voiceCallState == VOICECALL_ITEM_ATTACK) {
                    RaceVoice_TickItemAttackCall();
                }
                if (g_voiceCallState == VOICECALL_COUNTDOWN) {
                    RaceVoice_TickCountdownCall();
                }
                if (g_voiceCallState == VOICECALL_ITEM_USE_AFTER_CLIP && g_voiceQueueHead == 0 &&
                    g_currentVoiceDispatchId == -1) {
                    if (VoiceCallTimedOut()) {
                        g_voiceCallState = VOICECALL_NONE;
                    } else if (!((float)(OSTicksToMilliseconds(OSGetTime() - g_voiceCallStateTime)) /
                                     1000.0f <=
                                 g_itemCallVoiceLength)) {
                        RaceVoice_TickItemUseCall();
                    }
                }
                if (g_voiceCallState == VOICECALL_ITEM_USE && g_voiceQueueHead == 0 &&
                    g_currentVoiceDispatchId == -1) {
                    if (VoiceCallTimedOut()) {
                        g_voiceCallState = VOICECALL_NONE;
                    } else {
                        RaceVoice_TickItemUseCall();
                    }
                }
                if (g_voiceCallState == VOICECALL_HIT) {
                    RaceVoice_TickHitCall();
                }
                if (g_voiceCallState == VOICECALL_CHILD_HIT) {
                    RaceVoice_TickChildHitCall();
                }
            } else {
                RaceVoice_TickOpeningCall();
                RaceVoice_TickFirstLapCall();
                RaceVoice_TickFinalLapCall();
                RaceVoice_TickMidRaceCall();
                RaceVoice_TickCountdownCall();
                RaceVoice_TickReactionCalls();
            }
        }
    } else {
        unsigned char goal = CheckGoalLine();
        if (!goal) {
            if (!VoiceEvent_PushRace()) {
                if (g_voiceCallState != VOICECALL_NONE) {
                    if (g_voiceCallState == VOICECALL_ITEM_ATTACK) {
                        RaceVoice_TickItemAttackCall();
                    }
                    if (g_voiceCallState == VOICECALL_COUNTDOWN) {
                        RaceVoice_TickCountdownCall();
                    }
                    if (g_voiceCallState == VOICECALL_ITEM_USE_AFTER_CLIP && g_voiceQueueHead == 0 &&
                        g_currentVoiceDispatchId == -1) {
                        if (VoiceCallTimedOut()) {
                            g_voiceCallState = VOICECALL_NONE;
                        } else if (!((float)(OSTicksToMilliseconds(OSGetTime() - g_voiceCallStateTime)) /
                                         1000.0f <=
                                     g_itemCallVoiceLength)) {
                            RaceVoice_TickItemUseCall();
                        }
                    }
                    if (g_voiceCallState == VOICECALL_ITEM_USE && g_voiceQueueHead == 0 &&
                        g_currentVoiceDispatchId == -1) {
                        if (VoiceCallTimedOut()) {
                            g_voiceCallState = VOICECALL_NONE;
                        } else {
                            RaceVoice_TickItemUseCall();
                        }
                    }
                    if (g_voiceCallState == VOICECALL_HIT) {
                        RaceVoice_TickHitCall();
                    }
                    if (g_voiceCallState == VOICECALL_CHILD_HIT) {
                        RaceVoice_TickChildHitCall();
                    }
                } else {
                    RaceVoice_TickOpeningCall();
                    RaceVoice_TickFirstLapCall();
                    RaceVoice_TickFinalLapCall();
                    RaceVoice_TickMidRaceCall();
                    RaceVoice_TickCountdownCall();
                    RaceVoice_TickReactionCalls();
                }
            }
        } else if (RaceVoice_CheckGoalTrigger()) {
            goal = CheckGoalFanfare(entries);
            if (!goal) {
                RaceVoice_TickFinalStretchCall();
            } else {
                RaceVoice_TickGoalFanfare();
            }
        }
    }
    g_voiceSpeaker.bombTimer = -1;
    g_voiceSpeaker.kart = 0;
    g_voiceSpeaker.shielded = 0;
    {
        for (int k = 0; k < 8; entries++, k++) {
            entry = entries;
            if (entry->id != -1) {
                float(*matrix)[4] = entry->kart->GetKartRootMtx();
                entry->lastX = matrix[0][3];
                entry->lastZ = matrix[2][3];
                entry->present = 0;
                entry->lastItem = -1;
                entry->itemClass = VOICEITEM_NONE;
                entry->state = RACEVOICE_NONE;
                entry->homingTarget = 0;
                entry->driver = 0;
                entry->rival = 0;
                entry->announced = 0;
            }
        }
    }
    if (g_gameMode == GAMEMODE_VS) {
        unsigned char ready = 0;
        if (g_vsHostVoiceId != -1) {
            if (g_voiceClipTable[g_vsHostVoiceId].length <
                (float)(OSTicksToMilliseconds(OSGetTime() - g_voiceStreamTime)) / 1000.0f) {
                ready = 1;
            }
        } else {
            ready = 1;
        }
        if (ready) {
            if (QueuePeek() != -1) {
                g_vsHostVoiceId = QueuePeek();
                QueuePop();
            } else {
                g_vsHostVoiceId = -1;
            }
            SyncSlot_GetHostSend()->voiceId = (short)g_vsHostVoiceId;
            g_voiceStreamTime = OSGetTime();
        } else {
            SyncSlot_GetHostSend()->voiceId = -1;
        }
    } else {
        VoiceStream_Poll();
        if (g_currentVoiceStreamHandle == -1) {
            int id = QueuePeek();
            if (id != -1) {
                VoiceStream_Play(id);
                g_currentVoiceDispatchId = id;
                QueuePop();
            } else {
                g_currentVoiceDispatchId = -1;
            }
        }
    }
    return 1;
}

/* The linked cabinet's side: plays the clip the host sent (SyncSlot voiceId),
 * cutting off the one that plays. Returns 0 before VoiceSystem_Init, else 1.
 * */
int RaceVoice_PlaySyncRecvVoice(void) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    int id = SyncSlot_GetRecv()->voiceId;
    if (id != -1) {
        StopVoice();
    }
    if (g_currentVoiceStreamHandle != -1 && !ClStream_IsActive(g_currentVoiceStreamHandle)) {
        StopVoice();
    }
    if (g_currentVoiceStreamHandle == -1) {
        if (id == -1) {
            g_currentVoiceDispatchId = -1;
        } else {
            VoiceStream_Play(id);
            g_currentVoiceDispatchId = id;
        }
    }
    return 1;
}

/* Ties race entry kart (0-7) to its driver. playerType is the RACESLOT_* of
 * the kart; racing karts take part in the calls, and the first of them is the
 * top participant. Returns 1 when bound. */
int VoiceSystem_BindKartDriver(int kart, int playerType, int character, KartDriver *driver) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    g_raceEntryArray[kart].lapsLeft = 0;
    g_raceEntryArray[kart].id = playerType;
    g_raceEntryArray[kart].character = character;
    g_raceEntryArray[kart].kart = driver;
    if (playerType >= RACESLOT_KART_FIRST && playerType <= RACESLOT_KART_LAST) {
        g_raceEntryArray[kart].participant = 1;
    }
    if (playerType >= RACESLOT_KART_FIRST && playerType <= RACESLOT_KART_LAST) {
        if (g_voiceTopParticipantEntry == -1) {
            g_voiceTopParticipantEntry = kart;
        }
        g_raceEntryArray[kart].active = 1;
    }
    return 1;
}

int VoiceSystem_BindKartCarObject(int kart, clCarObject *carObject) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    g_raceEntryArray[kart].car = carObject;
    return 1;
}

/* Leaves kart out of the announcer's calls. */
int RaceVoice_SilenceEntry(int kart) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    g_raceEntryArray[kart].silent = 1;
    return 1;
}

/* Kart uses item: records it and its itemClass (and the super star's own
 * handling), then picks the announcer's call unless the versus host does
 * the voice, the goal fanfare has started or a call is running. For the
 * followed kart (g_voiceTopParticipantEntry): a dropped item with a kart
 * close behind, or a thrown one (not the dimension bombs, MEMAI_KIN or
 * HANDLE_KIN) with a kart ahead, starts an item attack / use call naming
 * the item; ITEM_STAR, swung items, HONOO_NO_MOTO, BIYOYON_PUNCH and
 * HEAVY_KINOKO get a short call. CPU karts get lower-priority calls for
 * the same items. 0 before the voice system is up or for a bad
 * kart, else 1; the paths that start a call return no value (an int
 * function ending in a bare return, as the original). */
int RaceVoice_OnItemUse(int kart, int item) {
    VoiceItemMap *maps;
    int nearest;
    int category;
    int i;
    unsigned int variant;
    OSTime now;
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    RaceEntry *active = MarkItemEntry(kart, item);
    category = GetItemDataEntry_Bounded(item)->category;
    if (category == ITEMCAT_THROW) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_THROWN;
    } else if (category == ITEMCAT_PIE) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_DROPPED;
    } else if (category == ITEMCAT_DROP) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_DROPPED;
    } else if (item == ITEM_DENGEKI_STICK) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_HAMMER_L) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_HAMMER_M) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_KINOKO_HAMMER) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_PIKOPIKO_HAMMER) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_PIKOPIKO_HAMMER_W) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_10T_HAMMER) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_FRYING_PAN) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_HARISEN) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_BIYOYON_PUNCH) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_MONSTER_HAMMER) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_DODEKA_ENPITU) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else if (item == ITEM_SPANNER) {
        g_raceEntryArray[kart].itemClass = VOICEITEM_SWUNG;
    } else {
        g_raceEntryArray[kart].itemClass = VOICEITEM_OTHER;
    }
    if (item == ITEM_SUPER_STAR) {
        RaceVoice_OnSuperStarUse(kart);
    }
    if (g_gameMode == GAMEMODE_VS && SyncSlot_GetHostSend() == 0) {
        return 1;
    }
    if (g_goalFanfareTriggered) {
        return 1;
    }
    if (g_voiceCallState != VOICECALL_NONE) {
        return 1;
    }
    if (!VoiceQueue_CanPush(VOICE_PRIORITY_ITEM_USE, 0)) {
        return 1;
    }
    if (kart == g_voiceTopParticipantEntry && (signed char)ItemClass_GetCategory(item) == ITEMCAT_DROP) {
        float best = 10000.0f;
        nearest = -1;
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].id != -1) {
                float distance = RaceVoice_KartDistanceBehind(g_raceEntryArray[g_voiceTopParticipantEntry].kart,
                                                              g_raceEntryArray[i].kart);
                if (0.0f <= distance && distance <= best) {
                    nearest = i;
                    best = distance;
                }
            }
        }
        if (nearest != -1) {
            maps = g_voiceItemMap;
            if (ItemVoice(item, 0) != -1) {
                if (VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                  g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                        VOICE_PRIORITY_ITEM_ATTACK, 1, 1)) {
                    VoiceQueue_Push(ItemVoiceWalk(maps, item, 0), VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z100, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
                    g_voiceCallState = VOICECALL_ITEM_ATTACK;
                    now = OSGetTime();
                    g_voiceCallStateTime = now;
                    g_itemCallItem = RaceVoice_SingleItemOf(item);
                    g_itemCallAttacker = g_voiceTopParticipantEntry;
                    g_itemCallTarget = nearest;
#ifdef __MWERKS__
                    return;
#else /* C++ needs a value: r3 still holds the high word of OSGetTime() (matching_rules 54) */
                    return (int)((unsigned long long)g_voiceCallStateTime >> 32);
#endif
                }
            }
        }
    }
    if (kart == g_voiceTopParticipantEntry && (signed char)ItemClass_GetCategory(item) == ITEMCAT_THROW &&
        item != ITEM_JIGEN_BAKUDAN_SMALL && item != ITEM_JIGEN_BAKUDAN_BIG && item != ITEM_MEMAI_KIN &&
        item != ITEM_HANDLE_KIN) {
        for (i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].id != -1 &&
                RaceVoice_KartDistanceAhead(g_raceEntryArray[g_voiceTopParticipantEntry].kart,
                                            g_raceEntryArray[i].kart) > 0.0f) {
                short voice = ItemVoiceCharacterForEntry(active);
                if (VoiceQueue_Push(voice, VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                    variant = g_voiceTickCounter % 3;
                    if (variant == 0) {
                        VoiceQueue_Push(ItemVoice(item, 0), VOICE_PRIORITY_ITEM_USE, 1, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z077, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    } else if (variant == 1) {
                        VoiceQueue_Push(VOICE_LIVE_X013, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_X014, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    }
                    g_voiceCallState = VOICECALL_ITEM_USE_AFTER_CLIP;
                    g_itemCallTauntPlayed = 0;
                    now = OSGetTime();
                    g_voiceCallStateTime = now;
                    g_itemCallVoiceLength =
                        2.0f + (g_voiceClipTable[VOICE_LIVE_Z077].length + g_voiceClipTable[voice].length);
                    g_itemCallItem = RaceVoice_SingleItemOf(item);
                    g_itemCallAttacker = kart;
                    g_itemCallAttackerRank = g_raceEntryArray[(signed char)(unsigned char)kart].rank;
                    g_itemCallAttackerDistance = g_raceEntryArray[(signed char)(unsigned char)kart].distance;
                    g_itemCallTarget = -1;
                    g_itemCallTargetRank = -1;
#ifdef __MWERKS__
                    return;
#else /* C++ needs a value: r3 still holds the high word of OSGetTime() (matching_rules 54) */
                    return (int)((unsigned long long)g_voiceCallStateTime >> 32);
#endif
                }
            }
        }
    }
    if (kart == g_voiceTopParticipantEntry) {
        if (item == ITEM_STAR) {
            if (VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1),
                    VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z146, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z147, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z148, VOICE_PRIORITY_ITEM_USE, 1, 1);
                }
                g_voiceCallState = VOICECALL_ITEM_USE;
            }
        } else if (g_raceEntryArray[kart].itemClass == VOICEITEM_SWUNG) {
            if (VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1),
                    VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(ItemVoice(item, 0), VOICE_PRIORITY_ITEM_USE, 1, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z149, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z150, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z151, VOICE_PRIORITY_ITEM_USE, 1, 1);
                }
                g_voiceCallState = VOICECALL_ITEM_USE;
            }
        } else if (item == ITEM_HONOO_NO_MOTO) {
            if (VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1),
                    VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                VoiceQueue_Push(VOICE_LIVE_Z153, VOICE_PRIORITY_ITEM_USE, 1, 1);
                g_voiceCallState = VOICECALL_ITEM_USE;
            }
        } else if (item == ITEM_BIYOYON_PUNCH) {
            if (VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1),
                    VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                VoiceQueue_Push(VOICE_LIVE_Z154, VOICE_PRIORITY_ITEM_USE, 1, 1);
                g_voiceCallState = VOICECALL_ITEM_USE;
            }
        } else if (item == ITEM_HEAVY_KINOKO) {
            if (VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1),
                    VOICE_PRIORITY_ITEM_USE, 1, 1)) {
                VoiceQueue_Push(VOICE_LIVE_Z155, VOICE_PRIORITY_ITEM_USE, 1, 1);
                g_voiceCallState = VOICECALL_ITEM_USE;
            }
        }
        if (g_voiceCallState != VOICECALL_NONE) {
            g_itemCallItem = RaceVoice_SingleItemOf(item);
            g_itemCallAttacker = kart;
            g_itemCallAttackerRank = g_raceEntryArray[(signed char)(unsigned char)kart].rank;
            g_itemCallAttackerDistance = g_raceEntryArray[(signed char)(unsigned char)kart].distance;
            now = OSGetTime();
            g_voiceCallStateTime = now;
            g_itemCallTarget = -1;
            g_itemCallTargetRank = -1;
#ifdef __MWERKS__
            return;
#else /* C++ needs a value: r3 still holds the high word of OSGetTime() (matching_rules 54) */
            return (int)((unsigned long long)g_voiceCallStateTime >> 32);
#endif
        }
    }
    if (!VoiceQueue_CanPush(VOICE_PRIORITY_CPU_STAR, 0)) {
        return 1;
    }
    if (g_raceEntryArray[kart].id == RACESLOT_CPU_KART && item == ITEM_STAR) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_CPU_STAR, 0,
            1);
        variant = g_voiceTickCounter % 3;
        if (variant == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z146, VOICE_PRIORITY_CPU_STAR, 0, 0);
        } else if (variant == 1) {
            VoiceQueue_Push(VOICE_LIVE_Z147, VOICE_PRIORITY_CPU_STAR, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z148, VOICE_PRIORITY_CPU_STAR, 0, 0);
        }
        return 1;
    }
    if (!RaceVoice_Queued(VOICE_PRIORITY_CPU_SWING) && g_raceEntryArray[kart].id == RACESLOT_CPU_KART && g_raceEntryArray[kart].itemClass == VOICEITEM_SWUNG) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_CPU_SWING, 0,
            1);
        variant = g_voiceTickCounter % 3;
        if (variant == 0) {
            VoiceQueue_Push(ItemVoice(item, 0), VOICE_PRIORITY_CPU_SWING, 0, 0);
            VoiceQueue_Push(VOICE_LIVE_Z149, VOICE_PRIORITY_CPU_SWING, 0, 0);
        } else if (variant == 1) {
            VoiceQueue_Push(VOICE_LIVE_Z150, VOICE_PRIORITY_CPU_SWING, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z151, VOICE_PRIORITY_CPU_SWING, 0, 0);
        }
        return 1;
    }
    if (item == ITEM_BERO && g_voiceTickCounter % 10 < 3) {
        VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_BERO, 0, 1);
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_BERO, 0,
            0);
        VoiceQueue_Push(VOICE_LIVE_Z152, VOICE_PRIORITY_BERO, 0, 0);
        return 1;
    }
    if (g_raceEntryArray[kart].id == RACESLOT_CPU_KART && item == ITEM_HONOO_NO_MOTO) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_CPU_FIRE, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z153, VOICE_PRIORITY_CPU_FIRE, 0, 0);
        return 1;
    }
    if (g_raceEntryArray[kart].id == RACESLOT_CPU_KART && item == ITEM_BIYOYON_PUNCH) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_CPU_PUNCH, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z154, VOICE_PRIORITY_CPU_PUNCH, 0, 0);
        return 1;
    }
    if (g_raceEntryArray[kart].id == RACESLOT_CPU_KART && item == ITEM_HEAVY_KINOKO) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_CPU_HEAVY, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z155, VOICE_PRIORITY_CPU_HEAVY, 0, 0);
        return 1;
    }
    if (item == ITEM_KYODAIKA_KINOKO && g_voiceTickCounter % 10 < 3) {
        VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_GIANT, 0, 1);
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_GIANT, 0,
            0);
        VoiceQueue_Push(VOICE_LIVE_Z156, VOICE_PRIORITY_GIANT, 0, 0);
        return 1;
    }
    if (item == ITEM_TOUMEI_KINOKO && g_voiceTickCounter % 10 < 3) {
        VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_INVISIBLE, 0, 1);
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_INVISIBLE, 0,
            0);
        VoiceQueue_Push(VOICE_LIVE_Z157, VOICE_PRIORITY_INVISIBLE, 0, 0);
        return 1;
    }
    return 1;
}

/* The announcer on a super star (item 0x99): the driver's name and a line
 * for their rank (first, second, or the rank number); after the goal only
 * the name and Z215. */
int RaceVoice_OnSuperStarUse(int kart) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    if (g_goalFanfareTriggered) {
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_ANY_TIME, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z215, VOICE_PRIORITY_ANY_TIME, 0, 1);
        return 1;
    }
    g_currentRaceEventPlayer = kart;
    OSTime now = OSGetTime();
    g_raceEventStartTime = now;
    now = OSGetTime();
    g_lastRaceEventVoiceTime = now;
    if (g_gameMode == GAMEMODE_VS && SyncSlot_GetHostSend() == 0) {
        return 1;
    }
    int player = g_raceEntryArray[kart].rank;
    switch (player) {
    case 0:
        VoiceQueue_Push(VOICE_LIVE_Z216, VOICE_PRIORITY_ANY_TIME, 0, 1);
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_ANY_TIME, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z217, VOICE_PRIORITY_ANY_TIME, 0, 1);
        break;
    case 1:
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_ANY_TIME, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z218, VOICE_PRIORITY_ANY_TIME, 0, 1);
        break;
    default:
        VoiceQueue_Push(
            Voice_LookupCharacterLine(g_raceEntryArray[kart].character, g_raceEntryArray[kart].id, 1), VOICE_PRIORITY_ANY_TIME, 0,
            1);
        VoiceQueue_Push(VOICE_LIVE_Z219, VOICE_PRIORITY_ANY_TIME, 0, 1);
        VoiceQueue_Push(RankVoice(player), VOICE_PRIORITY_ANY_TIME, 0, 1);
        VoiceQueue_Push(VOICE_LIVE_Z220, VOICE_PRIORITY_ANY_TIME, 0, 1);
        break;
    }
    return 1;
}

int RaceVoice_SetHomingTarget(int idx, int target) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (idx < 0 || idx >= 8) {
        return 0;
    }
    if (target < 0 || target >= 8) {
        return 0;
    }
    g_raceEntryArray[idx].homingTarget = target;
    return 1;
}

/* After 30 seconds without a call on kart, counts down its pending count; at
 * 0 it marks kart overtaken and starts the count again. */
int RaceVoice_TickOvertakeTimer(int kart) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart < 0 || kart >= 8) {
        return 0;
    }
    OSTime now = OSGetTime();
    if ((float)(OSTicksToMilliseconds(now - g_raceEntryArray[kart].lastTime)) / 1000.0f >= 30.0f) {
        if (--g_raceEntryArray[kart].pending == 0) {
            g_raceEntryArray[kart].overtaken = 1;
            g_raceEntryArray[kart].lastTime = now;
            g_raceEntryArray[kart].pending = OVERTAKE_CALL_FRAMES;
        }
    }
    return 1;
}

int RaceVoice_ResetOvertakeCountdown(int idx) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (idx < 0 || idx >= 8) {
        return 0;
    }
    g_raceEntryArray[idx].pending = OVERTAKE_CALL_FRAMES;
    return 1;
}

int RaceVoice_RestartIntro(int unused) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    ResetVoiceQueue();
    VoiceIntro_PushRaceStart();
    return 1;
}

/* Wraps a clip id into the table's 0x282 entries. */
int VoiceClip_WrapId(int id) {
    if (id < 0) {
        do {
            id += 0x282;
        } while (id < 0);
    }
    if (id >= 0x282) {
        do {
            id -= 0x282;
        } while (id >= 0x282);
    }
    return id;
}

VoiceClip *VoiceClip_Get(int id) {
    return &g_voiceClipTable[VoiceClip_WrapId(id)];
}

void RaceVoice_LiveTestButton(void) {}

/* Plays clip id in place of the one that plays, at the announcer's volume,
 * and counts the play. */
int VoiceStream_Play(int id) {
    if (g_currentVoiceStreamHandle != -1) {
        StopCurrentVoice();
    }
    g_countdownVoiceId = id;
    g_currentVoiceStreamHandle = ClStream_PlayMono(g_voiceClipTable[id].path, 0, 1);
    if (g_currentVoiceStreamHandle != -1) {
        ClStream_SetVolume(g_currentVoiceStreamHandle, g_voiceStreamVolume);
    }
    OSTime now = OSGetTime();
    g_voiceStreamStartTime = now;
    g_voiceStreamLastPollTime = now;
    g_voiceClipTable[id].playCount++;
    return 1;
}

/* Plays clip soundId at full volume beside the announcer's stream. Returns 0
 * when no stream is free. */
int PlaySoundDSP(int soundId) {
    int handle = ClStream_PlayMono(g_voiceClipTable[soundId].path, 0, 1);
    if (handle == -1) {
        return 0;
    }
    ClStream_SetVolume(handle, 0xff);
    return 1;
}

bool RaceVoice_IsSilent(void) {
    return g_currentVoiceStreamHandle == -1;
}

/* Sets the laps at which the announcer calls the final lap, the middle of the
 * race and the goal. */
void VoiceSystem_SetCheckpointsForTotalLaps(int totalLaps) {
    /* by number of laps, -1: no line */
    int finalLapCheckpoint[8] = { -1, -1, -1, 1, 2, 3, 4, 4 };
    int midRaceCheckpoint[8] = { -1, -1, 0, 1, 2, -1, 3, 4 };
    if (g_voiceSystemInitDone) {
        g_voiceTotalLaps = totalLaps;
        if (totalLaps > 7) {
            totalLaps = 7;
        }
        g_goalTriggerCheckpoint = g_voiceTotalLaps - 1;
        g_voiceFinalLapCheckpoint = finalLapCheckpoint[totalLaps];
        g_voiceMidRaceCheckpoint = midRaceCheckpoint[totalLaps];
    }
}

/* Counts coins taken less than 0.8 seconds apart. */
void VoiceSystem_CountCoinStreak(void) {
    if (g_voiceSystemInitDone) {
        OSTime now = OSGetTime();
        if ((float)(OSTicksToMilliseconds(now - g_coinStreakLastTime)) / 1000.0f <= 0.8f) {
            g_coinStreakCount++;
        } else {
            g_coinStreakCount = 1;
        }
        g_coinStreakLastTime = now;
    }
}

/* A kart's item hit a wall. If the call on that kart's item use is still
 * waiting for what the item does (no target yet), the announcer remarks on
 * the miss (Z083, Z084, X011 or X012) and the call ends. */
int RaceVoice_OnItemHitWall(KartDriver *kart) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    int entryIndex = kart->raceSlot;
    g_raceEntryArray[entryIndex].state = RACEVOICE_WALL;
    if (g_gameMode == GAMEMODE_VS && SyncSlot_GetHostSend() == 0) {
        return 1;
    }
    if (g_goalFanfareTriggered) {
        return 1;
    }
    if (g_voiceCallState == VOICECALL_ITEM_USE_AFTER_CLIP && g_itemCallTargetRank == -1 &&
        g_itemCallTauntPlayed == 0) {
        if (entryIndex == g_itemCallAttacker) {
            if ((g_voiceTickCounter & 3) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z083, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else if ((g_voiceTickCounter & 3) == 1) {
                VoiceQueue_Push(VOICE_LIVE_Z084, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else if ((g_voiceTickCounter & 3) == 2) {
                VoiceQueue_Push(VOICE_LIVE_X011, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_X012, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        }
        return 1;
    }
    return 1;
}

/* childHit: the item's child made the hit (NebanebaOil's spill); the call
 * then uses lines VOICE_LIVE_Z125 / VOICE_LIVE_Z126 and RaceVoice_TickChildHitCall. */
int RaceVoice_OnItemHitKart(KartDriver *kart, KartDriver *target, short item, bool childHit) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (!kart) {
        return 0;
    }
    if (!target) {
        return 0;
    }
    clCarObject *held = g_raceEntryArray[target->raceSlot].car;
    if (held && held->IsInWarpZone()) {
        g_voiceCallState = VOICECALL_NONE;
        return 0;
    }
    short voice = RaceVoice_SingleItemOf(item); /* the item; its clip id further down */
    g_raceEntryArray[target->raceSlot].state = RACEVOICE_HIT_BY;
    g_raceEntryArray[kart->raceSlot].state = RACEVOICE_HIT;
    g_raceEntryArray[kart->raceSlot].driver = target;
    if (g_gameMode == GAMEMODE_VS && !SyncSlot_GetHostSend()) {
        return 1;
    }
    if (g_goalFanfareTriggered) {
        return 1;
    }
    if (g_voiceCallState == VOICECALL_ITEM_ATTACK && g_itemCallAttacker == kart->raceSlot &&
        g_itemCallTarget == target->raceSlot) {
        VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                  g_raceEntryArray[g_itemCallTarget].id, 1),
                        VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        if (g_voiceTickCounter % 3 == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z078, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        } else if (g_voiceTickCounter % 3 == 1) {
            VoiceQueue_Push(VOICE_LIVE_Z101, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z102, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        }
        g_voiceCallState = VOICECALL_NONE;
    }
    if (g_voiceCallState == VOICECALL_ITEM_USE_AFTER_CLIP) {
        if (g_itemCallTarget == -1) {
            if (g_itemCallAttacker == kart->raceSlot && voice == g_itemCallItem) {
                voice = ItemVoice(voice, 1);
                g_itemCallTarget = target->raceSlot;
                if (voice != -1 && g_voiceClipTable[voice].playCount == 0) {
                    VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                              g_raceEntryArray[g_itemCallTarget].id, 1),
                                    VOICE_PRIORITY_ITEM_USE, 1, 1);
                    VoiceQueue_Push(voice, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    g_voiceCallState = VOICECALL_NONE;
                } else {
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z080, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_Push(VOICE_LIVE_Z236, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z237, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    }
                    g_itemCallTauntPlayed = 1;
                    if (g_voiceClipTable[VOICE_LIVE_Z117].playCount == 0 &&
                        g_raceEntryArray[g_itemCallAttacker].lapsLeft >
                            g_raceEntryArray[g_itemCallTarget].lapsLeft) {
                        VoiceQueue_Push(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                      g_raceEntryArray[g_itemCallAttacker].id, 1),
                            VOICE_PRIORITY_ITEM_USE, 1, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z117, VOICE_PRIORITY_ITEM_USE, 1, 1);
                        g_voiceCallState = VOICECALL_NONE;
                    } else {
                        g_itemCallTargetRank = g_raceEntryArray[g_itemCallTarget].rank;
                    }
                }
            }
        } else if (g_itemCallTarget == kart->raceSlot) {
            VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_ITEM_USE, 1, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                      g_raceEntryArray[g_itemCallTarget].id, 1),
                            VOICE_PRIORITY_ITEM_USE, 1, 1);
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z088, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z089, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        } else if (g_itemCallTarget == target->raceSlot) {
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z122, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z123, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        }
        return 1;
    } else if (g_voiceCallState == VOICECALL_ITEM_USE) {
        if (g_itemCallTarget == -1) {
            if (g_itemCallAttacker == kart->raceSlot && voice == g_itemCallItem) {
                g_itemCallTarget = target->raceSlot;
                if (g_voiceTickCounter % 3 == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z080, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else if (g_voiceTickCounter % 3 == 1) {
                    VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                              g_raceEntryArray[g_itemCallTarget].id, 1),
                                    VOICE_PRIORITY_ITEM_USE, 1, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z078, VOICE_PRIORITY_ITEM_USE, 1, 1);
                } else {
                    VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                              g_raceEntryArray[g_itemCallTarget].id, 1),
                                    VOICE_PRIORITY_ITEM_USE, 1, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z079, VOICE_PRIORITY_ITEM_USE, 1, 1);
                }
                if (g_voiceClipTable[VOICE_LIVE_Z117].playCount == 0 &&
                    g_raceEntryArray[g_itemCallAttacker].lapsLeft >
                        g_raceEntryArray[g_itemCallTarget].lapsLeft) {
                    VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                              g_raceEntryArray[g_itemCallAttacker].id, 1),
                                    VOICE_PRIORITY_ITEM_USE, 1, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z117, VOICE_PRIORITY_ITEM_USE, 1, 1);
                    g_voiceCallState = VOICECALL_NONE;
                } else {
                    g_itemCallTargetRank = g_raceEntryArray[g_itemCallTarget].rank;
                }
            }
        } else if (g_itemCallTarget == kart->raceSlot) {
            VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_ITEM_USE, 1, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                      g_raceEntryArray[g_itemCallTarget].id, 1),
                            VOICE_PRIORITY_ITEM_USE, 1, 1);
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z088, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z089, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        } else if (g_itemCallTarget == target->raceSlot) {
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z122, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z123, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        }
        return 1;
    } else if (g_voiceCallState == VOICECALL_HIT) {
        if (g_itemCallTarget == target->raceSlot) {
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z122, VOICE_PRIORITY_HIT, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z123, VOICE_PRIORITY_HIT, 1, 1);
            }
            g_voiceCallState = VOICECALL_NONE;
        }
        return 1;
    }
    if (!VoiceQueue_CanPush(VOICE_PRIORITY_RARE_HIT, 0)) {
        return 1;
    }
    if (g_raceEntryArray[target->raceSlot].participant) {
        int targetId = g_raceEntryArray[target->raceSlot].id;
        if (targetId >= 0 && targetId != 0) {
            if (voice == ITEM_HANDLE_KIN || voice == ITEM_MEMAI_KIN) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[target->raceSlot].character, targetId, 1), VOICE_PRIORITY_RARE_HIT,
                    0, 1);
                VoiceQueue_Push(ItemVoice(voice, 0), VOICE_PRIORITY_RARE_HIT, 0, 0);
                VoiceQueue_Push(VOICE_LIVE_Z097, VOICE_PRIORITY_RARE_HIT, 0, 0);
                VoiceQueue_Push(VOICE_LIVE_Z108, VOICE_PRIORITY_RARE_HIT, 0, 0);
                return 1;
            } else if (voice == ITEM_JIGEN_BAKUDAN_SMALL || voice == ITEM_JIGEN_BAKUDAN_BIG) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[target->raceSlot].character, targetId, 1), VOICE_PRIORITY_RARE_HIT,
                    0, 1);
                VoiceQueue_Push(ItemVoice(voice, 0), VOICE_PRIORITY_RARE_HIT, 0, 0);
                VoiceQueue_Push(VOICE_LIVE_Z097, VOICE_PRIORITY_RARE_HIT, 0, 0);
                VoiceQueue_Push(VOICE_LIVE_Z109, VOICE_PRIORITY_RARE_HIT, 0, 0);
                return 1;
            }
        }
        if (!VoiceQueue_CanPush(VOICE_PRIORITY_HIT_RESPONSE, 0)) {
            return 1;
        }
    }
    if (g_raceEntryArray[target->raceSlot].participant) {
        VoiceItemMap *maps = g_voiceItemMap;
        int item_p34x = voice;
        if (ItemVoice(item_p34x, 1) != -1) {
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[target->raceSlot].character,
                                                      g_raceEntryArray[target->raceSlot].id, 1),
                            VOICE_PRIORITY_HIT_RESPONSE, 1, 1);
            VoiceQueue_Push(ItemVoiceWalk(maps, item_p34x, 1), VOICE_PRIORITY_HIT_RESPONSE, 1, 1);
            return 1;
        }
    }
    if (!childHit) {
        g_itemCallAttacker = kart->raceSlot;
        g_itemCallTarget = target->raceSlot;
        if (g_raceEntryArray[g_itemCallAttacker].participant ||
            g_raceEntryArray[g_itemCallTarget].participant) {
            VoiceItemMap *maps = g_voiceItemMap;
            int item_p34x = voice;
            if (ItemVoice(item_p34x, 0) != -1) {
                if (VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                              g_raceEntryArray[g_itemCallTarget].id, 1),
                                    VOICE_PRIORITY_HIT, 1, 1)) {
                    VoiceQueue_Push(ItemVoiceWalk(maps, item_p34x, 0), VOICE_PRIORITY_HIT, 1, 1);
                    if ((g_voiceTickCounter & 1) == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z097, VOICE_PRIORITY_HIT, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z098, VOICE_PRIORITY_HIT, 1, 1);
                    }
                    g_voiceCallState = VOICECALL_HIT;
                    g_itemCallAttackerRank = g_raceEntryArray[g_itemCallAttacker].rank;
                    g_itemCallTargetRank = g_raceEntryArray[g_itemCallTarget].rank;
                }
                return 1;
            }
        }
    }
    if (childHit) {
        g_itemCallAttacker = kart->raceSlot;
        g_itemCallTarget = target->raceSlot;
        if (g_raceEntryArray[g_itemCallAttacker].participant ||
            g_raceEntryArray[g_itemCallTarget].participant) {
            VoiceItemMap *maps = g_voiceItemMap;
            int item_p34x = voice;
            if (ItemVoice(item_p34x, 0) != -1) {
                if (VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                              g_raceEntryArray[g_itemCallTarget].id, 1),
                                    VOICE_PRIORITY_CHILD_HIT, 1, 1)) {
                    VoiceQueue_Push(ItemVoiceWalk(maps, item_p34x, 0), VOICE_PRIORITY_CHILD_HIT, 1, 1);
                    if ((g_voiceTickCounter & 1) == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z125, VOICE_PRIORITY_CHILD_HIT, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z126, VOICE_PRIORITY_CHILD_HIT, 1, 1);
                    }
                    g_voiceCallState = VOICECALL_CHILD_HIT;
                    g_itemCallAttackerRank = g_raceEntryArray[g_itemCallAttacker].rank;
                    g_itemCallTargetRank = g_raceEntryArray[g_itemCallTarget].rank;
                }
                return 1;
            }
        }
    }
    return 1;
}

/* target blocked kart's item. If the call waiting on kart's item is about
 * target, or has no target yet, the announcer names target's driver and
 * says Z085 or Z086, and the call ends. A target in a warp zone or
 * unhittable (ITEMFX_UNHITTABLE) ends the call silently. */
int RaceVoice_OnItemBlocked(KartDriver *kart, KartDriver *target) {
    int selectedEntry;
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    clCarObject *item = g_raceEntryArray[target->raceSlot].car;
    if (item != 0 && item->IsInWarpZone()) {
        g_voiceCallState = VOICECALL_NONE;
        return 0;
    }
    g_raceEntryArray[kart->raceSlot].state = RACEVOICE_BLOCKED;
    g_raceEntryArray[kart->raceSlot].driver = target;
    if (g_gameMode == GAMEMODE_VS && SyncSlot_GetHostSend() == 0) {
        return 1;
    }
    if (g_goalFanfareTriggered) {
        return 1;
    }
    if (target->itemBus->HasFlag(ITEMFX_UNHITTABLE)) {
        g_voiceCallState = VOICECALL_NONE;
        return 1;
    }
    int priority = -1;
    if (g_voiceCallState == VOICECALL_ITEM_ATTACK) {
        if (g_itemCallAttacker == kart->raceSlot && g_itemCallTarget == target->raceSlot) {
            selectedEntry = g_itemCallTarget;
            priority = VOICE_PRIORITY_ITEM_ATTACK;
        }
    } else if (g_voiceCallState == VOICECALL_ITEM_USE_AFTER_CLIP) {
        if (g_itemCallTargetRank == -1 && g_itemCallAttacker == kart->raceSlot) {
            selectedEntry = target->raceSlot;
            priority = VOICE_PRIORITY_ITEM_USE;
        }
    } else if (g_voiceCallState == VOICECALL_ITEM_USE) {
        if (g_itemCallTarget == -1 && g_itemCallAttacker == kart->raceSlot) {
            priority = VOICE_PRIORITY_ITEM_USE;
            selectedEntry = target->raceSlot;
        }
    }
    if (priority != -1) {
        short voice = Voice_LookupCharacterLine(g_raceEntryArray[selectedEntry].character,
                                                g_raceEntryArray[selectedEntry].id, 1);
        VoiceQueue_Push(voice, priority, 1, 1);
        if ((g_voiceTickCounter & 1) == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z085, priority, 1, 1);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z086, priority, 1, 1);
        }
        g_raceEntryArray[kart->raceSlot].state = RACEVOICE_NONE;
        g_raceEntryArray[kart->raceSlot].driver = 0;
        g_voiceCallState = VOICECALL_NONE;
    }
    return 1;
}

/* kart's item was blocked by target; no call when target is in a warp zone.
 * */
int RaceVoice_OnItemDeflected(KartDriver *kart, KartDriver *target) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    clCarObject *item = g_raceEntryArray[target->raceSlot].car;
    if (item != 0 && item->IsInWarpZone()) {
        g_voiceCallState = VOICECALL_NONE;
        return 0;
    }
    g_raceEntryArray[kart->raceSlot].state = RACEVOICE_DEFLECTED;
    g_raceEntryArray[kart->raceSlot].driver = target;
    return 1;
}

/* target took hold of kart's item; no call when target is in a warp zone. */
int RaceVoice_OnItemHeld(KartDriver *kart, KartDriver *target) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    if (target == 0) {
        return 0;
    }
    clCarObject *item = g_raceEntryArray[target->raceSlot].car;
    if (item != 0 && item->IsInWarpZone()) {
        g_voiceCallState = VOICECALL_NONE;
        return 0;
    }
    g_raceEntryArray[kart->raceSlot].state = RACEVOICE_HELD;
    g_raceEntryArray[kart->raceSlot].driver = target;
    return 1;
}

/* Makes a and b each other's rival for the calls. */
int RaceVoice_SetRivalPair(KartDriver *a, KartDriver *b) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (a == 0) {
        return 0;
    }
    if (b == 0) {
        return 0;
    }
    g_raceEntryArray[a->raceSlot].rival = b;
    g_raceEntryArray[b->raceSlot].rival = a;
    return 1;
}

int RaceVoice_MarkAnnounced(KartDriver *kart) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    g_raceEntryArray[kart->raceSlot].announced = 1;
    return 1;
}

/* Picks the kart the bomb calls are about; one whose bomb goes off sooner
 * keeps the place. */
int RaceVoice_SetSpeaker(KartDriver *kart, int bombTimer, unsigned char shielded) {
    if (!g_voiceSystemInitDone) {
        return 0;
    }
    if (kart == 0) {
        return 0;
    }
    if (g_voiceSpeaker.bombTimer != -1 && g_voiceSpeaker.bombTimer < bombTimer) {
        return 0;
    }
    g_voiceSpeaker.kart = kart;
    g_voiceSpeaker.bombTimer = bombTimer;
    g_voiceSpeaker.shielded = shielded;
    return 1;
}

/* Mutes the queue for the goal and queues the goal line (Z214, which passes
 * the mute). */
void VoiceSystem_StartGoalFanfare(void) {
    if (g_voiceSystemInitDone) {
        if (!g_voiceQueueMuted) {
            g_voiceQueueMuted = 1;
            g_goalFanfareSubState = 1;
            ResetVoiceQueue();
            VoiceQueue_PushSimple(VOICE_LIVE_Z214, VOICE_PRIORITY_GOAL);
        }
    }
}

void RaceVoice_OnItemMove(void *pos) {}

/* 1 while the clip still plays and has not run past its length; otherwise
 * stops it and returns 0. */
int VoiceStream_Poll(void) {
    if (g_currentVoiceStreamHandle == -1) {
        return 0;
    }
    if (ClStream_IsActive(g_currentVoiceStreamHandle)) {
        OSTime now = OSGetTime();
        g_voiceStreamLastPollTime = now;
        if (g_voiceClipTable[g_countdownVoiceId].length >
            (float)(OSTicksToMilliseconds(now - g_voiceStreamStartTime)) / 1000.0f) {
            return 1;
        }
    }
    StopVoice();
    return 0;
}

/* Queues clip id at priority (a smaller number wins; 0 and below always
 * pass VoiceQueue_CanPush, and only -2 passes a queue muted for the goal).
 * Refused when the queue is full, or when the last line queued has
 * samePriorityOnly and another priority, or wins over this one; with
 * flush, a last line that loses to this one empties the queue first. On a
 * flushed empty queue, when g_countdownVoiceId and id both lie in
 * VOICE_LIVE_C001..VOICE_LIVE_D413, clip VOICE_LIVE_Z087 goes in front. Returns 1 when queued. */
unsigned char VoiceQueue_Push(short id, short priority, unsigned char samePriorityOnly, unsigned char flush) {
    if (id == -1) {
        return 0;
    }
    if (g_voiceQueueHead >= 0x40) {
        return 0;
    }
    if (g_voiceQueueMuted && priority != VOICE_PRIORITY_GOAL) {
        return 0;
    }
    if (!VoiceQueue_CanPush(priority, flush)) {
        return 0;
    }
    if (flush && g_voiceQueueHead == 0 && g_countdownVoiceId >= VOICE_LIVE_C001 && g_countdownVoiceId <= VOICE_LIVE_D413 &&
        id >= VOICE_LIVE_C001 && id <= VOICE_LIVE_D413) {
        VoiceQueue_Append(VOICE_LIVE_Z087, priority, samePriorityOnly);
    }
    VoiceQueue_Append(id, priority, samePriorityOnly);
    return 1;
}

/* Queues clip id without the priority tests of VoiceQueue_Push. Returns 1
 * when queued. */
int VoiceQueue_PushSimple(short id, short priority) {
    if (g_voiceQueueHead >= 0x40) {
        return 0;
    }
    if (g_voiceQueueMuted && priority != VOICE_PRIORITY_GOAL) {
        return 0;
    }
    g_voiceQueue[g_voiceQueueHead].id = id;
    g_voiceQueue[g_voiceQueueHead].priority = priority;
    g_voiceQueue[g_voiceQueueHead].samePriorityOnly = 0;
    g_voiceQueueHead++;
    return 1;
}

/* Seconds of speech left: the queued clips' lengths less what the playing one
 * has played. */
float VoiceQueue_GetRemainingSeconds(void) {
    float total = 0.0f;
    if (g_voiceQueueHead != 0) {
        for (int i = g_voiceQueueTail; i < g_voiceQueueHead; i++) {
            total += g_voiceClipTable[g_voiceQueue[i].id].length;
        }
        total -= (float)(OSTicksToMilliseconds(g_voiceStreamLastPollTime - g_voiceStreamStartTime)) / 1000.0f;
        if (total < 0.0f) {
            total = 0.0f;
        }
    }
    return total;
}

/* The announcer's line naming a character (0-12): variant 0 the race start
 * line, 1 the name, 2 the goal line. In versus, players 0-3 (RaceEntry::id)
 * take the line from their own row of the *ModeVoices table; anything else
 * uses the plain table. VOICE_LIVE_C101 for a character out of range. */
short Voice_LookupCharacterLine(int character, int player, short variant) {
    short result = VOICE_LIVE_C101;
    short *base;
    short *perKart;

    if (variant == 0) {
        base = g_charRaceStartVoiceTable;
        perKart = g_charRaceStartModeVoices;
    } else if (variant == 1) {
        base = g_characterVoices;
        perKart = g_characterModeVoices;
    } else {
        base = g_charGoalVoices;
        perKart = g_charGoalModeVoices;
    }
    if (character > -1 && character < 13) {
        if (g_gameMode == GAMEMODE_VS) {
            if (player >= 0 && player <= 3) {
                result = perKart[player * 13 + character];
            } else {
                result = base[character];
            }
        } else {
            result = base[character];
        }
    }
    return result;
}

/* The race start call (not on a versus guest): a pause, Z001, a pause, the
 * course's name (clip (cup - 1) * 2 + long round), then the course line of
 * the Grand Prix or versus intro. */
void VoiceIntro_PushRaceStart(void) {
    if (g_gameMode == GAMEMODE_VS && SyncSlot_GetHostSend() == 0) {
        return;
    }
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    VoiceQueue_Push(VOICE_MUON_08, VOICE_PRIORITY_ANY_TIME, 0, 0);
    VoiceQueue_Push(VOICE_LIVE_Z001, VOICE_PRIORITY_ANY_TIME, 0, 0);
    VoiceQueue_Push(VOICE_MUON_08, VOICE_PRIORITY_ANY_TIME, 0, 0);
    VoiceQueue_Push(longRound + (cup - 1) * 2, VOICE_PRIORITY_ANY_TIME, 0, 1);
    if (g_gameMode == GAMEMODE_GP) {
        RaceVoice_PushGpCourseIntro();
    }
    if (g_gameMode == GAMEMODE_VS) {
        RaceVoice_PushVsCourseIntro();
    }
}

/* The announcer's line on the course at a GP race start (the PC cup by
 * round). */
void RaceVoice_PushGpCourseIntro(void) {
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int variant = g_courseVariantIdx;
    int voice;
    if (cup == CUP_MR) {
        VoiceQueue_Push(VOICE_LIVE_B01 + longRound * 3 + variant, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_DK) {
        VoiceQueue_Push(VOICE_LIVE_B07 + longRound * 3 + variant, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_WC) {
        VoiceQueue_Push(VOICE_LIVE_B13 + longRound * 3 + variant, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_PC) {
        switch (g_roundIndex) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_B19, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_B21, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_B19, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_B21, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 4:
            VoiceQueue_Push(VOICE_LIVE_B19, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 5:
            VoiceQueue_Push(VOICE_LIVE_B21, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 6:
            VoiceQueue_Push(VOICE_LIVE_B20, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 7:
            VoiceQueue_Push(VOICE_LIVE_B22, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        }
    }
    if (cup == CUP_KP) {
        switch (g_roundIndex) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_B23, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_B25, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_B24, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_B26, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 4:
            VoiceQueue_Push(VOICE_LIVE_B24, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 5:
            VoiceQueue_Push(VOICE_LIVE_B26, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 6:
            VoiceQueue_Push(VOICE_LIVE_B24, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 7:
            VoiceQueue_Push(VOICE_LIVE_B26, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        }
    }
    if (cup == CUP_RB) {
        switch (g_roundIndex) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_B27, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_B29, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_B28, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_B30, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 4:
            VoiceQueue_Push(VOICE_LIVE_B27, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 5:
            VoiceQueue_Push(VOICE_LIVE_B29, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 6:
            VoiceQueue_Push(VOICE_LIVE_B28, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 7:
            VoiceQueue_Push(VOICE_LIVE_B30, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        }
    }
    if (cup == CUP_YI) {
        switch (g_roundIndex) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_B31, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_B32, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_B35, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_B36, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 4:
            VoiceQueue_Push(VOICE_LIVE_B31, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 5:
            VoiceQueue_Push(VOICE_LIVE_B32, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 6:
            VoiceQueue_Push(VOICE_LIVE_B35, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 7:
            VoiceQueue_Push(VOICE_LIVE_B36, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        }
    }
    if (cup == CUP_DN) {
        switch (g_roundIndex) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_B33, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_B34, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_B37, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_B38, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 4:
            VoiceQueue_Push(VOICE_LIVE_B33, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 5:
            VoiceQueue_Push(VOICE_LIVE_B34, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 6:
            VoiceQueue_Push(VOICE_LIVE_B37, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        case 7:
            VoiceQueue_Push(VOICE_LIVE_B38, VOICE_PRIORITY_ANY_TIME, 0, 1);
            break;
        }
    }
    voice = Voice_LookupCharacterLine(GetKartSlotCharId(g_kartStartSlot), -1, 0);
    if (g_raceRewardItem <= 0) {
        unsigned int pick = g_voiceTickCounter % 3;
        if (pick == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z015, VOICE_PRIORITY_INTRO, 0, 0);
        } else if (pick == 1) {
            VoiceQueue_Push(VOICE_LIVE_X003, VOICE_PRIORITY_INTRO, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z009, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(voice, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(VOICE_LIVE_X007, VOICE_PRIORITY_INTRO, 0, 0);
        }
    } else {
        switch (g_voiceTickCounter % 4) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_Z009, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(voice, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(VOICE_LIVE_X007, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_Z011, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(voice, VOICE_PRIORITY_INTRO, 0, 0);
            VoiceQueue_Push(VOICE_LIVE_X008, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_X005, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        default:
            VoiceQueue_Push(VOICE_LIVE_X003, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        }
    }
}

/* The same for a versus race, the course line picked by
 * g_courseVariantIdx. */
void RaceVoice_PushVsCourseIntro(void) {
    int cup = g_cupId;
    int longRound = g_longRoundFlag;
    int variant = g_courseVariantIdx;
    if (cup == CUP_MR) {
        VoiceQueue_Push(VOICE_LIVE_B01 + longRound * 3 + variant % 3, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_DK) {
        VoiceQueue_Push(VOICE_LIVE_B07 + longRound * 3 + variant % 3, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_WC) {
        VoiceQueue_Push(VOICE_LIVE_B13 + longRound * 3 + variant % 3, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_PC) {
        VoiceQueue_Push(VOICE_LIVE_B19 + longRound * 2 + variant % 2, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_KP) {
        VoiceQueue_Push(VOICE_LIVE_B23 + longRound * 2 + variant % 2, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_RB) {
        int voice = CourseVoiceId(VOICE_LIVE_B28, longRound);
        VoiceQueue_Push(voice, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_YI) {
        int voice = CourseVoiceId(VOICE_LIVE_B31, longRound);
        VoiceQueue_Push(voice, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    if (cup == CUP_DN) {
        int voice = CourseVoiceId(VOICE_LIVE_B33, longRound);
        VoiceQueue_Push(voice, VOICE_PRIORITY_ANY_TIME, 0, 1);
    }
    int participants = 0;
    for (int i = 0; i < 8; i++) {
        if (g_raceEntryArray[i].participant) {
            participants++;
        }
    }
    if (participants != 4) {
        if (g_voiceTickCounter % 2 == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z002, VOICE_PRIORITY_INTRO, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_X001, VOICE_PRIORITY_INTRO, 0, 0);
        }
    }
    for (int i = 0; i < 8; i++) {
        if (g_raceEntryArray[i].participant) {
            VoiceQueue_Push(
                Voice_LookupCharacterLine(g_raceEntryArray[i].character, g_raceEntryArray[i].id, 0), VOICE_PRIORITY_INTRO, 0, 0);
        }
    }
    if (participants == 4) {
        if (g_voiceTickCounter % 2 == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z003, VOICE_PRIORITY_INTRO, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_X002, VOICE_PRIORITY_INTRO, 0, 0);
        }
    }
    if (g_raceRewardItem <= 0) {
        if (g_voiceTickCounter % 2 == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z015, VOICE_PRIORITY_INTRO, 0, 0);
        } else {
            VoiceQueue_Push(VOICE_LIVE_X003, VOICE_PRIORITY_INTRO, 0, 0);
        }
    } else {
        switch (g_voiceTickCounter % 5) {
        case 0:
            VoiceQueue_Push(VOICE_LIVE_X004, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        case 1:
            VoiceQueue_Push(VOICE_LIVE_X005, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        case 2:
            VoiceQueue_Push(VOICE_LIVE_X006, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        case 3:
            VoiceQueue_Push(VOICE_LIVE_X003, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        default:
            VoiceQueue_Push(VOICE_LIVE_Z015, VOICE_PRIORITY_INTRO, 0, 0);
            break;
        }
    }
}

/* Once the leader, with g_goalTriggerCheckpoint laps left, crosses the
 * course's goal call line (g_voiceGoalTriggerLines by class, cup, long and
 * reverse round), starts
 * the goal fanfare call, picked by the top player's rank and lead. 1 from
 * then on. */
unsigned char RaceVoice_CheckGoalTrigger(void) {
    signed char rank;
    if (g_voiceGoalTriggered) {
        return 1;
    }
    if (g_voiceLeaderLapsLeft != g_goalTriggerCheckpoint) {
        return 0;
    }
    if (!RaceVoice_EntryCrossedSegment(
            &(&g_voiceGoalTriggerLines[g_ccClass * 128])[(g_cupId - 1) * 16 + g_longRoundFlag * 8 +
                                                         g_reverseRoundFlag * 4],
            &g_raceEntryArray[g_voiceLeaderEntry])) {
        return 0;
    }
    g_voiceGoalTriggered = 1;
    g_currentVoiceSubId = -1;
    g_goalFanfareVariant = 0;
    g_goalFanfarePhase = 0;
    g_goalFanfarePlayerIndex = g_voiceTopParticipantEntry;
    g_goalTriggerPlayerIndex = g_voiceLeaderEntry;
    g_goalFanfarePlayerId = g_raceEntryArray[g_voiceTopParticipantEntry].rank;
    {
        OSTime time = OSGetTime();
        g_goalFanfarePhaseTime = time;
    }
    {
        OSTime time = OSGetTime();
        g_goalCloseCallTime = time;
    }
    for (int rankIndex = 0; rankIndex < 8; rankIndex++) {
        g_voiceRankEntries[rankIndex] = RaceVoice_FindEntryByPlayer(rankIndex);
    }
    rank = g_raceEntryArray[g_voiceTopParticipantEntry].rank;
    switch (rank) {
    case 0: {
        int secondDistance = g_voiceRankEntries[1]->distance;
        if (secondDistance >= 7) {
            {
                unsigned int variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z158, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                  g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                        VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z159, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                  g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                        VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z160, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z161, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                  g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                        VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z160, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z162, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            }
        } else {
            if (secondDistance + g_voiceRankEntries[2]->distance + g_voiceRankEntries[3]->distance <= 2) {
                if ((g_voiceTickCounter & 1) == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z163, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z164, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z163, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z169, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            } else if (secondDistance <= 0 || secondDistance + g_voiceRankEntries[2]->distance <= 0) {
                VoiceQueue_Push(VOICE_LIVE_Z166, VOICE_PRIORITY_ANY_TIME, 0, 1);
                {
                    unsigned int variant = g_voiceTickCounter % 3;
                    if (variant == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z167, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    } else if (variant == 1) {
                        VoiceQueue_Push(VOICE_LIVE_Z168, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z169, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z168, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z170, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    }
                }
            } else if (secondDistance < 3) {
                VoiceQueue_Push(VOICE_LIVE_Z158, VOICE_PRIORITY_ANY_TIME, 0, 1);
                {
                    unsigned int variant = g_voiceTickCounter % 3;
                    if (variant == 0) {
                        VoiceQueue_Push(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z171, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    } else if (variant == 1) {
                        VoiceQueue_Push(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z172, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    } else {
                        VoiceQueue_Push(Voice_LookupCharacterLine((g_voiceRankEntries[1])->character,
                                                                  (g_voiceRankEntries[1])->id, 1),
                                        VOICE_PRIORITY_ANY_TIME, 0, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z173, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    }
                }
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z158, VOICE_PRIORITY_ANY_TIME, 0, 1);
            }
        }
        break;
    }
    case 1:
    case 2:
    case 3: {
        if (g_voiceRankEntries[1]->distance + g_voiceRankEntries[2]->distance +
                g_voiceRankEntries[3]->distance <=
            2) {
            if ((g_voiceTickCounter & 1) == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z163, VOICE_PRIORITY_ANY_TIME, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z164, VOICE_PRIORITY_ANY_TIME, 0, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z163, VOICE_PRIORITY_ANY_TIME, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z169, VOICE_PRIORITY_ANY_TIME, 0, 1);
            }
            break;
        }
        if (rank != 3 && (g_voiceRankEntries[1]->distance <= 0 ||
                          g_voiceRankEntries[1]->distance + g_voiceRankEntries[2]->distance <= 0)) {
            VoiceQueue_Push(VOICE_LIVE_Z166, VOICE_PRIORITY_ANY_TIME, 0, 1);
            {
                unsigned int variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z167, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z168, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z169, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z168, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z170, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            }
            break;
        }
    }
    default: {
        int diff = g_raceRankingPathObject->CompareKartProgress(
            g_voiceRankEntries[0]->kart->GetParticipantIndex(),
            g_raceEntryArray[g_voiceTopParticipantEntry].kart->GetParticipantIndex());
        if (diff < 3) {
            VoiceQueue_Push(VOICE_LIVE_Z158, VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            {
                unsigned int variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z174, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z175, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z176, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            }
        } else if (diff >= 3) {
            VoiceQueue_Push(VOICE_LIVE_Z177, VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            {
                unsigned int variant = g_voiceTickCounter % 3;
                if (variant == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z178, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (variant == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z179, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z180, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            }
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z177, VOICE_PRIORITY_ANY_TIME, 0, 1);
        }
        break;
    }
    }
    return 0;
}

/* For 10 s after a super star (RaceVoice_OnSuperStarUse) the announcer
 * follows the star kart: its driver's name and the first line that fits,
 * its item hit a kart (Z221), it was hit (Z222), a homing item locks on
 * it (Z223, at most every 6 s), an item was blocked by it (Z224), its
 * last item was not the star (Z225), it has a rival set (Z226), else every
 * 7 s one of Z227-Z229. Lines are queued only while less than 3 s of voice
 * waits. Returns 0 when no star kart is followed (or its 10 s are up). */
unsigned char VoiceEvent_PushRace(void) {
    if (g_currentRaceEventPlayer == -1) {
        return 0;
    }
    OSTime now = OSGetTime();
    if ((float)(OSTicksToMilliseconds(now - g_raceEventStartTime)) / 1000.0f >= 10.0f) {
        g_currentRaceEventPlayer = -1;
        return 0;
    }
    if (g_raceEntryArray[g_currentRaceEventPlayer].state == RACEVOICE_HIT) {
        if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                                      g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z221, VOICE_PRIORITY_ANY_TIME, 0, 1);
        }
        g_lastRaceEventVoiceTime = now;
        return 1;
    }
    if (g_raceEntryArray[g_currentRaceEventPlayer].state == RACEVOICE_HIT_BY) {
        if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                                      g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z222, VOICE_PRIORITY_ANY_TIME, 0, 1);
        }
        g_lastRaceEventVoiceTime = now;
        return 1;
    }
    for (int i = 0; i < 8; i++) {
        if (g_raceEntryArray[i].homingTarget == g_currentRaceEventPlayer) {
            if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
                if ((float)(OSTicksToMilliseconds(now - g_raceEventRepeatTime)) / 1000.0f >= 6.0f) {
                    VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                                  g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                        VOICE_PRIORITY_ANY_TIME, 0, 1);
                    VoiceQueue_Push(VOICE_LIVE_Z223, VOICE_PRIORITY_ANY_TIME, 0, 1);
                    g_raceEventRepeatTime = now;
                }
            }
            g_lastRaceEventVoiceTime = now;
            return 1;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (g_raceEntryArray[i].state == RACEVOICE_BLOCKED &&
            g_raceEntryArray[i].driver ==
                g_raceEntryArray[g_currentRaceEventPlayer].kart) {
            if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                              g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                    VOICE_PRIORITY_ANY_TIME, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z224, VOICE_PRIORITY_ANY_TIME, 0, 1);
            }
            g_lastRaceEventVoiceTime = now;
            return 1;
        }
    }
    if (g_raceEntryArray[g_currentRaceEventPlayer].present &&
        g_raceEntryArray[g_currentRaceEventPlayer].lastItem != ITEM_SUPER_STAR) {
        if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                                      g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z225, VOICE_PRIORITY_ANY_TIME, 0, 1);
        }
        g_lastRaceEventVoiceTime = now;
        return 1;
    }
    if (g_raceEntryArray[g_currentRaceEventPlayer].rival && !RaceEvent_Queued(VOICE_LIVE_Z226)) {
        if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                                      g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                            VOICE_PRIORITY_ANY_TIME, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z226, VOICE_PRIORITY_ANY_TIME, 0, 1);
        }
        g_lastRaceEventVoiceTime = now;
        return 1;
    }
    if ((float)(OSTicksToMilliseconds(now - g_lastRaceEventVoiceTime)) / 1000.0f >= 7.0f) {
        if (!RaceEvent_Queued(VOICE_LIVE_Z227) && !RaceEvent_Queued(VOICE_LIVE_Z228) && !RaceEvent_Queued(VOICE_LIVE_Z229)) {
            if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_currentRaceEventPlayer].character,
                                              g_raceEntryArray[g_currentRaceEventPlayer].id, 1),
                    VOICE_PRIORITY_ANY_TIME, 0, 1);
                if (g_voiceTickCounter % 3 == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z227, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (g_voiceTickCounter % 3 == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z228, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z229, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
            }
        }
        g_lastRaceEventVoiceTime = now;
    }
    return 1;
}

/* The call one second after the start, by each kart's boost level then
 * (4 = the best start). Grand Prix: the player's driver and Z016-Z018 at
 * level 4, else the driver and Z019 or Z020, or Z021 alone. Versus: one or
 * two karts at level 4 get their drivers and Z016-Z018; with four karts,
 * three at level 4 get the other's driver and Z022 and all four get Z023;
 * anything else gets Z021. Once a race. */
void RaceVoice_TickOpeningCall(void) {
    OSTime now = OSGetTime();
    int count;
    if (!g_voiceOpeningCallDone) {
        if (!IsRaceStarted()) {
            g_voiceOpeningTime = now;
        } else {
            if ((float)(OSTicksToMilliseconds(now - g_voiceOpeningTime)) / 1000.0f < 1.0f) {
                return;
            }
            if (g_gameMode == GAMEMODE_GP) {
                if (g_raceEntryArray[g_voiceTopParticipantEntry].car->GetBoostLevel() == SPEEDCLASS_ROCKET_START) {
                    VoiceQueue_Push(SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character),
                                    VOICE_PRIORITY_INTRO, 0, 0);
                    switch (g_voiceTickCounter % 3) {
                    case 0:
                        VoiceQueue_Push(VOICE_LIVE_Z016, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    case 1:
                        VoiceQueue_Push(VOICE_LIVE_Z017, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    default:
                        VoiceQueue_Push(VOICE_LIVE_Z018, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    }
                    g_voiceOpeningCallDone = 1;
                } else {
                    switch (g_voiceTickCounter % 3) {
                    case 0:
                        VoiceQueue_Push(
                            SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character), VOICE_PRIORITY_INTRO, 0, 0);
                        VoiceQueue_Push(VOICE_LIVE_Z019, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    case 1:
                        VoiceQueue_Push(
                            SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character), VOICE_PRIORITY_INTRO, 0, 0);
                        VoiceQueue_Push(VOICE_LIVE_Z020, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    default:
                        VoiceQueue_Push(VOICE_LIVE_Z021, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    }
                    g_voiceOpeningCallDone = 1;
                }
            } else if (g_gameMode == GAMEMODE_VS) {
                count = 0;
                int boosted = 0;
                for (int i = 0; i < 8; i++) {
                    if (g_raceEntryArray[i].participant) {
                        count++;
                        if (g_raceEntryArray[i].car->GetBoostLevel() == SPEEDCLASS_ROCKET_START) {
                            boosted++;
                        }
                    }
                }
                if (boosted == 1 || boosted == 2) {
                    for (int i = 0; i < 8; i++) {
                        if (g_raceEntryArray[i].participant &&
                            g_raceEntryArray[i].car->GetBoostLevel() == SPEEDCLASS_ROCKET_START) {
                            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].character,
                                                                      g_raceEntryArray[i].id, 1),
                                            VOICE_PRIORITY_INTRO, 0, 0);
                        }
                    }
                    switch (g_voiceTickCounter % 3) {
                    case 0:
                        VoiceQueue_Push(VOICE_LIVE_Z016, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    case 1:
                        VoiceQueue_Push(VOICE_LIVE_Z017, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    default:
                        VoiceQueue_Push(VOICE_LIVE_Z018, VOICE_PRIORITY_INTRO, 0, 0);
                        break;
                    }
                } else if (count == 4 && boosted == 3) {
                    for (int i = 0; i < 8; i++) {
                        if (g_raceEntryArray[i].participant &&
                            g_raceEntryArray[i].car->GetBoostLevel() != SPEEDCLASS_ROCKET_START) {
                            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].character,
                                                                      g_raceEntryArray[i].id, 1),
                                            VOICE_PRIORITY_INTRO, 0, 0);
                        }
                    }
                    VoiceQueue_Push(VOICE_LIVE_Z022, VOICE_PRIORITY_INTRO, 0, 0);
                } else if (count == 4 && boosted == 4) {
                    VoiceQueue_Push(VOICE_LIVE_Z023, VOICE_PRIORITY_INTRO, 0, 0);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z021, VOICE_PRIORITY_INTRO, 0, 0);
                }
                g_voiceOpeningCallDone = 1;
            }
        }
    }
}

/* The call when a kart first crosses the goal line after the start: its
 * driver and Z025 or Z026, or Z027 alone (not for a silent entry). Grand
 * Prix watches the player's kart; versus every active kart, so karts that
 * cross on the same frame each get a call. Once a race; g_voiceFirstLapCount
 * stays 0, so the count test only ends it when no kart is active. */
void RaceVoice_TickFirstLapCall(void) {

    if (!g_voiceFirstLapCallDone && IsRaceStarted()) {
        if (g_gameMode == GAMEMODE_GP) {
            if (RaceVoice_EntryCrossedSegment(GetGoalLine(), &g_raceEntryArray[g_voiceTopParticipantEntry])) {
                if (!g_raceEntryArray[g_voiceTopParticipantEntry].silent) {
                    switch (g_voiceTickCounter % 3) {
                    case 0:
                        VoiceQueue_Push(
                            SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character), VOICE_PRIORITY_FIRST_LAP, 0, 0);
                        VoiceQueue_Push(VOICE_LIVE_Z025, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                        break;
                    case 1:
                        VoiceQueue_Push(
                            SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character), VOICE_PRIORITY_FIRST_LAP, 0, 0);
                        VoiceQueue_Push(VOICE_LIVE_Z026, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                        break;
                    default:
                        VoiceQueue_Push(VOICE_LIVE_Z027, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                        break;
                    }
                }
                g_voiceFirstLapCallDone = 1;
            }
        } else {
            int count = 0;
            for (int i = 0; i < 8; i++) {
                if (g_raceEntryArray[i].active) {
                    count++;
                    if (RaceVoice_EntryCrossedSegment(GetGoalLine(), &g_raceEntryArray[i]) &&
                        !g_raceEntryArray[i].silent) {
                        switch (g_voiceTickCounter % 3) {
                        case 0:
                            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].character,
                                                                      g_raceEntryArray[i].id, 1),
                                            VOICE_PRIORITY_FIRST_LAP, 0, 0);
                            VoiceQueue_Push(VOICE_LIVE_Z025, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                            break;
                        case 1:
                            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].character,
                                                                      g_raceEntryArray[i].id, 1),
                                            VOICE_PRIORITY_FIRST_LAP, 0, 0);
                            VoiceQueue_Push(VOICE_LIVE_Z026, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                            break;
                        default:
                            VoiceQueue_Push(VOICE_LIVE_Z027, VOICE_PRIORITY_FIRST_LAP, 0, 0);
                            break;
                        }
                        g_voiceFirstLapCallDone = 1;
                        break;
                    }
                }
            }
            if (count == g_voiceFirstLapCount) {
                g_voiceFirstLapCallDone = 1;
            }
        }
    }
}

/* The final-lap call (VOICE_LIVE_Z028 and what follows), once per race when
 * the leader reaches g_voiceFinalLapCheckpoint: in a GP about the top
 * cabinet player's place, in a versus race about which of the leading karts
 * run close together and how far the leader is ahead. */
void RaceVoice_TickFinalLapCall(void) {
    RaceEntry *byRank[8];
    int first;
    int second;
    RaceEntry *entry;
    if (!g_voiceFinalLapPlayed && g_currentVoiceSubId == -1 && IsRaceStarted() &&
        g_voiceFinalLapCheckpoint != -1) {
        if (g_gameMode == GAMEMODE_GP) {
            if (g_voiceFinalLapCheckpoint == g_raceEntryArray[g_voiceLeaderEntry].lapsLeft) {
                VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                VoiceQueue_PushSimple(SelectCharacter(g_raceEntryArray[g_voiceTopParticipantEntry].character),
                                      VOICE_PRIORITY_RANKS);
                switch (g_raceEntryArray[g_voiceTopParticipantEntry].rank) {
                case 0:
                    entry = RaceVoice_FindEntryByPlayer(1);
                    if (entry) {
                        if (entry->distance <= 0) {
                            VoiceQueue_PushSimple(VOICE_LIVE_Z029, VOICE_PRIORITY_RANKS);
                        } else if (entry->distance >= 7) {
                            VoiceQueue_PushSimple(VOICE_LIVE_Z038, VOICE_PRIORITY_RANKS);
                        } else {
                            VoiceQueue_PushSimple(VOICE_LIVE_Z034, VOICE_PRIORITY_RANKS);
                        }
                    }
                    break;
                case 1:
                    if (g_raceEntryArray[g_voiceTopParticipantEntry].distance <= 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z029, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z072, VOICE_PRIORITY_RANKS);
                    }
                    break;
                default:
                    VoiceQueue_PushSimple(VOICE_LIVE_Z037, VOICE_PRIORITY_RANKS);
                    break;
                }
                g_voiceFinalLapPlayed = 1;
            }
        } else {
            for (int i = 0; i < 8; i++) {
                byRank[i] = RaceVoice_FindEntryByPlayer(i);
            }
            if (byRank[0]->lapsLeft == g_voiceFinalLapCheckpoint) {
                if (byRank[0]->active && byRank[1]->active && byRank[2]->active &&
                    byRank[1]->distance + byRank[2]->distance <= 0) {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[1]),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[2]),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(VOICE_LIVE_Z031, VOICE_PRIORITY_RANKS);
                    g_voiceFinalLapPlayed = 1;
                } else if (byRank[0]->active && byRank[1]->active && byRank[1]->distance <= 0) {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[1]),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(VOICE_LIVE_Z029, VOICE_PRIORITY_RANKS);
                    g_voiceFinalLapPlayed = 1;
                } else if (byRank[0]->active && byRank[1]->active && byRank[2]->active && byRank[3]->active &&
                           byRank[1]->distance + byRank[2]->distance + byRank[3]->distance < 2) {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z032, VOICE_PRIORITY_RANKS);
                    g_voiceFinalLapPlayed = 1;
                } else {
                    int gap = -1;
                    if (byRank[1]->active && byRank[2]->active) {
                        gap = byRank[2]->distance;
                        first = 1;
                        second = 2;
                    } else if (byRank[2]->active && byRank[3]->active) {
                        gap = byRank[3]->distance;
                        first = 2;
                        second = 3;
                    } else if (byRank[1]->active && byRank[3]->active) {
                        gap = byRank[2]->distance + byRank[3]->distance;
                        first = 1;
                        second = 3;
                    }
                    if (gap != -1 && gap <= 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            Voice_LookupCharacterLine(byRank[first]->character, byRank[first]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                        g_voiceFinalLapPlayed = 1;
                    } else if ((byRank[0]->active || byRank[1]->active) && byRank[1]->distance > 0 &&
                               byRank[1]->distance <= 3) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z056, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z058, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            ItemVoiceCharacterForEntry(byRank[1]), VOICE_PRIORITY_RANKS);
                        g_voiceFinalLapPlayed = 1;
                    } else if (byRank[0]->active && byRank[1]->distance >= 7) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z038, VOICE_PRIORITY_RANKS);
                        g_voiceFinalLapPlayed = 1;
                    } else if (byRank[0]->active) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z034, VOICE_PRIORITY_RANKS);
                        g_voiceFinalLapPlayed = 1;
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z028, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z035, VOICE_PRIORITY_RANKS);
                        g_voiceFinalLapPlayed = 1;
                    }
                }
            }
        }
    }
}

/* The two mid-race calls (g_voiceMidRaceIndex 0 and 1), each at the lap and,
 * where set, the line g_voiceMidRaceTriggers gives for the course; only
 * while the queue holds less than 3 s of speech. */
void RaceVoice_TickMidRaceCall(void) {
    RaceEntry *byRank[8];
    int first;
    int second;
    int j;
    int gap;
    RaceEntry *other;
    MidRaceTrigger *trigger;
    if (g_voiceMidRaceIndex < 2 && g_currentVoiceSubId == -1 && IsRaceStarted() && g_voiceLeaderEntry != -1 &&
        g_voiceMidRaceCheckpoint != -1) {
        if (g_gameMode == GAMEMODE_GP) {
            trigger = &g_voiceMidRaceTriggers[g_voiceMidRaceCheckpoint][g_voiceMidRaceIndex];
            if (trigger->lapsLeft == g_raceEntryArray[g_voiceLeaderEntry].lapsLeft &&
                (!trigger->useLine || RaceVoice_EntryCrossedSegment(
                                          (g_voiceMidRaceLines + ((g_cupId - 1) * 8 + g_longRoundFlag * 4)),
                                          &g_raceEntryArray[g_voiceLeaderEntry]))) {
                if (VoiceQueue_GetRemainingSeconds() < 3.0f) {
                    switch (g_raceEntryArray[g_voiceTopParticipantEntry].rank) {
                    case 0:
                        other = RaceVoice_FindEntryByPlayer(1);
                        if (other) {
                            if (other->distance >= 7) {
                                switch (g_voiceTickCounter % 3) {
                                case 0:
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z056, VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                        g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z057, VOICE_PRIORITY_RANKS);
                                    break;
                                case 1:
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z056, VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                        g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z058, VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(other->character, -1, 1), VOICE_PRIORITY_RANKS);
                                    break;
                                default:
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                        g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z034, VOICE_PRIORITY_RANKS);
                                    break;
                                }
                            } else {
                                gap = 1000;
                                if (RaceVoice_FindEntryByPlayer(1)) {
                                    gap = RaceVoice_FindEntryByPlayer(1)->distance;
                                }
                                if (RaceVoice_FindEntryByPlayer(2)) {
                                    gap += RaceVoice_FindEntryByPlayer(2)->distance;
                                }
                                if (gap <= 0) {
                                    switch (g_voiceTickCounter % 2) {
                                    case 0:
                                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                            g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(
                                            RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                                        break;
                                    default:
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z053, VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                            g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z046, VOICE_PRIORITY_RANKS);
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    case 1:
                    case 2:
                        other = RaceVoice_FindEntryByPlayer(
                            g_raceEntryArray[g_voiceTopParticipantEntry].rank + 1);
                        if (other) {
                            if (g_raceEntryArray[g_voiceTopParticipantEntry].distance >= 7 &&
                                other->distance >= 7) {
                                VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                    g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                if (g_voiceTickCounter % 2 == 0) {
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z054, VOICE_PRIORITY_RANKS);
                                } else {
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z055, VOICE_PRIORITY_RANKS);
                                }
                            } else {
                                gap = 1000;
                                if (RaceVoice_FindEntryByPlayer(1)) {
                                    gap = RaceVoice_FindEntryByPlayer(1)->distance;
                                }
                                if (RaceVoice_FindEntryByPlayer(2)) {
                                    gap += RaceVoice_FindEntryByPlayer(2)->distance;
                                }
                                if (gap <= 0) {
                                    switch (g_voiceTickCounter % 2) {
                                    case 0:
                                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                            g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(
                                            RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                                        break;
                                    default:
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z053, VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                            g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                        VoiceQueue_PushSimple(VOICE_LIVE_Z046, VOICE_PRIORITY_RANKS);
                                        break;
                                    }
                                }
                            }
                        }
                        break;
                    case 3:
                    case 4:
                        other = RaceVoice_FindEntryByPlayer(
                            g_raceEntryArray[g_voiceTopParticipantEntry].rank + 1);
                        if (other) {
                            if (g_raceEntryArray[g_voiceTopParticipantEntry].distance >= 7 &&
                                other->distance >= 7) {
                                VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                    g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                if (g_voiceTickCounter % 2 == 0) {
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z037, VOICE_PRIORITY_RANKS);
                                } else {
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z044, VOICE_PRIORITY_RANKS);
                                }
                            } else if (g_raceEntryArray[g_voiceTopParticipantEntry].distance <= 0 ||
                                       other->distance <= 0) {
                                switch (g_voiceTickCounter % 2) {
                                case 0:
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                        g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                                    break;
                                default:
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z052, VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                        g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                    VoiceQueue_PushSimple(VOICE_LIVE_Z046, VOICE_PRIORITY_RANKS);
                                    break;
                                }
                            }
                        }
                        break;
                    default:
                        if (g_raceEntryArray[g_voiceTopParticipantEntry].distance >= 7) {
                            VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                            VoiceQueue_PushSimple(RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                            if (g_voiceTickCounter % 2 == 0) {
                                VoiceQueue_PushSimple(VOICE_LIVE_Z040, VOICE_PRIORITY_RANKS);
                            } else {
                                VoiceQueue_PushSimple(VOICE_LIVE_Z039, VOICE_PRIORITY_RANKS);
                            }
                        } else if (g_raceEntryArray[g_voiceTopParticipantEntry].distance <= 0) {
                            switch (g_voiceTickCounter % 2) {
                            case 0:
                                VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                    g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(RankVoice(g_raceEntryArray[g_voiceTopParticipantEntry].rank), VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                                break;
                            default:
                                VoiceQueue_PushSimple(VOICE_LIVE_Z052, VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                    g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1), VOICE_PRIORITY_RANKS);
                                VoiceQueue_PushSimple(VOICE_LIVE_Z046, VOICE_PRIORITY_RANKS);
                                break;
                            }
                        }
                        break;
                    }
                }
                g_voiceMidRaceIndex++;
            }
        } else {
            trigger = &g_voiceMidRaceTriggers[g_voiceMidRaceCheckpoint][g_voiceMidRaceIndex];
            int count = 0;
            for (int i = 0; i < 8; i++) {
                byRank[i] = RaceVoice_FindEntryByPlayer(i);
                if (byRank[i] && byRank[i]->active) {
                    count++;
                }
            }
            if (trigger->lapsLeft != g_raceEntryArray[g_voiceLeaderEntry].lapsLeft) {
                return;
            }
            if (trigger->useLine && !RaceVoice_EntryCrossedSegment(
                                        (g_voiceMidRaceLines + ((g_cupId - 1) * 8 + g_longRoundFlag * 4)),
                                        &g_raceEntryArray[g_voiceLeaderEntry])) {
                return;
            }
            if (count == 2) {
                first = -1;
                second = -1;
                for (j = 0; j < 8; j++) {
                    if (byRank[j] && byRank[j]->active) {
                        if (first == -1) {
                            first = j;
                        } else {
                            second = j;
                        }
                    }
                }
                gap = g_raceRankingPathObject->CompareKartProgress(byRank[first]->kart->GetParticipantIndex(),
                                                                   byRank[second]->kart->GetParticipantIndex());
                if (gap >= 7) {
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z039, VOICE_PRIORITY_RANKS);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z040, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z041, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (gap <= 0) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[first]->character, byRank[first]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z042, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z043, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
            }
            if (count == 3) {
                int first = -1;
                int second = -1;
                int third = -1;
                for (int j = 0; j < 8; j++) {
                    if (byRank[j] && byRank[j]->active) {
                        if (first == -1) {
                            first = j;
                        } else if (second == -1) {
                            second = j;
                        } else {
                            third = j;
                        }
                    }
                }
                if (g_raceRankingPathObject->CompareKartProgress(byRank[first]->kart->GetParticipantIndex(),
                                                                 byRank[third]->kart->GetParticipantIndex()) <= 0) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[first]->character, byRank[first]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z030, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (g_raceRankingPathObject->CompareKartProgress(byRank[second]->kart->GetParticipantIndex(),
                                                                 byRank[third]->kart->GetParticipantIndex()) >= 7) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z039, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z040, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (g_raceRankingPathObject->CompareKartProgress(byRank[first]->kart->GetParticipantIndex(),
                                                                 byRank[second]->kart->GetParticipantIndex()) >= 7 &&
                    g_raceRankingPathObject->CompareKartProgress(byRank[second]->kart->GetParticipantIndex(),
                                                                 byRank[third]->kart->GetParticipantIndex()) <= 0) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z042, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (g_raceRankingPathObject->CompareKartProgress(byRank[first]->kart->GetParticipantIndex(),
                                                                 byRank[second]->kart->GetParticipantIndex()) >= 7 &&
                    g_raceRankingPathObject->CompareKartProgress(byRank[second]->kart->GetParticipantIndex(),
                                                                 byRank[third]->kart->GetParticipantIndex()) >= 7) {
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z037, VOICE_PRIORITY_RANKS);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z044, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z041, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
            }
            if (count == 4) {
                if (byRank[1]->distance + byRank[2]->distance + byRank[3]->distance <= 0) {
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z045, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z046, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z047, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z048, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (byRank[3]->distance <= 0) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z039, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z040, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (byRank[2]->distance >= 7 && byRank[3]->distance <= 0) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[2]->character, byRank[2]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z049, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z050, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (byRank[1]->distance >= 7 && byRank[2]->distance <= 0 && byRank[3]->distance >= 7) {
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[1]->character, byRank[1]->id, 1), VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[2]->character, byRank[2]->id, 1), VOICE_PRIORITY_RANKS);
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z042, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z033, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
                if (byRank[1]->distance >= 7 && byRank[2]->distance > 0 && byRank[3]->distance >= 7) {
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z037, VOICE_PRIORITY_RANKS);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[3]->character, byRank[3]->id, 1), VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z044, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z041, VOICE_PRIORITY_RANKS);
                    }
                    g_voiceMidRaceIndex++;
                    return;
                }
            }
            g_voiceMidRaceIndex++;
        }
    }
}

/* The call once the leader has g_goalTriggerCheckpoint laps left, made once
 * (g_raceAnnouncerDone): who leads and by how much. Returns 1 once it has
 * been made, else 0. */
unsigned char RaceVoice_TickLeaderCall(void) {
    RaceEntry *byRank[8];
    int second;
    int third;
    int gap;
    RaceEntry *other;

    if (g_raceAnnouncerDone) {
        return 1;
    }
    if (g_currentVoiceSubId != -1) {
        return 0;
    }
    if (!IsRaceStarted()) {
        return 0;
    }
    if (g_voiceLeaderEntry == -1) {
        return 0;
    }
    int mode = g_gameMode;
    if (mode == 0) {
        if (g_voiceLeaderLapsLeft != g_goalTriggerCheckpoint) {
            return 0;
        }
        float remaining = VoiceQueue_GetRemainingSeconds();
        if (remaining < 3.0f) {
            switch (g_raceEntryArray[g_voiceTopParticipantEntry].rank) {
            case 0:
                other = RaceVoice_FindEntryByPlayer(1);
                if (other) {
                    if (other->distance >= 7) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      -1, 1),
                            VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z068, VOICE_PRIORITY_RANKS);
                    } else if (other->distance <= 0) {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z060, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      -1, 1),
                            VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z071, VOICE_PRIORITY_RANKS);
                    } else {
                        VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(
                            Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      -1, 1),
                            VOICE_PRIORITY_RANKS);
                        VoiceQueue_PushSimple(VOICE_LIVE_Z069, VOICE_PRIORITY_RANKS);
                    }
                } else {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(Voice_LookupCharacterLine(
                                              g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1),
                                          VOICE_PRIORITY_RANKS);
                    VoiceQueue_PushSimple(VOICE_LIVE_Z069, VOICE_PRIORITY_RANKS);
                }
                break;
            case 1:
                VoiceQueue_PushSimple(VOICE_LIVE_Z060, VOICE_PRIORITY_RANKS);
                VoiceQueue_PushSimple(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1),
                    VOICE_PRIORITY_RANKS);
                if (g_raceEntryArray[g_voiceTopParticipantEntry].distance <= 0) {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z071, VOICE_PRIORITY_RANKS);
                } else {
                    VoiceQueue_PushSimple(VOICE_LIVE_Z072, VOICE_PRIORITY_RANKS);
                }
                break;
            default:
                VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
                VoiceQueue_PushSimple(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character, -1, 1),
                    VOICE_PRIORITY_RANKS);
                VoiceQueue_PushSimple(VOICE_LIVE_Z073, VOICE_PRIORITY_RANKS);
                break;
            }
        }
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if (g_voiceLeaderLapsLeft != g_goalTriggerCheckpoint) {
        return 0;
    }
    for (int i = 0; i < 8; i++) {
        byRank[i] = RaceVoice_FindEntryByPlayer(i);
    }
    if (byRank[0]->active && byRank[1]->active && byRank[2]->active &&
        byRank[1]->distance + byRank[2]->distance <= 0) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z063, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if (byRank[0]->active && byRank[1]->active && byRank[1]->distance <= 0) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z060, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[1]), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z061, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if (byRank[0]->active && byRank[1]->active && byRank[2]->active && byRank[3]->active &&
        (byRank[1]->distance + byRank[2]->distance) + byRank[3]->distance < 2) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z064, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z065, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    gap = -1;
    if (byRank[1]->active && byRank[2]->active) {
        gap = byRank[2]->distance;
        second = 1;
        third = 2;
    } else if (byRank[2]->active && byRank[3]->active) {
        gap = byRank[3]->distance;
        second = 2;
        third = 3;
    } else if (byRank[1]->active && byRank[3]->active) {
        gap = byRank[2]->distance + byRank[3]->distance;
        second = 1;
        third = 3;
    }
    if (gap != -1 && gap <= 0) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z060, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[second]->character, byRank[second]->id, 1), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(Voice_LookupCharacterLine(byRank[third]->character, byRank[third]->id, 1), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z067, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if ((byRank[0]->active || byRank[1]->active) && byRank[1]->distance > 0 && byRank[1]->distance <= 3) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z060, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z056, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z058, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[1]), VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if (byRank[0]->active && byRank[1]->distance >= 7) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z068, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    if (byRank[0]->active) {
        VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(ItemVoiceCharacterForEntry(byRank[0]), VOICE_PRIORITY_RANKS);
        VoiceQueue_PushSimple(VOICE_LIVE_Z069, VOICE_PRIORITY_RANKS);
        g_raceAnnouncerDone = 1;
        return 0;
    }
    VoiceQueue_PushSimple(VOICE_LIVE_Z062, VOICE_PRIORITY_RANKS);
    VoiceQueue_PushSimple(VOICE_LIVE_Z070, VOICE_PRIORITY_RANKS);
    g_raceAnnouncerDone = 1;
    return 0;
}

/* The dimension bomb countdown (g_voiceSpeaker): when the bomb has 280 to
 * 300 frames left, Z105, and the count goes on in g_goalFanfareVariant
 * (borrowed as the frame counter); at 180 frames Z106; at 0 the stuck
 * kart's driver and Z107, or Z085/Z086 when the bomb was shielded or the
 * kart is in a warp zone. No bomb, or one with more than 300 frames left,
 * clears the call. */
void RaceVoice_TickCountdownCall(void) {
    if ((g_currentVoiceSubId == -1 || g_currentVoiceSubId == 2) && IsRaceStarted()) {
        if (VoiceQueue_CanPush(VOICE_PRIORITY_COUNTDOWN, 0)) {
            if (g_voiceSpeaker.bombTimer == -1 || g_voiceSpeaker.bombTimer > 300) {
                if (g_voiceCallState == VOICECALL_COUNTDOWN) {
                    g_voiceCallState = VOICECALL_NONE;
                }
                g_currentVoiceSubId = -1;
            } else if (g_currentVoiceSubId != 2) {
                if (g_voiceSpeaker.bombTimer >= 280 && g_voiceSpeaker.bombTimer <= 300) {
                    if (VoiceQueue_Push(VOICE_LIVE_Z105, VOICE_PRIORITY_COUNTDOWN, 1, 1)) {
                        g_voiceCallState = VOICECALL_COUNTDOWN;
                        g_currentVoiceSubId = 2;
                        g_goalFanfareVariant = g_voiceSpeaker.bombTimer;
                    }
                }
            } else {
                g_goalFanfareVariant--;
                if (g_goalFanfareVariant == 180) {
                    VoiceQueue_Push(VOICE_LIVE_Z106, VOICE_PRIORITY_COUNTDOWN, 1, 1);
                }
                if (g_goalFanfareVariant == 0) {
                    if (VoiceQueue_Push(Voice_LookupCharacterLine(g_voiceSpeaker.kart->chara,
                                                                  g_voiceSpeaker.kart->slot, 1),
                                        VOICE_PRIORITY_COUNTDOWN, 1, 1)) {
                        unsigned char available = 1;
                        if (g_voiceSpeaker.shielded) {
                            available = 0;
                        }
                        if (g_raceEntryArray[g_voiceSpeaker.kart->GetRaceSlot()].car &&
                            g_raceEntryArray[g_voiceSpeaker.kart->GetRaceSlot()].car->IsInWarpZone()) {
                            available = 0;
                        }
                        if (available) {
                            VoiceQueue_Push(VOICE_LIVE_Z107, VOICE_PRIORITY_COUNTDOWN, 1, 0);
                        } else if (g_voiceTickCounter % 2 == 0) {
                            VoiceQueue_Push(VOICE_LIVE_Z085, VOICE_PRIORITY_COUNTDOWN, 1, 1);
                        } else {
                            VoiceQueue_Push(VOICE_LIVE_Z086, VOICE_PRIORITY_COUNTDOWN, 1, 1);
                        }
                    }
                    g_voiceCallState = VOICECALL_NONE;
                    g_currentVoiceSubId = -1;
                }
            }
        }
    }
}

/* The reaction calls, by priority: VOICE_PRIORITY_BLOCKED names the karts
 * whose item was blocked (RACEVOICE_BLOCKED); VOICE_PRIORITY_RIVALS, at most
 * every 3 s, the rivals running close to the top cabinet player; then the calls
 * from VOICE_PRIORITY_COURSE_POINT to VOICE_PRIORITY_FILLER. */
void RaceVoice_TickReactionCalls(void) {
    OSTime now = OSGetTime();
    unsigned char pushed;
    RaceEntry *entry;
    RaceEntry *first;
    float timer;
    VoiceList3 backCur;
    if (!RaceVoice_Queued(VOICE_PRIORITY_BLOCKED)) {
        pushed = 0;
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].state == RACEVOICE_BLOCKED) {
                if (VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].driver->GetChara(),
                                                              g_raceEntryArray[i].driver->GetSlot(), 1),
                                    VOICE_PRIORITY_BLOCKED, 0, 1)) {
                    pushed = 1;
                }
            }
        }
        if (pushed) {
            if (g_voiceTickCounter % 2 == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z085, VOICE_PRIORITY_BLOCKED, 0, 0);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z086, VOICE_PRIORITY_BLOCKED, 0, 0);
            }
            return;
        }
    }
    if (!VoiceQueue_CanPush(VOICE_PRIORITY_RIVALS, 0)) {
        return;
    }
    if (((float)(OSTicksToMilliseconds(now - (g_voiceTickTime))) / 1000.0f) >= 3.0f) {
        int count = 0;
        {
            for (int i = 0; i < 8; i++) {
                if (g_raceEntryArray[i].rival != 0 &&
                    (g_voiceTopParticipantEntry == i ||
                     g_voiceTopParticipantEntry == g_raceEntryArray[i].rival->raceSlot)) {
                    g_voiceRivalNearFlags[i] = 1;
                    count = 1;
                }
            }
        }
        if (((float)(OSTicksToMilliseconds(now - (g_voiceRivalNearWindowStart))) / 1000.0f) <= 3.0f) {
            if (count) {
                g_voiceRivalNearCount++;
            }
        } else {
            g_voiceRivalNearWindowStart = now;
            g_voiceRivalNearCount = 0;
            {
                for (int i = 0; i < 8; i++) {
                    g_voiceRivalNearFlags[i] = 0;
                }
            }
        }
        if (g_voiceRivalNearCount >= 4) {
            count = 0;
            {
                for (int i = 0; i < 8; i++) {
                    if (g_voiceRivalNearFlags[i]) {
                        count++;
                    }
                }
            }
            if (count != 0 && !RaceVoice_Queued(VOICE_PRIORITY_RIVALS)) {
                if (g_voiceTickCounter % 5 == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z128, VOICE_PRIORITY_RIVALS, 1, 1);
                } else if (g_voiceTickCounter % 5 == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z129, VOICE_PRIORITY_RIVALS, 1, 1);
                } else if (g_voiceTickCounter % 5 == 2) {
                    VoiceQueue_Push(VOICE_LIVE_Z130, VOICE_PRIORITY_RIVALS, 1, 1);
                } else if (g_voiceTickCounter % 5 == 3) {
                    VoiceQueue_Push(VOICE_LIVE_Z131, VOICE_PRIORITY_RIVALS, 1, 1);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z132, VOICE_PRIORITY_RIVALS, 1, 1);
                }
                switch (count) {
                case 3:
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z136, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_Push(VOICE_LIVE_Z137, VOICE_PRIORITY_RIVALS, 1, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z134, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z138, VOICE_PRIORITY_RIVALS, 1, 1);
                        VoiceQueue_Push(VOICE_LIVE_Z135, VOICE_PRIORITY_RIVALS, 1, 1);
                    }
                    break;
                case 4:
                case 5:
                case 6:
                    if (g_voiceTickCounter % 3 == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z139, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else if (g_voiceTickCounter % 3 == 1) {
                        VoiceQueue_Push(VOICE_LIVE_Z140, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z141, VOICE_PRIORITY_RIVALS, 1, 1);
                    }
                    break;
                default: {
                    int i;
                    for (i = 0; i < 8; i++) {
                        if (g_voiceRivalNearFlags[i]) {
                            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[i].character,
                                                                      g_raceEntryArray[i].id, 1),
                                            VOICE_PRIORITY_RIVALS, 1, 1);
                        }
                    }
                }
                    if (g_voiceTickCounter % 4 == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z133, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else if (g_voiceTickCounter % 4 == 1) {
                        VoiceQueue_Push(VOICE_LIVE_Z134, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else if (g_voiceTickCounter % 4 == 2) {
                        VoiceQueue_Push(VOICE_LIVE_Z135, VOICE_PRIORITY_RIVALS, 1, 1);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z042, VOICE_PRIORITY_RIVALS, 1, 1);
                    }
                    break;
                }
            }
            {
                int i;
                for (i = 0; i < 8; i++) {
                    g_voiceRivalNearFlags[i] = 0;
                }
            }
            g_voiceRivalNearWindowStart = now;
            g_voiceRivalNearCount++;
        }
    }
    if (!VoiceQueue_CanPush(VOICE_PRIORITY_COURSE_POINT, 0)) {
        return;
    }
    if (!g_voiceLeaderGoalCalled) {
        entry = RaceVoice_FindEntryByPlayer(1);
        if (entry->participant && RaceVoice_EntryCrossedSegment(GetGoalLine(), entry)) {
            g_voiceLeaderGoalCalled = 1;
            if (!entry->silent &&
                VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_COURSE_POINT, 0, 1)) {
                VoiceQueue_Push(VOICE_LIVE_Z142, VOICE_PRIORITY_COURSE_POINT, 0, 0);
                return;
            }
        }
    }
    if (g_voiceCupLongRoundTable != 0 && !g_raceEntryArray[g_voiceTopParticipantEntry].car->IsInWarpZone()) {
        {
            int i;
            for (i = 0;; i++) {
                if (RaceVoice_EntryCrossedSegment(g_voiceCupLongRoundTable[i].line,
                                                  &g_raceEntryArray[g_voiceTopParticipantEntry]) &&
                    VoiceQueue_Push(
                        Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                  g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                        VOICE_PRIORITY_COURSE_POINT_NAME, 0, 1)) {
                    if (g_voiceTickCounter % 2 == 0) {
                        VoiceQueue_Push(VOICE_LIVE_Z143, VOICE_PRIORITY_COURSE_POINT, 0, 0);
                    } else {
                        VoiceQueue_Push(VOICE_LIVE_Z144, VOICE_PRIORITY_COURSE_POINT, 0, 0);
                    }
                    break;
                }
                if (g_voiceCupLongRoundTable[i].last == 1) {
                    break;
                }
            }
        }
    }
    pushed = 0;
    {
        int i;
        for (i = 0; i < 8; i++) {
            entry = &g_raceEntryArray[i];
            if (entry->overtaken) {
                if (!pushed) {
                    VoiceQueue_Push(VOICE_LIVE_Z087, VOICE_PRIORITY_OVERTAKEN, 0, 1);
                }
                VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_OVERTAKEN, 0, 0);
                pushed = 1;
                entry->overtaken = 0;
            }
        }
    }
    if (pushed) {
        VoiceQueue_Push(VOICE_LIVE_Z145, VOICE_PRIORITY_OVERTAKEN, 0, 0);
        return;
    }
    {
        int i;
        for (i = 0; i < 8; i++) {
            entry = &g_raceEntryArray[i];
            pushed = 0;
            if (entry->participant) {
                unsigned char cond = 0;
                if (g_gameMode == GAMEMODE_VS) {
                    if (entry->rank >= 2 && entry->hits >= 2) {
                        cond = 1;
                    }
                } else {
                    if (entry->rank >= 3 && entry->hits >= 2) {
                        cond = 1;
                    }
                }
                if (cond) {
                    VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_MANY_HITS, 0,
                                    1);
                    entry->hits = 0;
                    pushed = 1;
                }
            }
            if (pushed) {
                if (g_voiceTickCounter % 6 == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z230, VOICE_PRIORITY_MANY_HITS, 0, 0);
                } else if (g_voiceTickCounter % 6 == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z231, VOICE_PRIORITY_MANY_HITS, 0, 0);
                } else if (g_voiceTickCounter % 6 == 2) {
                    VoiceQueue_Push(VOICE_LIVE_Z232, VOICE_PRIORITY_MANY_HITS, 0, 0);
                } else if (g_voiceTickCounter % 6 == 3) {
                    VoiceQueue_Push(VOICE_LIVE_Z233, VOICE_PRIORITY_MANY_HITS, 0, 0);
                } else if (g_voiceTickCounter % 6 == 4) {
                    VoiceQueue_Push(VOICE_LIVE_Z234, VOICE_PRIORITY_MANY_HITS, 0, 0);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z235, VOICE_PRIORITY_MANY_HITS, 0, 0);
                }
                return;
            }
        }
    }
    if (g_gameMode == GAMEMODE_GP) {
        clCarObject *item = g_raceEntryArray[g_voiceTopParticipantEntry].car;
        if (item != 0 && CarObject_GetDrift(item, &timer)) {
            if (!g_voiceBoostCallPlayed && timer >= 3.0f &&
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                              g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                    VOICE_PRIORITY_DRIFT_COINS, 0, 1)) {
                if (g_voiceTickCounter % 3 == 0) {
                    VoiceQueue_Push(VOICE_LIVE_Z238, VOICE_PRIORITY_DRIFT_COINS, 0, 0);
                } else if (g_voiceTickCounter % 3 == 1) {
                    VoiceQueue_Push(VOICE_LIVE_Z239, VOICE_PRIORITY_DRIFT_COINS, 0, 0);
                } else {
                    VoiceQueue_Push(VOICE_LIVE_Z240, VOICE_PRIORITY_DRIFT_COINS, 0, 0);
                }
                g_voiceBoostCallPlayed = 1;
                return;
            }
        } else {
            g_voiceBoostCallPlayed = 0;
        }
        if (g_coinStreakCount >= 5 &&
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceTopParticipantEntry].character,
                                                      g_raceEntryArray[g_voiceTopParticipantEntry].id, 1),
                            VOICE_PRIORITY_DRIFT_COINS, 0, 1)) {
            VoiceQueue_Push(VOICE_LIVE_Z241, VOICE_PRIORITY_DRIFT_COINS, 0, 0);
            g_coinStreakCount = 0;
            return;
        }
    }
    if (((float)(OSTicksToMilliseconds(now - (g_voiceTickTime))) / 1000.0f) >= 5.0f) {
        if (!(((float)(OSTicksToMilliseconds(now - (g_voiceLastTime))) / 1000.0f) >= 12.0f)) {
            return;
        }
        const RaceEntry *entry = &g_raceEntryArray[g_voiceTopParticipantEntry];
        unsigned char pushed2 = 0;
        if (entry == 0) {
            return;
        }
        switch (entry->rank) {
        case 0:
            first = RaceVoice_FindEntryByPlayer(1);
            if (first == 0 || first->distance >= 7) {
                {
                    int i;
                    for (i = 0; i < 6; i++) {
                        short farCur[6] = { VOICE_LIVE_Z243, VOICE_LIVE_Z244, VOICE_LIVE_Z245, VOICE_LIVE_X015, VOICE_LIVE_X016, VOICE_LIVE_X017 };
                        short voice = farCur[(g_voicePhraseRotation + i) % 6];
                        if (g_voiceClipTable[voice].playCount == 0) {
                            VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1),
                                            VOICE_PRIORITY_FILLER, 0, 1);
                            pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 0);
                            break;
                        }
                    }
                }
            } else if (first->distance >= 2) {
                {
                    int i;
                    for (i = 0; i < 5; i++) {
                        short nearCur[5] = { VOICE_LIVE_Z246, VOICE_LIVE_Z247, VOICE_LIVE_Z248, VOICE_LIVE_X018, VOICE_LIVE_X019 };
                        short voice = nearCur[(g_voicePhraseRotation + i) % 5];
                        if (g_voiceClipTable[voice].playCount == 0) {
                            VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1),
                                            VOICE_PRIORITY_FILLER, 0, 1);
                            pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 0);
                            break;
                        }
                    }
                }
            } else {
                {
                    int i;
                    for (i = 0; i < 5; i++) {
                        short closeCur[5] = { VOICE_LIVE_Z249, VOICE_LIVE_Z250, VOICE_LIVE_Z251, VOICE_LIVE_X020, VOICE_LIVE_Z254 };
                        short voice = closeCur[(g_voicePhraseRotation + i) % 5];
                        if (g_voiceClipTable[voice].playCount == 0) {
                            if (voice == VOICE_LIVE_Z249 || voice == VOICE_LIVE_Z250) {
                                VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1),
                                                VOICE_PRIORITY_FILLER, 0, 1);
                                pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 0);
                            } else {
                                pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 1);
                            }
                            break;
                        }
                    }
                }
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4: {
            int i;
            for (i = 0; i < 10; i++) {
                short voice;
                short chaseCur[10] = {
                    VOICE_LIVE_Z252, VOICE_LIVE_F01, VOICE_LIVE_Z253, VOICE_LIVE_Z254, VOICE_LIVE_Z255,
                    VOICE_LIVE_X021, VOICE_LIVE_X022, VOICE_LIVE_X023, VOICE_LIVE_X024, VOICE_LIVE_X025
                };
                voice = chaseCur[(g_voicePhraseRotation + i) % 10];
                if (voice == VOICE_LIVE_F01) {
                    if (g_voiceClipTable[voice + entry->rank].playCount == 0) {
                        VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_FILLER,
                                        0, 1);
                        pushed2 = VoiceQueue_Push(voice + entry->rank, VOICE_PRIORITY_FILLER, 0, 0);
                        break;
                    }
                } else if (g_voiceClipTable[voice].playCount == 0) {
                    if (voice == VOICE_LIVE_Z252 || voice == VOICE_LIVE_Z253 || voice == VOICE_LIVE_X024 || voice == VOICE_LIVE_X025) {
                        VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_FILLER,
                                        0, 1);
                        pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 0);
                    } else {
                        pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 1);
                    }
                    break;
                }
            }
        } break;
        default: {
            VoiceList3 backList = { VOICE_LIVE_Z256, VOICE_LIVE_Z257, VOICE_LIVE_Z258 };
            int i;
            for (i = 0; i < 3; i++) {
                short voice;
                backCur = backList;
                voice = backCur.v[(g_voicePhraseRotation + i) % 3];
                if (g_voiceClipTable[voice].playCount == 0) {
                    if (voice == VOICE_LIVE_Z256 || voice == VOICE_LIVE_Z257) {
                        VoiceQueue_Push(Voice_LookupCharacterLine((entry)->character, (entry)->id, 1), VOICE_PRIORITY_FILLER,
                                        0, 1);
                        if (voice == VOICE_LIVE_Z257) {
                            VoiceQueue_Push(VOICE_LIVE_F06, VOICE_PRIORITY_FILLER, 0, 0);
                        }
                        pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 0);
                    } else {
                        pushed2 = VoiceQueue_Push(voice, VOICE_PRIORITY_FILLER, 0, 1);
                    }
                    break;
                }
            }
        } break;
        }
        g_voiceLastTime = now;
        if (pushed2) {
            g_voicePhraseRotation++;
        }
    }
}

/* The calls of the final stretch, from the leader passing the goal call
 * line (RaceVoice_CheckGoalTrigger) until the player's kart finishes, each
 * only while no voice plays, the first that fits: a kart was hit (X026,
 * Z181, Z182); a kart's item use (Z183-Z186, by the player's item class);
 * a blocked item (Z187, Z188); the player's rank changed, a second after
 * the last change (Z189/Z190, then Z191-Z193); a rival is set (Z194-Z196);
 * a kart was announced (its goal line, Z197/Z198). Every 3 s while the
 * player's distance plus that of entry rank + 1 (an entry index, not a
 * rank) is 0 or less: Z199-Z201. */
void RaceVoice_TickFinalStretchCall(void) {
    unsigned char pushed = 0;
    OSTime now = OSGetTime();
    if (g_currentVoiceStreamHandle == -1) {
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].active && g_raceEntryArray[i].state == RACEVOICE_HIT_BY) {
                if (g_voiceTickCounter % 3 == 0) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_X026, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (g_voiceTickCounter % 3 == 1) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z181, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z182, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                break;
            }
        }
    }
    if (!pushed && g_currentVoiceStreamHandle == -1) {
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].active && g_raceEntryArray[i].present) {
                if (g_raceEntryArray[g_goalFanfarePlayerIndex].lastItem == ITEM_STAR) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z186, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                if (g_raceEntryArray[g_goalFanfarePlayerIndex].itemClass == VOICEITEM_THROWN) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z183, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                if (g_raceEntryArray[g_goalFanfarePlayerIndex].itemClass == VOICEITEM_DROPPED) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z184, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                if (g_raceEntryArray[g_goalFanfarePlayerIndex].itemClass == VOICEITEM_SWUNG) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z185, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                break;
            }
        }
    }
    if (!pushed && g_currentVoiceStreamHandle == -1) {
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].active && g_raceEntryArray[i].state == RACEVOICE_BLOCKED) {
                if (g_voiceTickCounter % 2 == 0) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z187, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z188, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                break;
            }
        }
    }
    signed char phase = g_goalFanfarePhase;
    if (phase == 0 || phase == 1) {
        if (g_goalFanfarePlayerId != g_raceEntryArray[g_goalFanfarePlayerIndex].rank) {
            if ((float)(OSTicksToMilliseconds(now - g_goalFanfarePhaseTime)) / 1000.0f >= 1.0f) {
                if (!pushed && g_currentVoiceStreamHandle == -1) {
                    if (phase == 0) {
                        if (g_voiceTickCounter % 2 == 0) {
                            pushed = VoiceQueue_Push(VOICE_LIVE_Z189, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        } else {
                            pushed = VoiceQueue_Push(VOICE_LIVE_Z190, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        }
                    } else {
                        if (g_voiceTickCounter % 3 == 0) {
                            pushed = VoiceQueue_Push(VOICE_LIVE_Z191, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        } else if (g_voiceTickCounter % 3 == 1) {
                            pushed = VoiceQueue_Push(VOICE_LIVE_Z192, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        } else {
                            pushed = VoiceQueue_Push(VOICE_LIVE_Z193, VOICE_PRIORITY_ANY_TIME, 0, 1);
                        }
                    }
                }
                g_goalFanfarePhase++;
                g_goalFanfarePhaseTime = now;
                g_goalFanfarePlayerId = g_raceEntryArray[g_goalFanfarePlayerIndex].rank;
            }
        } else if (phase == 0) {
            g_goalFanfarePhaseTime = now;
        }
    }
    if (!pushed && g_currentVoiceStreamHandle == -1) {
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].active && g_raceEntryArray[i].rival) {
                if (g_voiceTickCounter % 3 == 0) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z194, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else if (g_voiceTickCounter % 3 == 1) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z195, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z196, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                break;
            }
        }
    }
    if (!pushed && g_currentVoiceStreamHandle == -1) {
        for (int i = 0; i < 8; i++) {
            if (g_raceEntryArray[i].active && g_raceEntryArray[i].announced) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[i].character, g_raceEntryArray[i].id, 2), VOICE_PRIORITY_ANY_TIME,
                    0, 1);
                if (g_voiceTickCounter % 2 == 0) {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z197, VOICE_PRIORITY_ANY_TIME, 0, 1);
                } else {
                    pushed = VoiceQueue_Push(VOICE_LIVE_Z198, VOICE_PRIORITY_ANY_TIME, 0, 1);
                }
                break;
            }
        }
    }
    int next = g_raceEntryArray[g_goalFanfarePlayerIndex].rank + 1;
    if (g_gameMode == GAMEMODE_GP) {
        if (next > 4) {
            next = -1;
        }
    } else if (next > 6) {
        next = -1;
    }
    int distance = 0;
    if (g_raceEntryArray[g_goalFanfarePlayerIndex].rank != 0) {
        distance = g_raceEntryArray[g_goalFanfarePlayerIndex].distance;
    }
    if (next != -1) {
        distance += g_raceEntryArray[next].distance;
    }
    if (distance <= 0) {
        if ((float)(OSTicksToMilliseconds(now - g_goalCloseCallTime)) / 1000.0f >= 3.0f && !pushed &&
            g_currentVoiceStreamHandle == -1) {
            if (g_voiceTickCounter % 3 == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z199, VOICE_PRIORITY_ANY_TIME, 0, 1);
            } else if (g_voiceTickCounter % 3 == 1) {
                VoiceQueue_Push(VOICE_LIVE_Z200, VOICE_PRIORITY_ANY_TIME, 0, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z201, VOICE_PRIORITY_ANY_TIME, 0, 1);
            }
        }
        g_goalCloseCallTime = now;
    } else {
        g_goalCloseCallTime = now;
    }
}

/* The goal call, once, half a second after the goal (the queue is cleared
 * first). When another kart won a versus race before this cabinet's kart
 * finished (g_goalFanfareVariant 1): the winner and this driver (Z209) if
 * the winner is ahead, else the finishing order (Z210, Z211). Otherwise by
 * this kart's rank: its own win (Z204, Z205-Z207, or Z208 when the second
 * kart is close), the winner and this driver (Z203, Z209), or its place
 * (Z210 with Z212 for 2nd-3rd, Z213 below; not in versus). */
void RaceVoice_TickGoalFanfare(void) {
    RaceEntry *entry;
    OSTime now = OSGetTime();
    if (g_goalFanfareSubState != 0) {
        return;
    }
    if ((float)(OSTicksToMilliseconds(now - g_goalFanfareStartTime)) / 1000.0f < 0.5f) {
        return;
    }
    g_goalFanfareSubState = 1;
    ResetVoiceQueue();
    if (g_goalFanfareVariant == 1) {
        if (g_raceRankingPathObject->CompareKartProgress(
                g_raceEntryArray[g_voiceLeaderEntry].kart->GetParticipantIndex(),
                g_raceEntryArray[g_goalFanfarePlayerIndex].kart->GetParticipantIndex()) <= 0) {
            VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceLeaderEntry].character,
                                                      g_raceEntryArray[g_voiceLeaderEntry].id, 2),
                            VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(VOICE_MUON_08, VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                                      g_raceEntryArray[g_goalFanfarePlayerIndex].id, 1),
                            VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z209, VOICE_PRIORITY_GOAL, 0, 1);
        } else {
            entry = RaceVoice_FindEntryByPlayer(0);
            VoiceQueue_Push(Voice_LookupCharacterLine(entry->character, entry->id, 2), VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(VOICE_LIVE_Z210, VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(VOICE_MUON_08, VOICE_PRIORITY_GOAL, 0, 1);
            entry = RaceVoice_FindEntryByPlayer(1);
            if (entry && entry->participant) {
                VoiceQueue_Push(ItemVoiceCharacterForEntry(entry), VOICE_PRIORITY_GOAL, 0, 1);
            }
            entry = RaceVoice_FindEntryByPlayer(2);
            if (entry && entry->participant) {
                VoiceQueue_Push(ItemVoiceCharacterForEntry(entry), VOICE_PRIORITY_GOAL, 0, 1);
            }
            entry = RaceVoice_FindEntryByPlayer(3);
            if (entry && entry->participant) {
                VoiceQueue_Push(ItemVoiceCharacterForEntry(entry), VOICE_PRIORITY_GOAL, 0, 1);
            }
            VoiceQueue_Push(VOICE_LIVE_Z211, VOICE_PRIORITY_GOAL, 0, 1);
        }
        return;
    }
    int player = g_raceEntryArray[g_goalFanfarePlayerIndex].rank;
    if (g_goalFanfarePlayerIndex == g_goalTriggerPlayerIndex && player != 0) {
        VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
        VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceLeaderEntry].character,
                                                  g_raceEntryArray[g_voiceLeaderEntry].id, 2),
                        VOICE_PRIORITY_GOAL, 0, 1);
        VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                                  g_raceEntryArray[g_goalFanfarePlayerIndex].id, 1),
                        VOICE_PRIORITY_GOAL, 0, 1);
        VoiceQueue_Push(VOICE_LIVE_Z203, VOICE_PRIORITY_GOAL, 0, 1);
    } else if (g_goalFanfarePlayerIndex != g_goalTriggerPlayerIndex && player == 0) {
        VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
        VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                                  g_raceEntryArray[g_goalFanfarePlayerIndex].id, 2),
                        VOICE_PRIORITY_GOAL, 0, 1);
        VoiceQueue_Push(VOICE_LIVE_Z204, VOICE_PRIORITY_GOAL, 0, 1);
    } else {
        if (player == 0) {
            entry = RaceVoice_FindEntryByPlayer(1);
            if (entry && entry->distance <= 0) {
                VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                              g_raceEntryArray[g_goalFanfarePlayerIndex].id, 2),
                    VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z208, VOICE_PRIORITY_GOAL, 0, 1);
                return;
            }
        }
        if (player == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
            VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                                      g_raceEntryArray[g_goalFanfarePlayerIndex].id, 2),
                            VOICE_PRIORITY_GOAL, 0, 1);
            if (g_voiceTickCounter % 3 == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z205, VOICE_PRIORITY_GOAL, 0, 1);
            } else if (g_voiceTickCounter % 3 == 1) {
                VoiceQueue_Push(VOICE_LIVE_Z206, VOICE_PRIORITY_GOAL, 0, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z207, VOICE_PRIORITY_GOAL, 0, 1);
            }
        } else if (g_gameMode != GAMEMODE_VS) {
            int comparison = g_raceRankingPathObject->CompareKartProgress(
                g_raceEntryArray[g_voiceLeaderEntry].kart->GetParticipantIndex(),
                g_raceEntryArray[g_goalFanfarePlayerIndex].kart->GetParticipantIndex());
            if (player != 0 && comparison <= 0) {
                VoiceQueue_Push(VOICE_LIVE_Z202, VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_voiceLeaderEntry].character,
                                                          g_raceEntryArray[g_voiceLeaderEntry].id, 2),
                                VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_MUON_08, VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                              g_raceEntryArray[g_goalFanfarePlayerIndex].id, 1),
                    VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z209, VOICE_PRIORITY_GOAL, 0, 1);
            } else if (player == 1 || player == 2) {
                RaceVoice_FindEntryByPlayer(player + 1);
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                              g_raceEntryArray[g_goalFanfarePlayerIndex].id, 2),
                    VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z210, VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z212, VOICE_PRIORITY_GOAL, 0, 1);
            } else if (player >= 3) {
                VoiceQueue_Push(
                    Voice_LookupCharacterLine(g_raceEntryArray[g_goalFanfarePlayerIndex].character,
                                              g_raceEntryArray[g_goalFanfarePlayerIndex].id, 2),
                    VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z210, VOICE_PRIORITY_GOAL, 0, 1);
                VoiceQueue_Push(VOICE_LIVE_Z213, VOICE_PRIORITY_GOAL, 0, 1);
            }
        }
    }
}

/* The item attack call (a dropped item with a kart behind) ends 2.5 s
 * after it started with the target's name and Z103 or Z104. */
void RaceVoice_TickItemAttackCall(void) {
    if ((float)(OSTicksToMilliseconds(OSGetTime() - g_voiceCallStateTime)) / 1000.0f > 2.5f) {
        VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                  g_raceEntryArray[g_itemCallTarget].id, 1),
                        VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        if ((g_voiceTickCounter % 2) == 0) {
            VoiceQueue_Push(VOICE_LIVE_Z103, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        } else {
            VoiceQueue_Push(VOICE_LIVE_Z104, VOICE_PRIORITY_ITEM_ATTACK, 1, 1);
        }
        g_voiceCallState = VOICECALL_NONE;
    }
}

static int VoiceCallTimedOut(void) {
    return (float)(OSTicksToMilliseconds(OSGetTime() - g_voiceCallStateTime)) / 1000.0f > 8.0f;
}

/* Ends the item-use call with how the rank changed since the item was
 * used (g_itemCallAttackerRank): the user took the lead (Z091/Z092), stayed
 * second with a larger RaceEntry::distance (Z093/Z094), or from third or
 * lower got ahead of the target (Z114/Z092 with the user's name, Z115/Z116
 * with the target's). Nothing without a target. */
void RaceVoice_TickItemUseCall(void) {
    g_voiceCallState = VOICECALL_NONE;
    RaceEntry *current = &g_raceEntryArray[g_itemCallAttacker];
    if (g_itemCallTarget != -1) {
        if (g_itemCallAttackerRank != 0 && current->rank == 0) {
            VoiceQueue_Push(ItemVoiceCharacterForEntry(current), VOICE_PRIORITY_ITEM_USE, 1, 1);
            if (g_voiceTickCounter % 2 == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z091, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z092, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
        } else if (g_itemCallAttackerRank == 1 && current->rank == 1 &&
                   current->distance > g_itemCallAttackerDistance) {
            VoiceQueue_Push(ItemVoiceCharacterForEntry(current), VOICE_PRIORITY_ITEM_USE, 1, 1);
            if (g_voiceTickCounter % 2 == 0) {
                VoiceQueue_Push(VOICE_LIVE_Z093, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(VOICE_LIVE_Z094, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
        } else if (g_itemCallAttackerRank >= 2 && current->rank < g_raceEntryArray[g_itemCallTarget].rank) {
            if (g_voiceTickCounter % 4 == 0) {
                VoiceQueue_Push(ItemVoiceCharacterForEntry(current), VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z114, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else if (g_voiceTickCounter % 4 == 1) {
                VoiceQueue_Push(ItemVoiceCharacterForEntry(current), VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z092, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else if (g_voiceTickCounter % 4 == 2) {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                          g_raceEntryArray[g_itemCallTarget].id, 1),
                                VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z115, VOICE_PRIORITY_ITEM_USE, 1, 1);
            } else {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                          g_raceEntryArray[g_itemCallTarget].id, 1),
                                VOICE_PRIORITY_ITEM_USE, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z116, VOICE_PRIORITY_ITEM_USE, 1, 1);
            }
        }
    }
}

/* Once the queue is empty and no voice plays, the hit call ends with the
 * rank change: the attacker moved up (its name, Z114 or Z092), or else the
 * target dropped back (its name, Z115 or Z116). */
void RaceVoice_TickHitCall(void) {
    if (g_voiceQueueHead == 0 && g_currentVoiceDispatchId == -1) {
        if (g_itemCallAttackerRank > g_raceEntryArray[g_itemCallAttacker].rank) {
            if ((g_itemCallAttackerRank + g_raceEntryArray[g_itemCallAttacker].rank) % 2 == 0) {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                          g_raceEntryArray[g_itemCallAttacker].id, 1),
                                VOICE_PRIORITY_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z114, VOICE_PRIORITY_HIT, 1, 1);
            } else {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                          g_raceEntryArray[g_itemCallAttacker].id, 1),
                                VOICE_PRIORITY_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z092, VOICE_PRIORITY_HIT, 1, 1);
            }
        } else if (g_itemCallTargetRank < g_raceEntryArray[g_itemCallTarget].rank) {
            if ((g_itemCallTargetRank + g_raceEntryArray[g_itemCallAttacker].rank) % 2 == 0) {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                          g_raceEntryArray[g_itemCallTarget].id, 1),
                                VOICE_PRIORITY_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z115, VOICE_PRIORITY_HIT, 1, 1);
            } else {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallTarget].character,
                                                          g_raceEntryArray[g_itemCallTarget].id, 1),
                                VOICE_PRIORITY_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z116, VOICE_PRIORITY_HIT, 1, 1);
            }
        }
        g_voiceCallState = VOICECALL_NONE;
    }
}

/* Like RaceVoice_TickHitCall for a hit by an item's child: once the queue
 * is empty, if the attacker moved up, its name and Z115 or Z092. */
void RaceVoice_TickChildHitCall(void) {
    if (g_voiceQueueHead == 0 && g_currentVoiceDispatchId == -1) {
        if (g_itemCallAttackerRank > g_raceEntryArray[g_itemCallAttacker].rank) {
            if ((g_itemCallAttackerRank + g_raceEntryArray[g_itemCallAttacker].rank) % 2 == 0) {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                          g_raceEntryArray[g_itemCallAttacker].id, 1),
                                VOICE_PRIORITY_CHILD_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z115, VOICE_PRIORITY_CHILD_HIT, 1, 1);
            } else {
                VoiceQueue_Push(Voice_LookupCharacterLine(g_raceEntryArray[g_itemCallAttacker].character,
                                                          g_raceEntryArray[g_itemCallAttacker].id, 1),
                                VOICE_PRIORITY_CHILD_HIT, 1, 1);
                VoiceQueue_Push(VOICE_LIVE_Z092, VOICE_PRIORITY_CHILD_HIT, 1, 1);
            }
        }
        g_voiceCallState = VOICECALL_NONE;
    }
}

/* The entry of the kart in place player (0 the leader), or 0. */
RaceEntry *RaceVoice_FindEntryByPlayer(int player) {
    for (int i = 0; i < 8; i++) {
        if (g_raceEntryArray[i].id != -1 && player == g_raceEntryArray[i].rank) {
            return &g_raceEntryArray[i];
        }
    }
    return 0;
}

/* line: x1, z1, x2, z2 of a checkpoint segment in the course tables. */
unsigned char RaceVoice_EntryCrossedSegment(float *line, RaceEntry *entry) {
    Seg *s = (Seg *)line;
    float(*m)[4] = entry->kart->GetKartRootMtx();
    float px = m[0][3];
    float pz = m[2][3];
    float qx = entry->lastX;
    float qz = entry->lastZ;
    float sx, sz;
    if (s->x1 == s->x2 && s->z1 == s->z2) {
        return 0;
    }
    if (px == qx && pz == qz) {
        return 0;
    }
    float dx = qx - px;
    sx = s->x2 - s->x1;
    float dz = qz - pz;
    sz = s->z2 - s->z1;
    float den = sx * dz - dx * sz;
    if (0.0f == den) {
        return 0;
    }
    float ox = s->x1 - px;
    float oz = s->z1 - pz;
    float t = sx * oz - sz * ox;
    float u = dx * oz - dz * ox;
    if (WITHIN_SPAN(u, den)) {
        if (WITHIN_SPAN(t, den)) {
            return 1;
        }
    }
    return 0;
}

/* The ground distance from self to other when other is behind self, not more
 * than about 53 degrees off its axis and within 500; -1 otherwise, also for
 * self itself and karts the item bus hides. KartDistanceAhead is the same
 * in front, within 900. */
float RaceVoice_KartDistanceBehind(KartDriver *self, KartDriver *other) {
    float(*m)[4];
    Vec side;
    Vec fwd;
    Vec v;
    if (self == other) {
        return -1.0f;
    }
    if (other->itemBus->HasFlag(ITEMFX_REIKONKA)) {
        return -1.0f;
    }
    if (other->itemBus->HasFlag(ITEMFX_INVISIBLE)) {
        return -1.0f;
    }
    m = self->GetKartRootMtx();
    other->GetJointPosition(-1, &v);
    v.x -= m[0][3];
    v.y = 0.0f;
    v.z -= m[2][3];
    float dist = PSVECMag(&v);
    if (PSVECMag(&v) > 500.0f) {
        return -1.0f;
    }
    GetFlatAxes(m, v, side, fwd);
    float sideDot = PSVECDotProduct(&side, &v);
    float fwdDot = PSVECDotProduct(&fwd, &v);
    if (fwdDot > 0.0f) {
        return -1.0f;
    }
    sideDot = fabsf(sideDot);
    if (sideDot > 0.8f) {
        return -1.0f;
    }
    return dist;
}

/* The ground distance from self to other when other is ahead of self
 * within 900 units and inside the cone of about 53 degrees either side of
 * self's heading (|side| <= 0.8); -1.0f otherwise, also for self itself
 * and for an invisible kart. */
float RaceVoice_KartDistanceAhead(KartDriver *self, KartDriver *other) {
    float(*m)[4];
    Vec side;
    Vec fwd;
    Vec v;
    if (self == other) {
        return -1.0f;
    }
    if (other->itemBus->HasFlag(ITEMFX_REIKONKA)) {
        return -1.0f;
    }
    if (other->itemBus->HasFlag(ITEMFX_INVISIBLE)) {
        return -1.0f;
    }
    m = self->GetKartRootMtx();
    other->GetJointPosition(-1, &v);
    v.x -= m[0][3];
    v.y = 0.0f;
    v.z -= m[2][3];
    float dist = PSVECMag(&v);
    if (PSVECMag(&v) > 900.0f) {
        return -1.0f;
    }
    GetFlatAxes(m, v, side, fwd);
    float sideDot = PSVECDotProduct(&side, &v);
    float fwdDot = PSVECDotProduct(&fwd, &v);
    if (fwdDot < 0.0f) {
        return -1.0f;
    }
    sideDot = fabsf(sideDot);
    if (sideDot > 0.8f) {
        return -1.0f;
    }
    return dist;
}

/* The single item behind a triple one: the item calls name that one. */
short RaceVoice_SingleItemOf(short item) {
    switch (item) {
    case ITEM_TRIPLE_SHELL:
        item = ITEM_MIDORI_KOURA;
        break;
    case ITEM_TRIPLE_BANANA:
        item = ITEM_BANANA;
        break;
    case ITEM_TRIPLE_KINOKO:
        item = ITEM_DASH_KINOKO;
        break;
    case ITEM_TRIPLE_PIE:
        item = ITEM_PIE;
        break;
    case ITEM_TRIPLE_TARAI:
        item = ITEM_TARAI;
        break;
    case ITEM_TRIPLE_ENMAKU:
        item = ITEM_ENRAKU;
        break;
    case ITEM_TRIPLE_TERESA:
        item = ITEM_TERESA;
        break;
    case ITEM_TRIPLE_GABYOU:
        item = ITEM_GABYOU;
        break;
    case ITEM_TRIPLE_KAKUKAKU_TIYA:
        item = ITEM_KAKUKAKU_TIYA;
        break;
    case ITEM_TRIPLE_HARISENBON:
        item = ITEM_HARISENBON;
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        item = ITEM_RAKUGAKI_PEN;
        break;
    case ITEM_TRIPLE_TATUMAKI:
        item = ITEM_TATUMAKI;
        break;
    case ITEM_TRIPLE_KURO_KOURA:
        item = ITEM_BLACK_KOURA;
        break;
    }
    return item;
}
} /* extern "C" */
