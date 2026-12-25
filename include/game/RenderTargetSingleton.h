#ifndef GAME_RENDERTARGETSINGLETON_H
#define GAME_RENDERTARGETSINGLETON_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct RenderTargetHolder;
extern struct RenderTargetHolder *g_previewLight;
extern unsigned int g_previewLightRefCount;
extern char g_renderTargetLightDesc[];
#ifdef __cplusplus
}
#endif

#endif /* GAME_RENDERTARGETSINGLETON_H */
