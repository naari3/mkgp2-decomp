#ifndef GAME_CMD_H
#define GAME_CMD_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void InputCmd_Dtor(void *, int);
unsigned char InputCmd_GetDetectedFlag(void *cmd);
void InputCmd_PushSample(void *, int, float, float, float);
void InputCmd_TickAndDetectAndClear(void *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CMD_H */
