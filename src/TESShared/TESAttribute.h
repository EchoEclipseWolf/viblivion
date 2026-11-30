// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAttribute.h).
#ifndef TESSHARED_TESATTRIBUTE_H
#define TESSHARED_TESATTRIBUTE_H

#include "Oblivion/AI/Actor.h"
#include "TESShared/ActorValue.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESSkillDef.h"
#include "TESShared/TESTexture.h"

// Skill (SKIL). Names follow xOBSE.
// CLASS TESSkill. Name src: EXE
// Skill names. Name src: OR PDB
// Attribute names. Name src: OR PDB
// Type location src: OR PDB.
class GSAttributeNames
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0051BE50 XB1.2.1 ? PC1.2 0x0051C0A0 PC1.1 0x00510FF0 PC1.0 0x00511550 XB1.0 ?.
    static const char* GetAttributeName(ActorValue::Index aeIndex);
};

#endif // TESSHARED_TESATTRIBUTE_H
