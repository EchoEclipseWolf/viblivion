// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/WeaponObject.h).
#ifndef TESSHARED_WEAPONOBJECT_H
#define TESSHARED_WEAPONOBJECT_H

#include "BSHavok/bhkBlendCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS WeaponObject. Name src: EXE
class WeaponObject : public bhkBlendCollisionObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00539AE0 XB1.2.1 0x8228EC08 PC1.2 0x00539B30 PC1.1 0x0052E4E0 PC1.0 0x0052EA80 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B7180 XB1.2.1 0x82796CD8 PC1.2 F0x0070F560 PC1.1 F0x00710400 PC1.0 F0x00766010 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // FUNCTION PC1.2.1 0x00539A60 XB1.2.1 0x8228E640 PC1.2 0x00539AB0 PC1.1 0x0052E470 PC1.0 0x0052EA10 XB1.0 ?.
    virtual ~WeaponObject();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Kill();
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053A130 XB1.2.1 ? PC1.2 0x0053A180 PC1.1 0x0052EAA0 PC1.0 0x0052F040 XB1.0 ?.
    WeaponObject(float afLength, float afRadius, NiAVObject* apObject, class bhkCharacterController* apController);
protected:
    // Builds the weapon capsule body.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00539E00 XB1.2.1 0x8228E6B8 PC1.2 0x00539E50 PC1.1 0x0052E790 PC1.0 0x0052ED30 XB1.0 ?.
    void Init(float afLength, float afRadius, class bhkCharacterController* apController, NiAVObject* apObject);
    // Hinges the weapon body to the parent of the target.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00539B80 XB1.2.1 0x8228E938 PC1.2 0x00539BD0 PC1.1 0x0052E530 PC1.0 0x0052EAD0 XB1.0 ?.
    void Constrain(NiAVObject* apObject);
};

#endif
