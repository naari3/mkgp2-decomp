/* cmd.cpp (the name is in its debug messages), 0x8005AA04..0x8005B118: the
 * input command buffer, a ring of the kart's pedal and steering samples, and
 * the detector of the jump input set in the operator menu (both pedals
 * pressed together, the brake added while the accelerator is held, or the
 * accelerator pressed twice, each within about 15 samples).
 *
 * The helpers are ordinary static functions that -inline auto expands at
 * their only callers. MWCC still generates each of them, which is what puts
 * their float literals in the pool in this order (ClearSamples, DoubleAccel,
 * AccelAddBrake, AccelAndBrake) ahead of the code that uses them; mwld then
 * drops the unreferenced copies. */
#include "game/cmd.h"
#include "game/InputCmd.h"
#include "game/WrapInRange.h"
#include "game/Debug.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"

/* The jump input every new command reader starts with (set from the
 * operator menu). */
static int s_jumpMode = JUMP_INPUT_ACCEL_ADD_BRAKE;

static int ScanDoubleAccel(InputCmd *self);
static int ScanAccelAddBrake(InputCmd *self);
static int ScanAccelAndBrake(InputCmd *self);

/* `new InputCmdSample[n]` runs it for every sample. */
InputCmdSample::InputCmdSample() {
    live = 0;
}

void InputCmd_SetJumpMode(int jumpMode) {
    s_jumpMode = jumpMode;
}

int InputCmd_GetJumpMode() {
    return s_jumpMode;
}

unsigned char InputCmd::GetDetectedFlag() {
    return this->detected;
}

void InputCmd::SetCooldown(int cooldown) {
    this->cooldown = cooldown;
}

InputCmd::InputCmd(int count) {
    mode = 0;
    config = s_jumpMode;
    capacity = count;
    samples = new InputCmdSample[capacity];
    readIndex = 0;
    writeIndex = 0;
    detected = 0;
    cooldown = 0;
}

InputCmd::~InputCmd() {
    delete[] samples;
}

void InputCmd::PushSample(int code, float steer, float accel, float brake) {
    InputCmdSample *sample = &this->samples[this->writeIndex];
    sample->steer = steer;
    sample->accel = accel;
    sample->brake = brake;
    sample->code = code;
    sample->live = 1;
    this->writeIndex = WrapInRange(this->writeIndex + 1, 0, this->capacity - 1);
    if (this->writeIndex == this->readIndex) {
        this->readIndex = WrapInRange(this->readIndex + 1, 0, this->capacity - 1);
    }
}

void InputCmd::TickAndDetectAndClear() {
    this->detected = 0;
    if (this->cooldown > 0) {
        this->cooldown--;
        ClearSamples();
    } else {
        this->detected = this->DetectGesturePattern();
        if (this->detected == 1) {
            ClearSamples();
        }
    }
}

int InputCmd::DetectGesturePattern() {
    int result;
    switch (this->config) {
    case JUMP_INPUT_ACCEL_AND_BRAKE:
        result = ScanAccelAndBrake(this);
        break;
    case JUMP_INPUT_ACCEL_ADD_BRAKE:
        result = ScanAccelAddBrake(this);
        break;
    case JUMP_INPUT_DOUBLE_ACCEL:
        result = ScanDoubleAccel(this);
        break;
    default:
        DebugPrintf("%s %d error type not found\n", "cmd.cpp", 0x8E);
        result = ScanAccelAndBrake(this);
        break;
    }
    return result;
}

static int ScanAccelAndBrake(InputCmd *self) {
    int phase = 0;
    int budget = 15;
    int index = WrapInRange(self->writeIndex - 1, 0, self->capacity - 1);
    while (index != self->readIndex) {
        InputCmdSample *sample = &self->samples[index];
        float accel, brake;
        if (!sample->live) {
            return 0;
        }
        accel = sample->accel;
        brake = sample->brake;
        switch (phase) {
        case 0:
            if (accel > 0.7f && brake > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (accel < 0.5f && brake < 0.7f) {
                return 1;
            }
            break;
        default:
            return 0;
        }
        if (budget-- < 0) {
            return 0;
        }
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

static int ScanAccelAddBrake(InputCmd *self) {
    int phase = 0;
    int budget = 15;
    int index = WrapInRange(self->writeIndex - 1, 0, self->capacity - 1);
    while (index != self->readIndex) {
        InputCmdSample *sample = &self->samples[index];
        float accel, brake;
        if (!sample->live) {
            return 0;
        }
        accel = sample->accel;
        brake = sample->brake;
        switch (phase) {
        case 0:
            if (accel > 0.7f && brake > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (accel > 0.7f && brake < 0.7f) {
                return 1;
            }
            break;
        default:
            DebugPrintf("%s %d error switch case error\n", "cmd.cpp", 0xF1);
            return 0;
        }
        if (budget-- < 0) {
            return 0;
        }
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

static int ScanDoubleAccel(InputCmd *self) {
    int phase = 0;
    int budget = 15;
    int index = self->writeIndex;
    while (index != self->readIndex) {
        switch (phase) {
        case 3:
            if (self->samples[index].accel < 0.3f) {
                return 1;
            }
            break;
        case 2:
            if (self->samples[index].accel > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (self->samples[index].accel < 0.3f) {
                budget = 15;
                ++phase;
            }
            break;
        case 0:
            if (self->samples[index].accel > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        default:
            return 1;
        }
        if (budget-- < 0) {
            return 0;
        }
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

void InputCmd::ClearSamples() {
    int i;
    for (i = this->capacity; i-- > 0;) {
        InputCmdSample *sample = &this->samples[i];
        sample->steer = 0.0f;
        sample->accel = 0.0f;
        sample->brake = 0.0f;
        sample->code = 0;
        sample->live = 0;
    }
}
