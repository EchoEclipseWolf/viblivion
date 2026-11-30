// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiUVData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A03EA0 XB1.2.1 ? PC1.2 0x00A10F20 PC1.1 0x009DFB20 PC1.0 0x009CE4F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3D86C XB1.2.1 0x82A86C94 PC1.2 0x00BA8654 PC1.1 0x00B643DC PC1.0 0x00B4A764 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiUVData, NiObject);


// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D46D0 XB1.2.1 0x8267B970 PC1.2 0x00970E30 PC1.1 0x00774970 PC1.0 0x00774C00 XB1.0 ?.
NiUVData::NiUVData()
{
    m_uiNumUOffsetKeys = 0;
    m_pkUOffsetKeys = 0;
    m_eUOffsetType = NiAnimationKey::NOINTERP;
    m_uiNumVOffsetKeys = 0;
    m_pkVOffsetKeys = 0;
    m_eVOffsetType = NiAnimationKey::NOINTERP;

    m_uiNumUTilingKeys = 0;
    m_pkUTilingKeys = 0;
    m_eUTilingType = NiAnimationKey::NOINTERP;
    m_uiNumVTilingKeys = 0;
    m_pkVTilingKeys = 0;
    m_eVTilingType = NiAnimationKey::NOINTERP;

    m_fLastUOffset = 0.0f;
    m_fLastVOffset = 0.0f;
    m_fLastUTiling = 1.0f;
    m_fLastVTiling = 1.0f;

    m_ucUOffsetSize = 0;
    m_ucVOffsetSize = 0;
    m_ucUTilingSize = 0;
    m_ucVTilingSize = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4740 XB1.2.1 0x8267BA68 PC1.2 0x00970EA0 PC1.1 0x007749E0 PC1.0 0x00774C70 XB1.0 ?.
NiUVData::~NiUVData()
{
    NiFloatKey::DeleteFunction pfnDeleteFunc;

    if (m_pkUOffsetKeys)
    {
        pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eUOffsetType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkUOffsetKeys);
    }

    if (m_pkVOffsetKeys)
    {
        pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eVOffsetType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkVOffsetKeys);
    }

    if (m_pkUTilingKeys)
    {
        pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eUTilingType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkUTilingKeys);
    }

    if (m_pkVTilingKeys)
    {
        pfnDeleteFunc = NiFloatKey::GetDeleteFunction(m_eVTilingType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkVTilingKeys);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiUVData::SetUOffsetAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumUOffsetKeys = 0;
        m_pkUOffsetKeys = 0;
        m_eUOffsetType = NiAnimationKey::NOINTERP;
        m_ucUOffsetSize = 0;
        return;
    }

    m_uiNumUOffsetKeys = uiNumKeys;
    m_pkUOffsetKeys = pkKeys;
    m_eUOffsetType = eType;
    
    m_ucUOffsetSize = NiFloatKey::GetKeySize(eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiUVData::SetVOffsetAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumVOffsetKeys = 0;
        m_pkVOffsetKeys = 0;
        m_eVOffsetType = NiAnimationKey::NOINTERP;
        m_ucVOffsetSize = 0;
        return;
    }

    m_uiNumVOffsetKeys = uiNumKeys;
    m_pkVOffsetKeys = pkKeys;
    m_eVOffsetType = eType;

    m_ucVOffsetSize = NiFloatKey::GetKeySize(eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiUVData::SetUTilingAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumUTilingKeys = 0;
        m_pkUTilingKeys = 0;
        m_eUTilingType = NiAnimationKey::NOINTERP;
        m_ucUTilingSize = 0;
        return;
    }

    m_uiNumUTilingKeys = uiNumKeys;
    m_pkUTilingKeys = pkKeys;
    m_eUTilingType = eType;

    m_ucUTilingSize = NiFloatKey::GetKeySize(eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiUVData::SetVTilingAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    if (!pkKeys || uiNumKeys == 0)
    {
        m_uiNumVTilingKeys = 0;
        m_pkVTilingKeys = 0;
        m_eVTilingType = NiAnimationKey::NOINTERP;
        m_ucVTilingSize = 0;
        return;
    }

    m_uiNumVTilingKeys = uiNumKeys;
    m_pkVTilingKeys = pkKeys;
    m_eVTilingType = eType;

    m_ucVTilingSize = NiFloatKey::GetKeySize(eType);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4A10 XB1.2.1 0x8267BDE8 PC1.2 0x00971170 PC1.1 0x00774CD0 PC1.0 0x00774F50 XB1.0 ?.
void NiUVData::ReplaceUOffsetAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkUOffsetKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eUOffsetType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkUOffsetKeys);
    }

    SetUOffsetAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4A70 XB1.2.1 0x8267BE80 PC1.2 0x009711D0 PC1.1 0x00774D30 PC1.0 0x00774FB0 XB1.0 ?.
