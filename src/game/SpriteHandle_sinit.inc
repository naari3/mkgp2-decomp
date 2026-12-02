/* __sinit for this unit's static lists: LList[8] (SpriteHandle_bss_80657234), the 16-list
 * holder (lbl_806572A0) and the 600 resource slots (SpriteHandle_bss_806573E8), with their
 * destructor-chain records. Written out by hand like the other generated
 * helpers here (fn_80122204, fn_80121F54). */
extern "C" void fn_80122338(void) {
    __construct_array(SpriteHandle_bss_80657234, (void *)fn_801222F0, (void *)fn_8012223C, 0xC, 8);
    __register_global_object(0, (void *)fn_80122204, SpriteHandle_bss_80657228);
    __construct_array(lbl_806572A0, (void *)fn_801221D4, (void *)fn_80121FB4, 0xC, 0x10);
    __register_global_object(lbl_806572A0, (void *)fn_80121F54, lbl_80657294);
    __construct_array(SpriteHandle_bss_806573E8, (void *)fn_8011DF70, 0, 0x1C, 0x258);
}
