// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h).
#ifndef GAMEBRYO_NICLONINGPROCESS_H
#define GAMEBRYO_NICLONINGPROCESS_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"

// Type location src: FNV PDB.
// CLASS NiCloningProcess. Name src: Gamebryo 1.2.2.6
class NiCloningProcess
{
public:
    NiTPointerMap<NiObject*, NiObject*>* m_pkCloneMap; // 00. Name src: Gamebryo 1.2.2.6
    NiTPointerMap<NiObject*, bool>* m_pkProcessMap;     // 04. Name src: Gamebryo 1.2.2.6
    NiObjectNET::CopyType m_eCopyType;                        // 08. Name src: Gamebryo 1.2.2.6
    char m_cAppendChar;                                // 0C. Name src: Gamebryo 1.2.2.6

    // FUNCTION PC1.2.1 0x00478B90 XB1.2.1 0x821A79E0 PC1.2 0x004789D0 PC1.1 0x00471AB0 PC1.0 0x00471B70 XB1.0 ?.
    NiCloningProcess()
    {
        m_pkCloneMap = new NiTPointerMap<NiObject*, NiObject*>(257);
        m_pkProcessMap = new NiTPointerMap<NiObject*, bool>(37);
        m_eCopyType = NiObjectNET::ms_eCopyType;
        m_cAppendChar = NiObjectNET::ms_cAppendCharacter;
    }
    // FUNCTION PC1.2.1 0x004781A0 XB1.2.1 0x821A7978 PC1.2 0x00478010 PC1.1 0x00470D70 PC1.0 0x00470E30 XB1.0 ?.
    ~NiCloningProcess()
    {
        delete m_pkCloneMap;
        delete m_pkProcessMap;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetClone(NiObject* source, NiObject*& clone) const
    {
        return m_pkCloneMap && m_pkCloneMap->GetAt(source, clone);
    }
};

#endif
