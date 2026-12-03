#include "game/types/gx_data.h"
#include "game/types/VtxDesc.h"

#include "game/types/VtxAttrEntry.h"

#include "game/types/PObjView.h"

extern VtxAttrEntry g_dlistVtxAttrs[22];
extern unsigned int g_dlistVtxSize;
extern const char lbl_80376F9C[];
extern const char lbl_80376FB0[];
extern void DList_SetupVtxLayout(VtxDesc *verts);
extern void OSPanic(const char *file, int line, const char *msg, ...);

static inline unsigned char HasAttr(int attr) {
    int i;
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            return 1;
        }
    }
    return 0;
}

static inline unsigned char SetIndex(int attr, unsigned char *vtx, int idx) {
    int i;
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            if (g_dlistVtxAttrs[i].desc->type == 3) {
                GXDATA_SET_U16(vtx + g_dlistVtxAttrs[i].offset, idx);
                return 1;
            } else {
                *(unsigned char *)(vtx + g_dlistVtxAttrs[i].offset) = idx;
                return 1;
            }
        }
    }
    return 0;
}

static inline unsigned int CmdSize(unsigned char *p) {
    switch (*p) {
    case 0x00:
        return 1;
    case 0x61:
        return 5;
    case 0x08:
        return 6;
    case 0x10:
        return ((unsigned int)(GXDATA_U16(p + 1) + 1) * 32 + 40) / 8;
    case 0x20:
        return 5;
    case 0x28:
        return 5;
    case 0x30:
        return 5;
    case 0x38:
        return 5;
    }
    switch (*p & 0xf8) {
    case 0x80:
    case 0x90:
    case 0x98:
    case 0xa0:
    case 0xa8:
    case 0xb0:
    case 0xb8:
        return 0;
    }
    OSPanic(lbl_80376F9C, 0x103, lbl_80376FB0);
    return 0;
}

int DList_SetSequentialIndices(PObjView *pobj, int attr) {
    int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (SetIndex(attr, p, idx)) {
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}

#pragma push
#pragma use_lmw_stmw on

int DList_SetIndices(PObjView *pobj, int attr, unsigned short *indices, int count) {
    unsigned int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0 || indices == 0 || count <= 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (idx >= count) {
                return 0;
            }
            if (SetIndex(attr, p, *indices)) {
                indices++;
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw on

static inline unsigned char GetIndex(int attr, unsigned char *vtx, unsigned short *out) {
    int i;
    for (i = 0; i < 22; i++) {
        if (g_dlistVtxAttrs[i].desc == 0 || g_dlistVtxAttrs[i].desc->attr == 0xff) {
            break;
        }
        if (attr == g_dlistVtxAttrs[i].desc->attr) {
            if (g_dlistVtxAttrs[i].desc->type == 3) {
                *out = GXDATA_U16(vtx + g_dlistVtxAttrs[i].offset);
                return 1;
            } else {
                *out = *(unsigned char *)(vtx + g_dlistVtxAttrs[i].offset);
                return 1;
            }
        }
    }
    return 0;
}

int DList_GetIndices(PObjView *pobj, int attr, unsigned short *indices, int count) {
    unsigned int idx;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    unsigned int j;

    if (pobj == 0 || indices == 0 || count <= 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    if (!HasAttr(attr)) {
        return 0;
    }
    idx = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        p += 3;
        for (j = 0; j < n; j++) {
            if (idx >= count) {
                return 0;
            }
            if (GetIndex(attr, p, indices)) {
                indices++;
                idx++;
            } else {
                return 0;
            }
            p += g_dlistVtxSize;
        }
    }
    return 1;
}
#pragma pop

unsigned int DList_CountVertices(PObjView *pobj) {
    unsigned int count;
    unsigned char *p;
    unsigned char *end;
    unsigned int size;
    unsigned int n;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    count = 0;
    p = pobj->display;
    end = p + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        count += n;
        p += g_dlistVtxSize * n + 3;
    }
    return count;
}

unsigned int DList_CountFaces(PObjView *pobj) {
    unsigned int count;
    unsigned char *p;
    unsigned char *start;
    unsigned char *end;
    unsigned int size;
    unsigned int n;
    int prim;

    if (pobj == 0) {
        return 0;
    }
    DList_SetupVtxLayout(pobj->verts);
    if (g_dlistVtxSize == 0) {
        return 0;
    }
    count = 0;
    start = pobj->display;
    p = start;
    end = start + pobj->n_display * 32;
    while (p < end) {
        size = CmdSize(p);
        if (size != 0) {
            p += size;
            continue;
        }
        n = GXDATA_U16(p + 1);
        prim = *p & 0xf8;
        p += g_dlistVtxSize * n + 3;
        switch (prim) {
        case 0x80:
            count += n / 4;
            break;
        case 0x90:
            count += n / 3;
            break;
        case 0x98:
            count += n - 2;
            break;
        case 0xa0:
        case 0xa8:
        case 0xb0:
        case 0xb8:
            break;
        }
    }
    return count;
}

