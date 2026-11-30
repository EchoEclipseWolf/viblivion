// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiGeomMorpherController.inl).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
// Inline functions of NiGeomMorpherController.h; included at the end of it, like Gamebryo's NiGeomMorpherController.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMorphData::MorphTarget* NiGeomMorpherController::GetTargets()
    const
{
    return m_spMorphData->GetTargets();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiGeomMorpherController::GetNumVertsPerTarget() const
{
    return m_spMorphData ? m_spMorphData->GetNumVertsPerTarget() : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeomMorpherController::SetIncrementalUpdate(bool bIncrement)
{
    if (m_bIgnoreBaseTarget != bIncrement)
    {
        if (bIncrement)
            m_spMorphData->SetAndAdjustRelativeTargets(bIncrement);

        m_bIgnoreBaseTarget = bIncrement;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiGeomMorpherController::GetIncrementalUpdate() const
{
    return m_bIgnoreBaseTarget;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D11F0 XB1.2.1 0x826669A8 PC1.2 0x0096BF10 PC1.1 0x0072EFB0 PC1.0 0x0072F260 XB1.0 ?.
inline void NiGeomMorpherController::SetMorphData(NiMorphData* pkData, bool bCalculateMorphBound)
{
    m_spMorphData = pkData;
    if (m_spMorphData && m_spMorphData->GetNumTargets() > 0)
    {
        AllocateInterpArray(m_spMorphData->GetNumTargets());
    }
    else
    {
        AllocateInterpArray(0);
    }

    if (bCalculateMorphBound)
    {
        CalculateMorphBound();
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMorphData* NiGeomMorpherController::GetMorphData() const
{
    return m_spMorphData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeomMorpherController::SetAlwaysUpdate(bool v)
{
    m_bAlwaysUpdate = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMorphData::MorphTarget* NiGeomMorpherController::GetTarget(UInt32 index) const
{
    return m_spMorphData->GetTarget(index);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiGeomMorpherController::GetUpdateNormals() const
{
    return GetBit(1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D1280 XB1.2.1 0x82666A28 PC1.2 0x0096BFA0 PC1.1 0x0072F060 PC1.0 0x0072F310 XB1.0 ?.
inline NiPoint3* NiGeomMorpherController::GetVertexData()
{
    NiGeometry* pkGeom = static_cast<NiGeometry*>(m_pTarget);
    if (!pkGeom) return 0;
    NiPoint3* pkVerts = pkGeom->GetModelData()->GetVertices();
    if (!pkVerts)
    {
        UInt16 usVertCount = pkGeom->GetModelData()->GetVertexCount();
        NiPoint3* vertices = new NiPoint3[usVertCount];
        pkGeom->GetModelData()->ReplaceData(usVertCount, vertices,
            pkGeom->GetModelData()->GetNormals(),
            pkGeom->GetModelData()->GetColors(),
            pkGeom->GetModelData()->GetTextures(),
            pkGeom->GetModelData()->GetTextureSets(),
            pkGeom->GetModelData()->GetNormalBinormalTangentMethod());
        return vertices;
    }
    return pkVerts;
}
