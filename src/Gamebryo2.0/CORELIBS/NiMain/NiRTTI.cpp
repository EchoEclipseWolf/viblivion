// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRTTI.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0070E220 XB1.2.1 ? PC1.2 F0x008D9930 PC1.1 F0x006EC2C0 PC1.0 F0x006EC490 XB1.0 ?.
NiRTTI::NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI)
{
    m_pcName = pcName;
    m_pkBaseRTTI = pkBaseRTTI;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00405650 XB1.2.1 0x8242FD00 PC1.2 0x00405610 PC1.1 0x00404FA0 PC1.0 0x00405030 XB1.0 ?.
bool NiRTTI::IsObjectOfRTTIType(const NiRTTI* type, const NiObject* object)
{
    if (!object)
        return false;

    const NiRTTI* current = object->GetRTTI();
    while (current)
    {
        if (current == type)
            return true;
        current = current->GetBaseRTTI();
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00435CC0 XB1.2.1 ? PC1.2 0x008BE070 PC1.1 0x00933CD0 PC1.0 0x009337D0 XB1.0 ?.
bool NiRTTI::IsExactKindOf(const NiRTTI* type, const NiObject* object)
{
    if (!object)
        return false;
    return object->GetRTTI() == type;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiRTTI::IsExactKindOf(const NiObject* object) const
{
    return IsExactKindOf(this, object);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x00405650 XB1.2.1 ? PC1.2 F0x00405610 PC1.1 F0x00404FA0 PC1.0 F0x00405030 XB1.0 ?.
bool NiRTTI::IsKindOf(const NiRTTI* type, const NiObject* object)
{
    if (!object)
        return false;

    const NiRTTI* current = object->GetRTTI();
    while (current)
    {
        if (current == type)
            return true;
        current = current->GetBaseRTTI();
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiRTTI::IsKindOf(const NiObject* object) const
{
    return IsKindOf(this, object);
}
