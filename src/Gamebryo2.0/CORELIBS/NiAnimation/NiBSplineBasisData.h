// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h).
#ifndef GAMEBRYO_NIBSPLINEBASISDATA_H
#define GAMEBRYO_NIBSPLINEBASISDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasis.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

// Type location src: OR PDB.
// CLASS NiBSplineBasisData. Name src: EXE
class NiBSplineBasisData : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7990 XB1.2.1 0x82691168 PC1.2 0x00983920 PC1.1 0x00787740 PC1.0 0x007879C0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007876A0 PC1.0 0x00787920 XB1.0 ?.
    virtual ~NiBSplineBasisData() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineBasisData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E78E0 XB1.2.1 ? PC1.2 0x00983870 PC1.1 0x00787690 PC1.0 0x00787910 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E78F0 XB1.2.1 0x826910C8 PC1.2 0x00983880 PC1.1 0x007876B0 PC1.0 0x00787930 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSplineBasisData* pkDest, NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7A80 XB1.2.1 0x82691330 PC1.2 0x00983A10 PC1.1 0x00787810 PC1.0 0x00787A90 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7AC0 XB1.2.1 0x82691390 PC1.2 0x00983A50 PC1.1 0x00787850 PC1.0 0x00787AD0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E7A20 XB1.2.1 0x826911F0 PC1.2 0x009839B0 PC1.1 0x007877C0 PC1.0 0x00787A40 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E7B00 XB1.2.1 0x826912B8 PC1.2 0x00983A90 PC1.1 0x00787890 PC1.0 0x00787B10 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E78D0 XB1.2.1 ? PC1.2 0x00983860 PC1.1 0x00787680 PC1.0 0x00787900 XB1.0 ?.
    NiBSplineBasis<float, 3>& GetDegree3Basis();

protected:
    NiBSplineBasis<float, 3> m_kBasisDegree3; // 08. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBasis(const NiBSplineBasis<float, 3>* pkBasisDegree3);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineBasisData::SetBasis(const NiBSplineBasis<float, 3>* 
    pkBasisDegree3)
{

    m_kBasisDegree3 = *(pkBasisDegree3);
}

#endif
