// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicFogProjectile.h).
#ifndef OBLIVION_MAGICFOGPROJECTILE_H
#define OBLIVION_MAGICFOGPROJECTILE_H

#include "Oblivion/Magic/MagicProjectile.h"
#include "Types.h"

class bhkRigidBody;

class MagicLight;
class TESGameSoundHandle;

// Type location src: OR PDB.
// CLASS MagicFogProjectile. Name src: EXE
class MagicFogProjectile : public MagicProjectile
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetAcrobatics() { return 0.0f; }
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum State
    {
        FOG_STATE_SHOOTING = 0,
        FOG_STATE_PERSISTANT = 1,
    };
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D5E0 XB1.2.1 0x82457188 PC1.2 0x0069D1D0 PC1.1 0x00685C90 PC1.0 0x00685FA0 XB1.0 ?.
    MagicFogProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
        EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation, NiAVObject* apData3D, MagicLight* apLight);
    // FUNCTION PC1.2.1 0x0069C0D0 XB1.2.1 ? PC1.2 0x0069BA30 PC1.1 0x00684680 PC1.0 0x00684990 XB1.0 ?.
    MagicFogProjectile();
    // FUNCTION PC1.2.1 0x0069C140 XB1.2.1 0x82457448 PC1.2 0x0069BAA0 PC1.1 0x00684DC0 PC1.0 0x006850D0 XB1.0 ?.
    virtual ~MagicFogProjectile();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C250 XB1.2.1 0x82457EA0 PC1.2 0x0069BBB0 PC1.1 0x006846F0 PC1.0 0x00684A00 XB1.0 ?.
    virtual void Update(float afDelta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C600 XB1.2.1 0x82458488 PC1.2 0x0069BF60 PC1.1 0x00684A40 PC1.0 0x00684D50 XB1.0 ?.
    virtual bool IsActive();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C6C0 XB1.2.1 0x824588C0 PC1.2 0x0069C020 PC1.1 0x00684B00 PC1.0 0x00684E10 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C710 XB1.2.1 0x82458958 PC1.2 0x0069C070 PC1.1 0x00684B50 PC1.0 0x00684E60 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C850 XB1.2.1 0x82458B38 PC1.2 0x0069C1B0 PC1.1 0x00684C90 PC1.0 0x00684FA0 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069CC80 XB1.2.1 0x824582A8 PC1.2 0x0069C5E0 PC1.1 0x00685170 PC1.0 0x00685480 XB1.0 ?.
    virtual void Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069CDF0 XB1.2.1 0x82458CF0 PC1.2 0x0069C9E0 PC1.1 0x006852B0 PC1.0 0x006855C0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069D140 XB1.2.1 0x82457958 PC1.2 0x0069CD30 PC1.1 0x006855F0 PC1.0 0x00685900 XB1.0 ?.
    void InitHavok();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069CFB0 XB1.2.1 0x82458F28 PC1.2 0x0069CBA0 PC1.1 0x00685460 PC1.0 0x00685770 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C9A0 XB1.2.1 0x824575B8 PC1.2 0x0069C300 PC1.1 0x00684EC0 PC1.0 0x006851D0 XB1.0 ?.
    void AdjustParticles(class NiAVObject* apav);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069CB30 XB1.2.1 0x82457798 PC1.2 0x0069C490 PC1.1 0x00685050 PC1.0 0x00685360 XB1.0 ?.
    void Init3D();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C100 XB1.2.1 0x82457540 PC1.2 0x0069BA60 PC1.1 0x006846B0 PC1.0 0x006849C0 XB1.0 ?.
    void ClearTargetList();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069C620 XB1.2.1 0x824584B8 PC1.2 0x0069BF80 PC1.1 0x00684A60 PC1.0 0x00684D70 XB1.0 ?.
    virtual bool CheckAddTarget(MagicTarget* apTarget, ActiveEffect* apEffect);

    // Type location src: FNV PDB.
    // CLASS SpellTarget. Name src: OR PDB
    struct SpellTarget
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SpellTarget(TESObjectREFR* apRef, EffectItem* apEffect, SpellTarget* apNext) : pTarget(apRef), pEffect(apEffect), pNext(apNext) {}

        TESObjectREFR* pTarget;        // 00. Name src: OR PDB
        EffectItem* pEffect;        // 04. Name src: OR PDB
        SpellTarget* pNext;         // 08. Name src: OR PDB
    };

private:
    float fAge;                    // 7C. Name src: OR PDB
    float fProjectileDuration;                    // 80. Name src: OR PDB
    float fProjectileArea;                    // 84. Name src: OR PDB
    MagicFogProjectile::State eState; // 88. Name src: OR PDB
    float fScale;                   // 8C. Name src: OR PDB
    TESGameSoundHandle* pSound;     // 90. Name src: OR PDB
    SpellTarget* pTargetList;       // 94. Name src: OR PDB
    MagicLight* pLight;             // 98. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006957C0 XB1.2.1 ? PC1.2 0x0069C750 PC1.1 F0x0067EE40 PC1.0 F0x0067F160 XB1.0 ?.
    virtual void BuildAreaEffectGeometry();
};

#endif
