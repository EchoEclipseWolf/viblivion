// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.cpp).
// Adapted from GameBryo NiAccumulator.cpp (1.2/2.3 common streaming body).
// The target class has additional accumulator methods recovered separately;
// this translation unit intentionally promotes only the common stream hook.
#include "BSShader/BSShaderAccumulator.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <malloc.h>
#include "BSShared/BSTPersistentList.h"
#include <string.h>
#include "TESShared/TESForm.h"

// INIT PC1.2.1 0x00A0A460 XB1.2.1 ? PC1.2 0x00A062F0 PC1.1 0x009E91B0 PC1.0 0x009D7B60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40118 XB1.2.1 0x82A859A8 PC1.2 0x00BA4E78 PC1.1 0x00B66D1C PC1.0 0x00B4D094 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAccumulator, NiObject);

// FUNCTION PC1.2.1 0x007AA6E0 XB1.2.1 ? PC1.2 0x007B9130 PC1.1 0x00858590 PC1.0 0x00858750 XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<UInt32>, BSShaderAccumulator::GeometryGroup * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007AA740 XB1.2.1 ? PC1.2 0x007B9190 PC1.1 F0x00858590 PC1.0 F0x00858750 XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<UInt32>, BSShaderAccumulator::ImmediateGeometryGroup * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007AA7A0 XB1.2.1 ? PC1.2 0x007B91F0 PC1.1 F0x00858810 PC1.0 0x008586B0 XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<UInt32>, BSShaderAccumulator::ShadowVolumeRPList * >::~NiTPointerListBase()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x007AA940 XB1.2.1 ? PC1.2 0x007B92B0 PC1.1 F0x00858590 PC1.0 F0x00858750 XB1.0 ?.

// FUNCTION PC1.2.1 0x007AA950 XB1.2.1 ? PC1.2 0x007B92C0 PC1.1 F0x00858810 PC1.0 F0x008599C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007AA970 XB1.2.1 ? PC1.2 0x007B92E0 PC1.1 F0x008585F0 PC1.0 F0x00858750 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
void NiAccumulator::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
bool NiAccumulator::IsEqual(NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733830 XB1.2.1 0x8262CF60 PC1.2 0x008ECDA0 PC1.1 0x007B7140 PC1.0 0x007B7090 XB1.0 ?.
void NiAccumulator::FinishAccumulating()
{ 
    m_pkCamera = NULL;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00733840 XB1.2.1 ? PC1.2 0x008FE100 PC1.1 0x007B7150 PC1.0 0x007B70A0 XB1.0 ?.
bool NiAccumulator::IsAccumulating() const
{
    return m_pkCamera ? true : false;
}

// FUNCTION PC1.2.1 0x00733750 XB1.2.1 0x8262CE70 PC1.2 0x008FE5C0 PC1.1 0x007B7070 PC1.0 0x007B6FC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0071A9D0 XB1.2.1 0x8260EFA0 PC1.2 0x008E63C0 PC1.1 0x00738670 PC1.0 0x00738820 XB1.0 ?.

// FUNCTION PC1.2.1 0x007AD250 XB1.2.1 0x826C51A0 PC1.2 0x007BBBF0 PC1.1 0x0085CC30 PC1.0 0x0085CB00 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A9BB0 XB1.2.1 ? PC1.2 0x007B8590 PC1.1 0x00858730 PC1.0 0x00858640 XB1.0 ?.
// FUNCTION PC1.2.1 0x007A9B10 XB1.2.1 ? PC1.2 0x007B84D0 PC1.1 0x00858640 PC1.0 0x00858550 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::GeometryGroup *>;

// FUNCTION PC1.2.1 0x007A9BD0 XB1.2.1 ? PC1.2 0x007B85B0 PC1.1 0x00858750 PC1.0 0x00858660 XB1.0 ?.
// FUNCTION PC1.2.1 0x007A9B20 XB1.2.1 ? PC1.2 0x007B84E0 PC1.1 0x008586A0 PC1.0 0x008585B0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::ImmediateGeometryGroup *>;

// FUNCTION PC1.2.1 0x007A9BF0 XB1.2.1 ? PC1.2 0x007B85D0 PC1.1 0x008586B0 PC1.0 F0x00858600 XB1.0 ?.
// FUNCTION PC1.2.1 0x007A9B30 XB1.2.1 ? PC1.2 0x007B84F0 PC1.1 F0x007B6C10 PC1.0 F0x007B6B60 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::ShadowVolumeRPList *>;

// FUNCTION PC1.2.1 0x007AA990 XB1.2.1 ? PC1.2 0x007B9330 PC1.1 0x00861BD0 PC1.0 0x00861A30 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::GeometryGroup *>;

// FUNCTION PC1.2.1 0x007AA9F0 XB1.2.1 ? PC1.2 0x007B9390 PC1.1 0x00858880 PC1.0 0x00859A90 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::ImmediateGeometryGroup *>;

// FUNCTION PC1.2.1 0x007AAA10 XB1.2.1 ? PC1.2 0x007B93B0 PC1.1 0x00858860 PC1.0 0x00859A70 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,BSShaderAccumulator::ShadowVolumeRPList *>;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00733850 XB1.2.1 ? PC1.2 F0x008FE110 PC1.1 F0x0070CF50 PC1.0 F0x007B70B0 XB1.0 ?.
void NiAccumulator::CopyMembers(NiAccumulator* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiAccumulator::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733810 XB1.2.1 0x8262CF10 PC1.2 0x008FE090 PC1.1 0x007B7120 PC1.0 0x007B7070 XB1.0 ?.
NiAccumulator::NiAccumulator()
{ 
    m_pkCamera = NULL; 
}

struct ReferenceVolume;

// This list comes from game code, built without the Gamebryo library's no-throw RemoveAll: its destructor
// calls RemoveAll under an exception frame.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline NiTPointerListBase<NiTPointerAllocator<unsigned int>, ReferenceVolume*>::~NiTPointerListBase()
{
    this->RemoveAll();
}

template class NiTPointerList<ReferenceVolume *>;

// FUNCTION PC1.2.1 0x007AA980 XB1.2.1 ? PC1.2 0x007B92F0 PC1.1 F0x00859B80 PC1.0 F0x008599C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A9C10 XB1.2.1 ? PC1.2 0x007B85F0 PC1.1 F0x00858710 PC1.0 F0x00858640 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, ReferenceVolume * >;

// FUNCTION PC1.2.1 0x007AA800 XB1.2.1 ? PC1.2 0x007B9250 PC1.1 0x008585F0 PC1.0 0x00858560 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,ReferenceVolume *>;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiAccumulator::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiAccumulator::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}


// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00468230 XB1.2.1 ? PC1.2 F0x004680E0 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
void NiAccumulator::StartAccumulating(const NiCamera* pkCamera)
{
    m_pkCamera = pkCamera;
}
