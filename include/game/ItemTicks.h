#ifndef GAME_ITEMTICKS_H
#define GAME_ITEMTICKS_H

/* The tick callbacks g_itemClassTable (ItemClassTable.cpp) hands out, one per
 * item kind. Each is defined in the unit of its item (Item_<Kind>.c,
 * <Kind>Item.cpp, ItemObject_*.cpp). */

struct ItemObject;

extern "C" {

void Item_Tick_BananaTriple(struct ItemObject *item);
void Item_Tick_Onara(struct ItemObject *self);
void Item_Tick_HighBeam(struct ItemObject *self);
void Item_Tick_Bomb(struct ItemObject *item);
void Item_Tick_PakkunFlower(struct ItemObject *self);
void Item_Tick_Egg(struct ItemObject *self);
void Item_Tick_JigenBakudan(struct ItemObject *item);
void Item_Tick_Pie(struct ItemObject *item);
void Item_Tick_Block(struct ItemObject *item);
void Item_Tick_GabyouTriple(struct ItemObject *self);
void Item_Tick_HandOver(struct ItemObject *self);
void Item_Tick_HeartCompound(struct ItemObject *self);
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
void Item_Tick_SmokeCloud(struct ItemObject *self);
void Item_Tick_TibikkoGusuri(struct ItemObject *self);
void Item_Tick_Triple(struct ItemObject *self);
void Item_Tick_Unibo(struct ItemObject *self);
void Item_Tick_UniboAttached(struct ItemObject *self);
void Item_Tick_UsaMimi(struct ItemObject *self);
void Item_Tick_WaraiBukuro(struct ItemObject *self);
void Item_Tick_AwaitInitThenFree(struct ItemObject *self);
void Item_Tick_Mushroom(struct ItemObject *self);
void Item_Tick_KartGear(struct ItemObject *self);
void Item_Tick_Powerup(struct ItemObject *self);
void Item_Tick_Food(struct ItemObject *self);
void Item_Tick_Hammer(struct ItemObject *self);
void Item_Tick_Teresa(struct ItemObject *self);
void Item_Tick_Klaxon(struct ItemObject *self);
void Item_Tick_Harisenbon(struct ItemObject *self);
void Item_Tick_Dossun(struct ItemObject *self);
void Item_Tick_OnchiSpeaker(struct ItemObject *item);
void Item_Tick_Shell(struct ItemObject *self);
void Item_Tick_Enraku(struct ItemObject *self);
void Item_Tick_KuppaShell(struct ItemObject *self);
void Item_Tick_Conga(struct ItemObject *self);
void Item_Tick_HonooNoMotoFlame(struct ItemObject *self);
void Item_Tick_Tarai(struct ItemObject *item);
void Item_Tick_NebanebaOil(struct ItemObject *self);
void Item_Tick_DokuKinoko(struct ItemObject *self);
void Item_Tick_RakugakiPen(struct ItemObject *item);
void Item_Tick_Taru(struct ItemObject *item);
void Item_Tick_TornadoHold(struct ItemObject *self);
void Item_Tick_Wanwan(struct ItemObject *self);

}

#endif /* GAME_ITEMTICKS_H */
