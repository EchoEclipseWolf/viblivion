// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicBallProjectile.h).
#ifndef OBLIVION_MAGICBALLPROJECTILE_H
#define OBLIVION_MAGICBALLPROJECTILE_H

#include "Oblivion/Magic/MagicProjectile.h"
#include "Types.h"

class bhkRigidBody;

class MagicLight;
class TESGameSoundHandle;

// Type location src: OR PDB.
// CLASS MagicBallProjectile. Name src: EXE
class MagicBallProjectile : public MagicProjectile
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum State
    {
        BALL_STATE_CREATION = 0,
        BALL_STATE_FLYING = 1,
        BALL_STATE_EXPLODING = 2,
    };
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00695140 XB1.2.1 0x8244F450 PC1.2 0x00694D30 PC1.1 0x0067E0E0 PC1.0 0x0067E400 XB1.0 ?.
    virtual void Update(float afDelta);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00695400 XB1.2.1 0x8244F7D8 PC1.2 0x00694FF0 PC1.1 0x0067E370 PC1.0 0x0067E690 XB1.0 ?.
    virtual void Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle);
    // Attaches the area-of-effect sphere to the ball's 3D.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006957C0 XB1.2.1 0x824585A8 PC1.2 F0x0069C750 PC1.1 0x0067EE40 PC1.0 0x0067F160 XB1.0 ?.
    virtual void BuildAreaEffectGeometry();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00738500 XB1.2.1 ? PC1.2 0x00694900 PC1.1 F0x0044A7A0 PC1.0 0x00772FC0 XB1.0 ?.
    virtual bool CheckAddTarget(MagicTarget* apTarget, ActiveEffect* apEffect);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00696250 XB1.2.1 0x8244EAD8 PC1.2 0x00695BB0 PC1.1 0x0067F0C0 PC1.0 0x0067F3E0 XB1.0 ?.
    MagicBallProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
        EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation, NiAVObject* apData3D, MagicLight* apLight);
    // FUNCTION PC1.2.1 0x00694CF0 XB1.2.1 ? PC1.2 0x006948D0 PC1.1 0x0067DCE0 PC1.0 0x0067E000 XB1.0 ?.
    MagicBallProjectile();
    // FUNCTION PC1.2.1 0x00694D20 XB1.2.1 0x8244ECB8 PC1.2 0x00694910 PC1.1 0x0067DEE0 PC1.0 0x0067E200 XB1.0 ?.
    virtual ~MagicBallProjectile();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694E40 XB1.2.1 0x8244FCE8 PC1.2 0x00694A30 PC1.1 0x0067DD30 PC1.0 0x0067E050 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00694E80 XB1.2.1 0x8244FD68 PC1.2 0x00694A70 PC1.1 0x0067DD70 PC1.0 0x0067E090 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00694F20 XB1.2.1 0x8244FE40 PC1.2 0x00694B10 PC1.1 0x0067DE10 PC1.0 0x0067E130 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00694E20 XB1.2.1 0x8244FCB8 PC1.2 0x00694A10 PC1.1 0x0067DD10 PC1.0 0x0067E030 XB1.0 ?.
    virtual bool IsActive();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00695C40 XB1.2.1 0x82450148 PC1.2 0x006955A0 PC1.1 0x0067E8A0 PC1.0 0x0067EBC0 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00695A50 XB1.2.1 0x8244FF38 PC1.2 0x006953B0 PC1.1 0x0067E6D0 PC1.0 0x0067E9F0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00695DC0 XB1.2.1 0x8244EF38 PC1.2 0x00695720 PC1.1 0x0067EA30 PC1.0 0x0067ED50 XB1.0 ?.
    void InitHavok();
    // Sets up the 3D of the ball.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00695010 XB1.2.1 0x8244EDA8 PC1.2 0x00694C00 PC1.1 0x0067DFE0 PC1.0 0x0067E300 XB1.0 ?.
    void Init3D();

private:
    float fExplodingAge;                   // 7C. Name src: OR PDB
    MagicBallProjectile::State eState; // 80. Name src: OR PDB
    float fScale;                   // 84. Name src: OR PDB
    TESGameSoundHandle* pSound;     // 88. Name src: OR PDB
    MagicLight* pLight;             // 8C. Name src: OR PDB
};

#endif
