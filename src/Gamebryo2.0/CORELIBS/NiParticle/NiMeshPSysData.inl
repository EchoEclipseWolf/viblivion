// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.inl).
// Inline functions of NiMeshPSysData.h; included at the end of it, like Gamebryo's NiMeshPSysData.inl.
#include <assert.h>

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiMeshPSysData::GetDefaultPoolsSize()
{
    return m_uiDefaultPoolSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMeshPSysData::SetDefaultPoolsSize(unsigned int uiSize)
{
    m_uiDefaultPoolSize = uiSize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiMeshPSysData::GetNumGenerations()
{
    return m_kPools.GetSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiMeshPSysData::GetPoolSize(unsigned int uiGeneration)
{
    return m_kPools.GetAt(uiGeneration)->GetAllocatedSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPointer<NiAVObject> NiMeshPSysData::RemoveFromPool(UInt32 generation)
{
    NiPointer<NiAVObject> result;
    if (generation >= m_kPools.GetSize())
        return result;
    NiTArray<NiPointer<NiAVObject> >* pool = m_kPools.GetAt(generation);
    if (!pool || !pool->m_usSize)
        return result;
    UInt16 index = --pool->m_usSize;
    result = pool->m_pBase[index];
    pool->m_pBase[index] = 0;
    if (result && pool->m_usESize)
        --pool->m_usESize;
    return result;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiAVObject* NiMeshPSysData::GetMeshAt(UInt16 index) const
{
    return m_spParticleMeshes->GetAt(index);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x82641AE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline void NiMeshPSysData::SetMeshAt(UInt16 index, NiAVObject* pkMesh)
{
    m_spParticleMeshes->SetAt(index, pkMesh);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiMeshPSysData::GetFillPoolsOnLoad()
{
    return m_bFillPoolsOnLoad;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiMeshPSysData::SetFillPoolsOnLoad(bool v)
{
    m_bFillPoolsOnLoad = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiNode* NiMeshPSysData::GetContainerNode() const
{
    return m_spParticleMeshes;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
// FUNCTION PC1.2.1 0x0074D830 XB1.2.1 0x826420C8 PC1.2 0x00912D10 PC1.1 0x00762CC0 PC1.0 0x00762DF0 XB1.0 ?.
inline void NiMeshPSysData::FillPool(UInt32 uiGeneration, NiAVObject* pkOriginal)
{
    assert(pkOriginal != NULL);

    // Make sure we have something to fill
    if (uiGeneration >= m_kPools.GetSize() ||
        !m_kPools.GetAt(uiGeneration))
        return;

    NiTArray<NiPointer<NiAVObject> >* pkPool = m_kPools.GetAt(uiGeneration);

    for(unsigned int uiLoop = 0; uiLoop < pkPool->GetAllocatedSize(); 
        uiLoop++)
    {
        pkPool->SetAt(uiLoop, (NiAVObject*)pkOriginal->Clone());
    }
}
