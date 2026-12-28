#ifndef GAME_TYPES_KARTHELPER_H
#define GAME_TYPES_KARTHELPER_H

/* The kart's polymorphic display helpers (clFAllDisp, clMslDisp, clRubDisp,
 * clRubStar; KartDriver 0x35C..0x380). KartDriver::~KartDriver deletes them through
 * the virtual destructor; the item code switches them on and off. */
struct KartHelper {
    virtual ~KartHelper();
    unsigned char active;
};

#endif /* GAME_TYPES_KARTHELPER_H */
