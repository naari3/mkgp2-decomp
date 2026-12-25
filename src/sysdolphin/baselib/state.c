#include "state.h"

#include "lobj.h"
#include "mobj.h"
#include "pobj.h"
#include "tev.h"
#include "texp.h"
#include "util.h"
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXPixel.h>
#include <dolphin/gx/GXTev.h>

static GXColor dark_matter = { 0x00, 0x00, 0x00, 0xFF };


struct matstate_t {
    GXColor ambient;
    GXColor diffuse;
    GXColor specular;
    u8 alpha;
    f32 shininess;
};
struct matstate_t matstate;

/* tev.c's; tev.h does not declare it */
void HSD_DisableChannel(GXChannelID chan);

/* The six channel descriptors are separate objects (the target addresses
 * them off the pooled .data base, which needs 3+ objects). */
static HSD_Chan chan_table = { NULL, GX_COLOR1, 0, { 0 }, { 0xFF, 0xFF, 0xFF, 0xFF }, GX_ENABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_NONE, GX_AF_SPEC };
static HSD_Chan chan_table_30 = { NULL, GX_COLOR0, 0, { 0 }, { 0xFF, 0xFF, 0xFF, 0xFF }, GX_ENABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_SPOT };
static HSD_Chan chan_table_60 = { NULL, GX_ALPHA0, 0, { 0 }, { 0 }, GX_ENABLE, GX_SRC_REG, GX_SRC_REG, 0, GX_DF_CLAMP, GX_AF_SPOT };
static HSD_Chan chan_table_90 = { NULL, GX_ALPHA0, 0, { 0 }, { 0 }, GX_DISABLE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_SPOT };
static HSD_Chan chan_table_C0 = { NULL, GX_COLOR0, 0, { 0 }, { 0xFF, 0xFF, 0xFF, 0xFF }, GX_DISABLE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE };
static HSD_Chan chan_table_F0 = { NULL, GX_ALPHA0, 0, { 0 }, { 0x00, 0x00, 0x00, 0xFF }, GX_DISABLE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE };


void HSD_SetupChannelMode(u32 rendermode)
{
    HSD_LObj* lobj;
    u32 diffuse_mode;
    u32 alpha_mode;
    int specular = 0;
    int alpha_chan = 0;
    int i;
    int max;
    u8 alpha;

    diffuse_mode = rendermode & RENDER_DIFFUSE_BITS;
    if (diffuse_mode == 0) {
        diffuse_mode = RENDER_DIFFUSE_MAT;
    }
    alpha_mode = rendermode & RENDER_ALPHA_BITS;
    if (alpha_mode == 0) {
        alpha_mode = diffuse_mode << 13;
    }

    if (rendermode & RENDER_SPECULAR) {
        chan_table.light_mask = HSD_LObjGetLightMaskSpecular();
        HSD_SetupChannel(&chan_table);
        specular = 1;
        max = HSD_LObjGetNbActive();
        for (i = 0; i < max; i++) {
            lobj = HSD_LObjGetActiveByIndex(i);
            if (lobj != NULL) {
                HSD_LObjSetup(lobj, lobj->color, matstate.shininess);
            }
        }
    }

    if (rendermode & RENDER_DIFFUSE) {
        lobj = HSD_LObjGetActiveByID(0x100);
        if (lobj != NULL && (lobj->flags & 4)) {
            HSD_MulColor(&matstate.ambient, &lobj->color,
                         &chan_table_30.amb_color);
        } else {
            chan_table_30.amb_color = dark_matter;
        }
        chan_table_30.mat_src = (diffuse_mode >> 1) & 1;
        chan_table_30.light_mask = HSD_LObjGetLightMaskDiffuse();
        HSD_SetupChannel(&chan_table_30);
        if (alpha_mode & RENDER_ALPHA_VTX) {
            chan_table_60.chan = GX_ALPHA1;
            alpha_chan = 1;
            HSD_SetupChannel(&chan_table_90);
        } else {
            chan_table_60.chan = GX_ALPHA0;
        }
        chan_table_60.light_mask = HSD_LObjGetLightMaskAlpha();
        if (lobj != NULL && (lobj->flags & 0x10)) {
            alpha = lobj->color.a;
        } else {
            alpha = 0;
        }
        if (chan_table_60.light_mask != 0) {
            chan_table_60.enable = GX_ENABLE;
            chan_table_60.mat_color.a = 0xFF;
            chan_table_60.amb_color.a = alpha;
        } else {
            chan_table_60.enable = GX_DISABLE;
            chan_table_60.mat_color.a = alpha;
        }
        HSD_SetupChannel(&chan_table_60);
    } else {
        chan_table_C0.mat_src = (diffuse_mode >> 1) & 1;
        HSD_SetupChannel(&chan_table_C0);
        chan_table_F0.mat_src = (alpha_mode >> 14) & 1;
        HSD_SetupChannel(&chan_table_F0);
    }

    if (specular) {
        if (!alpha_chan) {
            HSD_DisableChannel(GX_ALPHA1);
        }
        HSD_StateSetNumChans(2);
    } else if (alpha_chan) {
        HSD_DisableChannel(GX_COLOR1);
        HSD_StateSetNumChans(2);
    } else {
        HSD_DisableChannel(GX_COLOR1A1);
        HSD_StateSetNumChans(1);
    }
}

