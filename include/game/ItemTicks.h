#ifndef GAME_ITEMTICKS_H
#define GAME_ITEMTICKS_H

/* The tick callbacks g_itemClassTable (ItemClassTable.c) hands out, one per
 * item kind. Each is defined in the unit of its item (Item_<Kind>.c,
 * <Kind>Item.c, ItemObject_*.c). */

struct ItemObject;

#ifdef __cplusplus
extern "C" {
#endif

void BananaTriple_Dispatch_32to36(struct ItemObject *self);
void BombItem_DropAndSpawnExplosionTick(struct ItemObject *self);
void BombItem_Tick(struct ItemObject *self);
void BombItem_Update(struct ItemObject *self);
void BoomerangItem_Tick(struct ItemObject *self);
void EggItem_Dispatch_38(struct ItemObject *self);
void JigenBakudanItem_Dispatch_2Eto31(struct ItemObject *self);
void PieItem_Tick(struct ItemObject *self);
void BlockItem_Update(struct ItemObject *self);
void GabyouTripleParent_Update(struct ItemObject *self);
void HandOverItem_Tick(struct ItemObject *self);
void HeartCompoundItem_Update(struct ItemObject *self);
void Item_Tick_Bagubaguti(struct ItemObject *self);
void Item_Tick_BananaTrain(struct ItemObject *self);
void Item_Tick_Bero(struct ItemObject *self);
void Item_Tick_BikuriHako(struct ItemObject *self);
void Item_Tick_BikuuriBall(struct ItemObject *self);
void Item_Tick_BikuuriBallBurst(struct ItemObject *self);
void Item_Tick_BossGaraga(struct ItemObject *self);
void Item_Tick_EiyoDrink(struct ItemObject *self);
void Item_Tick_Explosion(struct ItemObject *self);
void Item_Tick_FireBall(struct ItemObject *self);
void Item_Tick_GunyaGummi(struct ItemObject *self);
void Item_Tick_HanakusoBakudan(struct ItemObject *self);
void Item_Tick_HigeMissile(struct ItemObject *self);
void Item_Tick_Hou2(struct ItemObject *self);
void Item_Tick_ItemFuuinMisile(struct ItemObject *self);
void Item_Tick_Kamen(struct ItemObject *self);
void Item_Tick_KannsyakuDama(struct ItemObject *self);
void Item_Tick_KartPart(struct ItemObject *self);
void Item_Tick_Killer2Shot(struct ItemObject *self);
void Item_Tick_KinokoNoKona(struct ItemObject *self);
void Item_Tick_Kumo(struct ItemObject *self);
void Item_Tick_Magnet(struct ItemObject *self);
void Item_Tick_MameBlock(struct ItemObject *self);
void Item_Tick_MameDrink(struct ItemObject *self);
void Item_Tick_NazoNoTamago(struct ItemObject *self);
void Item_Tick_NezumiBakudan(struct ItemObject *self);
void Item_Tick_NiseMarioCoin(struct ItemObject *self);
void Item_Tick_OjamaFrame(struct ItemObject *self);
void Item_Tick_PetitMonster(struct ItemObject *self);
void Item_Tick_Pooka(struct ItemObject *self);
void Item_Tick_PrincessBird(struct ItemObject *self);
void Item_Tick_Pump(struct ItemObject *self);
void Item_Tick_PumpShot(struct ItemObject *self);
void Item_Tick_RarryX(struct ItemObject *self);
void Item_Tick_SealMissile(struct ItemObject *self);
void Item_Tick_SuperStar(struct ItemObject *self);
void Item_Tick_SwarmCloud(struct ItemObject *self);
void Item_Tick_TibikkoGusuri(struct ItemObject *self);
void Item_Tick_Triple(struct ItemObject *self);
void Item_Tick_Unibo(struct ItemObject *self);
void Item_Tick_UniboAttached(struct ItemObject *self);
void Item_Tick_UsaMimi(struct ItemObject *self);
void Item_Tick_WaraiBukuro(struct ItemObject *self);
void ItemObject_Tick_AwaitInitThenFree(struct ItemObject *self);
void ItemObject_Tick_Dispatch16To1d(struct ItemObject *self);
void ItemObject_Tick_Dispatch1eTo23(struct ItemObject *self);
void ItemObject_Tick_Dispatch24To29(struct ItemObject *self);
void ItemObject_Tick_DispatchcTo15(struct ItemObject *self);
void ItemObject_Tick_DispatchShellGroup(struct ItemObject *self);
void ItemObject_Tick_Kind2b_Teresa(struct ItemObject *self);
void ItemObject_Tick_Kind2c_Horn(struct ItemObject *self);
void ItemObject_Tick_Kind2d_ChainShellPair(struct ItemObject *self);
void ItemObject_Tick_Kind3b_Dossun(struct ItemObject *self);
void ItemObject_Tick_Kind3c_OnchiSpeaker(struct ItemObject *self);
void ItemObject_Tick_Kind3dTo3f_GreenShell(struct ItemObject *self);
void ItemObject_Tick_Kind40_Enraku(struct ItemObject *self);
void ItemObject_Tick_Kind41_KuppaShell(struct ItemObject *self);
void ItemObject_TickHornBlastShockwave(struct ItemObject *self);
void KartImpactRingItem_Update(struct ItemObject *self);
void TaraiItem_Dispatch_393A(struct ItemObject *self);
void NebanebaOilItem_Update(struct ItemObject *self);
void DokuKinokoItem_Update(struct ItemObject *self);
void RakugakiPenItem_Tick(struct ItemObject *self);
void TaruItem_Dispatch_37(struct ItemObject *self);
void TornadoItem_HoldTick(struct ItemObject *self);
void TornadoLaunch_Tick(struct ItemObject *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_ITEMTICKS_H */
