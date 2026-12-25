#ifndef GAME_PCBLISTENER_H
#define GAME_PCBLISTENER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TCPListenState;

#ifdef __cplusplus
extern "C" {
#endif

int PCBCheck_StateSet(TCPListenState* self);
const char *PcbListener_GetStateName(TCPListenState *self);
int PcbListener_TakeAcceptedSocket(TCPListenState* self);
unsigned char TCPListen_Poll(TCPListenState *self, unsigned char pause);

#ifdef __cplusplus
}
#endif

#endif /* GAME_PCBLISTENER_H */