void HSD_SetupPEMode(u32 flags, HSD_PEDesc* pe)
{
    u8 zUpdate;
    int blend;

    if (pe != NULL) {
        HSD_StateSetColorUpdate(pe->flags & 1);
        HSD_StateSetAlphaUpdate(pe->flags & 2);
        HSD_StateSetDstAlpha(pe->flags & 4, pe->dst_alpha);
        HSD_StateSetBlendMode(pe->type, pe->src_factor, pe->dst_factor,
                              pe->logic_op);
        HSD_StateSetZMode(pe->flags & 0x10, pe->z_comp, pe->flags & 0x20);
        HSD_StateSetZCompLoc(pe->flags & 8);
        HSD_StateSetAlphaCompare(pe->alpha_comp0, pe->ref0, pe->alpha_op,
                                 pe->alpha_comp1, pe->ref1);
        HSD_StateSetDither(pe->flags & 0x40);
        return;
    }
    HSD_StateSetColorUpdate(1);
    HSD_StateSetAlphaUpdate(0);
    HSD_StateSetDstAlpha(0, 0U);
    if (flags & 0x40000000) {
        blend = 1;
    } else {
        blend = 0;
    }
    HSD_StateSetBlendMode(blend, 4U, 5U, 0xFU);
    zUpdate = (flags & 0x20000000) ? GX_FALSE : GX_TRUE;
    HSD_StateSetZMode(1, (flags & 0x08000000) ? 7 : 3, zUpdate);
    if (!(flags & 0x20000000) && (flags & 0x40000000)) {
        HSD_StateSetZCompLoc(0);
        HSD_StateSetAlphaCompare(4U, 0U, 0U, 4U, 0U);
    } else {
        HSD_StateSetZCompLoc(1);
        HSD_StateSetAlphaCompare(7U, 0U, 0U, 7U, 0U);
    }
    HSD_StateSetDither(0);
}

static inline void setupTevMode_last(void)
{
    if (!HSD_StateGetNumTevStages()) {
        HSD_TevDesc tevdesc;
        tevdesc.flags = 0;
        tevdesc.stage = HSD_StateAssignTev();
        tevdesc.coord = 0xFF;
        tevdesc.map = GX_TEXMAP_NULL;
        tevdesc.color = GX_COLOR0A0;
        tevdesc.u.tevop.tevmode = GX_PASSCLR;
        HSD_SetupTevStage(&tevdesc);
    }
}

void HSD_SetupRenderModeWithCustomPE(u32 rendermode, HSD_PEDesc* pe)
{
    setupTevMode_last();
    HSD_SetupPEMode(rendermode, pe);
    HSD_SetTevRegAll();
    HSD_StateSetNumTevStages();
    HSD_StateSetNumTexGens();
    HSD_SetupChannelMode(rendermode);
}

void HSD_SetupRenderMode(u32 rendermode)
{
    HSD_SetupRenderModeWithCustomPE(rendermode, NULL);
}

static inline f32 clampf(f32 x, f32 lo, f32 hi)
{
    if (x <= lo) {
        return lo;
    }
    if (x >= hi) {
        return hi;
    }
    return x;
}

void HSD_SetMaterialColor(GXColor ambient, GXColor diffuse, GXColor specular,
                          f32 alpha)
{
    matstate.ambient = ambient;
    matstate.diffuse = diffuse;
    matstate.specular = specular;
    matstate.alpha = 255.0F * clampf(alpha, 0.0F, 1.0F);
}

/* Preserve target tail padding without changing the byte cache alignment. */
static u32 state_cache_padding_word;
static u8 state_cache_padding_byte1;
static u8 state_cache_padding_byte0;
static u8 state_point_size;
static u8 state_line_width;
static int state_cull_mode;
static int state_blend_type;
static int state_src_factor;
static int state_dst_factor;
static int state_logic_op;
static u8 state_z_enable;
static int state_z_func;
static u8 state_z_update;
static int state_alpha_comp0;
static u8 state_alpha_ref0;
static int state_alpha_op;
static int state_alpha_comp1;
static u8 state_alpha_ref1;
static u8 state_color_update;
static u8 state_alpha_update;
static u8 state_enable_dst_alpha;
static u8 state_dst_alpha;
static u8 state_before_tex;
static u8 state_dither;

