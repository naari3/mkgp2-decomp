/* Item tick callbacks and aliases indexed by the game item id. */
#include "game/ItemClassTable.h"

/* Item names for the debug menus (.rodata 0x8032D370..0x8032D9C8). */

extern void BananaTriple_Dispatch_32to36(struct ItemObject *);
extern void BombItem_DropAndSpawnExplosionTick(struct ItemObject *);
extern void BombItem_Tick(struct ItemObject *);
extern void BombItem_Update(struct ItemObject *);
extern void BoomerangItem_Tick(struct ItemObject *);
extern void EggItem_Dispatch_3B3C(struct ItemObject *);
extern void GabyouItem_Dispatch_2Eto31(struct ItemObject *);
extern void GabyouItem_Tick(struct ItemObject *);
extern void GabyouItem_Update(struct ItemObject *);
extern void GabyouTripleParent_Update(struct ItemObject *);
extern void HandOverItem_Tick(struct ItemObject *);
extern void HeartCompoundItem_Update(struct ItemObject *);
extern void ItemObject_TickHornBlastShockwave(struct ItemObject *);
extern void ItemObject_Tick_AwaitInitThenFree(struct ItemObject *);
extern void ItemObject_Tick_Dispatch16To1d(struct ItemObject *);
extern void ItemObject_Tick_Dispatch1eTo23(struct ItemObject *);
extern void ItemObject_Tick_Dispatch24To29(struct ItemObject *);
extern void ItemObject_Tick_DispatchShellGroup(struct ItemObject *);
extern void ItemObject_Tick_DispatchcTo15(struct ItemObject *);
extern void ItemObject_Tick_Kind2b_Teresa(struct ItemObject *);
extern void ItemObject_Tick_Kind2c_Horn(struct ItemObject *);
extern void ItemObject_Tick_Kind2d_ChainShellPair(struct ItemObject *);
extern void ItemObject_Tick_Kind3b_Dossun(struct ItemObject *);
extern void ItemObject_Tick_Kind3c_OnchiSpeaker(struct ItemObject *);
extern void ItemObject_Tick_Kind3dTo3f_GreenShell(struct ItemObject *);
extern void ItemObject_Tick_Kind40_Enraku(struct ItemObject *);
extern void ItemObject_Tick_Kind41_KuppaShell(struct ItemObject *);
extern void KartImpactRingItem_Update(struct ItemObject *);
extern void MukadeItem_Dispatch_3839(struct ItemObject *);
extern void PowItem_Update(struct ItemObject *);
extern void ShellItem_Update(struct ItemObject *);
extern void StarItem_Tick(struct ItemObject *);
extern void TaruItem_Dispatch_25(struct ItemObject *);
extern void TornadoItem_HoldTick(struct ItemObject *);
extern void TornadoLaunch_Tick(struct ItemObject *);
extern void ItemObject_NullTick(struct ItemObject *);
extern void Item_Tick_KinokoNoKona(struct ItemObject *);
extern void Item_Tick_SealMissile(struct ItemObject *);
extern void Item_Tick_KartPart(struct ItemObject *);
extern void Item_Tick_WaraiBukuro(struct ItemObject *);
extern void Item_Tick_FireBall(struct ItemObject *);
extern void Item_Tick_RarryX(struct ItemObject *);
extern void Item_Tick_BikuuriBallBurst(struct ItemObject *);
extern void Item_Tick_SwarmCloud(struct ItemObject *);
extern void Item_Tick_Explosion(struct ItemObject *);
extern void Item_Tick_KannsyakuDama(struct ItemObject *);
extern void Item_Tick_PetitMonster(struct ItemObject *);
extern void Item_Tick_BossGaraga(struct ItemObject *);
extern void Item_Tick_Killer2Shot(struct ItemObject *);
extern void Item_Tick_Hou2(struct ItemObject *);
extern void Item_Tick_Kumo(struct ItemObject *);
extern void Item_Tick_ItemFuuinMisile(struct ItemObject *);
extern void Item_Tick_HanakusoBakudan(struct ItemObject *);
extern void Item_Tick_Pooka(struct ItemObject *);
extern void Item_Tick_NazoNoTamago(struct ItemObject *);
extern void Item_Tick_PrincessBird(struct ItemObject *);
extern void Item_Tick_BikuuriBall(struct ItemObject *);
extern void Item_Tick_Bero(struct ItemObject *);
extern void Item_Tick_Triple(struct ItemObject *);
extern void Item_Tick_SuperStar(struct ItemObject *);
extern void Item_Tick_HigeMissile(struct ItemObject *);
extern void Item_Tick_PumpShot(struct ItemObject *);
extern void Item_Tick_Pump(struct ItemObject *);
extern void Item_Tick_UsaMimi(struct ItemObject *);
extern void Item_Tick_GunyaGummi(struct ItemObject *);
extern void Item_Tick_EiyoDrink(struct ItemObject *);
extern void Item_Tick_NezumiBakudan(struct ItemObject *);
extern void Item_Tick_NiseMarioCoin(struct ItemObject *);
extern void Item_Tick_BikuriHako(struct ItemObject *);
extern void Item_Tick_Magnet(struct ItemObject *);
extern void Item_Tick_BananaTrain(struct ItemObject *);
extern void Item_Tick_OjamaFrame(struct ItemObject *);
extern void Item_Tick_Kamen(struct ItemObject *);
extern void Item_Tick_MameDrink(struct ItemObject *);
extern void Item_Tick_TibikkoGusuri(struct ItemObject *);
extern void Item_Tick_UniboAttached(struct ItemObject *);
extern void Item_Tick_Unibo(struct ItemObject *);
extern void Item_Tick_Bagubaguti(struct ItemObject *);
extern void Item_Tick_MameBlock(struct ItemObject *);