void NiUVData::ReplaceVOffsetAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkVOffsetKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eVOffsetType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkVOffsetKeys);
    }

    SetVOffsetAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4AD0 XB1.2.1 0x8267BF18 PC1.2 0x00971230 PC1.1 0x00774D90 PC1.0 0x00775010 XB1.0 ?.
void NiUVData::ReplaceUTilingAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkUTilingKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eUTilingType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkUTilingKeys);
    }

    SetUTilingAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4B30 XB1.2.1 0x8267BFB0 PC1.2 0x00971290 PC1.1 0x00774DF0 PC1.0 0x00775070 XB1.0 ?.
void NiUVData::ReplaceVTilingAnim(NiFloatKey* pkKeys,
    unsigned int uiNumKeys, NiAnimationKey::KeyType eType)
{
    // Delete old copies of data
    if (m_pkVTilingKeys)
    {
        NiFloatKey::DeleteFunction pfnDeleteFunc =
            NiFloatKey::GetDeleteFunction(m_eVTilingType);
        assert(pfnDeleteFunc);
        pfnDeleteFunc(m_pkVTilingKeys);
    }

    SetVTilingAnim(pkKeys, uiNumKeys, eType);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiUVData::GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime)
{
    NiAnimationKey* pkKeys;

    if (m_uiNumUOffsetKeys != 0)
    {
        pkKeys = (NiAnimationKey*)m_pkUOffsetKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eUOffsetType, pkKeys, m_uiNumUOffsetKeys, fStartTime, fEndTime);
        m_pkUOffsetKeys = (NiFloatKey*)pkKeys;
    }

    if (m_uiNumVOffsetKeys != 0)
    {
        pkKeys = (NiAnimationKey*)m_pkVOffsetKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eVOffsetType, pkKeys, m_uiNumVOffsetKeys, fStartTime, fEndTime);
        m_pkVOffsetKeys = (NiFloatKey*)pkKeys;
    }

    if (m_uiNumUTilingKeys != 0)
    {
        pkKeys = (NiAnimationKey*)m_pkUTilingKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eUTilingType, pkKeys, m_uiNumUTilingKeys, fStartTime, fEndTime);
        m_pkUTilingKeys = (NiFloatKey*)pkKeys;
    }
    
    if (m_uiNumVTilingKeys != 0)
    {
        pkKeys = (NiAnimationKey*)m_pkVTilingKeys;
        NiAnimationKey::GuaranteeKeyAtStartAndEnd(NiAnimationKey::FLOATKEY,
            m_eVTilingType, pkKeys, m_uiNumVTilingKeys, fStartTime, fEndTime);
        m_pkVTilingKeys = (NiFloatKey*)pkKeys;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4800 XB1.2.1 0x8267BA10 PC1.2 0x00970F60 PC1.1 0x00774A90 PC1.0 0x00774D20 XB1.0 ?.
NiObject* NiUVData::CreateObject()
{
    return new NiUVData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4B90 XB1.2.1 0x8267C048 PC1.2 0x009712F0 PC1.1 0x00774E50 PC1.0 0x007750D0 XB1.0 ?.
void NiUVData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    // load U Offset keys
    unsigned int uiNumKeys;
    NiStreamLoadBinary(kStream, uiNumKeys);
    if (uiNumKeys > 0)
    {
        // load type of Offset
        NiAnimationKey::KeyType eUOffsetType;
        NiStreamLoadEnum(kStream, eUOffsetType);
        m_ucUOffsetSize = NiFloatKey::GetKeySize(eUOffsetType);

        // load Offsets
        NiFloatKey::CreateFunction pfnCreate = 
            NiFloatKey::GetCreateFunction(eUOffsetType);
        assert(pfnCreate);
        NiFloatKey* pkUOffsetKeys = (NiFloatKey*) pfnCreate(kStream,
            uiNumKeys);
        assert(pkUOffsetKeys);

        NiFloatKey::FillDerivedValsFunction pfnDerived =
            NiFloatKey::GetFillDerivedFunction(eUOffsetType);
        assert(pfnDerived);
        pfnDerived(pkUOffsetKeys, uiNumKeys, m_ucUOffsetSize);
        ReplaceUOffsetAnim(pkUOffsetKeys, uiNumKeys, eUOffsetType);
    }

    // load V Offset keys
    NiStreamLoadBinary(kStream,uiNumKeys);
    if (uiNumKeys > 0)
    {
        // load type of Offset
        NiAnimationKey::KeyType eVOffsetType;
        NiStreamLoadEnum(kStream, eVOffsetType);
        m_ucVOffsetSize = NiFloatKey::GetKeySize(eVOffsetType);

        // load Offsets
        NiFloatKey::CreateFunction pfnCreate = 
            NiFloatKey::GetCreateFunction(eVOffsetType);
        assert(pfnCreate);
        NiFloatKey* pkVOffsetKeys = (NiFloatKey*) pfnCreate(kStream,
            uiNumKeys);
        assert(pkVOffsetKeys);
                
        NiFloatKey::FillDerivedValsFunction pfnDerived =
            NiFloatKey::GetFillDerivedFunction(eVOffsetType);
        assert(pfnDerived);
        pfnDerived(pkVOffsetKeys, uiNumKeys, m_ucVOffsetSize);
        ReplaceVOffsetAnim(pkVOffsetKeys, uiNumKeys, eVOffsetType);
    }
    
    // load U Tiling keys
    NiStreamLoadBinary(kStream,uiNumKeys);
    if (uiNumKeys > 0)
    {
        // load type of Tiling
        NiAnimationKey::KeyType eUTilingType;
        NiStreamLoadEnum(kStream, eUTilingType);
        m_ucUTilingSize = NiFloatKey::GetKeySize(eUTilingType);

        // load Tilings
        NiFloatKey::CreateFunction pfnCreate = 
            NiFloatKey::GetCreateFunction(eUTilingType);
        assert(pfnCreate);
        NiFloatKey* pkUTilingKeys = (NiFloatKey*) pfnCreate(kStream,
            uiNumKeys);
        assert(pkUTilingKeys);
        
        NiFloatKey::FillDerivedValsFunction pfnDerived =
            NiFloatKey::GetFillDerivedFunction(eUTilingType);
        assert(pfnDerived);
        pfnDerived(pkUTilingKeys, uiNumKeys, m_ucUTilingSize);
        ReplaceUTilingAnim(pkUTilingKeys, uiNumKeys, eUTilingType);
    }

    // load V Tiling keys
    NiStreamLoadBinary(kStream,uiNumKeys);
    if (uiNumKeys > 0)
    {
        // load type of Tiling
        NiAnimationKey::KeyType eVTilingType;
        NiStreamLoadEnum(kStream, eVTilingType);
        m_ucVTilingSize = NiFloatKey::GetKeySize(eVTilingType);
        
        // load Tilings
        NiFloatKey::CreateFunction pfnCreate = 
            NiFloatKey::GetCreateFunction(eVTilingType);
        assert(pfnCreate);
        NiFloatKey* pkVTilingKeys = (NiFloatKey*) pfnCreate(kStream,
            uiNumKeys);
        assert(pkVTilingKeys);

        NiFloatKey::FillDerivedValsFunction pfnDerived =
            NiFloatKey::GetFillDerivedFunction(eVTilingType);
        assert(pfnDerived);
        pfnDerived(pkVTilingKeys, uiNumKeys, m_ucVTilingSize);
        ReplaceVTilingAnim(pkVTilingKeys, uiNumKeys, eVTilingType);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4DF0 XB1.2.1 0x8267C328 PC1.2 0x00971550 PC1.1 0x00775090 PC1.0 0x00775310 XB1.0 ?.
void NiUVData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    // save U Offset keys
    NiStreamSaveBinary(kStream, m_uiNumUOffsetKeys);
    if (m_uiNumUOffsetKeys > 0)
    {
        // save type of Offset
        NiStreamSaveEnum(kStream, m_eUOffsetType);

        // save Offsets
        NiFloatKey::SaveFunction pfnSave = 
            NiFloatKey::GetSaveFunction(m_eUOffsetType);
        assert(pfnSave);
        pfnSave(kStream, m_pkUOffsetKeys, m_uiNumUOffsetKeys);
    }

    // save V Offset keys
    NiStreamSaveBinary(kStream, m_uiNumVOffsetKeys);
    if (m_uiNumVOffsetKeys > 0)
    {
        // save type of Offset
        NiStreamSaveEnum(kStream, m_eVOffsetType);

        // save Offsets
        NiFloatKey::SaveFunction pfnSave = 
            NiFloatKey::GetSaveFunction(m_eVOffsetType);
        assert(pfnSave);
        pfnSave(kStream, m_pkVOffsetKeys, m_uiNumVOffsetKeys);
    }

    // save U Tiling keys
    NiStreamSaveBinary(kStream, m_uiNumUTilingKeys);
    if (m_uiNumUTilingKeys > 0)
    {
        // save type of Tiling
        NiStreamSaveEnum(kStream, m_eUTilingType);

        // save Tilings
        NiFloatKey::SaveFunction pfnSave = 
            NiFloatKey::GetSaveFunction(m_eUTilingType);
        assert(pfnSave);
        pfnSave(kStream, m_pkUTilingKeys, m_uiNumUTilingKeys);
    }

    // save V Tiling keys
    NiStreamSaveBinary(kStream, m_uiNumVTilingKeys);
    if (m_uiNumVTilingKeys > 0)
    {
        // save type of Tiling
        NiStreamSaveEnum(kStream, m_eVTilingType);

        // save Tilings
        NiFloatKey::SaveFunction pfnSave = 
            NiFloatKey::GetSaveFunction(m_eVTilingType);
        assert(pfnSave);
        pfnSave(kStream, m_pkVTilingKeys, m_uiNumVTilingKeys);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D4870 XB1.2.1 0x8267BB38 PC1.2 0x00970FD0 PC1.1 0x00774B00 PC1.0 0x00774D80 XB1.0 ?.
bool NiUVData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiUVData* pkData = (NiUVData*) pkObject;

    if (m_uiNumUOffsetKeys != pkData->m_uiNumUOffsetKeys ||
        m_eUOffsetType != pkData->m_eUOffsetType ||
        m_uiNumVOffsetKeys != pkData->m_uiNumVOffsetKeys ||
        m_eVOffsetType != pkData->m_eVOffsetType ||
        m_uiNumUTilingKeys != pkData->m_uiNumUTilingKeys ||
        m_eUTilingType != pkData->m_eUTilingType ||
        m_uiNumVTilingKeys != pkData->m_uiNumVTilingKeys ||
        m_eVTilingType != pkData->m_eVTilingType ||
        m_ucUOffsetSize != pkData->m_ucUOffsetSize ||
        m_ucVOffsetSize != pkData->m_ucVOffsetSize ||
        m_ucUTilingSize != pkData->m_ucUTilingSize ||
        m_ucVTilingSize != pkData->m_ucVTilingSize)
        
    {
        return false;
    }

    NiFloatKey::EqualFunction pfnUOffsetEqual =
        NiFloatKey::GetEqualFunction(m_eUOffsetType);
    assert(pfnUOffsetEqual);
    unsigned int uiI;
    for (uiI = 0; uiI < m_uiNumUOffsetKeys; uiI++)
    {
        if (!pfnUOffsetEqual(*m_pkUOffsetKeys->GetKeyAt(uiI, m_ucUOffsetSize),
            *pkData->m_pkUOffsetKeys->GetKeyAt(uiI, m_ucUOffsetSize)))
        {
            return false;
        }
    }

    NiFloatKey::EqualFunction pfnVOffsetEqual =
        NiFloatKey::GetEqualFunction(m_eVOffsetType);
    assert(pfnVOffsetEqual);
    for (uiI = 0; uiI < m_uiNumVOffsetKeys; uiI++)
    {
        if (!pfnVOffsetEqual(*m_pkVOffsetKeys->GetKeyAt(uiI, m_ucVOffsetSize),
            *pkData->m_pkVOffsetKeys->GetKeyAt(uiI, m_ucVOffsetSize)))
        {
            return false;
        }
    }

    NiFloatKey::EqualFunction pfnUTilingEqual =
        NiFloatKey::GetEqualFunction(m_eUTilingType);
    assert(pfnUTilingEqual);
    for (uiI = 0; uiI < m_uiNumUTilingKeys; uiI++)
    {
        if (!pfnUTilingEqual(*m_pkUTilingKeys->GetKeyAt(uiI, m_ucUTilingSize),
            *pkData->m_pkUTilingKeys->GetKeyAt(uiI, m_ucUTilingSize)))
        {
            return false;
        }
    }

    NiFloatKey::EqualFunction pfnVTilingEqual =
        NiFloatKey::GetEqualFunction(m_eVTilingType);
    assert(pfnVTilingEqual);
    for (uiI = 0; uiI < m_uiNumVTilingKeys; uiI++)
    {
        if (!pfnVTilingEqual(*m_pkVTilingKeys->GetKeyAt(uiI, m_ucVTilingSize),
            *pkData->m_pkVTilingKeys->GetKeyAt(uiI, m_ucVTilingSize)))
        {
            return false;
        }
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x006D4F70 XB1.2.1 0x8267C548 PC1.2 0x009716D0 PC1.1 0x00775200 PC1.0 0x00775480 XB1.0 ?.
void NiUVData::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiObject::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiUVData::ms_RTTI.GetName()));

    pStrings->Add(NiGetViewerString("m_uiNumUOffsetKeys",m_uiNumUOffsetKeys));
    pStrings->Add(NiGetViewerString("m_uiNumUTilingKeys",m_uiNumUTilingKeys));
    pStrings->Add(NiGetViewerString("m_uiNumVOffsetKeys",m_uiNumVOffsetKeys));
    pStrings->Add(NiGetViewerString("m_uiNumVTilingKeys",m_uiNumVTilingKeys));
}

// FUNCTION PC1.2.1 0x006D49F0 XB1.2.1 0x8267BD98 PC1.2 0x00971150 PC1.1 0x00774CB0 PC1.0 0x00774F30 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiUVData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiUVData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}
