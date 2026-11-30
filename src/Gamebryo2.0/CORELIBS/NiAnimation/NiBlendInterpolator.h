// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h).
#ifndef GAMEBRYO_NIBLENDINTERPOLATOR_H
#define GAMEBRYO_NIBLENDINTERPOLATOR_H

#include <assert.h>
#include <limits.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// Type location src: OR PDB.
// CLASS NiBlendInterpolator. Name src: EXE
class NiBlendInterpolator : public NiInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Type location src: OR PDB.
    // CLASS InterpArrayItem. Name src: Gamebryo 1.2.2.6
    struct InterpArrayItem
    {
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006CCDE0 XB1.2.1 ? PC1.2 0x00967B30 PC1.1 0x007261A0 PC1.0 0x00726400 XB1.0 ?.
        InterpArrayItem();
        InterpArrayItem& operator=(const InterpArrayItem& other);
        NiPointer<NiInterpolator> m_spInterpolator;  // Name src: Gamebryo 1.2.2.6
        float m_fWeight;  // Name src: Gamebryo 1.2.2.6
        float m_fNormalizedWeight;  // Name src: Gamebryo 1.2.2.6
        char m_cPriority;  // Name src: Gamebryo 1.2.2.6
        float m_fEaseSpinner;  // Name src: Gamebryo 1.2.2.6
        float m_fUpdateTime;  // Name src: Gamebryo 1.2.2.6

        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ClearValues()
        {
            m_spInterpolator = 0;
            m_fWeight = 0.0f;
            m_fNormalizedWeight = 0.0f;
            m_cPriority = 0;
            m_fEaseSpinner = 0.0f;
            m_fUpdateTime = INVALID_TIME;
        }
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006CD570 XB1.2.1 0x82672C20 PC1.2 0x009682C0 PC1.1 0x00726860 PC1.0 0x00726AC0 XB1.0 ?.
        void LoadBinary(NiStream& kStream);
        // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006CD680 XB1.2.1 0x82672D38 PC1.2 0x009683D0 PC1.1 0x00726960 PC1.0 0x00726BC0 XB1.0 ?.
        void SaveBinary(NiStream& kStream);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void RegisterStreamables(NiStream& kStream);
        // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006CCC50 XB1.2.1 0x82671CD8 PC1.2 0x009679A0 PC1.1 0x00726000 PC1.0 0x00726260 XB1.0 ?.
        bool IsEqual(InterpArrayItem& kDest);
    };

