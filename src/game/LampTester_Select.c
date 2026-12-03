/* Lamp test screen: the selected lamp; LampTester_Update indexes its
 * resource table with the int at 0x08. */
typedef struct LampTester {
    unsigned char pad_0[0x8];
    int selection; /* 0x08 */
} LampTester;

void LampTester_Select(LampTester *self, int value) {
    self->selection = value;
}
