// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESAttribute.cpp).
#include "BSShared/BSAssert.h"
#include <float.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESSkill.h"
#include <time.h>

// Name of an attribute, or null past the last one.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0051BE50 XB1.2.1 ? PC1.2 0x0051C0A0 PC1.1 0x00510FF0 PC1.0 0x00511550 XB1.0 ?.
const char* GSAttributeNames::GetAttributeName(ActorValue::Index aeIndex)
{
    if (ActorValue::IsAttribute(aeIndex))
        return ActorValue::GetActorValueName((ActorValue::Index)aeIndex);
    return 0;
}
