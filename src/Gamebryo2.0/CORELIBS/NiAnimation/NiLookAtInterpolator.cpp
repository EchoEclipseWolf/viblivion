// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtInterpolator.cpp).
#include <assert.h>
#include <cstring>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// INIT PC1.2.1 0x00A05820 XB1.2.1 ? PC1.2 0x00A128A0 PC1.1 0x009E14A0 PC1.0 0x009CFE70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3DF08 XB1.2.1 0x82A86D34 PC1.2 0x00BA8CF0 PC1.1 0x00B64A94 PC1.0 0x00B4AE1C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLookAtInterpolator, NiInterpolator);

namespace
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetMatrixCol(
        NiMatrix3& matrix, UInt32 col, const NiPoint3& value)
    {
        matrix.SetEntry(0, col, value.x);
        matrix.SetEntry(1, col, value.y);
        matrix.SetEntry(2, col, value.z);
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiMatrix3 TransposeTimes(
        const NiMatrix3& left, const NiMatrix3& right)
    {
        NiMatrix3 result;
        for (UInt32 row = 0; row < 3; ++row)
        {
            for (UInt32 col = 0; col < 3; ++col)
            {
                result.SetEntry(row, col, left.GetEntry(0, row) * right.GetEntry(0, col) +
                    left.GetEntry(1, row) * right.GetEntry(1, col) +
                    left.GetEntry(2, row) * right.GetEntry(2, col));
            }
        }
        return result;
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFB70 XB1.2.1 0x82687AD8 PC1.2 0x0097C050 PC1.1 0x0077F7E0 PC1.0 0x0077F9A0 XB1.0 ?.
NiLookAtInterpolator::NiLookAtInterpolator(NiAVObject* pkLookAt, Axis eAxis, bool bFlip) : m_uFlags(0), m_pkLookAt(pkLookAt),
    m_pcLookAtName(NULL)
{
    // Set the interpolator to always update.

    SetFlip(bFlip);
    SetAxis(eAxis);
    m_aspInterpolators[0] = NULL;
    m_aspInterpolators[1] = NULL;
    m_aspInterpolators[2] = NULL;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF0D0 XB1.2.1 0x82687BF8 PC1.2 0x0097B5B0 PC1.1 0x0077ED70 PC1.0 0x0077EF30 XB1.0 ?.
NiLookAtInterpolator::~NiLookAtInterpolator()
{
    SetLookAtName(NULL);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF160 XB1.2.1 0x82687558 PC1.2 0x0097B640 PC1.1 0x0077EE00 PC1.0 0x0077EFC0 XB1.0 ?.
void NiLookAtInterpolator::Collapse()
{
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] != NULL)
        {
            m_aspInterpolators[ui]->Collapse();
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF190 XB1.2.1 0x826875C8 PC1.2 0x0097B670 PC1.1 0x0077EE30 PC1.0 0x0077EFF0 XB1.0 ?.
void NiLookAtInterpolator::GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const
{
    fBeginKeyTime = NI_INFINITY;
    fEndKeyTime = -NI_INFINITY;
    
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] != NULL)
        {
            float fBegin, fEnd;
            m_aspInterpolators[ui]->GetActiveTimeRange(fBegin, fEnd);
            if (fBegin != fEnd)
            {
                if (fBegin < fBeginKeyTime)
                {
                    fBeginKeyTime = fBegin;
                }
                if (fEnd > fEndKeyTime)
                {
                    fEndKeyTime = fEnd;
                }
            }
        }
    }

    if (fBeginKeyTime == NI_INFINITY && fEndKeyTime == -NI_INFINITY)
    {
        fBeginKeyTime = 0.0f;
        fEndKeyTime = 0.0f;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF260 XB1.2.1 0x826876A8 PC1.2 0x0097B740 PC1.1 0x0077EEF0 PC1.0 0x0077F0B0 XB1.0 ?.
void NiLookAtInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] != NULL)
        {
            m_aspInterpolators[ui]->GuaranteeTimeRange(fStartTime, 
                fEndTime);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF2A0 XB1.2.1 0x82687738 PC1.2 0x0097B780 PC1.1 0x0077EF30 PC1.0 0x0077F0F0 XB1.0 ?.
NiInterpolator* NiLookAtInterpolator::GetSequenceInterpolator(float fStartTime, float fEndTime)
{
    NiLookAtInterpolator* pkSeqInterp = (NiLookAtInterpolator*)
        NiInterpolator::GetSequenceInterpolator(fStartTime, fEndTime);

    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] != NULL)
        {
            pkSeqInterp->m_aspInterpolators[ui] = 
                m_aspInterpolators[ui]->GetSequenceInterpolator(fStartTime,
                fEndTime);
        }
    }

    return pkSeqInterp;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006DF350 XB1.2.1 0x82687CA0 PC1.2 0x0097B830 PC1.1 0x0077EFD0 PC1.0 0x0077F190 XB1.0 ?.
