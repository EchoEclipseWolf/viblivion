// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSPSysArrayEmitter.h).
#ifndef BSSHARED_BSPSYSARRAYEMITTER_H
#define BSSHARED_BSPSYSARRAYEMITTER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysVolumeEmitter.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"

// Type location src: OR PDB.
// CLASS PArrayPoint. Name src: EXE
class PArrayPoint : public NiExtraData
{
public:
    NiDeclareRTTI;
};

class NiStream;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

class NiObject;

// Type location src: OR PDB.
// CLASS BSPSysArrayEmitter. Name src: EXE
class BSPSysArrayEmitter : public NiPSysVolumeEmitter
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum PARTICLEARRAYTYPE
    {
        PAT_VERTICES = 0,
        PAT_SPECIFICOBJS = 1,
        PAT_NODES = 2,
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FE9F0 XB1.2.1 0x825AAF08 PC1.2 0x007B7790 PC1.1 0x0079FFC0 PC1.0 0x007A0190 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FE7D0 XB1.2.1 0x825AAD10 PC1.2 0x007B7570 PC1.1 0x0079FE30 PC1.0 0x007A0000 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEB80 XB1.2.1 0x825AB288 PC1.2 0x007B7920 PC1.1 0x007A0160 PC1.0 0x007A0330 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE310 XB1.2.1 0x825AA8C0 PC1.2 0x007B6FA0 PC1.1 0x0079FA00 PC1.0 0x0079FBD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0074D200 XB1.2.1 0x82647B08 PC1.2 F0x009126E0 PC1.1 0x00762340 PC1.0 F0x007621B0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0074CF40 XB1.2.1 0x82647B10 PC1.2 F0x00912080 PC1.1 0x00762350 PC1.0 0x00761E10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE320 XB1.2.1 0x825AA8C8 PC1.2 0x007B6FB0 PC1.1 0x0079FA10 PC1.0 0x0079FBE0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE330 XB1.2.1 0x825AA8D0 PC1.2 0x007B6FC0 PC1.1 0x0079FA20 PC1.0 0x0079FBF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEB60 XB1.2.1 0x825AB278 PC1.2 0x007B7900 PC1.1 0x007A0140 PC1.0 0x007A0310 XB1.0 ?.
    virtual void ComputeVolumeInitialPositionAndVelocity(NiTransform& arEmitterToPSys, NiPoint3& arPosition, NiPoint3& arVelocity);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEEB0 XB1.2.1 0x825AB4E0 PC1.2 0x007B7C50 PC1.1 0x007A0440 PC1.0 0x007A0610 XB1.0 ?.
    virtual void SetEmitterObj(NiAVObject* apEmitter);
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEEC0 XB1.2.1 0x825AB4E8 PC1.2 0x007B7C60 PC1.1 0x007A0450 PC1.0 0x007A0620 XB1.0 ?.
    virtual void PostLinkObject(NiStream& arStream);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE8B0 XB1.2.1 0x825AAD88 PC1.2 0x007B7650 PC1.1 0x0079FE90 PC1.0 0x007A0060 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& arCloneData);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEC00 XB1.2.1 0x825AAF88 PC1.2 0x007B79A0 PC1.1 0x007A01D0 PC1.0 0x007A03A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

protected:
    // Picks a random object from the list and a point on it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEA60 XB1.2.1 0x825AB110 PC1.2 0x007B7800 PC1.1 0x007A0020 PC1.0 0x007A01F0 XB1.0 ?.
    void GetAPoint(NiPoint3& arPos, NiPoint3& arVel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE3C0 XB1.2.1 0x825AA990 PC1.2 0x007B7050 PC1.1 0x0079FAB0 PC1.0 0x0079FC80 XB1.0 ?.
    void GetPointFromObject(NiAVObject* pObject, NiPoint3& arPos, NiPoint3& arVel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE5A0 XB1.2.1 0x825AAB48 PC1.2 0x007B7230 PC1.1 0x0079FC60 PC1.0 0x0079FE30 XB1.0 ?.
    void GetPointFromGeometry(NiAVObject* pObject, NiPoint3& arPos, NiPoint3& arVel);

    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE860 XB1.2.1 0x825AAD20 PC1.2 0x007B7600 PC1.1 0x0079FE40 PC1.0 0x007A0010 XB1.0 ?.
    void CopyMembers(BSPSysArrayEmitter* apDest, NiCloningProcess& arCloneData);

    // Viewer line of the array type.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE340 XB1.2.1 0x825AA8D8 PC1.2 0x007B6FD0 PC1.1 0x0079FA30 PC1.0 0x0079FC00 XB1.0 ?.
    char* GetViewerString(const char* apPrefix, BSPSysArrayEmitter::PARTICLEARRAYTYPE aeType);

public:
    // Rebuilds the list of objects particles can spawn from.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FEE40 XB1.2.1 0x825AB440 PC1.2 0x007B7BE0 PC1.1 0x007A03E0 PC1.0 0x007A05B0 XB1.0 ?.
    void SetupArray();
protected:
    // Adds an object (and its children) that matches the array type to the list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FED30 XB1.2.1 0x825AB300 PC1.2 0x007B7AD0 PC1.1 0x007A02F0 PC1.0 0x007A04C0 XB1.0 ?.
    void SetObjectPointers(NiAVObject* pObject);

    // FUNCTION PC1.2.1 0x006FE760 XB1.2.1 ? PC1.2 0x007B7500 PC1.1 0x0079FDD0 PC1.0 0x0079FFA0 XB1.0 ?.
    BSPSysArrayEmitter();

    PARTICLEARRAYTYPE eType;     // 54. Name src: OR PDB
    NiTArray<NiPointer<NiAVObject> > aObjects; // 58. Name src: OR PDB
};

#endif
