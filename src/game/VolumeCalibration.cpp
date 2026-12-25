/* clCab (0x80039E10..0x8003A154): operator-menu "volume calibration" job.
 * Tracks the raw JVS analog channels (steering / accel / brake), records
 * the min/max excursion of each, and on teardown publishes the calibration
 * to the JVS input layer and the backup shadow block.
 *
 * Built with RTTI: the clJobRunner / clCab type_info objects, the vtable
 * and the TU's string pool (pedal names, "clJobRunner", overlay formats)
 * are all owned here. */


/* backup shadow block @ g_backupData, calibration slice */

#include "game/types/InputPlayer.h"

extern "C" {
#include "game/Profiler.h"
struct InputManager;
#include "game/InputMgr.h"
#include "game/Backup.h"

#include "game/types/BackupData.h"
extern BackupData g_backupData;
/* g_jvsOperatorBits: the operator inputs; 4 = steering, 5 = accel, 6 = brake. */
#include "game/clInputJAMMA.h"
}

static const char *const s_pedalNames[2] = { "RIGHT PEDAL", "LEFT  PEDAL" };
static const char *const s_jobRunnerName = "clJobRunner";

#include "game/types/clJobRunner.h"
#include "game/StrPcbDevice.h"

struct clCab : clJobRunner {
    int steer;     /* 0x04 */
    int posData;   /* 0x08 */
    int unused0C;  /* 0x0C */
    int steerMin;  /* 0x10 */
    int steerMax;  /* 0x14 */
    int accelMin;  /* 0x18 */
    int accelMax;  /* 0x1C */
    int brakeMin;  /* 0x20 */
    int brakeMax;  /* 0x24 */

    clCab() {
        int accel;
        int brake;

        steer = 0x7A40;
        posData = 0x1FF;
        steerMin = 0x7A3F;
        steerMax = 0x7A41;
        unused0C = 1;
        brake = g_jvsOperatorBits[6];
        accel = g_jvsOperatorBits[5];
        accelMin = accel;
        accelMax = accel;
        brakeMin = brake;
        brakeMax = brake;
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clCab();
};

void clCab::Draw()
{
    clCab *cur;
    const char *const *name;
    int row;
    int i;

    OverlayText(2, 1, 0, "Volume caribration");
    OverlayText(2, 1, 10, "===== Now Setting Parameter");
    OverlayText(2, 1, 11, "HANDLE NOW    %d", steer / 64);
    cur = this;
    i = 0;
    name = s_pedalNames;
    row = 15;
    for (; i < 2; i++) {

        OverlayText(2, 1, row + 1, "%s NOW %08x", *name, cur->accelMax);
        cur = (clCab *)((char *)cur + 8);
        name++;
        row += 3;

    }
}

/* fakematch (hand): `#pragma scheduling 603` for this one function. With the
 * default 750 model the pre-colouring scheduler issues the entry move
 * `mr r30,r3` in the same cycle as the `lis`, the jvs address `addi` then
 * does not overlap r3 and takes it (base r3, `this` through r30 everywhere).
 * The 603 model issues one integer instruction per cycle, the `addi` comes
 * before the move, interferes with r3 and takes r5; the first block then
 * keeps using `this` in r3 (target). Putting the pragma on the whole file
 * breaks the other three functions. Natural: unknown, the same body without
 * the pragma.
 * The two pedals are a loop over a local array (the compiler unrolls it and
 * turns the array into registers): that gives accel r4 / brake r0 / steer r5
 * and r3 for the compare temporaries. Three named locals and three written
 * out blocks give accel r4 / brake r5 / steer r3 / temp r0.
 * Without the pragma, 9 words off in every form tried: member function, free
 * function with a `self` parameter, the volume half or the pad half (or
 * both) in an inline helper, a block-local copy of `this` (12-23).
 * 12-25: matches without the pragma when the function begins with (or has
 * after the four loads) an unused intrinsic result, `float d =
 * __fabs(0.0f);`: the dead instruction gives a second scheduling pass, as
 * in clWarpAutoRun's constructor. 90 other statements without code (unused
 * locals, casts, empty loops and branches, temporaries) do not. */
#pragma scheduling 603
int clCab::Update()
{
    InputPlayer *pad;
    int v[2];
    int i;
    int s;

    v[0] = g_jvsOperatorBits[5];
    v[1] = g_jvsOperatorBits[6];
    s = g_jvsOperatorBits[4];
    steer = s;
    if (steerMin > s) {
        steerMin = s;
    } else if (steerMax < s) {
        steerMax = s;
    }
    for (i = 0; i < 2; i++) {
        if ((&accelMin)[i * 2] > v[i]) {
            (&accelMin)[i * 2] = v[i];
        } else if ((&accelMax)[i * 2] < v[i]) {
            (&accelMax)[i * 2] = v[i];
        }
    }
    pad = InputMgr_GetPlayer(GetInputManager(), 0);
    if (pad->IsPressed(0x401) == 1) {
        return -4;
    }
    posData = StrPcb_GetReceivedPosData(StrPcb_GetInstance());
    if (pad->IsPressed(0x40) == 1) {
        StrPcb_SetStatusBits(StrPcb_GetInstance(), 0xC, 0);
    }
    return -2;
}
#pragma scheduling reset

clCab::~clCab()
{
    clInputJAMMA::SetSteeringCalibration(steer);
    clInputJAMMA::SetAccelCalibration(accelMin);
    clInputJAMMA::SetBrakeCalibration(brakeMin);
    StrPcb_SetPositionTarget(StrPcb_GetInstance(), (short)posData);
    g_backupData.steerCalib = steer;
    g_backupData.posCalib = posData;
    g_backupData.accelCalib = accelMin;
    g_backupData.brakeCalib = brakeMin;
    Backup_PublishShadowCopy_Inline();
}

extern "C" clCab *VolumeCalibration_Ctor(void)
{
    return new clCab;
}
