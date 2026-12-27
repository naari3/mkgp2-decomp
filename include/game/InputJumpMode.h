#ifndef GAME_INPUTJUMPMODE_H
#define GAME_INPUTJUMPMODE_H

enum {
    JUMP_INPUT_ACCEL_AND_BRAKE,
    JUMP_INPUT_ACCEL_ADD_BRAKE,
    JUMP_INPUT_DOUBLE_ACCEL
};

#ifdef __cplusplus
extern "C" {
#endif
int InputCmd_GetJumpMode(void);
void InputCmd_SetJumpMode(int jumpMode);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INPUTJUMPMODE_H */
