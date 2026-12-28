#ifndef GAME_INPUTJUMPMODE_H
#define GAME_INPUTJUMPMODE_H

enum {
    JUMP_INPUT_ACCEL_AND_BRAKE,
    JUMP_INPUT_ACCEL_ADD_BRAKE,
    JUMP_INPUT_DOUBLE_ACCEL
};

extern "C" {
int InputCmd_GetJumpMode(void);
void InputCmd_SetJumpMode(int jumpMode);
}

#endif /* GAME_INPUTJUMPMODE_H */
