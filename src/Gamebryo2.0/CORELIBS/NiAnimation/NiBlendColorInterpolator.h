// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.h).
#ifndef GAMEBRYO_NIBLENDCOLORINTERPOLATOR_H
#define GAMEBRYO_NIBLENDCOLORINTERPOLATOR_H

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
// CLASS NiBlendColorInterpolator. Name src: EXE
class NiBlendColorInterpolator : public NiBlendInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAE90 XB1.2.1 0x82693CA8 PC1.2 0x00985D10 PC1.1 0x0078AB80 PC1.0 0x0078AE00 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82693C18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiBlendColorInterpolator()
        : m_kColorValue(INVALID_COLORA), m_bValidValue(false) {}
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAE20 XB1.2.1 0x82693BA0 PC1.2 0x00985CA0 PC1.1 0x0078AB10 PC1.0 0x0078AD90 XB1.0 ?.
    NiBlendColorInterpolator(bool bManagerControlled,
        float fWeightThreshold, UInt8 ucArraySize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EAE70 XB1.2.1 0x82693D38 PC1.2 0x00985CF0 PC1.1 0x0078AB60 PC1.0 0x0078ADE0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB290 XB1.2.1 0x82693D98 PC1.2 0x00986110 PC1.1 0x0078AF30 PC1.0 0x0078B1B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB360 XB1.2.1 0x82694260 PC1.2 0x009861E0 PC1.1 0x0078AFF0 PC1.0 0x0078B270 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAF30 XB1.2.1 0x82693CF0 PC1.2 0x00985DB0 PC1.1 0x0078AC10 PC1.0 0x0078AE90 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006EB3D0 XB1.2.1 0x826943A8 PC1.2 0x00986250 PC1.1 0x0078B060 PC1.0 0x0078B2E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB230 XB1.2.1 0x826941E0 PC1.2 0x009860B0 PC1.1 0x0078AED0 PC1.0 0x0078B150 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EB3A0 XB1.2.1 0x82694300 PC1.2 0x00986220 PC1.1 0x0078B030 PC1.0 0x0078B2B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAE80 XB1.2.1 0x82693C90 PC1.2 0x00985D00 PC1.1 0x0078AB70 PC1.0 0x0078ADF0 XB1.0 ?.
    virtual bool InterpolatorIsCorrectType(
        NiInterpolator* pkInterpolator) const;
public:
    // FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
    virtual ~NiBlendColorInterpolator();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    NiColorA m_kColorValue;             // 30. Name src: Gamebryo 1.2.2.6
    bool m_bValidValue;                // 40. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBlendColorInterpolator* dest, NiCloningProcess& cloning);

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EAF50 XB1.2.1 0x82693E18 PC1.2 0x00985DD0 PC1.1 0x0078AC30 PC1.0 0x0078AEB0 XB1.0 ?.
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EB000 XB1.2.1 0x82693F20 PC1.2 0x00985E80 PC1.1 0x0078ACE0 PC1.0 0x0078AF60 XB1.0 ?.
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsColorAValueSupported() const;
};

#endif
