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
/* g_jvsOperatorBits: the operator inputs; 4 = steering, 5 = accel, 6 = brake. */
#include "game/clInputJAMMA.h"
}

static const char *const s_pedalNames[2] = { "RIGHT PEDAL", "LEFT  PEDAL" };
static const char *const s_jobRunnerName = "clJobRunner";

#include "game/types/clJobRunner.h"
#include "game/StrPcbDevice.h"

/* The lowest and highest raw value seen on one analog channel. */
struct CalibrationRange {
    int min;
    int max;

    void Track(int value) {
        if (min > value) {
            min = value;
        } else if (max < value) {
            max = value;
        }
    }
};

struct clCab : clJobRunner {
    int steer;     /* 0x04 */
    int posData;   /* 0x08 */
    int unused0C;  /* 0x0C */
    CalibrationRange steerRange;     /* 0x10 */
    CalibrationRange pedalRange[2];  /* 0x18: accel, brake */

    clCab() {
        int accel;
        int brake;

        steer = 0x7A40;
        posData = 0x1FF;
        steerRange.min = 0x7A3F;
        steerRange.max = 0x7A41;
        unused0C = 1;
        brake = g_jvsOperatorBits[6];
        accel = g_jvsOperatorBits[5];
        pedalRange[0].min = accel;
        pedalRange[0].max = accel;
        pedalRange[1].min = brake;
        pedalRange[1].max = brake;
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clCab();
};

void clCab::Draw()
{
    const char *const *name;
    int row;
    int i;

    OverlayText(2, 1, 0, "Volume caribration");
    OverlayText(2, 1, 10, "===== Now Setting Parameter");
    OverlayText(2, 1, 11, "HANDLE NOW    %d", steer / 64);
    i = 0;
    name = s_pedalNames;
    row = 15;
    for (; i < 2; i++, name++, row += 3) {
        OverlayText(2, 1, row + 1, "%s NOW %08x", *name, pedalRange[i].max);
    }
}

int clCab::Update()
{
    InputPlayer *pad;
    int pedals[2] = { g_jvsOperatorBits[5], g_jvsOperatorBits[6] };
    int wheel = g_jvsOperatorBits[4];
    int i;

    steer = wheel;
    steerRange.Track(wheel);
    for (i = 0; i < 2; i++) {
        pedalRange[i].Track(pedals[i]);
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

clCab::~clCab()
{
    clInputJAMMA::SetSteeringCalibration(steer);
    clInputJAMMA::SetAccelCalibration(pedalRange[0].min);
    clInputJAMMA::SetBrakeCalibration(pedalRange[1].min);
    StrPcb_SetPositionTarget(StrPcb_GetInstance(), (short)posData);
    g_backupData.steerCalib = steer;
    g_backupData.posCalib = posData;
    g_backupData.accelCalib = pedalRange[0].min;
    g_backupData.brakeCalib = pedalRange[1].min;
    Backup_PublishShadowCopy_Inline();
}

extern "C" clCab *VolumeCalibration_Ctor(void)
{
    return new clCab;
}
