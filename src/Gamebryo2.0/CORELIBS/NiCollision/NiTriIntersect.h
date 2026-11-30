// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiCollision/NiTriIntersect.h).
#ifndef GAMEBRYO_NITRIINTERSECT_H
#define GAMEBRYO_NITRIINTERSECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

// Type location src: FNV PDB.
// CLASS NiTriIntersect. Name src: OR PDB
class NiTriIntersect
{

    // *** begin Emergent internal use only ***

public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTriIntersect (NiPoint3* apkP[3], const NiPoint3& rkV0,
        NiPoint3* apkQ[3], const NiPoint3& rkV1);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Test (float fTime);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Find (float fTime, float& fIntrTime, NiPoint3& kIntrPt,
        bool bCalcNormals = false, NiPoint3* pkNormal0 = 0,
        NiPoint3* pkNormal1 = 0);

    // *** end Emergent internal use only ***

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Sort (float fR0, float fR1, float& rfMin, float& rfMax);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Sort (float fR0, float fR1, float fR2, float& rfMin, float& rfMax);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Sort (float fR0, float fR1, float fR2, float afSort[3],
        int aiIndex[3]);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestIntervals (float fPMin, float fPMax, float fQMin, float fQMax,
        float fW);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindIntervals (unsigned int uiAxis, float afPSort[3],
        int aiPIndex[3], float afQSort[3], int aiQIndex[3], float fW);

    // test any triangles
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestN ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestM ();

    // test nonparallel triangles only
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE0xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE0xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE0xF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE1xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE1xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE1xF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE2xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE2xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestE2xF2 ();

    // test parallel triangles only
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestMxF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestMxF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestMxF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestNxE0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestNxE1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool TestNxE2 ();

    // find any triangles
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindN ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindM ();

    // find nonparallel triangles only
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE0xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE0xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE0xF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE1xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE1xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE1xF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE2xF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE2xF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindE2xF2 ();

    // find parallel triangles only
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindMxF0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindMxF1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindMxF2 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindNxE0 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindNxE1 ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool FindNxE2 ();

