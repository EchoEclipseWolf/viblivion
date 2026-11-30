// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBinaryExtraData.h).
#ifndef GAMEBRYO_NIBINARYEXTRADATA_H
#define GAMEBRYO_NIBINARYEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "SDK/BSMemory/MemoryHeap.h"

// Type location src: OR PDB.
// CLASS NiBinaryExtraData. Name src: EXE
class NiBinaryExtraData : public NiExtraData
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00727F20 XB1.2.1 0x82620928 PC1.2 0x008F3850 PC1.1 0x00747430 PC1.0 0x00747520 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004C1620 XB1.2.1 0x821FEF20 PC1.2 0x004C1630 PC1.1 0x004B75B0 PC1.0 0x004B7700 XB1.0 ?.
    NiDeclareRTTI;

protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBinaryExtraData() { m_uiSize = 0; m_pcBinaryData = 0; }
public:
    // FUNCTION PC1.2.1 0x004C15F0 XB1.2.1 ? PC1.2 0x004C1600 PC1.1 0x004B7580 PC1.0 0x004B76D0 XB1.0 ?.
    NiBinaryExtraData(UInt32 size, char* data) { SetValue(size, data); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetValue(UInt32 auiSize, char* apData) { m_uiSize = auiSize; m_pcBinaryData = apData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetValue(UInt32& auiSize, char*& apData) const { auiSize = m_uiSize; apData = m_pcBinaryData; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004B75E0 PC1.0 0x004B7730 XB1.0 ?.
    virtual ~NiBinaryExtraData()
    {
        operator delete(m_pcBinaryData);
        m_pcBinaryData = 0;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728050 XB1.2.1 0x82620998 PC1.2 0x008F3980 PC1.1 0x007474F0 PC1.0 0x007475E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (-NiAlloc; , -> *)operator new(; -);NIASSERT(m_pcBinaryData).
    // FUNCTION PC1.2.1 0x00728110 XB1.2.1 0x82620A40 PC1.2 0x008F3A40 PC1.1 0x00747570 PC1.0 0x00747660 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 ? PC1.2 F0x008FB5E0 PC1.1 F0x007DE820 PC1.0 F0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728180 XB1.2.1 0x82620AC8 PC1.2 0x008F3AB0 PC1.1 0x007475E0 PC1.0 0x007476D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00727FA0 XB1.2.1 0x826208C0 PC1.2 0x008F38D0 PC1.1 0x007474B0 PC1.0 0x007475A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007281F0 XB1.2.1 0x82620B48 PC1.2 0x008F3B20 PC1.1 0x00747640 PC1.0 0x00747730 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

protected:
    char* m_pcBinaryData; // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSize; // 10. Name src: Gamebryo 1.2.2.6
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007473D0 PC1.0 0x007474C0 XB1.0 ?.
    void CopyMembers(NiBinaryExtraData* dest, NiCloningProcess& cloning);
};

#endif
