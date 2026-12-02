#ifndef GAME_COINMILAGEFADETRACK_H
#define GAME_COINMILAGEFADETRACK_H
/* One animated value of the coin mileage menu nodes. Under -sym on the
 * inline constructor is this header's .text, after the main file. */
extern "C" {
extern const float lbl_806DB190;
extern const float lbl_806DB194;
}
struct FadeTrack {
    unsigned char active;
    float from;
    float to;
    float speed;
    float t;
    float value;
    FadeTrack() : speed(lbl_806DB190), t(lbl_806DB190) {}
    void Set(float f, float e, float s) {
        from = f;
        to = e;
        speed = s;
        t = lbl_806DB190;
        value = f;
        active = 1;
    }
    void Step() {
        if (active == 1) {
            value = from * (lbl_806DB194 - t) + to * t;
            t += speed;
            if (t > lbl_806DB194) {
                t = lbl_806DB194;
            }
        }
    }
};

#endif
