// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkPackedNiTriStripsShape.h).
#ifndef BSHAVOK_HKPACKEDNITRISTRIPSSHAPE_H
#define BSHAVOK_HKPACKEDNITRISTRIPSSHAPE_H

#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkCharacterListener.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/Triangle/hkTriangleShape.h>
#include "Types.h"

// STRUCT TriangleData. Name src: OR PDB
// Type location src: inferred.
struct TriangleData
{
    UInt16 us1;                         // 00. Name src: OR PDB
    UInt16 us2;                         // 02. Name src: OR PDB
    UInt16 us3;                         // 04. Name src: OR PDB
    UInt16 unused;                      // 06. Name src: inferred
    NiPoint3 vNormal;                   // 08. Name src: OR PDB
};

// STRUCT SubPartData. Name src: OR PDB
// Type location src: inferred.
struct SubPartData
{
    UInt32 uiFilter;                    // 00. Name src: OR PDB
    UInt32 uiNumVerts;                  // 04. Name src: OR PDB
    MATERIAL_TYPE material;             // 08. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS hkPackedNiTriStripsData. Name src: EXE
class hkPackedNiTriStripsData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // FUNCTION PC1.2.1 0x008C47C0 XB1.2.1 0x827D7C70 PC1.2 0x0071CA80 PC1.1 0x007958D0 PC1.0 0x00795AB0 XB1.0 ?.
    virtual ~hkPackedNiTriStripsData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C47B0 XB1.2.1 ? PC1.2 0x0071CA70 PC1.1 0x007958C0 PC1.0 0x00795AA0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C4840 XB1.2.1 0x827D7D28 PC1.2 0x0071CB20 PC1.1 0x00795900 PC1.0 0x00795B10 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4ED0 XB1.2.1 0x827D8478 PC1.2 0x0071D1B0 PC1.1 0x00795F00 PC1.0 0x00796110 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4DD0 XB1.2.1 0x827D8340 PC1.2 0x0071D0B0 PC1.1 0x00795E10 PC1.0 0x00796020 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4820 XB1.2.1 ? PC1.2 0x0071CAE0 PC1.1 0x007958F0 PC1.0 0x00795AD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);

    // The object is 0x20 bytes (CreateObject allocates 0x20).
    UInt32 uiKeyCount;            // 08. Name src: OR PDB
    UInt32 uiVertCount;             // 0C. Name src: OR PDB
    UInt16 usPartCount;             // 10. Name src: OR PDB
    TriangleData* paTriData; // 14. Name src: OR PDB
    NiPoint3* paVertData;              // 18. Name src: OR PDB
    SubPartData* paSubPartData;        // 1C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS hkPackedNiTriStripsShape. Name src: EXE
class hkPackedNiTriStripsShape : public hkShapeCollection
{
	friend class bhkPackedNiTriStripsShape;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkShapeKey getFirstKey() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual hkShapeType getType() const;
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)
    // FUNCTION PC1.2.1 0x008C5030 XB1.2.1 0x827D8158 PC1.2 0x0071D310 PC1.1 0x00796020 PC1.0 0x00796230 XB1.0 ?.
    virtual ~hkPackedNiTriStripsShape();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C48A0 XB1.2.1 0x827D80E0 PC1.2 0x0071CB80 PC1.1 0x00795950 PC1.0 0x00795B60 XB1.0 ?.
    hkPackedNiTriStripsShape(class hkPackedNiTriStripsShapeCinfo& arInfo);  // Name src: OR PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008C4950 XB1.2.1 ? PC1.2 0x0071CC30 PC1.1 0x007959F0 PC1.0 0x00795C00 XB1.0 ?.
    void CopyCinfo(class hkPackedNiTriStripsShapeCinfo* apInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4CA0 XB1.2.1 0x827D81F0 PC1.2 0x0071CF80 PC1.1 0x00795CF0 PC1.0 0x00795F00 XB1.0 ?.
    virtual void getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4A70 XB1.2.1 ? PC1.2 0x0071CD50 PC1.1 0x00795AF0 PC1.0 0x00795D00 XB1.0 ?.
    virtual hkShapeKey getNextKey(hkShapeKey aOldKey) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4AD0 XB1.2.1 0x827D7EB8 PC1.2 0x0071CDB0 PC1.1 0x00795B50 PC1.0 0x00795D60 XB1.0 ?.
    virtual const hkShape* getChildShape(hkShapeKey aKey, hkShapeCollection::ShapeBuffer& arBuffer) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C4C70 XB1.2.1 ? PC1.2 0x0071CF50 PC1.1 0x00795CC0 PC1.0 0x00795ED0 XB1.0 ?.
    virtual unsigned int getCollisionFilterInfo(unsigned int aKey) const;

protected:
    NiPointer<hkPackedNiTriStripsData> spTriStripsData; // 10. Name src: OR PDB
    hkVector4 vScale;                  // 20. Name src: OR PDB
    float fRadius;                     // 30. Name src: OR PDB
public:
	hkReal getRadius() const;
public:
	void setRadius(hkReal);
public:
	const hkVector4& getScale();
public:
	void setScale(hkReal);
public:
	void setScale(const hkVector4&);
public:
public:
	void getCinfo(hkPackedNiTriStripsShapeCinfo&) const;
};

#endif
