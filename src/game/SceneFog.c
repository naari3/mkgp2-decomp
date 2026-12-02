/*
 * 0x8016B0A0..0x8016B32C: the scene's HSD fog object, kept in g_sceneFog
 * (apply/disable, start/end/type/colour setters, release, (re)create).
 */

typedef struct HSDObjMethods {
    char pad[0x30];
    void (*release)(void *);
    void (*destroy)(void *);
} HSDObjMethods;

typedef struct HSDObj {
    HSDObjMethods *methods;
    unsigned short ref_count;
    char pad06[2];
    int type;
    char pad0C[4];
    float start;
    float end;
} HSDObj;

extern HSDObj *g_sceneFog;
extern void HSD_FogSet(HSDObj *);
extern HSDObj *HSD_FogLoadDesc(void *);
extern HSDObj *HSD_FogAlloc(void);

static inline int ref_DEC(HSDObj *o) {
    unsigned char ret = o->ref_count == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    ret = o->ref_count-- == 0;
    return ret;
}

static inline void HSDObj_Destroy(HSDObj *o) {
    if (o) {
        o->methods->release(o);
        o->methods->destroy(o);
    }
}

static inline void HSDObj_Release(HSDObj *o) {
    if (o) {
        if (ref_DEC(o)) {
            HSDObj_Destroy(o);
        }
    }
}

static inline void Holder_Release(void) {
    if (g_sceneFog) {
        HSD_FogSet(0);
        HSDObj_Release(g_sceneFog);
    }
    g_sceneFog = 0;
}

static inline void Fog_SetEnd(HSDObj *o, float v) {
    if (o) {
        o->end = v;
    }
}

static inline void Fog_SetStart(HSDObj *o, float v) {
    if (o) {
        o->start = v;
    }
}

static inline void Fog_SetType(HSDObj *o, int v) {
    if (o) {
        o->type = v;
    }
}

#pragma exceptions on

void SceneFog_Disable(void) {
    HSD_FogSet(0);
}

void SceneFog_Apply(void) {
    if (g_sceneFog) {
        HSD_FogSet(g_sceneFog);
    }
}

typedef struct RGBA8 {
    unsigned char r, g, b, a;
} RGBA8;

extern const RGBA8 lbl_806DCF40;

static inline RGBA8 RGBA8_Make(unsigned char r, unsigned char g, unsigned char b) {
    RGBA8 c = lbl_806DCF40;
    c.r = r;
    c.g = g;
    c.b = b;
    return c;
}

static inline void Holder_SetColor(HSDObj *o, RGBA8 c) {
    if (o) {
        RGBA8 *dst = (RGBA8 *)((char *)o + 0x18);
        dst->r = c.r;
        dst->g = c.g;
        dst->b = c.b;
        dst->a = c.a;
    }
}

void SceneFog_SetColor(unsigned char r, unsigned char g, unsigned char b) {
    HSDObj *o = g_sceneFog;
    if (o) {
        RGBA8 c = lbl_806DCF40;
        c.r = r;
        c.g = g;
        c.b = b;
        Holder_SetColor(o, c);
    }
}

void SceneFog_SetEnd(float v) {
    if (g_sceneFog) {
        Fog_SetEnd(g_sceneFog, v);
    }
}

void SceneFog_SetStart(float v) {
    if (g_sceneFog) {
        Fog_SetStart(g_sceneFog, v);
    }
}

void SceneFog_SetType(int v) {
    if (g_sceneFog) {
        Fog_SetType(g_sceneFog, v);
    }
}

void SceneFog_Release(void) {
    Holder_Release();
}

void SceneFog_Create(void *desc) {
    if (g_sceneFog) {
        Holder_Release();
    }
    if (desc) {
        g_sceneFog = HSD_FogLoadDesc(desc);
    } else {
        g_sceneFog = HSD_FogAlloc();
    }
}

#pragma exceptions reset
