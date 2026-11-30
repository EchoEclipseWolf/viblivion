// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.h).
#ifndef GAMEBRYO_NIBLENDPOINT3INTERPOLATOR_H
#define GAMEBRYO_NIBLENDPOINT3INTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

class NiStream;

class NiCloningProcess;

class NiObject;

class NiObjectNET;

class NiInterpolator;

// Type location src: OR PDB.
// CLASS NiBlendPoint3Interpolator. Name src: EXE
class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA8C0 XB1.2.1 ? PC1.2 0x00985730 PC1.1 0x0078A5E0 PC1.0 0x0078A860 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826934C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiBlendPoint3Interpolator()
        : m_kPoint3Value(INVALID_POINT3), m_bValidValue(false) {}
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA850 XB1.2.1 0x82693458 PC1.2 0x009856C0 PC1.1 0x0078A570 PC1.0 0x0078A7F0 XB1.0 ?.
    NiBlendPoint3Interpolator(bool bManagerControlled, float fWeightThreshold,
        UInt8 ucArraySize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EA8A0 XB1.2.1 0x826935C0 PC1.2 0x00985710 PC1.1 0x0078A5C0 PC1.0 0x0078A840 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAC40 XB1.2.1 0x826935D0 PC1.2 0x00985AC0 PC1.1 0x0078A940 PC1.0 0x0078ABC0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}).
    // FUNCTION PC1.2.1 0x006EAD00 XB1.2.1 0x826939D0 PC1.2 0x00985B80 PC1.1 0x0078A9F0 PC1.0 0x0078AC70 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA950 XB1.2.1 0x82693578 PC1.2 0x009857D0 PC1.1 0x0078A670 PC1.0 0x0078A8F0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EAD90 XB1.2.1 0x82693AF8 PC1.2 0x00985C10 PC1.1 0x0078AA80 PC1.0 0x0078AD00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EABE0 XB1.2.1 0x82693950 PC1.2 0x00985A60 PC1.1 0x0078A8E0 PC1.0 0x0078AB60 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAD60 XB1.2.1 0x82693A60 PC1.2 0x00985BE0 PC1.1 0x0078AA50 PC1.0 0x0078ACD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA8B0 XB1.2.1 ? PC1.2 0x00985720 PC1.1 0x0078A5D0 PC1.0 0x0078A850 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
    virtual ~NiBlendPoint3Interpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);

protected:
    NiPoint3 m_kPoint3Value;            // 30. Name src: Gamebryo 1.2.2.6
    bool m_bValidValue;                // 3C. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendPoint3Interpolator* dest, NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA970 XB1.2.1 0x82693648 PC1.2 0x009857F0 PC1.1 0x0078A690 PC1.0 0x0078A910 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAA10 XB1.2.1 0x82693738 PC1.2 0x00985890 PC1.1 0x0078A730 PC1.0 0x0078A9B0 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsPoint3ValueSupported() const;
};

#endif
