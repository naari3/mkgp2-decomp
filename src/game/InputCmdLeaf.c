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
    return InputCmd_data_806CEE50[0];
}

void InputCmd_SetGlobalConfig(int jumpMode)
{
    InputCmd_data_806CEE50[0] = jumpMode;
}

/* Preserve the unmangled external constructor bridge used by array lifetime. */
InputCmdSampleView *fn_8005B10C(InputCmdSampleView *self)
{
    self->live = 0;
    return self;
}