    // locate any triangles
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void PEdgeQEdgeIntersect (const NiPoint3& rkP0, const NiPoint3& rkP1,
        const NiPoint3& rkQ0, const NiPoint3& rkQ1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void PEdgeQFaceIntersect (const NiPoint3& rkP0, const NiPoint3& rkP1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void PFaceQEdgeIntersect (const NiPoint3& rkQ0, const NiPoint3& rkQ1);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void PFaceQFaceIntersect ();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LocateIntersection ();

    // input triangles and velocities
    const NiPoint3* m_apkP[3];  // Name src: Gamebryo 1.2.2.6
    const NiPoint3& m_rkV0;  // Name src: Gamebryo 1.2.2.6
    const NiPoint3* m_apkQ[3];  // Name src: Gamebryo 1.2.2.6
    const NiPoint3& m_rkV1;  // Name src: Gamebryo 1.2.2.6

    NiPoint3 m_kD, m_kW, m_kNxM;  // Name src: Gamebryo 1.2.2.6
    float m_fNxMdNxM;  // Name src: Gamebryo 1.2.2.6

    NiPoint3 m_kE0xF0, m_kE0xF1, m_kE1xF0, m_kE1xF1;  // Name src: Gamebryo 1.2.2.6
    float m_fE0xF0dD, m_fE0xF1dD, m_fE0xF2dD;  // Name src: Gamebryo 1.2.2.6
    float m_fE1xF0dD, m_fE1xF1dD, m_fE1xF2dD;  // Name src: Gamebryo 1.2.2.6
    float m_fE2xF0dD, m_fE2xF1dD, m_fE2xF2dD;  // Name src: Gamebryo 1.2.2.6
    float m_fE0xF0dW, m_fE0xF1dW, m_fE0xF2dW;  // Name src: Gamebryo 1.2.2.6
    float m_fE1xF0dW, m_fE1xF1dW, m_fE1xF2dW;  // Name src: Gamebryo 1.2.2.6
    float m_fE2xF0dW, m_fE2xF1dW, m_fE2xF2dW;  // Name src: Gamebryo 1.2.2.6

    NiPoint3 m_kE0, m_kE1, m_kN, m_kNxE0, m_kNxE1, m_kNxE2;  // Name src: Gamebryo 1.2.2.6
    float m_fNdN, m_fNdF0, m_fNdF1, m_fNdF2, m_fNdD, m_fNdW;  // Name src: Gamebryo 1.2.2.6
    float m_fNxE0dD, m_fNxE1dD, m_fNxE2dD;  // Name src: Gamebryo 1.2.2.6
    float m_fNxE0dW, m_fNxE1dW, m_fNxE2dW;  // Name src: Gamebryo 1.2.2.6
    float m_fNxE0dF0, m_fNxE0dF1, m_fNxE0dF2;  // Name src: Gamebryo 1.2.2.6
    float m_fNxE1dF0, m_fNxE1dF1, m_fNxE1dF2;  // Name src: Gamebryo 1.2.2.6
    float m_fNxE2dF0, m_fNxE2dF1, m_fNxE2dF2;  // Name src: Gamebryo 1.2.2.6

    NiPoint3 m_kF0, m_kF1, m_kM, m_kMxF0, m_kMxF1, m_kMxF2;  // Name src: Gamebryo 1.2.2.6
    float m_fMdM, m_fMdE0, m_fMdE1, m_fMdE2, m_fMdD, m_fMdW;  // Name src: Gamebryo 1.2.2.6
    float m_fMxF0dD, m_fMxF1dD, m_fMxF2dD;  // Name src: Gamebryo 1.2.2.6
    float m_fMxF0dW, m_fMxF1dW, m_fMxF2dW;  // Name src: Gamebryo 1.2.2.6
    float m_fMxF0dE0, m_fMxF0dE1, m_fMxF0dE2;  // Name src: Gamebryo 1.2.2.6
    float m_fMxF1dE0, m_fMxF1dE1, m_fMxF1dE2;  // Name src: Gamebryo 1.2.2.6
    float m_fMxF2dE0, m_fMxF2dE1, m_fMxF2dE2;  // Name src: Gamebryo 1.2.2.6

    // potential separating axes
    enum
    {
        AXIS_NONE  = 0x00000000,
        AXIS_N     = 0x00000001,
        AXIS_M     = 0x00000002,
        AXIS_E0xF0 = 0x00000004,
        AXIS_E0xF1 = 0x00000008,
        AXIS_E0xF2 = 0x00000010,
        AXIS_E1xF0 = 0x00000020,
        AXIS_E1xF1 = 0x00000040,
        AXIS_E1xF2 = 0x00000080,
        AXIS_E2xF0 = 0x00000100,
        AXIS_E2xF1 = 0x00000200,
        AXIS_E2xF2 = 0x00000400,
        AXIS_NxE0  = 0x00000800,
        AXIS_NxE1  = 0x00001000,
        AXIS_NxE2  = 0x00002000,
        AXIS_MxF0  = 0x00004000,
        AXIS_MxF1  = 0x00008000,
        AXIS_MxF2  = 0x00010000
    };

    // for finding intersection points
    unsigned int m_uiAxis;  // Name src: Gamebryo 1.2.2.6
    float m_afPSort[3], m_afQSort[3];  // Name src: Gamebryo 1.2.2.6
    int m_aiPIndex[3], m_aiQIndex[3];  // Name src: Gamebryo 1.2.2.6

    float m_fTime, m_fIntrTime;  // Name src: Gamebryo 1.2.2.6
    NiPoint3 m_kIntrPt;  // Name src: Gamebryo 1.2.2.6

    static float ms_fEpsilon;
};

#endif
