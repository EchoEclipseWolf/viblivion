// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h).
#ifndef NIPROCESSOR_H
#define NIPROCESSOR_H


class NiTransform;
class NiMatrix3;

// Type location src: OR PDB.
// CLASS NiProcessorSpecificCode. Name src: Gamebryo 2.3.0.1
class NiProcessorSpecificCode
{
public:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717440 XB1.2.1 ? PC1.2 0x008E2D70 PC1.1 0x0072A770 PC1.0 0x0072AA00 XB1.0 ?.
    static void OptimizeMainEngineForProcessor();

    typedef enum
    {
        NI_UNSUPPORTED,
        NI_PENTIUM,
        NI_PENTIUM_MMX,
        NI_PENTIUM_PRO,
        NI_PENTIUM_II,
        NI_PENTIUM_III,
        NI_3DNOW,
        NI_NUM_PROCESSOR_IDS
    } ProcessorID;

    // Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x007170D0 XB1.2.1 ? PC1.2 0x008E2A00 PC1.1 0x0072A420 PC1.0 0x0072A6B0 XB1.0 ?.
    static void IdentifyProcessor();
    static ProcessorID GetID(); 
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static const char* GetIdentityString();

    // transforms
    typedef void (*VectorTransformFunc) (unsigned short uiVerts,
        const float* pModel, float* pWorld, NiMatrix3* pMatrix);

    typedef void (*PointTransformFunc) (unsigned short uiVerts,
        const float* pModel, float* pWorld, const NiTransform* pXform);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717280 XB1.2.1 ? PC1.2 0x008E2BB0 PC1.1 0x0072A5B0 PC1.0 0x0072A840 XB1.0 ?.
    static void TransformPointsBasic (unsigned short uiVerts,
        const float* pModel, float* pWorld, const NiTransform* pXform);

    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00717370 XB1.2.1 ? PC1.2 0x008E2CA0 PC1.1 0x0072A6A0 PC1.0 0x0072A930 XB1.0 ?.
    static void TransformVectorsBasic (unsigned short uiVerts,
        const float* pModel, float* pWorld, NiMatrix3* pMatrix);

    // These call whichever optimized version that has been installed or the
    // above basic functions if no optimized versions have been installed.
    static void TransformPoints (unsigned short uiVerts, const float* pModel,
        float* pWorld, const NiTransform* pXform);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void TransformVectors (unsigned short uiVerts, const float* pModel,
        float* pWorld, NiMatrix3* pMatrix);

    // These default to Transform*Basic, but can be changed using the
    // following functions to replace them with optimized versions.
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716F20 XB1.2.1 ? PC1.2 0x008E2850 PC1.1 0x0072A280 PC1.0 0x0072A510 XB1.0 ?.
    static void SetVectorTransformFunction (VectorTransformFunc vtf);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00716F30 XB1.2.1 ? PC1.2 0x008E2860 PC1.1 0x0072A290 PC1.0 0x0072A520 XB1.0 ?.
    static void SetPointTransformFunction (PointTransformFunc ptf);
protected:
    static ProcessorID ms_eProcessorID;
    static bool ms_bIDSet;

    static const char* ms_ppIDStrings[NI_NUM_PROCESSOR_IDS];

    // specialized transformation functions
    static VectorTransformFunc ms_pVectorsTransform;
    static PointTransformFunc ms_pPointsTransform;
};

//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiProcessorSpecificCode::ProcessorID 
NiProcessorSpecificCode::GetID() 
{ 
    if(!ms_bIDSet) 
        IdentifyProcessor();
    return ms_eProcessorID; 
}
//---------------------------------------------------------------------------
#ifndef XENON
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline void NiProcessorSpecificCode::TransformPoints (unsigned short uiVerts,
    const float* pModel, float* pWorld, const NiTransform* pXform)
{
    (*ms_pPointsTransform)(uiVerts,pModel,pWorld,pXform);
}
#endif
//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiProcessorSpecificCode::TransformVectors (unsigned short uiVerts,
    const float* pModel, float* pWorld, NiMatrix3* pMatrix)
{
    (*ms_pVectorsTransform)(uiVerts,pModel,pWorld,pMatrix);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716F20 XB1.2.1 ? PC1.2 0x008E2850 PC1.1 0x0072A280 PC1.0 0x0072A510 XB1.0 ?.
inline void NiProcessorSpecificCode::SetVectorTransformFunction (VectorTransformFunc vtf)
{
    ms_pVectorsTransform = vtf;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00716F30 XB1.2.1 ? PC1.2 0x008E2860 PC1.1 0x0072A290 PC1.0 0x0072A520 XB1.0 ?.
inline void NiProcessorSpecificCode::SetPointTransformFunction (PointTransformFunc ptf)
{
    ms_pPointsTransform = ptf;
}

#endif // NIPROCESSOR_H
