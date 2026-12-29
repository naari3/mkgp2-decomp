#ifndef GAME_SHADOWAREAMGR_H
#define GAME_SHADOWAREAMGR_H

/* Creating and removing the clShadowManager instance (clShadowManager.cpp). */
int ShadowAreaMgr_GetOrCreate(const char *archive);
int ShadowAreaMgr_Destroy(void);
extern "C" {
}

#endif /* GAME_SHADOWAREAMGR_H */
