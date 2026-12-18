/* The kart driver's two constructors, 0x80045E20..0x80045EB8: both forward
 * to the display base (DisplayStruct_Init); the full one then runs
 * KartDriver_InitFull. No allocation and no cleanup action. */

struct KartFullDisplay {
    unsigned char opaque[0x380];
    KartFullDisplay();
    /* Trivial destruction: the target has only a plain exception record. */
};

struct KartFullDriver : KartFullDisplay {
    KartFullDriver(int slot, int character, float* matrix,
                   int raceSlot, int displayMode, int modelMode);
    KartFullDriver();
};

extern "C" int KartDriver_InitFull(void* self, int slot, int character,
                                   float* matrix, int raceSlot,
                                   int displayMode, int modelMode);

KartFullDriver::KartFullDriver(int slot, int character, float* matrix,
                               int raceSlot, int displayMode, int modelMode)
    : KartFullDisplay()
{
    KartDriver_InitFull(this, slot, character, matrix,
                        raceSlot, displayMode, modelMode);
}

KartFullDriver::KartFullDriver()
    : KartFullDisplay()
{
}
