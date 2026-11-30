// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h).
#ifndef GAMEBRYO_NIPARTICLESDATA_H
#define GAMEBRYO_NIPARTICLESDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiQuaternion;

class NiPoint3;

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiParticlesData. Name src: EXE
class NiParticlesData : public NiGeometryData
{
    friend class BSParentVelocityModifier;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiQuaternion* GetRotations();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiQuaternion* GetRotations() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EF50 XB1.2.1 0x82632E10 PC1.2 0x00907F90 PC1.1 0x007DC7A0 PC1.0 0x007DC730 XB1.0 ?.
    void ReplaceRotations(NiQuaternion* pkRotations);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073EF10 XB1.2.1 0x82632D90 PC1.2 0x00907F50 PC1.1 0x007DC760 PC1.0 0x007DC6F0 XB1.0 ?.
    void ReplaceRadii(float* pfRadii);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073EF30 XB1.2.1 0x82632DD0 PC1.2 0x00907F70 PC1.1 0x007DC780 PC1.0 0x007DC710 XB1.0 ?.
    void ReplaceSizes(float* pfSizes);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073EF70 XB1.2.1 0x82632E50 PC1.2 0x00907FB0 PC1.1 0x007DC7C0 PC1.0 0x007DC750 XB1.0 ?.
    void ReplaceRotationAngles(float* pfRotationAngles);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x0073EF90 XB1.2.1 0x82632E90 PC1.2 0x00907FD0 PC1.1 0x007DC7E0 PC1.0 0x007DC770 XB1.0 ?.
    void ReplaceRotationAxes(NiPoint3* pkRotationAxes);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073F0D0 XB1.2.1 0x826331A8 PC1.2 0x00908110 PC1.1 0x007DC920 PC1.0 0x007DC8B0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073F170 XB1.2.1 0x826331F0 PC1.2 0x009081B0 PC1.1 0x007DC9B0 PC1.0 0x007DC940 XB1.0 ?.
    static NiObject* CreateOldRotatingParticlesObject();
    // FUNCTION PC1.2.1 0x0073EE80 XB1.2.1 0x82633138 PC1.2 0x00907EC0 PC1.1 0x007DC6D0 PC1.0 0x007DC660 XB1.0 ?.
    NiParticlesData();
    // FUNCTION PC1.2.1 0x0073EEC0 XB1.2.1 0x82632D28 PC1.2 0x00907F00 PC1.1 0x007DC710 PC1.0 0x007DC6A0 XB1.0 ?.
    virtual ~NiParticlesData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073EE40 XB1.2.1 0x82633070 PC1.2 0x00907E80 PC1.1 0x007DC6C0 PC1.0 0x007DC650 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0073F460 XB1.2.1 0x826334F0 PC1.2 0x009084A0 PC1.1 0x007DCC60 PC1.0 0x007DCBF0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0073F950 XB1.2.1 0x82633B10 PC1.2 0x00908990 PC1.1 0x007DD0F0 PC1.0 0x007DD080 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073F270 XB1.2.1 0x82633230 PC1.2 0x009082B0 PC1.1 0x007DCA70 PC1.0 0x007DCA00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0073FB80 XB1.2.1 0x82633DC8 PC1.2 0x00908BC0 PC1.1 0x007DD300 PC1.0 0x007DD290 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EE50 XB1.2.1 0x82633080 PC1.2 0x00907E90 PC1.1 0x007ACF00 PC1.0 0x007ACFB0 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16 usActive);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073EE70 XB1.2.1 0x826330A8 PC1.2 0x00907EB0 PC1.1 0x007ACF20 PC1.0 0x007ACFD0 XB1.0 ?.
    virtual UInt16 GetActiveVertexCount() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void CalculateNormals()
    {
    }
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0073EFB0 XB1.2.1 0x82632ED0 PC1.2 0x00907FF0 PC1.1 0x007DC800 PC1.0 0x007DC790 XB1.0 ?.
    virtual void RemoveParticle(UInt16 usParticle);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetNumParticles() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetMaxParticles() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetRadii();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetRadii() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetSizes();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float* GetSizes() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float* GetRotationAngles();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetRotationAxes();

    bool m_bIsOldRotatingParticlesObject; // 40. Name src: Gamebryo 1.2.2.6
protected:
    float* m_pfRadii;                   // 44. Name src: Gamebryo 1.2.2.6
    UInt16 m_usActive;             // 48. Name src: Gamebryo 1.2.2.6
    float* m_pfSizes;                   // 4C. Name src: Gamebryo 1.2.2.6
    NiQuaternion* m_pkRotations;        // 50. Name src: Gamebryo 1.2.2.6
    float* m_pfRotationAngles;          // 54. Name src: Gamebryo 2.3.0.1
    NiPoint3* m_pkRotationAxes;         // 58. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRadiiData(float* pfRadii);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSizesData(float* pfSizes);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotationsData(NiQuaternion* pkRotations);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotationAnglesData(float* pfRotationAngles);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotationAxesData(NiPoint3* pkRotationAxes);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticlesData::SetRotationAnglesData(float* pfRotationAngles)
{
    m_pfRotationAngles = pfRotationAngles;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticlesData::SetRotationAxesData(NiPoint3* pkRotationAxes)
{
    m_pkRotationAxes = pkRotationAxes;
}

#endif
