/* __sinit for this unit's static lists: LList[8] (SpriteHandle_bss_80657234), the 16-list
 * holder (lbl_806572A0) and the 600 resource slots (SpriteHandle_bss_806573E8), with their
 * destructor-chain records. Written out by hand like the other generated
 * helpers here (LListArray8_Destroy, LListImpArray16_Destroy). */
extern "C" void __sinit_SpriteHandle_cpp(void) {
    __construct_array(SpriteHandle_bss_80657234, (void *)LList_Init, (void *)LList_Delete, 0xC, 8);
    __register_global_object(0, (void *)LListArray8_Destroy, SpriteHandle_bss_80657228);
    __construct_array(lbl_806572A0, (void *)LListImp_Init, (void *)LListImp_Delete, 0xC, 0x10);
    __register_global_object(lbl_806572A0, (void *)LListImpArray16_Destroy, lbl_80657294);
    __construct_array(SpriteHandle_bss_806573E8, (void *)ResourceSlot_Clear, 0, 0x1C, 0x258);
}
