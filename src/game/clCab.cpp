/* clCab (0x80039E10..0x8003A154): the operator menu's volume calibration
 * page. It follows the raw JVS analog channels (wheel, accelerator, brake),
 * records each one's lowest and highest value, and when the page closes
 * hands the calibration to the JVS input layer and the backup block.
 *
 * Built with RTTI: the type_info of clJobRunner and clCab, the vtable and
 * the file's strings (pedal names, "clJobRunner", the page's formats) are
 * all in this file. */

#include "game/InputButtons.h"
#include "game/types/InputPlayer.h"
#include "game/clJobRunner.h"
#include "game/StrPcbDevice.h"

#include "game/Profiler.h"
#include "game/InputMgr.h"
#include "game/Backup.h"
#include "game/types/BackupData.h"
#include "game/clInputJAMMA.h"

static const char *const s_pedalNames[2] = { "RIGHT PEDAL", "LEFT  PEDAL" };
static const char *const s_jobRunnerName = "clJobRunner";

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

        steer = 0x7A40;
        posData = STRPCB_POS_CENTER;
        steerRange.min = 0x7A3F;
        steerRange.max = 0x7A41;
        unused0C = 1;
        int brake = g_jvsOperatorInput.analog[JVS_ANALOG_BRAKE];
        accel = g_jvsOperatorInput.analog[JVS_ANALOG_ACCEL];
        pedalRange[0].min = accel;
        pedalRange[0].max = accel;
        pedalRange[1].min = brake;
        pedalRange[1].max = brake;
    }
    virtual int Update();
    virtual void Draw();
    virtual ~clCab();
};

extern "C" clJobRunner *VolumeCalibration_Ctor()
{
    return new clCab;
}

clCab::~clCab() {
    clInputJAMMA::SetSteeringCalibration(steer);
    clInputJAMMA::SetAccelCalibration(pedalRange[0].min);
    clInputJAMMA::SetBrakeCalibration(pedalRange[1].min);
    StrPcb_GetInstance()->SetPositionTarget(posData);
    g_backupData.steerCalib = steer;
    g_backupData.posCalib = posData;
    g_backupData.accelCalib = pedalRange[0].min;
    g_backupData.brakeCalib = pedalRange[1].min;
    Backup_PublishShadowCopy_Inline();
}

/* Reads the wheel and the two pedals and widens their ranges, and takes
 * the position data the steering board sent; INPUT_UP lights its blue and
 * red lamps. Returns FLOWJUMP_MENU on DECIDE or CANCEL, else FLOWJUMP_STAY. */
int clCab::Update() {
    int pedals[2] = { g_jvsOperatorInput.analog[JVS_ANALOG_ACCEL], g_jvsOperatorInput.analog[JVS_ANALOG_BRAKE] };
    int wheel = g_jvsOperatorInput.analog[JVS_ANALOG_STEERING];

    steer = wheel;
    steerRange.Track(wheel);
    for (int i = 0; i < 2; i++) {
        pedalRange[i].Track(pedals[i]);
    }
    InputPlayer *pad = GetInputManager()->GetPlayer(0);
    if (pad->IsPressed(INPUT_DECIDE | INPUT_CANCEL) == 1) {
        return FLOWJUMP_MENU;
    }
    posData = StrPcb_GetInstance()->GetReceivedPosData();
    if (pad->IsPressed(INPUT_UP) == 1) {
        StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE | STRPCB_LAMP_RED, 0);
    }
    return FLOWJUMP_STAY;
}

/* The page: the wheel's current value (/64) and each pedal's highest value. */
void clCab::Draw() {
    const char *const *name;
    int row;

    OverlayText(2, 1, 0, "Volume caribration");
    OverlayText(2, 1, 10, "===== Now Setting Parameter");
    OverlayText(2, 1, 11, "HANDLE NOW    %d", steer / 64);
    int i = 0;
    name = s_pedalNames;
    row = 15;
    for (; i < 2; i++, name++, row += 3) {
        OverlayText(2, 1, row + 1, "%s NOW %08x", *name, pedalRange[i].max);
    }
}
