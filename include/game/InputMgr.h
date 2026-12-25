#ifndef GAME_INPUTMGR_H
#define GAME_INPUTMGR_H

/* InputMgr.cpp: the input manager's per-player accessor. The manager holds
 * one clInputJAMMA; callers use it through its interface. */
struct InputManager;
#ifdef __cplusplus
class clInputInterface;
extern "C" {
#else
typedef struct clInputInterface clInputInterface;
#endif

clInputInterface *InputMgr_GetPlayer(struct InputManager *mgr, unsigned int playerIdx);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct InputManager *GetInputManager(void);

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void InputMgr_Init(void);
void InputMgr_Shutdown(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INPUTMGR_H */
