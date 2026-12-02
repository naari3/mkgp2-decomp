/* LookupCos (0x801868EC)
 *
 * 12-bit cos lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */

extern const float lbl_806D9270;
extern const float lbl_806D9274;
extern const float lbl_806D9290;
extern float g_sinLut[];

#pragma exceptions on
float LookupCos(float a) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9274 * a + lbl_806D9290)) & 0xFFF];
}
#pragma exceptions reset
