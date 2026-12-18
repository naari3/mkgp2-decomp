/* cmd.cpp of the original: input command detection (jump / drift inputs),
 * 0x8005AA04..0x8005B118. The detection part is still written as C. */
extern "C" {
/* cmd.cpp (the name in its assert strings): the gesture detector of the
 * input command buffer.
 *
 * The helpers are ordinary static functions that -inline auto expands at
 * their only callers. MWCC still generates each of them, which is what puts
 * their float literals in the pool in this order (ClearSamples, DoubleAccel,
 * AccelAddBrake, AccelAndBrake) ahead of the code that uses them; mwld then
 * drops the unreferenced copies. */
#include "game/InputCmd.h"

/* The jump input every new command reader starts with (set from the
 * operator menu). */
static int s_jumpMode = JUMP_INPUT_ACCEL_ADD_BRAKE;

extern int WrapInRange(int value, int low, int high);
extern void DebugPrintf(const char *format, ...);
int InputCmd_DetectGesturePattern(InputCmdView *self);

static void InputCmd_ClearSamples(InputCmdView *self) {
    int i;
    for (i = self->capacity; i-- > 0;) {
        InputCmdSampleView *sample = &self->samples[i];
        sample->x = 0.0f;
        sample->y = 0.0f;
        sample->z = 0.0f;
        sample->code = 0;
        sample->live = 0;
    }
}

static int ScanDoubleAccel(InputCmdView *self)
{
    int phase = 0;
    int budget = 15;
    int index = self->writeIndex;
    while (index != self->readIndex) {
        switch (phase) {
        case 3:
            if (self->samples[index].y < 0.3f) return 1;
            break;
        case 2:
            if (self->samples[index].y > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (self->samples[index].y < 0.3f) {
                budget = 15;
                ++phase;
            }
            break;
        case 0:
            if (self->samples[index].y > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        default: return 1;
        }
        if (budget-- < 0) return 0;
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

static int ScanAccelAddBrake(InputCmdView *self)
{
    int phase = 0;
    int budget = 15;
    int index = WrapInRange(self->writeIndex - 1, 0, self->capacity - 1);
    while (index != self->readIndex) {
        InputCmdSampleView *sample = &self->samples[index];
        float y, z;
        if (!sample->live) return 0;
        y = sample->y;
        z = sample->z;
        switch (phase) {
        case 0:
            if (y > 0.7f && z > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (y > 0.7f && z < 0.7f) return 1;
            break;
        default:
            DebugPrintf("%s %d error switch case error\n", "cmd.cpp", 0xF1);
            return 0;
        }
        if (budget-- < 0) return 0;
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

static int ScanAccelAndBrake(InputCmdView *self)
{
    int phase = 0;
    int budget = 15;
    int index = WrapInRange(self->writeIndex - 1, 0, self->capacity - 1);
    while (index != self->readIndex) {
        InputCmdSampleView *sample = &self->samples[index];
        float y, z;
        if (!sample->live) return 0;
        y = sample->y;
        z = sample->z;
        switch (phase) {
        case 0:
            if (y > 0.7f && z > 0.8f) {
                budget = 15;
                ++phase;
            }
            break;
        case 1:
            if (y < 0.5f && z < 0.7f) return 1;
            break;
        default: return 0;
        }
        if (budget-- < 0) return 0;
        index = WrapInRange(index - 1, 0, self->capacity - 1);
    }
    return 0;
}

int InputCmd_DetectGesturePattern(InputCmdView *self)
{
    int result;
    switch (self->config) {
    case JUMP_INPUT_ACCEL_AND_BRAKE: result = ScanAccelAndBrake(self); break;
    case JUMP_INPUT_ACCEL_ADD_BRAKE: result = ScanAccelAddBrake(self); break;
    case JUMP_INPUT_DOUBLE_ACCEL: result = ScanDoubleAccel(self); break;
    default:
        DebugPrintf("%s %d error type not found\n", "cmd.cpp", 0x8E);
        result = ScanAccelAndBrake(self);
        break;
    }
    return result;
}

void InputCmd_TickAndDetectAndClear(InputCmdView *self) {
    self->detected = 0;
    if (self->cooldown > 0) {
        self->cooldown--;
        InputCmd_ClearSamples(self);
    } else {
        self->detected = InputCmd_DetectGesturePattern(self);
        if (self->detected == 1) {
            InputCmd_ClearSamples(self);
        }
    }
}

void InputCmd_PushSample(InputCmdView *self, int code, float x, float y, float z) {
    InputCmdSampleView *sample = &self->samples[self->writeIndex];
    sample->x = x;
    sample->y = y;
    sample->z = z;
    sample->code = code;
    sample->live = 1;
    self->writeIndex = WrapInRange(self->writeIndex + 1, 0, self->capacity - 1);
    if (self->writeIndex == self->readIndex) {
        self->readIndex = WrapInRange(self->readIndex + 1, 0, self->capacity - 1);
    }
}
}

#pragma push
#pragma readonly_strings off
#include "game/types/size_t.h"
void *operator new[](size_t);
void operator delete[](void *);
void operator delete(void *);
#ifndef __MWERKS__
InputCmdSampleView::InputCmdSampleView()
{
    InputCmdSampleView_ctor(this);
}
#endif

struct InputCmdLifetime : InputCmdView {
    ~InputCmdLifetime();
    InputCmdLifetime(int);
};

InputCmdLifetime::~InputCmdLifetime()
{
    delete[] samples;
}

InputCmdLifetime::InputCmdLifetime(int count)
{
    mode = 0;
    config = s_jumpMode;
    capacity = count;
    samples = new InputCmdSampleView[capacity];
    readIndex = 0;
    writeIndex = 0;
    detected = 0;
    cooldown = 0;
}

#pragma exceptions off
extern "C" {
void InputCmd_SetCooldown(InputCmdView *self, int cooldown)
{
    self->cooldown = cooldown;
}

unsigned char InputCmd_GetDetectedFlag(InputCmdView *self)
{
    return self->detected;
}

int InputCmd_GetGlobalConfig(void)
{
    return s_jumpMode;
}

void InputCmd_SetGlobalConfig(int jumpMode)
{
    s_jumpMode = jumpMode;
}

/* Preserve the unmangled external constructor bridge used by array lifetime. */
InputCmdSampleView *InputCmdSampleView_ctor(InputCmdSampleView *self)
{
    self->live = 0;
    return self;
}
}
#pragma pop
