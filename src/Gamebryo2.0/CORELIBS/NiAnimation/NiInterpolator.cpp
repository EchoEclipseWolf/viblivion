// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationKey.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// GLOBAL PC1.2.1 0x00A7C6B0 XB1.2.1 0x8204FC04 PC1.2 0x00AA4B34 PC1.1 0x00A568B0 PC1.0 0x00A45D50 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NiInterpolator::INVALID_FLOAT = -3.402823466e+38f;


// INIT PC1.2.1 0x00A08820 XB1.2.1 ? PC1.2 0x00A15120 PC1.1 0x009E4820 PC1.0 0x009D31F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EB8C XB1.2.1 0x82A87000 PC1.2 0x00BA978C PC1.1 0x00B65798 PC1.0 0x00B4BB20 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiInterpolator, NiObject);

// INIT PC1.2.1 0x00A08840 XB1.2.1 ? PC1.2 0x00A15140 PC1.1 0x009E4840 PC1.0 0x009D3210 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EBA0 XB1.2.1 0x82A87008 PC1.2 0x00BA97A0 PC1.1 0x00B657E4 PC1.0 0x00B4BB6C XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiQuaternion NiInterpolator::INVALID_QUATERNION(
    -FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);

// GLOBAL PC1.2.1 0x00B24FC8 XB1.2.1 ? PC1.2 0x00B30F80 PC1.1 0x00AE6B14 PC1.0 0x00AD1504 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiPoint3 NiInterpolator::INVALID_POINT3(
    -3.402823466e+38F, -3.402823466e+38F, -3.402823466e+38F);

// GLOBAL PC1.2.1 0x00A7C6AC XB1.2.1 0x8204FC00 PC1.2 0x00AA4B30 PC1.1 0x00A568AC PC1.0 0x00A45D4C XB1.0 ?. Name src: Gamebryo 1.2.2.6
const UInt8 NiInterpolator::INVALID_BOOL = 2;

// GLOBAL PC1.2.1 0x00B24FD4 XB1.2.1 0x82A50138 PC1.2 0x00B30F8C PC1.1 0x00AE6B20 PC1.0 0x00AD1510 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const NiColorA NiInterpolator::INVALID_COLORA =
    NiColorA(-FLT_MAX, -FLT_MAX, -FLT_MAX, -FLT_MAX);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EBA00 XB1.2.1 0x82694AC0 PC1.2 0x009862E0 PC1.1 0x0079E630 PC1.0 0x0079E8A0 XB1.0 ?.
NiInterpolator::NiInterpolator()
    : m_fLastTime(-NI_INFINITY)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EBA90 XB1.2.1 0x82694B88 PC1.2 0x00986380 PC1.1 0x0079E6C0 PC1.0 0x0079E920 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EBA30 XB1.2.1 0x82694B10 PC1.2 0x00986310 PC1.1 0x0079E660 PC1.0 0x0079E8D0 XB1.0 ?.
NiInterpolator::~NiInterpolator()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; -NIVERIFY).
// FUNCTION PC1.2.1 0x006EBA60 XB1.2.1 0x82694B38 PC1.2 0x00986360 PC1.1 0x0079E690 PC1.0 0x0079E900 XB1.0 ?.
NiInterpolator* NiInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiInterpolator* pkInterp = (NiInterpolator*) Clone();
    assert(pkInterp);
    (pkInterp->SetUpDependencies());
    return pkInterp;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool NiInterpolator::ResolveDependencies(NiAVObjectPalette* pkPalette) { return true; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiInterpolator::SetUpDependencies() { return true; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::AlwaysUpdate() const { return false; }

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EBAC0 XB1.2.1 0x82694BE8 PC1.2 0x009863B0 PC1.1 0x0079E6E0 PC1.0 0x0079E940 XB1.0 ?.
void NiInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiInterpolator::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E7260 XB1.2.1 0x82470968 PC1.2 F0x008FF610 PC1.1 0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiInterpolator::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiInterpolator::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EBA40 XB1.2.1 0x82694B20 PC1.2 0x00986330 PC1.1 0x0079E670 PC1.0 0x0079E8E0 XB1.0 ?.
void NiInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = 0.0f;
    fEndKeyTime = 0.0f;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiInterpolator::Collapse() {}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void NiInterpolator::GuaranteeTimeRange(float, float) {}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00733850 XB1.2.1 ? PC1.2 0x008FE110 PC1.1 F0x0070CF50 PC1.0 0x007B70B0 XB1.0 ?.
void NiInterpolator::CopyMembers(NiInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,class NiColorA &)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,class NiPoint3 &)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,class NiQuaternion &)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,float &)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,bool &)
{
    return false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D060 XB1.2.1 ? PC1.2 0x00986320 PC1.1 F0x006E7C40 PC1.0 F0x006E7DA0 XB1.0 ?.
bool NiInterpolator::Update(float,class NiObjectNET *,class NiQuatTransform &)
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsBoolValueSupported(void) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsFloatValueSupported(void) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsQuaternionValueSupported(void) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsPoint3ValueSupported(void) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsColorAValueSupported(void) const
{
    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiInterpolator::IsTransformValueSupported(void) const
{
    return false;
}

// NiInterpolator primary vtable slot 7.
// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
void NiInterpolator::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
bool NiInterpolator::IsEqual(NiObject* pkObject)
{
    return NiObject::IsEqual(pkObject);
}
