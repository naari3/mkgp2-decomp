/* clCab (0x80039E10..0x8003A154): operator-menu "volume calibration" job.
 * Tracks the raw JVS analog channels (steering / accel / brake), records
 * the min/max excursion of each, and on teardown publishes the calibration
 * to the JVS input layer and the backup shadow block.
 *
 * Built with RTTI: the clJobRunner / clCab type_info objects, the vtable
 * and the TU's string pool (pedal names, "clJobRunner", overlay formats)
 * are all owned here. */

struct JvsOperatorInput {
    unsigned char pad_0x00[0x8];
    unsigned short steer; /* 0x08 */
    unsigned short accel; /* 0x0A */
    unsigned short brake; /* 0x0C */
};

/* backup shadow block @ lbl_80598A60, calibration slice */
struct BackupCalibView {
    unsigned char pad_0x00[0x34];
    int steer; /* 0x34 */
    int pos;   /* 0x38 */
    int brake; /* 0x3C */
    int accel; /* 0x40 */
};

#include "game/types/InputPlayer.h"

extern "C" {
void OverlayText(int layer, int flag, int row, const char *fmt, ...);
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int index);
void *StrPcb_GetInstance(void);
int StrPcb_GetReceivedPosData(void *pcb);
void StrPcb_SetStatusBits(void *pcb, int bits, int arg);
void StrPcb_SetPositionTarget(void *pcb, short target);
void JvsInput_SetSteeringCalibration(int value);
void JvsInput_SetAccelCalibration(int value);
void JvsInput_SetBrakeCalibration(int value);
void Backup_PublishShadowCopy_Inline(void);

extern BackupCalibView lbl_80598A60;
extern JvsOperatorInput g_jvsOperatorBits;
}

static const char *const s_pedalNames[2] = { "RIGHT PEDAL", "LEFT  PEDAL" };
static const char *const s_jobRunnerName = "clJobRunner";

#include "game/types/clJobRunner.h"

struct clCab : clJobRunner {
    int steer;     /* 0x04 */
    int posData;   /* 0x08 */
    int field_0c;  /* 0x0C */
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
        field_0c = 1;
        brake = g_jvsOperatorBits.brake;
        accel = g_jvsOperatorBits.accel;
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
 * out blocks give accel r4 / brake r5 / steer r3 / temp r0. */
#pragma scheduling 603
int clCab::Update()
{
    InputPlayer *pad;
    int v[2];
    int i;
    int s;

    v[0] = g_jvsOperatorBits.accel;
    v[1] = g_jvsOperatorBits.brake;
    s = g_jvsOperatorBits.steer;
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
    if (pad->Pressed(0x401) == 1) {
        return -4;
    }
    posData = StrPcb_GetReceivedPosData(StrPcb_GetInstance());
    if (pad->Pressed(0x40) == 1) {
        StrPcb_SetStatusBits(StrPcb_GetInstance(), 0xC, 0);
    }
    return -2;
}
#pragma scheduling reset

clCab::~clCab()
{
    JvsInput_SetSteeringCalibration(steer);
    JvsInput_SetAccelCalibration(accelMin);
    JvsInput_SetBrakeCalibration(brakeMin);
    StrPcb_SetPositionTarget(StrPcb_GetInstance(), (short)posData);
    lbl_80598A60.steer = steer;
    lbl_80598A60.pos = posData;
    lbl_80598A60.accel = accelMin;
    lbl_80598A60.brake = brakeMin;
    Backup_PublishShadowCopy_Inline();
}

extern "C" clCab *VolumeCalibration_Ctor(void)
{
    return new clCab;
}
