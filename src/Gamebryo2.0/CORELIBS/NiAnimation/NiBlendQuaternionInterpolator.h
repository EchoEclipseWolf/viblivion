// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendQuaternionInterpolator.h).
#ifndef GAMEBRYO_NIBLENDQUATERNIONINTERPOLATOR_H
#define GAMEBRYO_NIBLENDQUATERNIONINTERPOLATOR_H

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
// CLASS NiBlendQuaternionInterpolator. Name src: EXE
class NiBlendQuaternionInterpolator : public NiBlendInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA230 XB1.2.1 0x82692CD8 PC1.2 0x009850C0 PC1.1 0x00789F80 PC1.0 0x0078A200 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82692C50 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiBlendQuaternionInterpolator()
        : m_kQuaternionValue(INVALID_QUATERNION) {}
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EA210 XB1.2.1 0x82692DB0 PC1.2 0x009850A0 PC1.1 0x00789F60 PC1.0 0x0078A1E0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA700 XB1.2.1 0x82692DC0 PC1.2 0x00985570 PC1.1 0x0078A420 PC1.0 0x0078A6A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA2B0 XB1.2.1 0x82692D20 PC1.2 0x00985140 PC1.1 0x0078A000 PC1.0 0x0078A280 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA2D0 XB1.2.1 0x82692D68 PC1.2 0x00985160 PC1.1 0x0078A020 PC1.0 0x0078A2A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EA7C0 XB1.2.1 0x826933B0 PC1.2 0x00985630 PC1.1 0x0078A4E0 PC1.0 0x0078A760 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA6A0 XB1.2.1 0x82693330 PC1.2 0x00985510 PC1.1 0x0078A3C0 PC1.0 0x0078A640 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuaternion& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA2F0 XB1.2.1 0x82692E38 PC1.2 0x00985180 PC1.1 0x0078A040 PC1.0 0x0078A2C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA220 XB1.2.1 0x82692CC0 PC1.2 0x009850B0 PC1.1 0x00789F70 PC1.0 0x0078A1F0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
    virtual ~NiBlendQuaternionInterpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    NiQuaternion m_kQuaternionValue;    // 30. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendQuaternionInterpolator* dest, NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA340 XB1.2.1 0x82692ED8 PC1.2 0x009851B0 PC1.1 0x0078A070 PC1.0 0x0078A2F0 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget,
        NiQuaternion& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EA430 XB1.2.1 0x82693038 PC1.2 0x009852A0 PC1.1 0x0078A160 PC1.0 0x0078A3E0 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget,
        NiQuaternion& kValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsQuaternionValueSupported() const;
};

#endif
