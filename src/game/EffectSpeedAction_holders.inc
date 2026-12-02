/* Included by EffectSpeedAction_SpeedScale_Dtor.cpp (-inline deferred,
 * -sym on) between the two Reset methods. The inline mue holder destructor
 * is generated right after the SpeedInitOwner constructor whose cleanup
 * names it; the scale holder's, an ordinary definition, between the two
 * Resets. Their .text follows the main file's. */

/* 0x800656B8 */
inline SpeedMueHolder::~SpeedMueHolder() throw() { delete p; }

/* 0x80065748 */
SpeedScaleHolder::~SpeedScaleHolder() throw() { delete p; }
