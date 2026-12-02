/* TornadoEffect_ComposeRenderMatrix (0x80057A8C, size 0xA84): builds the render
 * matrix: scale, roll by the clamped lean angle, bob while spinning, translate
 * to the kart. */

extern double cos(double x);
extern double sin(double x);

typedef union { float m[4][4]; float f[16]; } TEMtx;
void TornadoEffect_ComposeRenderMatrix(const void *e, const TEMtx *src, TEMtx *out);

static inline void TE_MtxIdentity(TEMtx *a)
{
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            a->m[i][j] = 0.0f;
        }
    }
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}

static inline void TE_MtxMul(TEMtx *a, const TEMtx *b, float *t)
{
    const float *row;
    const float *column;
    float *output;
    const float *right = b->f;
    int n;
    int i;
    int j;
    n = 0;
    i = 0;
    row = a->f;
    output = t;
    for (; i < 4; i++) {
        column = right;

        for (j = 0; j < 4; j++, column++) {
            float value = row[0] * column[0];
            value += row[1] * column[4];
            value += row[2] * column[8];
            value += row[3] * column[12];
            output[n + j] = value;
        }
        row += 4;
        n += 4;
    }
    for (i = 0; i < 16; ++i) {
        a->f[i] = t[i];
    }
}

static inline void TE_MtxMulNested(TEMtx *a, const TEMtx *b, float *t)
{
    TE_MtxMul(a, b, t);
}

/* fakematch (hand): three things here are shaped for the register allocator
 * (docs/regalloc_patterns.md section 130).
 * - The body is an always-inline function, so `ap` and `rp` are compiler
 *   temporaries: only then does the row pointer of the matrix product merge
 *   with them (r30 and r19 are walked directly). natural: the body written
 *   straight into TornadoEffect_ComposeRenderMatrix with plain `&a` / `&r`.
 * - TE_MtxMulNested puts the second product one inline level deeper, which
 *   numbers its temporaries after those of the third product (rp in r19).
 *   natural: TE_MtxMul(rp, &a, t2).
 * - The kart position is read into a z/y/x struct through a pointer local, so
 *   the three floats stay on the stack at 0x10/0xC/0x8. natural: a Vec3 copy.
 * Not a fakematch: `const void *e`. A pointer-to-const parameter has its own
 * alias set in GC/2.6, which is why the three scale loads run between the
 * identity stores. */
#pragma push
#pragma inline_max_size(100000)
#pragma inline_max_total_size(100000)
#pragma always_inline on
static inline void TE_Body(const void *e, const TEMtx *src, TEMtx *out)
{
    float t2[16];
    float t3[16];
    TEMtx r;
    float t1[16];
    TEMtx a;
    TEMtx *rp;
    TEMtx *ap;
    void *st;
    float ang;
    int k;

    TE_MtxIdentity(out);
    out->m[0][0] *= 1.2f * TE_F(e, 0xEC);
    out->m[1][1] *= 1.2f * TE_F(e, 0xF0);
    out->m[2][2] *= 1.2f * TE_F(e, 0xF4);
    TE_MtxMul(out, src, t1);

    ap = &a;
    st = TE_PTR(TE_PTR(e, 0xC), 0x304);
    TE_MtxIdentity(&a);
    ang = 0.017453292519943295 * Saturate_Double(TE_F(e, 0x120), -10.0f, 10.0f);
    rp = &r;
    TE_MtxIdentity(&r);
    {
        float c = cos(ang);
        float s = sin(ang);
        r.m[0][0] = c;
        r.m[0][1] = s;
        r.m[1][1] = c;
        r.m[1][0] = -s;
    }
    TE_MtxMulNested(rp, &a, t2);

    a = r;
    TE_MtxMul(ap, out, t3);
    for (k = 0; k < 16; k++) {
        out->f[k] = ap->f[k];
    }

    if (TE_StateHasFlagLo(st, 0x10) == 1 || TE_StateHasFlagLo(st, 0x8) == 1) {
        float k = TE_F(e, 0x10C);
        if (TE_StateHasFlagLo(TE_PTR(TE_PTR(e, 0xC), 0x304), 0x10) == 1) {
            k *= 1.0f + (1.0f - (float)__fabs((float)sin(TE_F(e, 0x114))));
        }
        out->m[3][1] += TE_F(e, 0x18) * (k - 1.0f);
    }
    {
        struct TEVec3r { float z, y, x; } p;
        struct TEVec3r *pp = &p;
        pp->x = TE_F(st, 0x30);
        pp->y = TE_F(st, 0x34);
        pp->z = TE_F(st, 0x38);
        out->m[3][0] += pp->x;
        out->m[3][1] += pp->y;
        out->m[3][2] += pp->z;
    }
}

#pragma use_lmw_stmw on
void TornadoEffect_ComposeRenderMatrix(const void *e, const TEMtx *src, TEMtx *out)
{
    TE_Body(e, src, out);
}
#pragma pop
