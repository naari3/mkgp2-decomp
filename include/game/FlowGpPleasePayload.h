#ifndef GAME_FLOWGPPLEASEPAYLOAD_H
#define GAME_FLOWGPPLEASEPAYLOAD_H
struct GpSpriteSlot {
    void *sprite;
    ~GpSpriteSlot() throw() { Sprite_Destroy(sprite, 1); }
};
struct GpTextPayload {
    int flags;
    GpSpriteSlot slot;
    char opaque[0x160 - 8];
    GpTextPayload(int);
};
struct GpPayloadHolder {
    GpTextPayload *p;
    GpPayloadHolder(GpTextPayload *q) : p(q) {}
    ~GpPayloadHolder() throw() { delete p; }
};

#endif
