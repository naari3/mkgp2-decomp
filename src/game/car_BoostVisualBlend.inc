/* KartMovement_UpdateBoostVisualBlend (C; included at the end of car.cpp).
 * Under -sym on it gets the .text of this file, the last of the unit. */
void KartMovement_UpdateBoostVisualBlend(KartDriver *drv, KartMovement *mv, float *outA, float *outB, int *counter) { /* 0x80052DBC size:0x164 */
    int ticks = drv->gapToLeader;
    if (ticks <= 0) {
        g_boostBlendLevel = 0.0f;
        g_boostBlendScale = 0.0f;
        if (*counter > 0) {
            (*counter)--;
            mv->boostSpeed = sBoostVisualBlend[1];
            mv->boostAccel = sBoostVisualBlend[2];
            mv->boostGrip = sBoostVisualBlend[3];
            mv->wallDamping = 1.0f;
            *outA = sBoostVisualBlend[0];
        } else {
            mv->boostSpeed = 0.0f;
            mv->boostAccel = 0.0f;
            mv->boostGrip = -0.0015f;
            mv->wallDamping = 0.7f;
            *outA = -0.05f;
        }
    } else {
        float sat, s, inv, r, g, b, a;
        *counter = 120;
        sat = Saturate_Double((float)ticks - 1.0f, 0.0f, 2.0f);
        s = sat * lbl_806D2700;
        inv = 1.0f - s;
        a = inv * sBoostVisualBlend[0] + s * sBoostVisualBlend[4];
        r = inv * sBoostVisualBlend[1] + s * sBoostVisualBlend[5];
        g = inv * sBoostVisualBlend[2] + s * sBoostVisualBlend[6];
        b = inv * sBoostVisualBlend[3] + s * sBoostVisualBlend[7];
        mv->boostSpeed = r;
        mv->boostAccel = g;
        mv->boostGrip = b;
        mv->wallDamping = 1.0f;
        *outA = a;
        g_boostBlendLevel = sat;
        g_boostBlendScale = s;
    }
}
