// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h"
#include <intrin.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731AE0 XB1.2.1 0x8262ACE0 PC1.2 0x00901B00 PC1.1 0x0079E780 PC1.0 0x0079E9E0 XB1.0 ?.
NiDynamicEffectState::~NiDynamicEffectState()
{
    // remove all items
    ListDelete(m_pLightList);
    ListDelete(m_pProjLightList);
    ListDelete(m_pProjShadowList);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00709E60 XB1.2.1 ? PC1.2 0x008D55B0 PC1.1 0x00700420 PC1.0 0x00700680 XB1.0 ?.
NiDynamicEffectState::NiDynamicEffectState() throw()
{ 
    m_bMultiTexture = false;
    m_pLightList = NULL; 
    m_pProjLightList = NULL; 
    m_pProjShadowList = NULL; 

    m_pEnvMap = 0;
    m_pFogMap = 0;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731B60 XB1.2.1 0x8262AD60 PC1.2 0x00901B80 PC1.1 0x0079E800 PC1.0 0x0079EA60 XB1.0 ?.
NiDynamicEffectState* NiDynamicEffectState::Copy() const
{
    NiDynamicEffectState* pNew = new NiDynamicEffectState;

    pNew->m_bMultiTexture = m_bMultiTexture;
    ListCopy(m_pLightList, pNew->m_pLightList);
    ListCopy(m_pProjLightList, pNew->m_pProjLightList);
    ListCopy(m_pProjShadowList, pNew->m_pProjShadowList);

    pNew->m_pEnvMap = m_pEnvMap;
    pNew->m_pFogMap = m_pFogMap;

    return pNew;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00731CE0 XB1.2.1 0x8262AF80 PC1.2 0x00901D00 PC1.1 0x0079E980 PC1.0 0x0079EBE0 XB1.0 ?.
void NiDynamicEffectState::AddEffect(NiDynamicEffect* pEffect)
{
    if(!pEffect)
        return;

    if(pEffect->GetEffectType() <= NiDynamicEffect::MAX_LIGHT_TYPE)
        ListInsertSorted(m_pLightList, pEffect);
    else
    {
        const NiTextureEffect::TextureType eTex = 
            ((NiTextureEffect*)pEffect)->GetTextureType();

        switch(eTex)
        {
            case NiTextureEffect::PROJECTED_LIGHT:
                ListInsertSorted(m_pProjLightList, pEffect);
                break;
            case NiTextureEffect::PROJECTED_SHADOW:
                ListInsertSorted(m_pProjShadowList, pEffect);
                break;
            case NiTextureEffect::ENVIRONMENT_MAP:
                m_pEnvMap = (NiTextureEffect*)pEffect;
                break;
            case NiTextureEffect::FOG_MAP:
                m_pFogMap = (NiTextureEffect*)pEffect;
                break;
            default:
                assert(!"Unknown effect type");
                break;
        }

        m_bMultiTexture = true;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiDynamicEffectState::SetMultiTexture()
{
    m_bMultiTexture = GetProjLightHeadPos() || GetProjShadowHeadPos() ||
        GetEnvironmentMap() || GetFogMap();
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00731D80 XB1.2.1 0x8262B050 PC1.2 0x00901DA0 PC1.1 0x0079EA20 PC1.0 0x0079EC80 XB1.0 ?.
void NiDynamicEffectState::RemoveEffect(NiDynamicEffect* pEffect)
{
    if(!pEffect)
        return;

    if(pEffect->GetEffectType() <= NiDynamicEffect::MAX_LIGHT_TYPE)
        ListRemove(m_pLightList, pEffect);
    else
    {
        const NiTextureEffect::TextureType eTex = 
            ((NiTextureEffect*)pEffect)->GetTextureType();

        switch(eTex)
        {
            case NiTextureEffect::PROJECTED_LIGHT:
                ListRemove(m_pProjLightList, pEffect);
                break;
            case NiTextureEffect::PROJECTED_SHADOW:
                ListRemove(m_pProjShadowList, pEffect);
                break;
            case NiTextureEffect::ENVIRONMENT_MAP:
                if(pEffect == m_pEnvMap)
                    m_pEnvMap = 0;
                break;
            case NiTextureEffect::FOG_MAP:
                if(pEffect == m_pFogMap)
                    m_pFogMap = 0;
                break;
            default:
                assert(!"Unknown effect type");
                break;

        }

        SetMultiTexture();
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731BF0 XB1.2.1 0x8262AE48 PC1.2 0x00901C10 PC1.1 0x0079E890 PC1.0 0x0079EAF0 XB1.0 ?.
void NiDynamicEffectState::ListInsertSorted(ListItem* &pL, 
    NiDynamicEffect* pItem)
{
    // insert the effect in ascending order of index...
    int iIndex = pItem->GetIndex();

    if(!pL || (iIndex < pL->m_pItem->GetIndex()))
    {
        ListItem* pNew = new ListItem;
        pNew->m_pItem = pItem;
        pNew->m_pNext = pL;
        pL = pNew;
    }
    else if(iIndex == pL->m_pItem->GetIndex())
        return;
    else
    {
        ListItem* pIter = pL;
        ListItem* pNext = pL->m_pNext;

        assert(pL->m_pItem && (iIndex >= pL->m_pItem->GetIndex()));

        // While the current node has a lower or equal index item
        while(pNext && (iIndex > pNext->m_pItem->GetIndex()))
        {
            pIter = pNext;
            pNext = pIter->m_pNext;
        }

        // item is in list - return
        if(pNext && (iIndex == pNext->m_pItem->GetIndex()))
            return;

        // either we are pointing to the last item and our new item has a
        // higher index, or the current item has a lower index than the new
        // item, and the next item has a higher index than the new item.
        // In either case, the place for the new item is after pIter

        // add after current item
        ListItem* pNew = new ListItem;
        pNew->m_pItem = pItem;
        pNew->m_pNext = pNext;
        pIter->m_pNext = pNew;
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731C70 XB1.2.1 0x8262AF00 PC1.2 0x00901C90 PC1.1 0x0079E910 PC1.0 0x0079EB70 XB1.0 ?.
void NiDynamicEffectState::ListRemove(ListItem* &pL, NiDynamicEffect* pItem)
{
    int iIndex = pItem->GetIndex();

    if(!pL || (iIndex < pL->m_pItem->GetIndex()))
        return;
    else if(iIndex == pL->m_pItem->GetIndex())
    {
        ListItem* pKill = pL;
        pL = pL->m_pNext;
        delete pKill;
    }
    else
    {
        ListItem* pIter = pL;
        ListItem* pNext = pL->m_pNext;

        assert(pL->m_pItem && (iIndex >= pL->m_pItem->GetIndex()));

        // While the current node has a lower or equal index item
        while(pNext && (iIndex > pNext->m_pItem->GetIndex()))
        {
            pIter = pNext;
            pNext = pIter->m_pNext;
        }

        // item is in list - return
        if(pNext && (iIndex == pNext->m_pItem->GetIndex()))
        {
            pIter->m_pNext = pNext->m_pNext;
            delete pNext;
        }
    }
}

// FUNCTION PC1.2.1 0x00709EA0 XB1.2.1 0x825F6850 PC1.2 0x008D55F0 PC1.1 0x00700460 PC1.0 0x007006C0 XB1.0 ?.
