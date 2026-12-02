/* === extracted from auto_03_800578C4_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- function index (3 fns, .text 0x800578C4..0x80057960) ---
 * [  0] 0x800578C4 size:0x10    global TornadoEffect_SetMatrixRow0_5c
 * [  1] 0x800578D4 size:0x8     global TornadoEffect_SetFieldAc
 * [  2] 0x800578DC size:0x84    global TornadoEffect_SetMatrix1c
 */

/* --- forward decls --- */

/* --- asm function bodies (.text order = fn address order) --- */
/* 0x800578C4 size:0x10 */
void TornadoEffect_SetMatrixRow0_5c(TornadoEffect *e, float x, float y, float z) {
    e->matrixRow.x = x;
    e->matrixRow.y = y;
    e->matrixRow.z = z;
}

/* 0x800578D4 size:0x8 */
void TornadoEffect_SetFieldAc(TornadoEffect *e, float v) {
    e->steer = v;
}

/* 0x800578DC size:0x84: copies a 4x4 matrix to e+0x1C. The pointer-to-const
 * source gets its own alias set (GC/2.6), so each load runs one ahead of the
 * previous store. */
void TornadoEffect_SetMatrix1c(TornadoEffect *e, const float *m) {
    e->modelMatrix[0] = m[0];
    e->modelMatrix[1] = m[1];
    e->modelMatrix[2] = m[2];
    e->modelMatrix[3] = m[3];
    e->modelMatrix[4] = m[4];
    e->modelMatrix[5] = m[5];
    e->modelMatrix[6] = m[6];
    e->modelMatrix[7] = m[7];
    e->modelMatrix[8] = m[8];
    e->modelMatrix[9] = m[9];
    e->modelMatrix[10] = m[10];
    e->modelMatrix[11] = m[11];
    e->modelMatrix[12] = m[12];
    e->modelMatrix[13] = m[13];
    e->modelMatrix[14] = m[14];
    e->modelMatrix[15] = m[15];
}

