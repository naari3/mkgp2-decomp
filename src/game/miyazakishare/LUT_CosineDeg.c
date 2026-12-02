extern float g_sinLut[];
extern const float lbl_806D9290;
extern const float lbl_806D9270;

float LUT_CosineDeg(float x) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9290 + x)) & 0xfff];
}