extern char lbl_806D5978[];
extern char lbl_806D5980[];
extern char lbl_806D5988[];
extern char lbl_806D5990[];
extern char lbl_806D5998[];
extern char lbl_806D59A0[];
extern char lbl_806D59A8[];
extern char lbl_806D59B0[];
extern char lbl_806D59B8[];
extern char lbl_806D59C0[];
extern char lbl_806D59C8[];
extern char lbl_806D59D0[];
extern char lbl_806D59D8[];
extern char lbl_806D59E0[];
extern char lbl_806D59E4[];
extern char lbl_806D59EC[];
extern char lbl_806D59F4[];
extern char lbl_806D59FC[];
extern char lbl_806D5A04[];
extern char lbl_806D5A0C[];
extern char lbl_806D5A14[];
extern char lbl_806D5A1C[];
extern char lbl_806D5A24[];
extern char lbl_806D5A28[];
extern char lbl_806D5A30[];
extern char lbl_806D5A38[];
extern char lbl_806D5A40[];
extern char lbl_806D5A48[];
extern char lbl_806D5A50[];
extern char lbl_806D5A58[];
extern char lbl_806D5A60[];
extern char lbl_806D5A68[];
extern char lbl_806D5A70[];
extern char lbl_806D5A78[];

ItemClassRow g_itemClassTable[278] = {
    { ItemObject_Tick_AwaitInitThenFree, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D5978, 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "hammer (L)", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "hammer (M)", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "kinoko hammer", 2, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "pikopiko hammer", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "pikopiko hammer (W)", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "10t hammer", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "monster hammer", 2, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "dengeki stick", 3, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, lbl_806D5980, 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "frying pan", 4, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "biyoyon punch", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, lbl_806D5988, 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, lbl_806D5990, 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, "power esa", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, "monster esa", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, "star banana", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, lbl_806D5998, 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, "honoo no moto", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 1, -1, { 0, 0, 0 }, "oisii banana", 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, lbl_806D59A0, 0, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchcTo15, 1, 3, 0, 0, -1, { 0, 0, 0 }, "princess drink", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "miracle kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 11, 0, 0, -1, { 0, 0, 0 }, "dash kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "genki kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "kyodaika kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "kyuusyuu kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "nurunuru kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "toumei kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch16To1d, 1, 3, 0, 0, -1, { 0, 0, 0 }, "heavy kinoko", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, "wario car", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, "shell body", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, "tamago body", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, "reikonka", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, lbl_806D59A8, 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch1eTo23, 1, 4, 0, 0, -1, { 0, 0, 0 }, "hansya shield", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, lbl_806D59B0, 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, "special coin (L)", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, "special coin (M)", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, lbl_806D59B8, 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, "monster shield", 0, { 0, 0, 0 } },
    { ItemObject_Tick_Dispatch24To29, 1, 2, 0, 0, -1, { 0, 0, 0 }, "uso alarm", 0, { 0, 0, 0 } },
    { ItemObject_TickHornBlastShockwave, 1, 10, 0, 0, -1, { 0, 0, 0 }, lbl_806D59C0, 0, { 0, 0, 0 } },
    { ItemObject_Tick_Kind2b_Teresa, 1, 5, 0, 0, 6, { 0, 0, 0 }, lbl_806D59C8, 2, { 0, 0, 0 } },
    { ItemObject_Tick_Kind2c_Horn, 1, 4, 0, 1, -1, { 0, 0, 0 }, lbl_806D59D0, 2, { 0, 0, 0 } },
    { ItemObject_Tick_Kind2d_ChainShellPair, 1, 5, 0, 0, 6, { 0, 0, 0 }, "harisenbon", 2, { 0, 0, 0 } },
    { GabyouItem_Dispatch_2Eto31, 1, 5, 0, 0, 6, { 0, 0, 0 }, "jigen bakudan (SMALL)", 0, { 0, 0, 0 } },
    { GabyouItem_Dispatch_2Eto31, 1, 5, 0, 0, 6, { 0, 0, 0 }, "jigen bakudan (BIG)", 0, { 0, 0, 0 } },
    { GabyouItem_Dispatch_2Eto31, 1, 5, 0, 0, 6, { 0, 0, 0 }, "handle kin", 0, { 0, 0, 0 } },
    { GabyouItem_Dispatch_2Eto31, 1, 5, 0, 0, 6, { 0, 0, 0 }, "memai kin", 0, { 0, 0, 0 } },
    { BananaTriple_Dispatch_32to36, 1, 7, 0, 1, 2, { 0, 0, 0 }, lbl_806D59D8, 2, { 0, 0, 0 } },
    { BananaTriple_Dispatch_32to36, 1, 7, 0, 1, 2, { 0, 0, 0 }, "gold banana", 2, { 0, 0, 0 } },
    { BananaTriple_Dispatch_32to36, 1, 7, 0, 1, -1, { 0, 0, 0 }, "jumbo banana", 2, { 0, 0, 0 } },
    { BananaTriple_Dispatch_32to36, 0, 0, 0, 0, 6, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { BananaTriple_Dispatch_32to36, 0, 0, 0, 0, 6, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { TaruItem_Dispatch_25, 1, 5, 1, 1, -1, { 0, 0, 0 }, lbl_806D59E4, 3, { 0, 0, 0 } },
    { EggItem_Dispatch_3B3C, 1, 5, 1, 0, -1, { 0, 0, 0 }, "gorogor tamago", 3, { 0, 0, 0 } },
    { MukadeItem_Dispatch_3839, 1, 5, 0, 0, 6, { 0, 0, 0 }, lbl_806D59EC, 2, { 0, 0, 0 } },
    { MukadeItem_Dispatch_3839, 1, 5, 0, 0, 6, { 0, 0, 0 }, "gold tarai", 2, { 0, 0, 0 } },
    { ItemObject_Tick_Kind3b_Dossun, 1, 7, 0, 0, -1, { 0, 0, 0 }, lbl_806D59F4, 3, { 0, 0, 0 } },
    { ItemObject_Tick_Kind3c_OnchiSpeaker, 1, 5, 0, 0, 6, { 0, 0, 0 }, "onchi speaker", 2, { 0, 0, 0 } },
    { ItemObject_Tick_Kind3dTo3f_GreenShell, 1, 5, 0, 0, -1, { 0, 0, 0 }, "midori koura", 3, { 0, 0, 0 } },
    { ItemObject_Tick_Kind3dTo3f_GreenShell, 1, 5, 0, 0, -1, { 0, 0, 0 }, "black koura", 3, { 0, 0, 0 } },
    { ItemObject_Tick_Kind3dTo3f_GreenShell, 1, 5, 0, 0, -1, { 0, 0, 0 }, "gold koura", 3, { 0, 0, 0 } },
    { ItemObject_Tick_Kind40_Enraku, 1, 7, 0, 1, -1, { 0, 0, 0 }, lbl_806D59FC, 2, { 0, 0, 0 } },
    { ItemObject_Tick_Kind41_KuppaShell, 1, 5, 1, 0, -1, { 0, 0, 0 }, "kuppa no koura", 3, { 0, 0, 0 } },
    { HeartCompoundItem_Update, 1, 2, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A04, 0, { 0, 0, 0 } },
    { GabyouItem_Update, 1, 7, 0, 0, -1, { 0, 0, 0 }, "block (L)", 3, { 0, 0, 0 } },
    { GabyouItem_Update, 1, 7, 0, 0, -1, { 0, 0, 0 }, "block (M)", 3, { 0, 0, 0 } },
    { KartImpactRingItem_Update, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { GabyouTripleParent_Update, 1, 7, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A0C, 2, { 0, 0, 0 } },
    { ShellItem_Update, 1, 5, 1, 0, -1, { 0, 0, 0 }, "doku kinoko", 2, { 0, 0, 0 } },
    { ShellItem_Update, 1, 6, 0, 0, -1, { 0, 0, 0 }, "genkaku kinoko", 2, { 0, 0, 0 } },
    { ShellItem_Update, 0, 0, 0, 0, 6, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { PowItem_Update, 1, 7, 0, 0, -1, { 0, 0, 0 }, "nebaneba oil", 2, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { BombItem_Update, 1, 7, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A14, 3, { 0, 0, 0 } },
    { TornadoLaunch_Tick, 1, 5, 0, 0, 6, { 0, 0, 0 }, lbl_806D5A1C, 4, { 0, 0, 0 } },
    { TornadoItem_HoldTick, 1, 5, 0, 0, -1, { 0, 0, 0 }, "tatumaki", 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 3, { 0, 0, 0 } },
    { GabyouItem_Tick, 1, 6, 0, 0, 2, { 0, 0, 0 }, lbl_806D5A24, 2, { 0, 0, 0 } },
    { BombItem_DropAndSpawnExplosionTick, 0, 10, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A28, 0, { 0, 0, 0 } },
    { BombItem_Tick, 1, 4, 0, 0, -1, { 0, 0, 0 }, "high beam", 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { HandOverItem_Tick, 1, 2, 0, 0, -1, { 0, 0, 0 }, "magic hand", 2, { 0, 0, 0 } },
    { StarItem_Tick, 1, 5, 0, 1, 6, { 0, 0, 0 }, "rakugaki pen", 2, { 0, 0, 0 } },
    { BoomerangItem_Tick, 1, 7, 0, 0, -1, { 0, 0, 0 }, "pakkun flower", 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_KinokoNoKona, 1, 7, 0, 0, -1, { 0, 0, 0 }, "kinoko no kona", 2, { 0, 0, 0 } },
    { Item_Tick_SealMissile, 1, 5, 0, 1, 6, { 0, 0, 0 }, "jump fuuin misile", 2, { 0, 0, 0 } },
    { Item_Tick_SealMissile, 1, 5, 0, 1, 6, { 0, 0, 0 }, lbl_806D5A30, 2, { 0, 0, 0 } },
    { Item_Tick_KartPart, 1, 5, 0, 0, 6, { 0, 0, 0 }, "onboro handle", 2, { 0, 0, 0 } },
    { Item_Tick_KartPart, 1, 5, 0, 0, 6, { 0, 0, 0 }, "dekatibi tiya", 2, { 0, 0, 0 } },
    { Item_Tick_KartPart, 1, 5, 0, 0, 6, { 0, 0, 0 }, "kakukaku tiya", 2, { 0, 0, 0 } },
    { Item_Tick_WaraiBukuro, 1, 5, 0, 0, 6, { 0, 0, 0 }, "warai bukuro", 2, { 0, 0, 0 } },
    { Item_Tick_FireBall, 1, 5, 1, 0, -1, { 0, 0, 0 }, "fire ball (M)", 3, { 0, 0, 0 } },
    { Item_Tick_FireBall, 1, 5, 1, 0, -1, { 0, 0, 0 }, "fire ball (L)", 3, { 0, 0, 0 } },
    { Item_Tick_RarryX, 1, 3, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A38, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_Explosion, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { Item_Tick_Explosion, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { Item_Tick_SwarmCloud, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_SwarmCloud, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_SwarmCloud, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_BikuuriBallBurst, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 0, { 0, 0, 0 } },
    { Item_Tick_KannsyakuDama, 1, 7, 0, 0, -1, { 0, 0, 0 }, "kannsyaku dama", 2, { 0, 0, 0 } },
    { Item_Tick_PetitMonster, 1, 5, 1, 0, -1, { 0, 0, 0 }, "petit monster", 3, { 0, 0, 0 } },
    { Item_Tick_BossGaraga, 1, 5, 0, 0, -1, { 0, 0, 0 }, "boss garaga", 2, { 0, 0, 0 } },
    { Item_Tick_Hou2, 1, 9, 0, 1, -1, { 0, 0, 0 }, "banana hou 2", 0, { 0, 0, 0 } },
    { Item_Tick_Hou2, 1, 9, 0, 1, -1, { 0, 0, 0 }, "doku banana hou 2", 0, { 0, 0, 0 } },
    { Item_Tick_Hou2, 1, 9, 0, 1, -1, { 0, 0, 0 }, "kinoko hou 2", 0, { 0, 0, 0 } },
    { Item_Tick_Hou2, 1, 9, 0, 1, -1, { 0, 0, 0 }, "killer 2", 0, { 0, 0, 0 } },
    { Item_Tick_Killer2Shot, 0, 0, 0, 0, -1, { 0, 0, 0 }, lbl_806D59E0, 3, { 0, 0, 0 } },
    { Item_Tick_Kumo, 1, 5, 0, 0, 6, { 0, 0, 0 }, lbl_806D5A40, 2, { 0, 0, 0 } },
    { Item_Tick_Kumo, 1, 5, 0, 0, 6, { 0, 0, 0 }, "yuki gumo", 2, { 0, 0, 0 } },
    { Item_Tick_Kumo, 1, 5, 0, 0, 6, { 0, 0, 0 }, "ama gumo", 2, { 0, 0, 0 } },
    { Item_Tick_ItemFuuinMisile, 1, 5, 0, 0, 6, { 0, 0, 0 }, "item fuuin misile", 2, { 0, 0, 0 } },
    { Item_Tick_HanakusoBakudan, 1, 5, 1, 0, -1, { 0, 0, 0 }, "hanakuso bakudan", 3, { 0, 0, 0 } },
    { Item_Tick_Pooka, 1, 5, 1, 0, -1, { 0, 0, 0 }, lbl_806D5A48, 3, { 0, 0, 0 } },
    { Item_Tick_NazoNoTamago, 1, 7, 0, 0, -1, { 0, 0, 0 }, "nazo no tamago", 2, { 0, 0, 0 } },
    { Item_Tick_PrincessBird, 1, 5, 1, 0, -1, { 0, 0, 0 }, "princess bird", 3, { 0, 0, 0 } },
    { Item_Tick_BikuuriBall, 1, 7, 0, 0, 2, { 0, 0, 0 }, "bikuuri ball", 3, { 0, 0, 0 } },
    { Item_Tick_Bero, 1, 1, 0, 1, 9, { 0, 0, 0 }, lbl_806D5A50, 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple shell", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 7, 0, 1, 2, { 0, 0, 0 }, "triple banana", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 3, 0, 0, -1, { 0, 0, 0 }, "triple kinoko", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 6, 0, 0, 2, { 0, 0, 0 }, "triple pie", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple tarai", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 7, 0, 1, -1, { 0, 0, 0 }, "triple enmaku", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple teresa", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 7, 0, 0, -1, { 0, 0, 0 }, "triple gabyou", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple kakukaku tiya", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple harisenbon", 0, { 0, 0, 0 } },
    { StarItem_Tick, 1, 5, 0, 1, -1, { 0, 0, 0 }, "triple rakugaki pen", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple tatumaki", 0, { 0, 0, 0 } },
    { Item_Tick_Triple, 1, 5, 0, 0, -1, { 0, 0, 0 }, "triple kuro koura", 0, { 0, 0, 0 } },
    { Item_Tick_HigeMissile, 1, 5, 1, 0, -1, { 0, 0, 0 }, "hige missile", 3, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, lbl_806D5A58, 4, { 0, 0, 0 } },
    { Item_Tick_NiseMarioCoin, 1, 7, 0, 0, 2, { 0, 0, 0 }, "nise mario coin", 3, { 0, 0, 0 } },
    { Item_Tick_EiyoDrink, 1, 4, 0, 0, -1, { 0, 0, 0 }, "eiyo drink", 0, { 0, 0, 0 } },
    { Item_Tick_Unibo, 1, 4, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A60, 0, { 0, 0, 0 } },
    { Item_Tick_UniboAttached, 0, 1, 0, 0, 0, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_MameBlock, 1, 5, 1, 0, -1, { 0, 0, 0 }, "mame block", 2, { 0, 0, 0 } },
    { ItemObject_Tick_DispatchShellGroup, 1, 1, 0, 1, 1, { 0, 0, 0 }, "dodeka enpitu", 3, { 0, 0, 0 } },
    { Item_Tick_Bagubaguti, 1, 7, 0, 0, 2, { 0, 0, 0 }, "bagubaguti", 2, { 0, 0, 0 } },
    { Item_Tick_MameDrink, 1, 4, 0, 0, -1, { 0, 0, 0 }, "mame drink", 0, { 0, 0, 0 } },
    { Item_Tick_TibikkoGusuri, 1, 5, 0, 0, 6, { 0, 0, 0 }, "tibikko gusuri", 2, { 0, 0, 0 } },
    { Item_Tick_Kamen, 1, 5, 0, 0, 6, { 0, 0, 0 }, lbl_806D5A68, 2, { 0, 0, 0 } },
    { Item_Tick_OjamaFrame, 1, 5, 0, 0, 6, { 0, 0, 0 }, "ojama frame", 2, { 0, 0, 0 } },
    { Item_Tick_UsaMimi, 1, 5, 0, 0, 6, { 0, 0, 0 }, "usa mimi", 2, { 0, 0, 0 } },
    { Item_Tick_NezumiBakudan, 1, 7, 0, 0, 2, { 0, 0, 0 }, "nezumi bakudan", 3, { 0, 0, 0 } },
    { Item_Tick_BikuriHako, 1, 7, 0, 0, 2, { 0, 0, 0 }, "bikuri hako", 2, { 0, 0, 0 } },
    { Item_Tick_GunyaGummi, 1, 5, 0, 0, 6, { 0, 0, 0 }, "gunya gummi", 2, { 0, 0, 0 } },
    { Item_Tick_SuperStar, 1, 2, 0, 0, -1, { 0, 0, 0 }, "super star", 0, { 0, 0, 0 } },
    { Item_Tick_Magnet, 1, 4, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A70, 0, { 0, 0, 0 } },
    { Item_Tick_BananaTrain, 1, 7, 0, 0, -1, { 0, 0, 0 }, "banana train", 2, { 0, 0, 0 } },
    { ItemObject_NullTick, 0, 1, 0, 0, 0, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { Item_Tick_Pump, 1, 4, 0, 0, -1, { 0, 0, 0 }, lbl_806D5A78, 0, { 0, 0, 0 } },
    { Item_Tick_PumpShot, 0, 0, 0, 0, 0, { 0, 0, 0 }, lbl_806D59E0, 2, { 0, 0, 0 } },
    { 0, 0, -1, 0, 255, -1, { 0, 0, 0 }, "no equip", 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } },
    { 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0, { 0, 0, 0 } }
};
ItemAliasEntry g_itemAliasTable[156] = {
    { 0, 0, 0 },
    { 61, 61, 159 },
    { 50, 50, 160 },
    { 78, 78, 161 },
    { 78, 79, 265 },
    { 62, 62, 162 },
    { 109, 109, 163 },
    { 109, 54, 163 },
    { 63, 63, 164 },
    { 51, 51, 165 },
    { 108, 108, 166 },
    { 108, 53, 166 },
    { 58, 58, 171 },
    { 82, 82, 167 },
    { 82, 83, 266 },
    { 80, 80, 168 },
    { 57, 57, 169 },
    { 64, 64, 170 },
    { 64, 101, 267 },
    { 43, 43, 172 },
    { 93, 93, 173 },
    { 92, 92, 174 },
    { 91, 91, 175 },
    { 45, 45, 176 },
    { 44, 44, 177 },
    { 70, 70, 178 },
    { 74, 74, 179 },
    { 74, 75, 268 },
    { 8, 8, 180 },
    { 113, 113, 181 },
    { 114, 114, 182 },
    { 105, 105, 183 },
    { 90, 90, 184 },
    { 46, 46, 185 },
    { 47, 47, 186 },
    { 48, 48, 187 },
    { 49, 49, 188 },
    { 116, 116, 189 },
    { 84, 84, 190 },
    { 110, 110, 191 },
    { 110, 73, 191 },
    { 115, 115, 192 },
    { 41, 41, 193 },
    { 89, 89, 194 },
    { 23, 23, 195 },
    { 26, 26, 196 },
    { 28, 28, 197 },
    { 27, 27, 198 },
    { 25, 25, 199 },
    { 29, 29, 200 },
    { 34, 34, 201 },
    { 35, 35, 202 },
    { 85, 85, 203 },
    { 94, 94, 204 },
    { 60, 60, 205 },
    { 123, 123, 0 },
    { 124, 124, 0 },
    { 127, 127, 0 },
    { 126, 126, 0 },
    { 125, 125, 0 },
    { 128, 128, 0 },
    { 129, 129, 0 },
    { 130, 130, 0 },
    { 131, 131, 0 },
    { 132, 132, 0 },
    { 133, 133, 0 },
    { 134, 134, 0 },
    { 135, 135, 0 },
    { 36, 36, 206 },
    { 95, 95, 207 },
    { 96, 96, 208 },
    { 2, 2, 209 },
    { 1, 1, 210 },
    { 68, 68, 211 },
    { 67, 67, 212 },
    { 38, 38, 213 },
    { 37, 37, 214 },
    { 77, 77, 215 },
    { 21, 21, 216 },
    { 120, 120, 217 },
    { 10, 10, 218 },
    { 86, 86, 219 },
    { 86, 87, 269 },
    { 12, 12, 220 },
    { 66, 66, 221 },
    { 31, 31, 222 },
    { 65, 65, 223 },
    { 18, 18, 224 },
    { 18, 69, 270 },
    { 111, 111, 225 },
    { 111, 112, 271 },
    { 20, 20, 226 },
    { 59, 59, 227 },
    { 30, 30, 228 },
    { 117, 117, 229 },
    { 11, 11, 230 },
    { 81, 81, 231 },
    { 81, 103, 272 },
    { 13, 13, 232 },
    { 76, 76, 233 },
    { 32, 32, 234 },
    { 56, 56, 235 },
    { 9, 9, 236 },
    { 119, 119, 237 },
    { 17, 17, 238 },
    { 122, 122, 239 },
    { 22, 22, 240 },
    { 71, 71, 241 },
    { 3, 3, 242 },
    { 88, 88, 243 },
    { 88, 102, 273 },
    { 24, 24, 244 },
    { 72, 72, 245 },
    { 16, 16, 246 },
    { 55, 55, 247 },
    { 6, 6, 248 },
    { 52, 52, 249 },
    { 19, 19, 250 },
    { 42, 42, 251 },
    { 14, 14, 252 },
    { 118, 118, 253 },
    { 4, 4, 254 },
    { 5, 5, 255 },
    { 97, 97, 256 },
    { 97, 98, 274 },
    { 39, 39, 257 },
    { 107, 107, 258 },
    { 40, 40, 259 },
    { 106, 106, 260 },
    { 7, 7, 261 },
    { 121, 121, 262 },
    { 121, 104, 275 },
    { 15, 15, 263 },
    { 33, 33, 264 },
    { 136, 136, 0 },
    { 137, 137, 0 },
    { 138, 138, 0 },
    { 139, 139, 0 },
    { 140, 141, 0 },
    { 142, 142, 0 },
    { 143, 143, 0 },
    { 144, 144, 0 },
    { 145, 145, 0 },
    { 146, 146, 0 },
    { 147, 147, 0 },
    { 148, 148, 0 },
    { 149, 149, 0 },
    { 150, 150, 0 },
    { 151, 151, 0 },
    { 152, 152, 0 },
    { 153, 153, 0 },
    { 154, 154, 0 },
    { 155, 155, 0 },
    { 157, 158, 0 },
    { 0, 99, 276 },
    { 0, 0, 0 }
};