protected:
    // FUNCTION PC1.2.1 0x006CC4E0 XB1.2.1 0x826715C8 PC1.2 0x00967230 PC1.1 0x007258B0 PC1.0 0x00725B10 XB1.0 ?.
    NiBlendInterpolator();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006CCE40 XB1.2.1 0x82672740 PC1.2 0x00967B90 PC1.1 0x007261E0 PC1.0 0x00726440 XB1.0 ?.
    NiBlendInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetOnlyUseHighestWeight(bool value);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWeight(float weight, UInt8 index = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEaseSpinner(float easeSpinner, UInt8 index = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float time, UInt8 index = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetArraySize() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt8 GetArrayGrowBy();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetArrayGrowBy(UInt8 growBy);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWeight(UInt8 index = 0) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetNormalizedWeight(UInt8 index = 0) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetPriority(UInt8 index = 0) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetHighestPriority();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetEaseSpinner(UInt8 index = 0) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetOnlyUseHighestWeight() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetWeightThreshold() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWeightThreshold(float threshold);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetComputeNormalizedWeights() const;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetManagerControlled() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetManagerControlled(bool value);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetComputeNormalizedWeights(bool value);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CC540 XB1.2.1 0x826716F8 PC1.2 0x00967290 PC1.1 0x00725910 PC1.0 0x00725B70 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // GLOBAL PC1.2.1 0x00B242A0 XB1.2.1 0x82A50068 PC1.2 0x00B3035C PC1.1 0x00AE61E0 PC1.0 0x00AD0BD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt8 ms_ucArrayGrowBy;
public:
    // GLOBAL PC1.2.1 0x00A79EFC XB1.2.1 0x8204D77C PC1.2 0x00AA24CC PC1.1 0x00A4E66C PC1.0 0x00A3DADC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const UInt8 INVALID_INDEX;
    // GLOBAL PC1.2.1 0x00A79F00 XB1.2.1 0x8204D780 PC1.2 0x00AA24D0 PC1.1 0x00A4E670 PC1.0 0x00A3DAE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const float INVALID_TIME;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CD720 XB1.2.1 0x82672E08 PC1.2 0x00968470 PC1.1 0x00726A00 PC1.0 0x00726C60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCCC0 XB1.2.1 0x82671DA0 PC1.2 0x00967A10 PC1.1 0x00726070 PC1.0 0x007262D0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CDC10 XB1.2.1 0x82673410 PC1.2 0x00968960 PC1.1 0x00726EE0 PC1.0 0x00727140 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCD10 XB1.2.1 0x82671E40 PC1.2 0x00967A60 PC1.1 0x007260C0 PC1.0 0x00726320 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006CDDB0 XB1.2.1 0x82673638 PC1.2 0x00968B20 PC1.1 0x00727090 PC1.0 0x007272F0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCBC0 XB1.2.1 0x82671C20 PC1.2 0x00967910 PC1.1 0x00725F70 PC1.0 0x007261D0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCF50 XB1.2.1 0x826720B8 PC1.2 0x00967CA0 PC1.1 0x007262D0 PC1.0 0x00726530 XB1.0 ?.
    virtual ~NiBlendInterpolator();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCB00 XB1.2.1 0x82671AA0 PC1.2 0x00967850 PC1.1 0x00725EC0 PC1.0 0x00726120 XB1.0 ?.
    virtual void Collapse();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCB50 XB1.2.1 0x82671B50 PC1.2 0x009678A0 PC1.1 0x00725F10 PC1.0 0x00726170 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CD0F0 XB1.2.1 0x82672370 PC1.2 0x00967E40 PC1.1 0x00726440 PC1.0 0x007266A0 XB1.0 ?.
    void ComputeNormalizedWeights();
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CC550 XB1.2.1 0x82671670 PC1.2 0x009672A0 PC1.1 0x00725920 PC1.0 0x00725B80 XB1.0 ?.
    UInt8 GetHighestWeightedIndex() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0074F7F0 XB1.2.1 ? PC1.2 0x00914C70 PC1.1 0x00764A30 PC1.0 0x00764B70 XB1.0 ?.
    float GetTime(UInt8 ucIndex = 0) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiInterpolator* GetInterpolator(UInt8 ucIndex = 0) const;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CC5C0 XB1.2.1 0x82671708 PC1.2 0x00967310 PC1.1 0x00725980 PC1.0 0x00725BE0 XB1.0 ?.
    virtual UInt8 AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight,
        char cPriority = 0, float fEaseSpinner = 1.0f);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CC6E0 XB1.2.1 0x82672108 PC1.2 0x00967430 PC1.1 0x00725AA0 PC1.0 0x00725D00 XB1.0 ?.
    virtual NiPointer<NiInterpolator> RemoveInterpInfo(UInt8 ucIndex);
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const = 0;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CCFD0 XB1.2.1 0x82672910 PC1.2 0x00967D20 PC1.1 0x00726340 PC1.0 0x007265A0 XB1.0 ?.
    virtual bool ReallocateArrays();

public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkWeightsDirty();
    NiDeclareFlags(UInt8);                    // 0C
protected:
    UInt8 m_ucArraySize;                // 0D. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucInterpCount;              // 0E. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucSingleIdx;                // 0F. Name src: Gamebryo 1.2.2.6
    char m_cHighPriority;               // 10. Name src: Gamebryo 1.2.2.6
    char m_cNextHighPriority;           // 11. Name src: Gamebryo 1.2.2.6
    InterpArrayItem* m_pkInterpArray;   // 14. Name src: Gamebryo 1.2.2.6
    NiInterpolator* m_pkSingleInterpolator; // 18. Name src: Gamebryo 1.2.2.6
    float m_fWeightThreshold;           // 1C. Name src: Gamebryo 1.2.2.6
    float m_fSingleTime;                // 20. Name src: Gamebryo 1.2.2.6
    float m_fHighSumOfWeights;          // 24. Name src: Gamebryo 1.2.2.6
    float m_fNextHighSumOfWeights;      // 28. Name src: Gamebryo 1.2.2.6
    float m_fHighEaseSpinner;           // 2C. Name src: Gamebryo 1.2.2.6

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CD3D0 XB1.2.1 0x82672A78 PC1.2 0x00968120 PC1.1 0x007266F0 PC1.0 0x00726950 XB1.0 ?.
    void CopyMembers(NiBlendInterpolator* dest,
        NiCloningProcess& cloning);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSingleUpdateTime(float& time);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUpdateTimeForItem(float& time, InterpArrayItem& item);

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x006CC900 XB1.2.1 ? PC1.2 0x00967650 PC1.1 0x00725CF0 PC1.0 0x00725F50 XB1.0 ?.
    void ComputeNormalizedWeightsFor2();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInterpolator(NiInterpolator* pkInterpolator,
            unsigned char ucIndex = 0);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearWeightSums();
public:
    enum
    {
        MANAGER_CONTROLLED_MASK = 1,
        ONLY_USE_HIGHEST_WEIGHT_MASK = 2,
        COMPUTE_NORMALIZED_WEIGHTS_MASK = 4,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPriority(char cPriority, unsigned char ucIndex = 0);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetInterpolator(
    NiInterpolator* pkInterpolator, unsigned char ucIndex)
{
    assert(pkInterpolator && ucIndex < m_ucArraySize);
    assert(InterpolatorIsCorrectType(pkInterpolator));
    m_pkInterpArray[ucIndex].m_spInterpolator = pkInterpolator;
    SetComputeNormalizedWeights(true);

    if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx)
    {
        // Set the cached interpolator for a single interpolator.
        m_pkSingleInterpolator = pkInterpolator;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::ClearWeightSums()
{
    m_fHighSumOfWeights = -NI_INFINITY;
    m_fNextHighSumOfWeights = -NI_INFINITY;
    m_fHighEaseSpinner = -NI_INFINITY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiInterpolator* NiBlendInterpolator::GetInterpolator(UInt8 index) const
{
    if (m_ucInterpCount == 1 && index == m_ucSingleIdx)
        return m_pkSingleInterpolator;
    return m_pkInterpArray[index].m_spInterpolator;
}

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetPriority(char cPriority, unsigned char ucIndex)
{
    assert(ucIndex < m_ucArraySize);

    // Only set priority if it differs from the current priority.
    if (m_pkInterpArray[ucIndex].m_cPriority == cPriority)
    {
        return;
    }

    m_pkInterpArray[ucIndex].m_cPriority = cPriority;

    if (cPriority > m_cHighPriority)
    {
        m_cNextHighPriority = m_cHighPriority;
        m_cHighPriority = cPriority;
    }
    else
    {
        // Determine highest priority.
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            InterpArrayItem& kTempItem = m_pkInterpArray[uc];
            if (kTempItem.m_spInterpolator != NULL)
            {
                if (kTempItem.m_cPriority > m_cNextHighPriority)
                {
                    if (kTempItem.m_cPriority > m_cHighPriority)
                    {
                        m_cNextHighPriority = m_cHighPriority;
                        m_cHighPriority = kTempItem.m_cPriority;
                    }
                    else if (kTempItem.m_cPriority < m_cHighPriority)
                    {
                        m_cNextHighPriority = kTempItem.m_cPriority;
                    }
                }
            }
        }
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);
}

class NiControllerManager;
extern NiControllerManager* pLastViewerStringsControllerManager[2];

#endif
