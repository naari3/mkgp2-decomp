#ifndef GAME_SHADOWAREAMGR_H
#define GAME_SHADOWAREAMGR_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

unsigned char ShadowAreaMgr_QueryPoint(const class clShadowManager *mgr, float x, float y, float z);
int ShadowAreaMgr_Destroy(void);
/* teSingleton<clShadowManager>::ms_instance under its symbol name
 * (clShadowManager.cpp defines it through the singleton template). */
extern class clShadowManager *g_shadowAreaMgr;

#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

int ShadowAreaMgr_GetOrCreate(void *archive);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SHADOWAREAMGR_H */
