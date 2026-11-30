// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h).
#ifndef GAMEBRYO_NIDYNAMICEFFECTSTATE_H
#define GAMEBRYO_NIDYNAMICEFFECTSTATE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"
#include "OblivionVersion.h"

class NiDynamicEffect;
class NiLight;
class NiTextureEffect;

typedef void* NiDynEffectStateIter;  // Name src: Gamebryo 1.2.2.6

// Type location src: OR PDB.
// CLASS NiDynamicEffectState. Name src: EXE
class NiDynamicEffectState : public NiRefObject
{
    friend class NiLines;
public:
    // Type location src: inferred.
    // CLASS ListItem. Name src: Gamebryo 1.2.2.6
    class ListItem
    {
    public:
        ListItem* m_pNext;  // Name src: Gamebryo 1.2.2.6
        NiDynamicEffect* m_pItem;  // Name src: Gamebryo 1.2.2.6
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00709E60 XB1.2.1 ? PC1.2 0x008D55B0 PC1.1 0x00700420 PC1.0 0x00700680 XB1.0 ?.
    NiDynamicEffectState() throw();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731B60 XB1.2.1 0x8262AD60 PC1.2 0x00901B80 PC1.1 0x0079E800 PC1.0 0x0079EA60 XB1.0 ?.
    NiDynamicEffectState* Copy() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00731CE0 XB1.2.1 0x8262AF80 PC1.2 0x00901D00 PC1.1 0x0079E980 PC1.0 0x0079EBE0 XB1.0 ?.
    void AddEffect(NiDynamicEffect* pEffect);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00731D80 XB1.2.1 0x8262B050 PC1.2 0x00901DA0 PC1.1 0x0079EA20 PC1.0 0x0079EC80 XB1.0 ?.
    void RemoveEffect(NiDynamicEffect* pEffect);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731AE0 XB1.2.1 0x8262ACE0 PC1.2 0x00901B00 PC1.1 0x0079E780 PC1.0 0x0079E9E0 XB1.0 ?.
    virtual ~NiDynamicEffectState();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDynEffectStateIter GetLightHeadPos() const { return m_pLightList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiLight* GetNextLight(NiDynEffectStateIter& kPos) const
    {
        if (!kPos)
            return 0;

        NiDynamicEffect* pItem = ((ListItem*)kPos)->m_pItem;

        kPos = ((ListItem*)kPos)->m_pNext;

        return (NiLight*)pItem;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDynEffectStateIter GetProjLightHeadPos() const { return m_pProjLightList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureEffect* GetNextProjLight(NiDynEffectStateIter& kPos) const
    {
        NiDynamicEffect** element = &((ListItem*)kPos)->m_pItem;
        kPos = ((ListItem*)kPos)->m_pNext;
        return reinterpret_cast<NiTextureEffect*>(*element);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDynEffectStateIter GetProjShadowHeadPos() const { return m_pProjShadowList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureEffect* GetNextProjShadow(NiDynEffectStateIter& kPos) const
    {
        NiDynamicEffect** element = &((ListItem*)kPos)->m_pItem;
        kPos = ((ListItem*)kPos)->m_pNext;
        return reinterpret_cast<NiTextureEffect*>(*element);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureEffect* GetEnvironmentMap() const { return m_pEnvMap; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureEffect* GetFogMap() const { return m_pFogMap; }

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool ListsEqual(const ListItem* pL1, const ListItem* pL2);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8262AC00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void ListDelete(ListItem*& pL);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731A90 XB1.2.1 0x8262AC50 PC1.2 0x00901AB0 PC1.1 0x0079E730 PC1.0 0x0079E990 XB1.0 ?.
    static void ListCopy(const ListItem* pSrc, ListItem*& pDest);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731BF0 XB1.2.1 0x8262AE48 PC1.2 0x00901C10 PC1.1 0x0079E890 PC1.0 0x0079EAF0 XB1.0 ?.
    static void ListInsertSorted(ListItem*& pL, NiDynamicEffect* pItem);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731C70 XB1.2.1 0x8262AF00 PC1.2 0x00901C90 PC1.1 0x0079E910 PC1.0 0x0079EB70 XB1.0 ?.
    static void ListRemove(ListItem*& pL, NiDynamicEffect* pItem);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMultiTexture();

    bool m_bMultiTexture;                 // 08. Name src: Gamebryo 1.2.2.6
    ListItem* m_pLightList;              // 0C. Name src: Gamebryo 1.2.2.6
    ListItem* m_pProjLightList;     // 10. Name src: Gamebryo 1.2.2.6
    ListItem* m_pProjShadowList;    // 14. Name src: Gamebryo 1.2.2.6
    NiTextureEffect* m_pEnvMap;  // 18. Name src: Gamebryo 1.2.2.6
    NiTextureEffect* m_pFogMap;          // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsMultiTexture() const;
protected:
    // Name src: OR PDB
    NiDynamicEffectState(const NiDynamicEffectState&);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBool Equal(const NiDynamicEffectState* pState) const;
};

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x8262AC00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline void NiDynamicEffectState::ListDelete(ListItem*& pL)
{
    // remove all items
    while (pL)
    {
        ListItem* pKill = pL;

        pL = pL->m_pNext;

        delete pKill;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDynamicEffectState::ListsEqual(const ListItem* pL1,
    const ListItem* pL2)
{
    while (pL1)
    {
        if (!pL2)
            return false;

        if (pL1->m_pItem != pL2->m_pItem)
            return false;

        pL1 = pL1->m_pNext;
        pL2 = pL2->m_pNext;
    }

    if (pL2)
        return false;

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDynamicEffectState::IsMultiTexture() const
{
    return m_bMultiTexture;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00731A90 XB1.2.1 0x8262AC50 PC1.2 0x00901AB0 PC1.1 0x0079E730 PC1.0 0x0079E990 XB1.0 ?.
inline void NiDynamicEffectState::ListCopy(const ListItem* pSrc, 
    ListItem* &pDest)
{
    if(pSrc)
    {
        pDest = new ListItem;
        pDest->m_pItem = pSrc->m_pItem;

        const ListItem* pSrcItem = pSrc;
        ListItem* pDestItem = pDest;
        while(pSrcItem->m_pNext)
        {
            pDestItem->m_pNext = new ListItem;

            pDestItem = pDestItem->m_pNext;
            pSrcItem = pSrcItem->m_pNext;

            pDestItem->m_pItem = pSrcItem->m_pItem;
        }

        pDestItem->m_pNext = NULL;
    }

}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBool NiDynamicEffectState::Equal(const NiDynamicEffectState* pState) const
{
    if(!pState)
        return false;

    if(m_pEnvMap != pState->m_pEnvMap)
        return false;
    if(m_pFogMap != pState->m_pFogMap)
        return false;

    if(!ListsEqual(m_pLightList, pState->m_pLightList))
        return false;
    if(!ListsEqual(m_pProjLightList, pState->m_pProjLightList))
        return false;
    if(!ListsEqual(m_pProjShadowList, pState->m_pProjShadowList))
        return false;

    return true;
}

#endif
