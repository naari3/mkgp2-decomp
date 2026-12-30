/*
 * 0x8016B0A0..0x8016B32C: the scene's HSD fog object, kept in g_sceneFog
 * (apply/disable, start/end/type/colour setters, release, (re)create).
 */
#include "game/HsdRefInline.h"

#include "game/SceneFog.h"
extern "C" {

typedef struct HSD_Fog : HSD_Obj {
    int type;
    void *fogAdj;
    float start;
    float end;
    struct RGBA8 {
        unsigned char r, g, b, a;
    } color;
} HSD_Fog;

HSD_Fog *g_sceneFog;
/* sysdolphin has no fog header here; HSD_Fog above has the members this file uses */
extern void HSD_FogSet(HSD_Fog *);
extern HSD_Fog *HSD_FogLoadDesc(struct HSD_FogDesc *);
extern HSD_Fog *HSD_FogAlloc(void);

typedef HSD_Fog::RGBA8 RGBA8;
} /* extern "C" */

/* Makes the scene's fog from a fog description, or a default fog without one,
 * in place of any fog already made. */
void SceneFog_Create(struct HSD_FogDesc *desc) {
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
        HsdRef_Unref(g_sceneFog);
    }
    g_sceneFog = 0;
}

static void Fog_SetType(HSD_Fog *fog, int type) {
    if (fog) {
        fog->type = type;
    }
}

void SceneFog_SetType(int type) {
    if (g_sceneFog) {
        Fog_SetType(g_sceneFog, type);
    }
}

static void Fog_SetStart(HSD_Fog *fog, float start) {
    if (fog) {
        fog->start = start;
    }
}

void SceneFog_SetStart(float start) {
    if (g_sceneFog) {
        Fog_SetStart(g_sceneFog, start);
    }
}

static void Fog_SetEnd(HSD_Fog *fog, float end) {
    if (fog) {
        fog->end = end;
    }
}

void SceneFog_SetEnd(float end) {
    if (g_sceneFog) {
        Fog_SetEnd(g_sceneFog, end);
    }
}

static void Holder_SetColor(HSD_Fog *fog, RGBA8 rgba) {
    if (fog) {
        RGBA8 *dst = &fog->color;
        dst->r = rgba.r;
        dst->g = rgba.g;
        dst->b = rgba.b;
        dst->a = rgba.a;
    }
}

/* The fog's colour (alpha 0). The SceneFog_Set* calls do nothing before
 * SceneFog_Create. */
void SceneFog_SetColor(unsigned char r, unsigned char g, unsigned char b) {
    if (g_sceneFog) {
        RGBA8 c = { 0 };
        c.r = r;
        c.g = g;
        c.b = b;
        Holder_SetColor(g_sceneFog, c);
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
