// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiOBBox.h).
#ifndef GAMEBRYO_NIOBBOX_H
#define GAMEBRYO_NIOBBOX_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"

class NiOBBRoot;

// Type location src: OR PDB.
// CLASS NiOBBox. Name src: Gamebryo 1.2.2.6
class NiOBBox
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3& GetCenter() { return m_center; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiOBBRoot* GetRoot() const { return m_pRoot; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetWorldCenter() const { return m_wCenter; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiOBBox(NiOBBRoot* root = 0) : m_pRoot(root) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097AEC0 XB1.2.1 0x828A56E0 PC1.2 0x006DC1F0 PC1.1 0x006C0250 PC1.0 0x006C00D0 XB1.0 ?.
    void Transform(const NiTransform& xform);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097AFC0 XB1.2.1 0x828A5840 PC1.2 0x006DC2F0 PC1.1 0x006C0350 PC1.0 0x006C01D0 XB1.0 ?.
    int TestIntersection(const NiOBBox& box) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009803B0 XB1.2.1 0x828A8B98 PC1.2 0x006E16E0 PC1.1 0x006C4260 PC1.0 0x006C40E0 XB1.0 ?.
    int TestIntersection(const NiPoint3& origin,
        const NiPoint3& direction);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0097CBE0 XB1.2.1 ? PC1.2 0x006DDF10 PC1.1 0x006C13B0 PC1.0 0x006C1230 XB1.0 ?.
    int FindIntersection(const NiOBBox& box, float& t, NiPoint3& p) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+{; +}).
    // FUNCTION PC1.2.1 0x00980240 XB1.2.1 0x828A8A40 PC1.2 0x006E1570 PC1.1 0x006C4120 PC1.0 0x006C3FA0 XB1.0 ?.
    void ComputeNormal(const NiPoint3& p, NiPoint3& normal) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int FindIntersection(const NiPoint3& origin, const NiPoint3& dir,
        float& t, NiPoint3& normal) const;

protected:
    NiPoint3 m_center;                 // 00. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_basis[3];              // 0C. Name src: Gamebryo 1.2.2.6
    float m_extent[3];                // 30. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_wCenter;            // 3C. Name src: Gamebryo 1.2.2.6
    NiPoint3 m_wBasis[3];         // 48. Name src: Gamebryo 1.2.2.6
    float m_wExtent[3];           // 6C. Name src: Gamebryo 1.2.2.6
    NiOBBRoot* m_pRoot;                // 78. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetBasis ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetExtent ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetWorldBasis () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetWorldExtent () const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRoot (NiOBBRoot* pRoot);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3* NiOBBox::GetBasis ()
{
    return m_basis;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiOBBox::GetExtent ()
{
    return m_extent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3* NiOBBox::GetWorldBasis () const
{
    return m_wBasis;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const float* NiOBBox::GetWorldExtent () const
{
    return m_wExtent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiOBBox::SetRoot (NiOBBRoot* pRoot)
{
    m_pRoot = pRoot;
}

#endif
