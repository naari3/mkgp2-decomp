/*
 * 0x8016B0A0..0x8016B32C: the scene's HSD fog object, kept in g_sceneFog
 * (apply/disable, start/end/type/colour setters, release, (re)create).
 */
extern "C" {
#include "game/SceneFog.h"

#include "game/types/HSD_ClassInfo.h"

typedef struct HsdFog {
    HSD_ClassInfo *methods;
    unsigned short ref_count;
    int type;
    void *fogAdj;
    float start;
    float end;
    struct RGBA8 {
        unsigned char r, g, b, a;
    } color;
} HsdFog;

HsdFog *g_sceneFog;
/* sysdolphin has no fog header here; HsdFog above is this file's view of HSD_Fog */
extern void HSD_FogSet(HsdFog *);
extern HsdFog *HSD_FogLoadDesc(void *);
extern HsdFog *HSD_FogAlloc(void);

typedef HsdFog::RGBA8 RGBA8;
} /* extern "C" */

static inline int ref_DEC(HsdFog *o) {
    unsigned char ret = o->ref_count == (unsigned short)-1;
    if (ret) {
        return ret;
    }
    ret = o->ref_count-- == 0;
    return ret;
}

static inline void HSDObj_Destroy(HsdFog *o) {
    if (o) {
        o->methods->release(o);
        o->methods->destroy(o);
    }
}

static inline void HSDObj_Release(HsdFog *o) {
    if (o) {
        if (ref_DEC(o)) {
            HSDObj_Destroy(o);
        }
    }
}

/* Makes the scene's fog from a fog description, or a default fog without one,
 * in place of any fog already made. */
void SceneFog_Create(void *desc) {
    if (g_sceneFog) {
        SceneFog_Release();
    }
    if (desc) {
        g_sceneFog = HSD_FogLoadDesc(desc);
    } else {
        g_sceneFog = HSD_FogAlloc();
    }
}

/* Turns the fog off and drops the scene's fog object. */
void SceneFog_Release(void) {
    if (g_sceneFog) {
        HSD_FogSet(0);
        HSDObj_Release(g_sceneFog);
    }
    g_sceneFog = 0;
}

static inline void Fog_SetType(HsdFog *o, int type) {
    if (o) {
        o->type = type;
    }
}

void SceneFog_SetType(int type) {
    if (g_sceneFog) {
        Fog_SetType(g_sceneFog, type);
    }
}

static inline void Fog_SetStart(HsdFog *o, float start) {
    if (o) {
        o->start = start;
    }
}

void SceneFog_SetStart(float start) {
    if (g_sceneFog) {
        Fog_SetStart(g_sceneFog, start);
    }
}

static inline void Fog_SetEnd(HsdFog *o, float end) {
    if (o) {
        o->end = end;
    }
}

void SceneFog_SetEnd(float end) {
    if (g_sceneFog) {
        Fog_SetEnd(g_sceneFog, end);
    }
}

static inline void Holder_SetColor(HsdFog *o, RGBA8 c) {
    if (o) {
        RGBA8 *dst = &o->color;
        dst->r = c.r;
        dst->g = c.g;
        dst->b = c.b;
        dst->a = c.a;
    }
}

/* The fog's colour (alpha 0). The SceneFog_Set* calls do nothing before
 * SceneFog_Create. */
void SceneFog_SetColor(unsigned char r, unsigned char g, unsigned char b) {
    HsdFog *o = g_sceneFog;
    if (o) {
        RGBA8 c = { 0 };
        c.r = r;
        c.g = g;
        c.b = b;
        Holder_SetColor(o, c);
    }
}

void SceneFog_Apply(void) {
    if (g_sceneFog) {
        HSD_FogSet(g_sceneFog);
    }
}

void SceneFog_Disable(void) {
    HSD_FogSet(0);
}
