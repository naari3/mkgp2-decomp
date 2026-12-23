#ifndef GAME_TYPES_RENDERTARGETHOLDER_H
#define GAME_TYPES_RENDERTARGETHOLDER_H

/* The preview light set (RenderTargetSingleton.cpp): an HSD LObj and
 * whether it is the current light list. */
typedef struct RenderTargetHolder {
    unsigned char active;
    void *rt;
#ifdef __cplusplus
    RenderTargetHolder();
    void Free();
#endif
} RenderTargetHolder;

#endif /* GAME_TYPES_RENDERTARGETHOLDER_H */
