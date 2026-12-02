/* LookupSin (0x80186928)
 *
 * 12-bit sin lookup into the shared LUT g_sinLut. Built with GC/2.6,
 * which schedules the constant loads ahead of the `stwu`.
 */

extern const float lbl_806D9270;
extern const float lbl_806D9274;

extern float g_sinLut[];

#pragma exceptions on
float LookupSin(float a) {
    return g_sinLut[(int)(lbl_806D9270 * (lbl_806D9274 * a)) & 0xFFF];
}
#pragma exceptions reset
