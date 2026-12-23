#ifndef GAME_TYPES_GXCHANNEL_H
#define GAME_TYPES_GXCHANNEL_H

struct HSD_JObj;
struct HSD_DObj;

/* Binds a joint's display object for immediate drawing (extlib.cpp,
 * 0x8007D11C..0x8007DC08). `renderMode` goes to HSD_MObjSetup. */
class GXChannel {
public:
    GXChannel(HSD_JObj *jobj, HSD_DObj *dobj, unsigned int renderMode, unsigned char bind);
    ~GXChannel();
    int PushTransform(float m[3][4]);
    int Unbind();
    int Bind();

private:
    HSD_JObj *jobj;           /* 0x00 */
    HSD_DObj *dobj;           /* 0x04 */
    unsigned int renderMode;  /* 0x08 */
    unsigned char bound;      /* 0x0C */
    float (*viewMtx)[4];      /* 0x10: current CObj view matrix */
};

#endif /* GAME_TYPES_GXCHANNEL_H */
