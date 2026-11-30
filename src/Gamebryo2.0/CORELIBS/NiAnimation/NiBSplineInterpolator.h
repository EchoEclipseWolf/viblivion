// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineInterpolator.h).
#ifndef GAMEBRYO_NIBSPLINEINTERPOLATOR_H
#define GAMEBRYO_NIBSPLINEINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineBasisData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

// Type location src: OR PDB.
// CLASS NiBSplineInterpolator. Name src: EXE
class NiBSplineInterpolator : public NiInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineBasisData* GetBasisData() const { return m_spBasisData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineData* GetData() const { return m_spData; }
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED140 XB1.2.1 0x82696310 PC1.2 0x009879D0 PC1.1 0x007DEEA0 PC1.0 0x007DEE00 XB1.0 ?.
    NiBSplineInterpolator(NiBSplineData* pkData = 0,
        NiBSplineBasisData* pkBasisData = 0);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ED1A0 XB1.2.1 0x826963B8 PC1.2 0x00987A30 PC1.1 0x007DEF00 PC1.0 0x007DEE60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED420 XB1.2.1 0x82696508 PC1.2 0x00987C90 PC1.1 0x007DF1A0 PC1.0 0x007DF100 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED330 XB1.2.1 0x82696170 PC1.2 0x00987BC0 PC1.1 0x007DF0B0 PC1.0 0x007DF010 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED500 XB1.2.1 0x826965A0 PC1.2 0x00987D70 PC1.1 0x007DF280 PC1.0 0x007DF1E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED370 XB1.2.1 0x82696200 PC1.2 0x00987C00 PC1.1 0x007DF0F0 PC1.0 0x007DF050 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkOther);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006ED580 XB1.2.1 0x82696640 PC1.2 0x00987DF0 PC1.1 0x007DF2F0 PC1.0 0x007DF250 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED090 XB1.2.1 0x82695FD8 PC1.2 0x00987910 PC1.1 0x007DEDD0 PC1.0 0x007DED50 XB1.0 ?.
    virtual void GetActiveTimeRange(float& fBeginTime, float& fEndTime) const;
    virtual UInt16 GetChannelCount() const = 0;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006ED260 XB1.2.1 0x826960D0 PC1.2 0x00987AF0 PC1.1 0x007DEFB0 PC1.0 0x007DEF10 XB1.0 ?.
    virtual UInt32 GetControlPointCount(UInt16 usChannel) const;
    virtual UInt32 GetDimension(UInt16 channel) const = 0;
    virtual UInt32 GetDegree(UInt16 channel) const = 0;
    virtual bool GetChannelPosed(UInt16 channel) const = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool UsesCompressedControlPoints() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED0E0 XB1.2.1 0x82696028 PC1.2 0x00987970 PC1.1 0x007DEE30 PC1.0 0x007DEDA0 XB1.0 ?.
    virtual UInt32 GetAllocatedSize(UInt16 usChannel) const;
    virtual UInt32 GetControlHandle(UInt16 channel) const = 0;
    virtual void SetControlHandle(UInt32 handle, UInt16 channel) = 0;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED1B0 XB1.2.1 0x826963C8 PC1.2 0x00987A40 PC1.1 0x007DEF10 PC1.0 0x007DEE70 XB1.0 ?.
    virtual ~NiBSplineInterpolator();

protected:
    float m_fStartTime;                         // 0C. Name src: Gamebryo 1.2.2.6
    float m_fEndTime;                           // 10. Name src: Gamebryo 1.2.2.6
    NiPointer<NiBSplineData> m_spData;          // 14. Name src: Gamebryo 1.2.2.6
    NiPointer<NiBSplineBasisData> m_spBasisData;// 18. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006ED2B0 XB1.2.1 0x826964A8 PC1.2 0x00987B40 PC1.1 0x007DF000 PC1.0 0x007DEF60 XB1.0 ?.
    void CopyMembers(NiBSplineInterpolator* dest,
        NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 0x00987960 PC1.1 0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(float fStartTime, float fEndTime);
public:
    enum
    {
        MAXIMUM_DIMENSIONALITY = 4,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetData(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTimeRange(float fStart, float fEnd);
};

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineInterpolator::SetData(NiBSplineData* pkData, 
    NiBSplineBasisData* pkBasisData)
{
    m_spData = pkData; 
    m_spBasisData = pkBasisData;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBSplineInterpolator::SetTimeRange(float fStart, float fEnd)
{
    m_fStartTime = fStart;
    m_fEndTime = fEnd;
}

#endif
