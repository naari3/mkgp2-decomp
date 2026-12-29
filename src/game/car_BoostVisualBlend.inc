/* KartMovement_UpdateBoostVisualBlend (included by car.cpp).
 * Under -sym on it gets the .text of this file, the last of the unit. */
extern "C" void KartMovement_UpdateBoostVisualBlend(KartDriver *drv, KartMovement *mv, float *outA, float *outB, int *counter) {
    int ticks = drv->gapToLeader;
    if (ticks <= 0) {
        g_boostBlendLevel = 0.0f;
        g_boostBlendScale = 0.0f;
        if (*counter > 0) {
            (*counter)--;
            mv->boostSpeed = sBoostVisualBlend[0].speed;
            mv->boostAccel = sBoostVisualBlend[0].accel;
            mv->boostGrip = sBoostVisualBlend[0].grip;
            mv->wallDamping = 1.0f;
            *outA = sBoostVisualBlend[0].visual;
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
        sat = Saturate<float>((float)ticks - 1.0f, 0.0f, 2.0f);
        s = sat / 2.0f;
        inv = 1.0f - s;
        a = inv * sBoostVisualBlend[0].visual + s * sBoostVisualBlend[1].visual;
        r = inv * sBoostVisualBlend[0].speed + s * sBoostVisualBlend[1].speed;
        g = inv * sBoostVisualBlend[0].accel + s * sBoostVisualBlend[1].accel;
        b = inv * sBoostVisualBlend[0].grip + s * sBoostVisualBlend[1].grip;
        mv->boostSpeed = r;
        mv->boostAccel = g;
        mv->boostGrip = b;
        mv->wallDamping = 1.0f;
        *outA = a;
        g_boostBlendLevel = sat;
        g_boostBlendScale = s;
    }
}
