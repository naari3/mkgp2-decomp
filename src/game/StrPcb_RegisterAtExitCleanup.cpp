/* The two StrPcb tick stamps at 0x806D1008/0x806D100C: global objects of a
 * class with a destructor (~BootWait, dtor_8002F978), so the unit's static initializer
 * registers them for destruction at exit. The StrPcb units read and write
 * them as plain words. */
struct StrPcbTick {
    unsigned int tick;
    ~StrPcbTick();
};

extern "C" {
StrPcbTick g_strPcbLastOutputTick;
StrPcbTick g_strPcbLastResponseTick;
}
