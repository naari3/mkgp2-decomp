#ifndef GAME_TYPES_GXCHANNEL_H
#define GAME_TYPES_GXCHANNEL_H

struct HSD_JObj;
struct HSD_DObj;

/* Binds a joint's display object for immediate drawing (GXChannel_Init /
 * _Bind / _PushTransform / _Unbind; the C side is GXChannelPrivate.h). */
class GXChannel {
public:
    GXChannel(HSD_JObj *jobj, HSD_DObj *dobj, unsigned int flags, int bind);
    ~GXChannel();
    void PushTransform(float m[3][4]);

private:
    HSD_JObj *jobj;           /* 0x00 */
    HSD_DObj *dobj;           /* 0x04 */
    void *arg;                /* 0x08 */
    unsigned char bound;      /* 0x0C */
    float (*viewMtx)[4];      /* 0x10 */
};

#endif /* GAME_TYPES_GXCHANNEL_H */
