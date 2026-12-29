#ifndef GAME_INCLUDE_TRIFORCE_AMBOOT_H
#define GAME_INCLUDE_TRIFORCE_AMBOOT_H

/* Declarations of amboot.c's functions that game units call
 * (the definitions' types; typedefs written as the builtins they name). */

#ifdef __cplusplus
extern "C" {
#endif
int AmBoot_Reboot(unsigned long mode, void *save);
int AmBoot_GetSavedRegion(void *buf);
const struct _GXRenderModeObj *AmBoot_GetRenderMode(unsigned long i);
#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_TRIFORCE_AMBOOT_H */
