// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/SunDamageEffect.h).
#ifndef OBLIVION_SUNDAMAGEEFFECT_H
#define OBLIVION_SUNDAMAGEEFFECT_H

#include "Oblivion/Magic/ActiveEffect.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS SunDamageEffect. Name src: EXE
class SunDamageEffect : public ActiveEffect
{
    friend class PlayerCharacter;
    // GLOBAL PC1.2.1 0x00B15EB0 XB1.2.1 ? PC1.2 0x00B15EB0 PC1.1 0x00AD6588 PC1.0 0x00AC0F98 XB1.0 ?. Name src: OR PDB
    static float fPlayerPainCountdown;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6890 XB1.2.1 0x82464DD8 PC1.2 0x006A6440 PC1.1 0x0068E670 PC1.0 0x0068E8D0 XB1.0 ?.
    static ActiveEffect* Instantiate(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    // FUNCTION PC1.2.1 F0x0068D970 XB1.2.1 ? PC1.2 F0x0068D360 PC1.1 F0x00676E80 PC1.0 F0x00677110 XB1.0 ?.
    virtual ~SunDamageEffect();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SunDamageEffect(MagicCaster* caster, MagicItem* item, EffectItem* effectItem)
        : ActiveEffect(caster, item, effectItem)
    {
        fGlowEffect = 0.0f;
        bDoNotTakeDamageNextUpdate = 0;
        bHitEffectApplied = 0;
    }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A67E0 XB1.2.1 0x82464640 PC1.2 0x006A6390 PC1.1 0x0068E580 PC1.0 0x0068E7E0 XB1.0 ?.
    virtual ActiveEffect* Copy();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6C90 XB1.2.1 0x824650F8 PC1.2 0x006A6840 PC1.1 0x0068E850 PC1.0 0x0068EAB0 XB1.0 ?.
    virtual UInt16 GetSaveSize(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6CB0 XB1.2.1 0x82465138 PC1.2 0x006A6860 PC1.1 0x0068E870 PC1.0 0x0068EAD0 XB1.0 ?.
    virtual void SaveGame(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6CE0 XB1.2.1 0x82465188 PC1.2 0x006A6890 PC1.1 0x0068E8A0 PC1.0 0x0068EB00 XB1.0 ?.
    virtual void LoadGame(Actor* apActor);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A7260 XB1.2.1 0x82464E60 PC1.2 0x006A6E10 PC1.1 0x0068EA70 PC1.0 0x0068ECD0 XB1.0 ?.
    virtual bool IsCausingDamage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6D10 XB1.2.1 0x82465208 PC1.2 0x006A68C0 PC1.1 - PC1.0 - XB1.0 ?.
    virtual void FinishInitLoadGame(Actor* apActor);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6AA0 XB1.2.1 0x82464D80 PC1.2 0x006A6650 PC1.1 0x0068E630 PC1.0 0x0068E890 XB1.0 ?.
    virtual void Finish();

public:
    // Current sun damage.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6920 XB1.2.1 0x82464B18 PC1.2 0x006A64D0 PC1.1 0x0068E8D0 PC1.0 0x0068EB30 XB1.0 ?.
    void UpdateHitEffect(bool abDamaging);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6DE0 XB1.2.1 0x82464750 PC1.2 0x006A6990 PC1.1 0x0068EAA0 PC1.0 0x0068ED00 XB1.0 ?.
    virtual void Update(float afSecondsElapsed);

private:
    float fGlowEffect;  // 38. Name src: OR PDB
    bool bHitEffectApplied;  // 3C. Name src: OR PDB
    bool bDoNotTakeDamageNextUpdate;  // 3D. Name src: OR PDB
public:
    UInt8 pad3E[2]; // 3E. Name src: inferred
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8A90 XB1.2.1 ? PC1.2 F0x006A4820 PC1.1 0x0068E620 PC1.0 0x0068E880 XB1.0 ?.
    virtual void CopyData(ActiveEffect* apDestination);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006A8AA0 XB1.2.1 ? PC1.2 F0x006935D0 PC1.1 F0x006902A0 PC1.0 F0x00679450 XB1.0 ?.
    virtual bool CheckTarget(MagicTarget* apTarget);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A6AF0 XB1.2.1 0x82464EC0 PC1.2 0x006A66A0 PC1.1 0x0068E6F0 PC1.0 0x0068E950 XB1.0 ?.
    float GetDamageAmount();
};

#endif