bool NiLookAtInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!m_pkLookAt)
    {
        kValue.MakeInvalid();
        m_kTransformValue.MakeInvalid();
        return false;
    }

    NiAVObject* target = static_cast<NiAVObject*>(pkInterpTarget);
    NiPoint3 kTargetWorldPos = m_pkLookAt->GetWorldTransform().m_Translate;
    NiAVObject* pkParent = reinterpret_cast<NiAVObject*>(target->GetParent());
    NiMatrix3 kParentWorldRot;
    NiPoint3 kMyWorldPos;
    NiPoint3 kLocalTranslate;

    if (m_aspInterpolators[0])
    {
        if (!m_aspInterpolators[0]->Update(
            fTime, pkInterpTarget, kLocalTranslate))
        {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.SetTranslate(kLocalTranslate);
    }
    else
    {
        kLocalTranslate = target->GetLocalTransform().m_Translate;
    }

    if (pkParent)
    {
        kParentWorldRot = pkParent->GetWorldTransform().m_Rotate;
        float parentScale = pkParent->GetWorldTransform().m_fScale;
        const NiPoint3& kParentTrans = pkParent->GetWorldTransform().m_Translate;
        kMyWorldPos = kParentTrans +
            parentScale * (kParentWorldRot * kLocalTranslate);
    }
    else
    {
        kParentWorldRot = NiMatrix3::IDENTITY;
        kMyWorldPos = kLocalTranslate;
    }

    NiMatrix3 kRot;
    NiPoint3 kAt = kTargetWorldPos - kMyWorldPos;
    if (kAt.SqrLength() < 0.001f)
    {
        kRot.MakeIdentity();
    }
    else
    {
        NiPoint3 kUp;
        NiPoint3 kRight;
        float fDot;

        kAt.Unitize();

        if (((kAt.z < 1.001f) && (kAt.z > 0.999f)) ||
            ((kAt.z > -1.001f) && (kAt.z < -0.999f)))
        {
            // kUp & kAt are too close - use the Y axis as an alternate kUp
            kUp = NiPoint3::UNIT_Y;
            fDot = kAt.y;
        }
        else
        {
            kUp = NiPoint3::UNIT_Z;
            fDot = kAt.z;
        }

        // subtract off the component of 'kUp' in the 'kAt' direction
        kUp -= fDot*kAt;
        kUp.Unitize();

        if (!GetFlip())
            kAt = -kAt;
        kRight = kUp.Cross(kAt);

        switch (GetAxis())
        {
        case X:
            SetMatrixCol(kRot, 0, kAt);
            SetMatrixCol(kRot, 1, kUp);
            SetMatrixCol(kRot, 2, -kRight);
            break;
        case Y:
            SetMatrixCol(kRot, 0, kRight);
            SetMatrixCol(kRot, 1, kAt);
            SetMatrixCol(kRot, 2, -kUp);
            break;
        case Z:
            SetMatrixCol(kRot, 0, kRight);
            SetMatrixCol(kRot, 1, kUp);
            SetMatrixCol(kRot, 2, kAt);
            break;
        }

        kRot = kParentWorldRot.TransposeTimes(kRot);
        if (m_aspInterpolators[1])
        {
            float fRoll;
            if (!m_aspInterpolators[1]->Update(fTime, pkInterpTarget, fRoll))
            {
                m_kTransformValue.MakeInvalid();
                return false;
            }
            NiMatrix3 roll;
            roll.MakeZRotation(-fRoll);
            kRot = kRot * roll;
        }
    }

    NiQuaternion kQuatValue;
    kQuatValue.FromRotation(kRot);
    m_kTransformValue.SetRotate(kQuatValue);
    if (m_aspInterpolators[2])
    {
        float fScale;
        if (!m_aspInterpolators[2]->Update(fTime, pkInterpTarget, fScale))
        {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        
        m_kTransformValue.SetScale(fScale);
    }

    if (m_kTransformValue.IsTransformInvalid())
    {
        kValue.MakeInvalid();
        return false;
    }

    kValue = m_kTransformValue;
    m_fLastTime = fTime;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006DF010 XB1.2.1 0x826877D0 PC1.2 0x0097B4F0 PC1.1 0x0077EC90 PC1.0 0x0077EE50 XB1.0 ?.
void NiLookAtInterpolator::SetLookAtName(const char* pcName)
{
    delete [] m_pcLookAtName;
    m_pcLookAtName = NULL;
    if (pcName)
    {
        size_t uiLen = strlen(pcName) + 1;
        m_pcLookAtName = new char[uiLen];
        NiStrcpy(m_pcLookAtName, uiLen, pcName);
    }
    
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF060 XB1.2.1 0x826874C8 PC1.2 0x0097B540 PC1.1 0x0077ED00 PC1.0 0x0077EEC0 XB1.0 ?.
bool NiLookAtInterpolator::ResolveDependencies(NiAVObjectPalette* pkPalette)
{
    if (m_pkLookAt != NULL)
        return true;
    
    NiAVObject* pkTarget = pkPalette->GetAVObject(m_pcLookAtName);
    if (pkTarget != NULL)
    {
        m_pkLookAt = pkTarget;
        return true;
    }
    else
    {
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF090 XB1.2.1 0x82687848 PC1.2 0x0097B570 PC1.1 0x0077ED30 PC1.0 0x0077EEF0 XB1.0 ?.
bool NiLookAtInterpolator::SetUpDependencies()
{
    assert(m_pkLookAt);
    const char* pcName = m_pkLookAt->GetName();
    if (pcName)
    {
        SetLookAtName(pcName);
        m_pkLookAt = NULL;
        return true;
    }
    else
    {
        SetLookAtName(NULL);
        return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DF950 XB1.2.1 0x82688288 PC1.2 0x0097BE30 PC1.1 0x0077F5C0 PC1.0 0x0077F780 XB1.0 ?.
void NiLookAtInterpolator::CopyMembers(NiLookAtInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->SetFlip(GetFlip());
    pkDest->SetAxis(GetAxis());
    pkDest->SetLookAt(GetLookAt());
    
    pkDest->m_kTransformValue = m_kTransformValue;
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] != NULL)
        {
            pkDest->m_aspInterpolators[ui] = (NiInterpolator*)
                m_aspInterpolators[ui]->Clone();
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFCF0 XB1.2.1 0x82688408 PC1.2 0x0097C1D0 PC1.1 0x0077F960 PC1.0 0x0077FB20 XB1.0 ?.
NiObject* NiLookAtInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiLookAtInterpolator* pkClone = new NiLookAtInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFA20 XB1.2.1 0x826878B8 PC1.2 0x0097BF00 PC1.1 0x0077F690 PC1.0 0x0077F850 XB1.0 ?.
void NiLookAtInterpolator::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpolator::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*) pkClone;

    bCloned = kCloning.m_pkCloneMap->GetAt(m_pkLookAt, pkClone);
    if (bCloned)
    {
        pkDest->m_pkLookAt = (NiAVObject*) pkClone;
    }
    else
    {
        pkDest->m_pkLookAt = m_pkLookAt;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFDE0 XB1.2.1 0x82688468 PC1.2 0x0097C2C0 PC1.1 0x0077FA30 PC1.0 0x0077FBF0 XB1.0 ?.
void NiLookAtInterpolator::LoadBinary(NiStream& kStream)
{
    NiInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uFlags);
    m_pkLookAt = (NiAVObject*) kStream.ResolveLinkID();
    kStream.LoadCString(m_pcLookAtName);
    m_kTransformValue.LoadBinary(kStream);

    for (unsigned int ui = 0; ui < 3; ui++)
    {
        m_aspInterpolators[ui] = (NiInterpolator*) kStream.ResolveLinkID();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFA70 XB1.2.1 0x82687930 PC1.2 0x0097BF50 PC1.1 0x0077F6E0 PC1.0 0x0077F8A0 XB1.0 ?.
bool NiLookAtInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpolator::RegisterStreamables(kStream))
        return false;

    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui] && !m_aspInterpolators[ui]->
            RegisterStreamables(kStream))
        {
            return false;
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFEA0 XB1.2.1 0x82688508 PC1.2 0x0097C380 PC1.1 0x0077FAF0 PC1.0 0x0077FCB0 XB1.0 ?.
void NiLookAtInterpolator::SaveBinary(NiStream& kStream)
{
    NiInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
    kStream.SaveLinkID(m_pkLookAt);
    kStream.SaveCString(m_pcLookAtName);
    m_kTransformValue.SaveBinary(kStream);
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        kStream.SaveLinkID(m_aspInterpolators[ui]);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFAC0 XB1.2.1 0x826879B0 PC1.2 0x0097BFA0 PC1.1 0x0077F730 PC1.0 0x0077F8F0 XB1.0 ?.
bool NiLookAtInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiLookAtInterpolator* pkDest = (NiLookAtInterpolator*) pkObject;

    if (m_uFlags != pkDest->m_uFlags)
    {
        return false;
    }

    if ((m_pkLookAt && !pkDest->m_pkLookAt) ||
        (!m_pkLookAt && pkDest->m_pkLookAt) ||
        (m_pkLookAt && pkDest->m_pkLookAt &&
            !m_pkLookAt->IsEqual(pkDest->m_pkLookAt)))
    {
        return false;
    }

    if (m_kTransformValue != pkDest->m_kTransformValue)
    {
        return false;
    }

    for (unsigned int ui = 0; ui < 3; ui++)
    {
        NiInterpolator* pkInterp = m_aspInterpolators[ui];
        NiInterpolator* pkDestInterp = pkDest->m_aspInterpolators[ui];
        if ((pkInterp && !pkDestInterp) ||
            (!pkInterp && pkDestInterp) ||
            (pkInterp && !pkInterp->IsEqual(pkDestInterp)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006DFF20 XB1.2.1 0x826885B0 PC1.2 0x0097C400 PC1.1 0x0077FB60 PC1.0 0x0077FD20 XB1.0 ?.
void NiLookAtInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLookAtInterpolator::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pkLookAt", m_pkLookAt));
    
    m_kTransformValue.GetViewerStrings(pkStrings);
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        if (m_aspInterpolators[ui])
            m_aspInterpolators[ui]->GetViewerStrings(pkStrings);
    }

}

// FUNCTION PC1.2.1 0x006DFCD0 XB1.2.1 0x826883B8 PC1.2 0x0097C1B0 PC1.1 0x0077F940 PC1.0 0x0077FB00 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006DFD70 XB1.2.1 0x82688368 PC1.2 0x0097C250 PC1.1 0x0077F9D0 PC1.0 0x0077FB90 XB1.0 ?.
NiObject* NiLookAtInterpolator::CreateObject()
{
    return new NiLookAtInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiLookAtInterpolator::LinkObject(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiLookAtInterpolator::IsTransformValueSupported() const
{
    return true;
}
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiLookAtInterpolator::AlwaysUpdate() const
{
    return true;
}
