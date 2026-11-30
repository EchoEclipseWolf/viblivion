// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/HudReticle.h).
#ifndef OBLIVION_HUDRETICLE_H
#define OBLIVION_HUDRETICLE_H

#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Tile.h"
#include <stddef.h>
#include "Types.h"
class TESObjectREFR;

// Type location src: OR PDB.
// CLASS HUDReticle. Name src: EXE
class HUDReticle : public Menu
{
friend class TESObjectREFR;
public:
    // GLOBAL PC1.2.1 0x00B3B368 XB1.2.1 ? PC1.2 0x00B3B368 PC1.1 0x00AFC178 PC1.0 0x00AE2B78 XB1.0 ?. Name src: OR PDB
    static SInt32 iDetectionLevel;
private:
    // GLOBAL PC1.2.1 0x00B3B364 XB1.2.1 ? PC1.2 0x00B3B364 PC1.1 0x00AFC174 PC1.0 0x00AE2B74 XB1.0 ?. Name src: OR PDB
    static Actor* pCurrentEnemy;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eCrossHair = 1,
        eSneak = 2,
        eEnemyHealth = 3,
    };
    // FUNCTION PC1.2.1 0x005A7FE0 XB1.2.1 ? PC1.2 0x005A7E80 PC1.1 0x0059A330 PC1.0 0x0059A4F0 XB1.0 ?.
    HUDReticle();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0059A380 PC1.0 0x0059A540 XB1.0 ? HUDReticle::~HUDReticle.
    virtual ~HUDReticle() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8090 XB1.2.1 0x82314E00 PC1.2 0x005A7F30 PC1.1 0x0059A420 PC1.0 0x0059A5E0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8260 XB1.2.1 ? PC1.2 0x005A8100 PC1.1 0x0059AA40 PC1.0 0x0059AC00 XB1.0 ?.
    static Tile* GetCrosshairTile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8270 XB1.2.1 ? PC1.2 0x005A8110 PC1.1 0x0059AA50 PC1.0 INLINEE XB1.0 ?.
    static Tile* GetSneakTile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8280 XB1.2.1 ? PC1.2 0x005A8120 PC1.1 0x0059AA60 PC1.0 INLINEE XB1.0 ?.
    static Tile* GetEnemyHealthTile();

    // GLOBAL PC1.2.1 0x00B3B361 XB1.2.1 ? PC1.2 0x00B3B361 PC1.1 0x00AFC17C PC1.0 0x00AE2B7C XB1.0 ?. Name src: OR PDB
    static bool bWasSneaking;
    // GLOBAL PC1.2.1 0x00B3B362 XB1.2.1 ? PC1.2 0x00B3B362 PC1.1 0x00AFC17D PC1.0 0x00AE2B7D XB1.0 ?. Name src: OR PDB
    static bool bWasFighting;

    // Enemy health bar state in save games.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8B20 XB1.2.1 0x823BBF58 PC1.2 0x005A89C0 PC1.1 0x0059A9A0 PC1.0 0x0059AB60 XB1.0 ?.
    static void SaveGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8B60 XB1.2.1 ? PC1.2 0x005A8A00 PC1.1 0x0059A9E0 PC1.0 0x0059ABA0 XB1.0 ?.
    static void LoadGame();
    // Clears the enemy health bar.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8BA0 XB1.2.1 ? PC1.2 0x005A8A40 PC1.1 0x0059AA20 PC1.0 0x0059ABE0 XB1.0 ?.
    static void Revert();
    // Sets the crosshair tile state values.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8BC0 XB1.2.1 0x82315D40 PC1.2 0x005A8A60 PC1.1 0x0059AE20 PC1.0 0x0059AFC0 XB1.0 ?.
    static void SetTargetType(Interface::enumTargetType aiValue);
    // Updates the crosshair for the reference under it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8C90 XB1.2.1 0x82315E50 PC1.2 0x005A8B30 PC1.1 0x0059AEE0 PC1.0 0x0059B080 XB1.0 ?.
    static void SetTargetType(TESObjectREFR* apRef);
    // Finds the reticle tiles under the menu root and caches their fade values.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8000 XB1.2.1 0x82314CB0 PC1.2 0x005A7EA0 PC1.1 0x0059A390 PC1.0 0x0059A550 XB1.0 ?.
    static Tile* Create(Tile* apTile);
    // Save data version.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8250 XB1.2.1 ? PC1.2 0x005A80F0 PC1.1 0x0059A990 PC1.0 0x0059AB50 XB1.0 ?.
    static UInt16 GetSaveSize();
    // Fades the sneak tile for the player detection level.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A80D0 XB1.2.1 0x823158C0 PC1.2 0x005A7F70 PC1.1 0x0059A6D0 PC1.0 0x0059A890 XB1.0 ?.
    static void AlphaRecticleSneak();
    // Shows or hides the reticle tiles.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8710 XB1.2.1 0x82315460 PC1.2 0x005A85B0 PC1.1 0x0059A460 PC1.0 0x0059A620 XB1.0 ?.
    static void ToggleReticle(SInt32 abForceSetTo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A8290 XB1.2.1 0x82316058 PC1.2 0x005A8130 PC1.1 0x0059A350 PC1.0 0x0059A510 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A82D0 XB1.2.1 0x82314E48 PC1.2 0x005A8170 PC1.1 0x0059AA70 PC1.0 0x0059AC10 XB1.0 ?.
    static void Idle();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A89A0 XB1.2.1 0x82315B18 PC1.2 0x005A8840 PC1.1 0x0059A830 PC1.0 0x0059A9F0 XB1.0 ?.
    static void SetEnemyActor(Actor* target);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A8290 XB1.2.1 0x82316058 PC1.2 0x005A8130 PC1.1 0x0059A350 PC1.0 0x0059A510 XB1.0 ?.
inline SInt32 HUDReticle::GetClass()
{
    return 1006;
}

extern UInt8 g_bFirstMemoryProblem;

#endif
