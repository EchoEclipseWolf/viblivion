// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBSplineData.h).
#ifndef GAMEBRYO_NIBSPLINEDATA_H
#define GAMEBRYO_NIBSPLINEDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include <stddef.h>

class NiBSplineBasisData;

// Type location src: OR PDB.
// CLASS NiBSplineData. Name src: EXE
class NiBSplineData : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E71E0 XB1.2.1 0x826902C8 PC1.2 0x00983190 PC1.1 0x00787000 PC1.0 0x00787280 XB1.0 ?.
    static NiObject* CreateObject();
    typedef UInt32 Handle;
    enum { INVALID_HANDLE = 0xFFFF };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBSplineData();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E71D0 XB1.2.1 0x826908D0 PC1.2 0x00983180 PC1.1 0x00786FC0 PC1.0 0x00787240 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x006E7640 XB1.2.1 0x82690DB8 PC1.2 0x009835D0 PC1.1 0x00787410 PC1.0 0x00787690 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7740 XB1.2.1 0x82690EF0 PC1.2 0x009836D0 PC1.1 0x007874F0 PC1.0 0x00787770 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006E7280 XB1.2.1 0x82690340 PC1.2 0x00983210 PC1.1 0x00787080 PC1.0 0x00787300 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006E7800 XB1.2.1 0x82690FC8 PC1.2 0x00983790 PC1.1 0x007875B0 PC1.0 0x00787830 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00786FD0 PC1.0 0x00787250 XB1.0 ?.
    virtual ~NiBSplineData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Handle InsertControlPoints(const float* pafControlPoints, UInt32 uiCount,
        UInt32 uiDimension);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetControlPoint(Handle kHandle, UInt32 uiIndex,
        UInt32 uiDimension) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const SInt16* GetCompactControlPoint(Handle kHandle, UInt32 uiIndex,
        UInt32 uiDimension) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+unsigned int j;{; -;unsigned int j; +}; +float).
    // FUNCTION PC1.2.1 0x006E72F0 XB1.2.1 0x82690950 PC1.2 0x00983280 PC1.1 0x007870D0 PC1.0 0x00787350 XB1.0 ?.
    void GetValueDegree3(float fTime, float* afPos, UInt32 uiDimension,
        NiBSplineBasisData* pkBasisData, Handle kControlPointHandle) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006E7470 XB1.2.1 0x82690B40 PC1.2 0x00983400 PC1.1 0x00787250 PC1.0 0x007874D0 XB1.0 ?.
    void GetCompactedValueDegree3(float fTime, float* afPos,
        UInt32 uiDimension, NiBSplineBasisData* pkBasisData,
        Handle kControlPointHandle, float fOffset, float fHalfRange) const;

protected:
    float* m_pafControlPoints;             // 08. Name src: Gamebryo 1.2.2.6
    SInt16* m_pasCompactControlPoints;     // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiControlPointCount;          // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCompactControlPointCount;   // 14. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

// Type location src: inferred.
struct NiBSplineDataLayoutCheck
{
};

#endif
