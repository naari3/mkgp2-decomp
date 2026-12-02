typedef signed char s8;
typedef float f32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

void TexMgr_SetAngle(void *arg0, f32 farg0) {
    M2C_FIELD(arg0, f32 *, 0x14) = farg0;
}

void TexMgr_SetScale(void *arg0, f32 farg0, f32 farg1) {
    M2C_FIELD(arg0, f32 *, 0xC) = farg0;
    M2C_FIELD(arg0, f32 *, 0x10) = farg1;
}

void TexMgr_SetPosZ(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0) = farg0;
    M2C_FIELD(arg0, f32 *, 4) = farg1;
    M2C_FIELD(arg0, f32 *, 0x224) = farg2;
}

void TexMgr_SetPos(void *arg0, f32 farg0, f32 farg1) {
    M2C_FIELD(arg0, f32 *, 0) = farg0;
    M2C_FIELD(arg0, f32 *, 4) = farg1;
}