struct invalidate_funcs_t {
    int mask;
    void (*func)(void);
} invalidate_funcs[] = {
    { HSD_STATE_PRIMITIVE, _HSD_StateInvalidatePrimitive },
    { HSD_STATE_VTX_ATTR, _HSD_StateInvalidateVtxAttr },
    { HSD_STATE_COLOR_CHANNEL, _HSD_StateInvalidateColorChannel },
    { HSD_STATE_TEV_STAGE, _HSD_StateInvalidateTevStage },
    { HSD_STATE_TEV_REGISTER, _HSD_StateInvalidateTevRegister },
    { HSD_STATE_TEX_COORD_GEN, _HSD_StateInvalidateTexCoordGen },
    { HSD_STATE_RENDER_MODE, _HSD_StateInvalidateRenderMode },
    { HSD_STATE_NONE }
};

void HSD_SetMaterialShininess(f32 shininess)
{
    matstate.shininess = shininess;
}

void HSD_StateSetCullMode(int mode)
{
    if (state_cull_mode != mode) {
        GXSetCullMode(mode);
        state_cull_mode = mode;
    }
}

void HSD_StateSetBlendMode(int type, int src_factor, int dst_factor, int op)
{
    if (state_blend_type != type || state_src_factor != src_factor ||
        state_dst_factor != dst_factor || state_logic_op != op)
    {
        GXSetBlendMode(type, src_factor, dst_factor, op);
        state_blend_type = type;
        state_src_factor = src_factor;
        state_dst_factor = dst_factor;
        state_logic_op = op;
    }
}

void HSD_StateSetZMode(int enable, int func, int update)
{
    update = update ? GX_TRUE : GX_FALSE;
    enable = enable ? GX_TRUE : GX_FALSE;

    if (state_z_enable != (u32) enable || state_z_func != func ||
        state_z_update != (u32) update)
    {
        GXSetZMode(enable, func, update);
        state_z_enable = enable;
        state_z_func = func;
        state_z_update = update;
    }
}

void HSD_StateSetAlphaCompare(int comp0, u8 ref0, int op, int comp1, u8 ref1)
{
    if (state_alpha_comp0 != comp0 || state_alpha_ref0 != ref0 ||
        state_alpha_op != op || state_alpha_comp1 != comp1 ||
        state_alpha_ref1 != ref1)
    {
        GXSetAlphaCompare(comp0, ref0, op, comp1, ref1);
        state_alpha_comp0 = comp0;
        state_alpha_ref0 = ref0;
        state_alpha_op = op;
        state_alpha_comp1 = comp1;
        state_alpha_ref1 = ref1;
    }
}

void HSD_StateSetColorUpdate(int enable)
{
    enable = enable ? GX_TRUE : GX_FALSE;
    if (state_color_update != (u32) enable) {
        GXSetColorUpdate(enable);
        state_color_update = enable;
    }
}

void HSD_StateSetAlphaUpdate(int enable)
{
    enable = enable ? GX_TRUE : GX_FALSE;
    if (state_alpha_update != (u32) enable) {
        GXSetAlphaUpdate(enable);
        state_alpha_update = enable;
    }
}

void HSD_StateSetDstAlpha(int enable, u8 alpha)
{
    enable = enable ? GX_TRUE : GX_FALSE;
    if (state_enable_dst_alpha != (u32) enable || state_dst_alpha != alpha) {
        GXSetDstAlpha(enable, alpha);
        state_enable_dst_alpha = enable;
        state_dst_alpha = alpha;
    }
}

void HSD_StateSetZCompLoc(int before_tex)
{
    before_tex = before_tex ? GX_TRUE : GX_FALSE;
    if (state_before_tex != (u32) before_tex) {
        GXSetZCompLoc(before_tex);
        state_before_tex = (u8) before_tex;
    }
}

void HSD_StateSetDither(int dither)
{
    dither = dither ? GX_TRUE : GX_FALSE;
    if (state_dither != (u32) dither) {
        GXSetDither(dither);
        state_dither = dither;
    }
}

void _HSD_StateInvalidatePrimitive(void)
{
    state_line_width = 0;
    state_cull_mode = -1;
    state_point_size = 0xFF;
}

void _HSD_StateInvalidateVtxAttr(void)
{
    HSD_ClearVtxDesc();
}

void _HSD_StateInvalidateRenderMode(void)
{
    state_blend_type = -1;
    state_src_factor = -1;
    state_dst_factor = -1;
    state_logic_op = -1;
    state_z_enable = -1;
    state_z_func = -1;
    state_z_update = -1;
    state_alpha_comp0 = -1;
    state_alpha_ref0 = 0;
    state_alpha_op = -1;
    state_alpha_comp1 = -1;
    state_alpha_ref1 = 0;
    state_color_update = -1;
    state_alpha_update = -1;
    state_enable_dst_alpha = -1;
    state_dst_alpha = 0;
    state_before_tex = -1;
    state_dither = -1;
}

void HSD_StateInvalidate(int mask)
{
    int i;
    for (i = 0; invalidate_funcs[i].mask != HSD_STATE_NONE; i++) {
        if (mask & invalidate_funcs[i].mask) {
            invalidate_funcs[i].func();
        }
    }
}
