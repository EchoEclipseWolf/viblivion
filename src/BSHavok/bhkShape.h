// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShape.h).
#ifndef BSHAVOK_BHKSHAPE_H
#define BSHAVOK_BHKSHAPE_H

#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"

class NiCloningProcess;
class NiNode;
class NiAVObject;
class NiColor;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkShape. Name src: EXE
class hkShape;

// Root of the Bethesda shape cinfo chain.
// Type location src: FNV PDB.
// CLASS hkShapeCinfo. Name src: OR PDB
struct hkShapeCinfo : public hkSerializableCinfo
{
    int m_userData;                     // 00. Name src: OR PDB

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkShapeCinfo() : m_userData(0) {}
};

class bhkShapeCollection;
// Type location src: OR PDB.
class bhkShape : public bhkSerializable
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MATERIAL_TYPE QMaterial();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaterial(UInt32 aeMaterial);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bhkShape* Getbhk(const hkShape* apShape);
    // GLOBAL PC1.2.1 0x00BA7D74 XB1.2.1 0x82AEC3E4 PC1.2 0x00B9C774 PC1.1 0x00B62F6C PC1.0 0x00B492EC XB1.0 ?. Name src: OR PDB
    static bool bMaterialColor;
    // GLOBAL PC1.2.1 0x00B2E908 XB1.2.1 ? PC1.2 0x00B24720 PC1.1 0x00AE6258 PC1.0 0x00AD0C48 XB1.0 ?. Name src: OR PDB
    static char* pMaterialNameA[31];
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapeCinfo* QCinfoPtr() { bool bCreated; return (hkShapeCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShape* operator*() { return this ? (hkShape*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00531D50 XB1.2.1 0x82286F70 PC1.2 0x00531990 PC1.1 0x005266E0 PC1.0 0x00526C10 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2A50 XB1.2.1 0x827B72F0 PC1.2 0x006FAEA0 PC1.1 0x00734A30 PC1.0 0x00734BE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A25C0 XB1.2.1 0x827B6D58 PC1.2 0x006FAA10 PC1.1 0x007345A0 PC1.0 0x00734750 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2600 XB1.2.1 ? PC1.2 0x006FAA50 PC1.1 0x007345E0 PC1.0 0x00734790 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2610 XB1.2.1 0x827B6DD0 PC1.2 0x006FAA60 PC1.1 0x007345F0 PC1.0 0x007347A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 2.0. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2650 XB1.2.1 0x827B6E48 PC1.2 0x006FAAA0 PC1.1 0x00734630 PC1.0 0x007347E0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2670 XB1.2.1 0x827B6EA8 PC1.2 0x006FAAC0 PC1.1 0x00734650 PC1.0 0x00734800 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Computes the mass properties of the wrapped shape; the density sits at +4 of the structure.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A26F0 XB1.2.1 0x827B6F48 PC1.2 0x006FAB40 PC1.1 0x007346D0 PC1.0 0x00734880 XB1.0 ?.
    virtual hkResult CalcMass(struct hkMassProperties& arProp);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual bhkShapeCollection* FindShapeCollection(void) { return 0; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2760 XB1.2.1 0x827B6FB0 PC1.2 0x006FABB0 PC1.1 0x00734730 PC1.0 0x007348E0 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void BuildDisplayGeometry(class NiNode * apNode)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A27B0 XB1.2.1 0x827B6FF8 PC1.2 0x006FAC00 PC1.1 0x00734780 PC1.0 0x00734930 XB1.0 ?.
    virtual void BuildDisplayFromhkGeometry(NiNode* apNode, struct hkGeometry* apGeom, const char* apName);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2950 XB1.2.1 0x827B7200 PC1.2 0x006FADA0 PC1.1 0x00734930 PC1.0 0x00734AE0 XB1.0 ?.
    virtual void SetupColor(NiAVObject* apObject);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A26C0 XB1.2.1 0x827B6F18 PC1.2 0x006FAB10 PC1.1 0x007346A0 PC1.0 0x00734850 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // A shape is in no world. Folded with every return-null function.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkWorld* GethkWorld() { return 0; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape() : eMaterial(0) { ++iCount; }
    // FUNCTION PC1.2.1 0x008A2550 XB1.2.1 0x827B6CC0 PC1.2 0x006FA9A0 PC1.1 0x00734540 PC1.0 0x007346F0 XB1.0 ?.
    virtual ~bhkShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2730 XB1.2.1 0x827B6D20 PC1.2 0x006FAB80 PC1.1 0x00734700 PC1.0 0x007348B0 XB1.0 ?.
    static void GetMaterialColor(MATERIAL_TYPE aeType, NiColor& arColor);

    // Copies the wrapped shape's user data into a cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2690 XB1.2.1 0x827B6EE8 PC1.2 0x006FAAE0 PC1.1 0x00734670 PC1.0 0x00734820 XB1.0 ?.
    void GetCinfo(hkShapeCinfo& arInfo);
    // Casts a ray against the wrapped Havok shape; false without a shape.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006077F0 XB1.2.1 ? PC1.2 0x00607640 PC1.1 0x005F7600 PC1.0 0x005F76F0 XB1.0 ?.
    bool CastRay(const struct hkShapeRayCastInput& arInput, struct hkShapeRayCastOutput& arOutput);

    // GLOBAL PC1.2.1 0x00BA7D70 XB1.2.1 ? PC1.2 0x00B9C770 PC1.1 0x00B62F68 PC1.0 0x00B492E8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;

protected:
    friend class BSTreeNode;
    UInt32 eMaterial; // 0x10, MATERIAL_TYPE. Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline MATERIAL_TYPE bhkShape::QMaterial() { return (MATERIAL_TYPE)eMaterial; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkShape::SetMaterial(UInt32 aeMaterial) { eMaterial = aeMaterial; }

#include <hkcollide/shape/hkShape.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkShape* bhkShape::Getbhk(const hkShape* apShape) { return (bhkShape*)const_cast<hkShape*>(apShape)->getUserData(); }



#endif
