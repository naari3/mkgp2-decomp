#ifndef GAME_RENDERTARGETSINGLETON_H
#define GAME_RENDERTARGETSINGLETON_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct RenderTargetHolder;
extern struct RenderTargetHolder *g_previewLight;
extern unsigned int g_previewLightRefCount;
extern char g_renderTargetLightDesc[];
}

#endif /* GAME_RENDERTARGETSINGLETON_H */
