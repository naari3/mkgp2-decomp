/* KartMovement_UpdateCatchUp (included by car.cpp): the versus catch-up of
 * a kart behind the leading player (KartDriver::gapToLeader > 0). It raises
 * boostSpeed / boostAccel / boostGrip, drops the wall slowdown and returns in
 * *bonus what clCarObject adds to its coin bonus; after it catches up the
 * first step holds for *counter frames (120). g_catchUpLevel / g_catchUpScale
 * are how strong it is (0..2, 0..1).
 * Under -sym on it gets the .text of this file, the last of the unit. */
void KartMovement_UpdateCatchUp(KartDriver *drv, KartMovement *mv, float *bonus, float *unused, int *counter) {
    int ticks = drv->gapToLeader;
    if (ticks <= 0) {
        g_catchUpLevel = 0.0f;
        g_catchUpScale = 0.0f;
        if (*counter > 0) {
            (*counter)--;
            mv->boostSpeed = sCatchUpSteps[0].speed;
            mv->boostAccel = sCatchUpSteps[0].accel;
            mv->boostGrip = sCatchUpSteps[0].grip;
            mv->wallDamping = 1.0f;
            *bonus = sCatchUpSteps[0].bonus;
        } else {
            mv->boostSpeed = 0.0f;
            mv->boostAccel = 0.0f;
            mv->boostGrip = -0.0015f;
            mv->wallDamping = 0.7f;
            *bonus = -0.05f;
        }
    } else {
        float sat, s, inv, r, g, b, a;
        *counter = 120;
        sat = Saturate<float>((float)ticks - 1.0f, 0.0f, 2.0f);
        s = sat / 2.0f;
        inv = 1.0f - s;
        a = inv * sCatchUpSteps[0].bonus + s * sCatchUpSteps[1].bonus;
        r = inv * sCatchUpSteps[0].speed + s * sCatchUpSteps[1].speed;
        g = inv * sCatchUpSteps[0].accel + s * sCatchUpSteps[1].accel;
        b = inv * sCatchUpSteps[0].grip + s * sCatchUpSteps[1].grip;
        mv->boostSpeed = r;
        mv->boostAccel = g;
        mv->boostGrip = b;
        mv->wallDamping = 1.0f;
        *bonus = a;
        g_catchUpLevel = sat;
        g_catchUpScale = s;
    }
}
