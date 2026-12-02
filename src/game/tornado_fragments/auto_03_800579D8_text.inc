/* === extracted from auto_03_800579D8_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* --- extern decls: sda21-referenced data --- */
extern const float lbl_806D28CC;
extern const float lbl_806D28D0;
extern const float lbl_806D28F8;

/* --- function index (5 fns, .text 0x800579D8..0x80057A8C) ---
 * [  0] 0x800579D8 size:0x28    global TornadoEffect_SetColorY
 * [  1] 0x80057A00 size:0x8     global TornadoEffect_GetField114
 * [  2] 0x80057A08 size:0x10    global TornadoEffect_SetField114
 * [  3] 0x80057A18 size:0x34    global TornadoEffect_TriggerWheelScaleAnim
 * [  4] 0x80057A4C size:0x40    global TornadoEffect_SetColorRGBLerp
 */

/* --- forward decls --- */

/* --- asm function bodies (.text order = fn address order) --- */
/* 0x800579D8 size:0x28 */
void TornadoEffect_SetColorY(TornadoEffect *e, float y) {
    e->scaleMode = 1;
    e->targetScale.x = lbl_806D28CC;
    e->targetScale.y = y;
    e->targetScale.z = lbl_806D28CC;
    e->scale.x = lbl_806D28CC;
    e->scale.y = y;
    e->scale.z = lbl_806D28CC;
}

/* 0x80057A00 size:0x8 */
float TornadoEffect_GetField114(TornadoEffect *e) {
    return e->spinAngle;
}

/* 0x80057A08 size:0x10 */
void TornadoEffect_SetField114(TornadoEffect *e, float v) {
    e->previousSpinAngle = e->spinAngle;
    e->spinAngle = v;
}

/* 0x80057A18 size:0x34 */
void TornadoEffect_TriggerWheelScaleAnim(TornadoEffect *e, float v) {
    e->wheelScaleMode = 1;
    e->targetWheelScale = v;
    if (e->targetWheelScale > e->wheelScale) {
        e->wheelScaleStep = lbl_806D28D0;
    } else {
        e->wheelScaleStep = lbl_806D28F8;
    }
}

/* 0x80057A4C size:0x40 */
void TornadoEffect_SetColorRGBLerp(TornadoEffect *e, float r, float g, float b, unsigned char now) {
    if (now == 1) {
        e->scale.x = r;
        e->scale.y = g;
        e->scale.z = b;
        e->targetScale.x = r;
        e->targetScale.y = g;
        e->targetScale.z = b;
    } else {
        e->scaleMode = 3;
        e->targetScale.x = r;
        e->targetScale.y = g;
        e->targetScale.z = b;
    }
}

