// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkNiTriStripsShape.h).
#ifndef BSHAVOK_BHKNITRISTRIPSSHAPE_H
#define BSHAVOK_BHKNITRISTRIPSSHAPE_H

#include "BSHavok/bhkShapeCollection.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/hkShape.h>
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/hkNiTriStripsShape.h"

// CLASS bhkNiTriStripsShape. Name src: EXE
class hkNiTriStripsShape;

class hkNiTriStripsData;

class hkNiTriStripsShapeCinfo;
// Type location src: OR PDB.
class bhkNiTriStripsShape : public bhkShapeCollection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetNumSubparts();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsData& GetSubpartAt(int aiAt);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkNiTriStripsData& GetSubpart(UInt32 aiKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddSubpart(const hkNiTriStripsData& arPart);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkNiTriStripsShape* Getbhk(const hkShape* apShape) { return (bhkNiTriStripsShape*)const_cast<hkShape*>(apShape)->getUserData(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsShape* operator*() { return this ? (hkNiTriStripsShape*)phkObject : 0; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BDBE0 XB1.2.1 ? PC1.2 F0x00716B10 PC1.1 F0x00557650 PC1.0 F0x00557CA0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x30; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C6200 XB1.2.1 0x827D9AC8 PC1.2 0x0071E4E0 PC1.1 0x00797150 PC1.0 0x00797320 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C62B0 XB1.2.1 0x827D9BE8 PC1.2 0x0071E590 PC1.1 0x007971C0 PC1.0 0x00797390 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6560 XB1.2.1 0x827D9E58 PC1.2 0x0071E840 PC1.1 0x00797420 PC1.0 0x007975F0 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6450 XB1.2.1 0x827D9D20 PC1.2 0x0071E730 PC1.1 0x00797330 PC1.0 0x00797500 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C64A0 XB1.2.1 0x827D9D90 PC1.2 0x0071E780 PC1.1 0x00797380 PC1.0 0x00797550 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6CE0 XB1.2.1 0x827DAFD0 PC1.2 0x0071EFC0 PC1.1 0x00797B90 PC1.0 0x00797D70 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetCinfo(hkNiTriStripsShapeCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkNiTriStripsShapeCinfo* QCinfoPtr() { bool bCreated; return (hkNiTriStripsShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C7F50 XB1.2.1 0x827DBAB0 PC1.2 0x00720230 PC1.1 0x00798DB0 PC1.0 0x00798F90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C65D0 XB1.2.1 0x827D9F20 PC1.2 0x0071E8B0 PC1.1 0x007974B0 PC1.0 0x00797690 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6630 XB1.2.1 0x827D9FD8 PC1.2 0x0071E910 PC1.1 0x00797510 PC1.0 0x007976F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5430 XB1.2.1 0x827D9AC0 PC1.2 0x0071D710 PC1.1 0x007963B0 PC1.0 0x00797640 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C7C20 XB1.2.1 0x827DB7A0 PC1.2 0x0071FF00 PC1.1 0x00798AB0 PC1.0 0x00798C90 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkNiTriStripsShape() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6360 XB1.2.1 0x827D9C60 PC1.2 0x0071E640 PC1.1 0x00797250 PC1.0 0x00797420 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008C6240 XB1.2.1 0x827D9B00 PC1.2 0x0071E520 PC1.1 0x00797160 PC1.0 0x00797330 XB1.0 ?.
    virtual ~bhkNiTriStripsShape();
    // Material of a triangle by shape key, or of the whole shape for key -1.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6820 XB1.2.1 0x827DA220 PC1.2 0x0071EB00 PC1.1 0x00797710 PC1.0 0x007978F0 XB1.0 ?.
    virtual MATERIAL_TYPE QSubMaterial(UInt32 aiKey);

    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C7160 XB1.2.1 0x827DA860 PC1.2 0x0071F440 PC1.1 0x00797FF0 PC1.0 0x007981D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Loads the shape, reading the hkMeshShapeCinfo of streams before version 2.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C74F0 XB1.2.1 0x827DB0B0 PC1.2 0x0071F7D0 PC1.1 0x007983A0 PC1.0 0x00798580 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C7D60 XB1.2.1 0x827DB898 PC1.2 0x00720040 PC1.1 0x00798BE0 PC1.0 0x00798DC0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6680 XB1.2.1 0x827DA070 PC1.2 0x0071E960 PC1.1 0x00797560 PC1.0 0x00797740 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);

    // Scale of the wrapped Havok shape, 1 without one.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C6210 XB1.2.1 ? PC1.2 0x0071E4F0 PC1.1 - PC1.0 - XB1.0 ?.
    float GetScale();

    // GLOBAL PC1.2.1 0x00BA812C XB1.2.1 ? PC1.2 0x00B9CB2C PC1.1 0x00B65758 PC1.0 0x00B4BAE0 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
protected:
    // GLOBAL PC1.2.1 0x00BA8138 XB1.2.1 0x82AEC624 PC1.2 0x00B9CB38 PC1.1 0x00B65764 PC1.0 0x00B4BAEC XB1.0 ?. Name src: OR PDB
    static NiPointer<NiObject> EmptySubpart;
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C6210 XB1.2.1 ? PC1.2 0x0071E4F0 PC1.1 - PC1.0 - XB1.0 ?.
inline float bhkNiTriStripsShape::GetScale()
{
    hkNiTriStripsShape* pm = this ? (hkNiTriStripsShape*)phkObject : 0;
    return pm ? pm->getScale()(0) : 1.0f;
}

#endif
