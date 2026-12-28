#ifndef GAME_TYPES_RENDERTARGETHOLDER_H
#define GAME_TYPES_RENDERTARGETHOLDER_H

/* The preview light set (RenderTargetSingleton.cpp): an HSD LObj and
 * whether it is the current light list. */
typedef struct RenderTargetHolder {
    unsigned char active;
    void *rt;
    RenderTargetHolder();
    void Free();

    void Deactivate();
    int Apply();
} RenderTargetHolder;

#endif /* GAME_TYPES_RENDERTARGETHOLDER_H */
