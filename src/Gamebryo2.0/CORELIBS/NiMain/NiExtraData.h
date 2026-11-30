// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h).
#ifndef GAMEBRYO_NIEXTRADATA_H
#define GAMEBRYO_NIEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

class NiCloningProcess;

// Type location src: OR PDB.
// CLASS NiExtraData. Name src: EXE
class NiExtraData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x005895D0 XB1.2.1 0x822F0D60 PC1.2 0x00589560 PC1.1 0x0057C1C0 PC1.0 0x0057C3A0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721350 XB1.2.1 0x826174E0 PC1.2 0x008ECC50 PC1.1 0x0073F3F0 PC1.0 0x0073F560 XB1.0 ?.
    NiExtraData();
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00721370 XB1.2.1 0x82617750 PC1.2 0x008ECC70 PC1.1 0x0073F410 PC1.0 0x0073F580 XB1.0 ?.
    NiExtraData(const char* name);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721410 XB1.2.1 0x82617528 PC1.2 0x008ECD10 PC1.1 0x0073F4A0 PC1.0 0x0073F610 XB1.0 ?.
    virtual ~NiExtraData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007214D0 XB1.2.1 ? PC1.2 0x008ECDE0 PC1.1 0x0073F560 PC1.0 0x0073F6D0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00721610 XB1.2.1 0x82617910 PC1.2 0x008ECF40 PC1.1 0x0073F680 PC1.0 0x0073F810 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721550 XB1.2.1 0x826178C8 PC1.2 0x008ECE60 PC1.1 0x0073F5D0 PC1.0 0x0073F740 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731E60 XB1.2.1 0x826175E8 PC1.2 F0x008FAA10 PC1.1 0x007728D0 PC1.0 0x00772B50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FE000 XB1.2.1 0x82617618 PC1.2 0x008ECE80 PC1.1 F0x0079F6F0 PC1.0 0x0073F760 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00721570 XB1.2.1 0x82617660 PC1.2 0x008ECEA0 PC1.1 0x0073F5F0 PC1.0 0x0073F780 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00721730 XB1.2.1 0x82617A38 PC1.2 0x008ED060 PC1.1 0x0073F7B0 PC1.0 0x0073F940 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsStreamable() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsCloneable() const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00721440 XB1.2.1 0x826177F8 PC1.2 0x008ECD40 PC1.1 0x0073F4D0 PC1.0 0x0073F640 XB1.0 ?.
    void SetName(const char* pcName);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00733830 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x007B7140 PC1.0 F0x007B7090 XB1.0 ?.
    void ClearName();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00452A60 XB1.2.1 0x82629EA0 PC1.2 0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    const char* GetName() const;

protected:
    // Older streams temporarily use the name slot for a resolved object link.
    union
    {
        char* m_pcName;          // 08. Name src: Gamebryo 1.2.2.6
        NiObject* m_pkLegacyLink;  // Name src: inferred
    };

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007214A0 XB1.2.1 0x82617880 PC1.2 0x008ECDB0 PC1.1 0x0073F530 PC1.0 0x0073F6A0 XB1.0 ?.
    void CopyMembers(NiExtraData* dest, NiCloningProcess& cloning);
};

#endif
