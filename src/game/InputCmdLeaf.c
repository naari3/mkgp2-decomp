#include "game/InputCmd.h"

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
    return g_inputJumpMode[0];
}

void InputCmd_SetGlobalConfig(int jumpMode)
{
    g_inputJumpMode[0] = jumpMode;
}

/* Preserve the unmangled external constructor bridge used by array lifetime. */
InputCmdSampleView *InputCmdSampleView_ctor(InputCmdSampleView *self)
{
    self->live = 0;
    return self;
}
