// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A07920 XB1.2.1 ? PC1.2 0x00A14820 PC1.1 0x009E35A0 PC1.0 0x009D1F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E728 XB1.2.1 0x82A86DE0 PC1.2 0x00BA94B0 PC1.1 0x00B652B0 PC1.0 0x00B4B638 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBSplineBasisData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiBSplineBasisData::NiBSplineBasisData()
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineBasisData::CopyMembers(NiBSplineBasisData* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_kBasisDegree3 = m_kBasisDegree3;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E78F0 XB1.2.1 0x826910C8 PC1.2 0x00983880 PC1.1 0x007876B0 PC1.0 0x00787930 XB1.0 ?.
NiObject* NiBSplineBasisData::CreateClone(NiCloningProcess& kCloning)
{
    NiBSplineBasisData* pkClone = new NiBSplineBasisData;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E78D0 XB1.2.1 ? PC1.2 0x00983860 PC1.1 0x00787680 PC1.0 0x00787900 XB1.0 ?.
NiBSplineBasis<float, 3>& NiBSplineBasisData::GetDegree3Basis()
{
    return m_kBasisDegree3;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7A80 XB1.2.1 0x82691330 PC1.2 0x00983A10 PC1.1 0x00787810 PC1.0 0x00787A90 XB1.0 ?.
void NiBSplineBasisData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    m_kBasisDegree3.LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7AC0 XB1.2.1 0x82691390 PC1.2 0x00983A50 PC1.1 0x00787850 PC1.0 0x00787AD0 XB1.0 ?.
void NiBSplineBasisData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    m_kBasisDegree3.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E7A20 XB1.2.1 0x826911F0 PC1.2 0x009839B0 PC1.1 0x007877C0 PC1.0 0x00787A40 XB1.0 ?.
bool NiBSplineBasisData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;
    NiBSplineBasisData* pkData = static_cast<NiBSplineBasisData*>(pkObject);
    return pkData->m_kBasisDegree3.IsEqual(m_kBasisDegree3);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006E7B00 XB1.2.1 0x826912B8 PC1.2 0x00983A90 PC1.1 0x00787890 PC1.0 0x00787B10 XB1.0 ?.
void NiBSplineBasisData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiBSplineBasisData::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x006E7A50 XB1.2.1 0x82691258 PC1.2 0x009839E0 PC1.1 0x007877F0 PC1.0 0x00787A70 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7990 XB1.2.1 0x82691168 PC1.2 0x00983920 PC1.1 0x00787740 PC1.0 0x007879C0 XB1.0 ?.
NiObject* NiBSplineBasisData::CreateObject()
{
    return new NiBSplineBasisData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiBSplineBasisData::RegisterStreamables(NiStream& stream)
{
    return NiObject::RegisterStreamables(stream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiBSplineBasisData::LinkObject(NiStream& stream)
{
    NiObject::LinkObject(stream);
}
