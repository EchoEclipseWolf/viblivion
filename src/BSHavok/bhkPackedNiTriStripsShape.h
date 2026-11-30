// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPackedNiTriStripsShape.h).
#ifndef BSHAVOK_BHKPACKEDNITRISTRIPSSHAPE_H
#define BSHAVOK_BHKPACKEDNITRISTRIPSSHAPE_H

#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"

class hkPackedNiTriStripsData;

// Havok cinfo of a packed tri strips shape: the packed data object, radius and scale.
// Type location src: inferred.
// CLASS hkPackedNiTriStripsShapeCinfo. Name src: OR PDB
class hkPackedNiTriStripsShapeCinfo : public hkShapeCollectionCinfo  // Name src: OR PDB
{
public:
    // FUNCTION PC1.2.1 0x008C5580 XB1.2.1 0x827D8BE0 PC1.2 0x0071D860 PC1.1 0x007964F0 PC1.0 0x007966F0 XB1.0 ?.
    hkPackedNiTriStripsShapeCinfo();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void*) {}

    NiPointer<hkPackedNiTriStripsData> spData; // 04. Name src: OR PDB
    float fRadius;                      // 08. Name src: OR PDB
    hkVector4 vScale;                   // 10. Name src: OR PDB
};

// CLASS bhkPackedNiTriStripsShape. Name src: EXE
class hkPackedNiTriStripsShape;

// Type location src: OR PDB.
class bhkPackedNiTriStripsShape : public bhkShapeCollection
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPackedNiTriStripsShape* operator*() { return this ? (hkPackedNiTriStripsShape*)phkObject : 0; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00564C90 XB1.2.1 ? PC1.2 F0x00564BF0 PC1.1 F0x00557F20 PC1.0 F0x00558570 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x20; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C5060 XB1.2.1 0x827D8768 PC1.2 0x0071D340 PC1.1 0x00796050 PC1.0 0x00796260 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C5160 XB1.2.1 0x827D8898 PC1.2 0x0071D440 PC1.1 0x00796120 PC1.0 0x00796330 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkPackedNiTriStripsShape() { ++iCount; }
    // Uniform scale of the packed shape; 1.0 without a Havok object.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5070 XB1.2.1 ? PC1.2 0x0071D350 PC1.1 - PC1.0 - XB1.0 ?.
    float GetScale();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5210 XB1.2.1 0x827D8910 PC1.2 0x0071D4F0 PC1.1 0x007961B0 PC1.0 0x007963C0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C53F0 XB1.2.1 0x827D8B00 PC1.2 0x0071D6D0 PC1.1 0x00796370 PC1.0 0x00796580 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C57E0 XB1.2.1 0x827D8CF0 PC1.2 0x0071DAC0 PC1.1 0x007967B0 PC1.0 0x00796980 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C56E0 XB1.2.1 0x827D8B80 PC1.2 0x0071D9C0 PC1.1 0x00796650 PC1.0 0x00796850 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5720 XB1.2.1 0x827D8D90 PC1.2 0x0071DA00 PC1.1 0x007966C0 PC1.0 0x007968C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5860 XB1.2.1 0x827D8F90 PC1.2 0x0071DB40 PC1.1 0x00796830 PC1.0 0x00796A00 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5750 XB1.2.1 0x827D8E00 PC1.2 0x0071DA30 PC1.1 0x007966F0 PC1.0 0x007968F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5300 XB1.2.1 0x827D89D0 PC1.2 0x0071D5E0 PC1.1 0x00796290 PC1.0 0x007964A0 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5640 XB1.2.1 0x827D8C50 PC1.2 0x0071D920 PC1.1 0x007965A0 PC1.0 0x007967A0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPackedNiTriStripsShapeCinfo* QCinfoPtr() { bool bCreated; return (hkPackedNiTriStripsShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5340 XB1.2.1 0x827D8A38 PC1.2 0x0071D620 PC1.1 0x007962D0 PC1.0 0x007964E0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C61A0 XB1.2.1 0x827D9A70 PC1.2 0x0071E480 PC1.1 0x00797110 PC1.0 0x007972E0 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5900 XB1.2.1 0x827D9058 PC1.2 0x0071DBE0 PC1.1 0x007968C0 PC1.0 0x00796A90 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Builds one NiTriStrips per sub part of the packed data, chaining triangles that share an edge into strips.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5A70 XB1.2.1 0x827D9210 PC1.2 0x0071DD50 PC1.1 0x00796A30 PC1.0 0x00796C00 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C57A0 XB1.2.1 ? PC1.2 0x0071DA80 PC1.1 0x00796740 PC1.0 0x00796940 XB1.0 ?.
    virtual MATERIAL_TYPE QSubMaterial(UInt32 aiKey);
    // FUNCTION PC1.2.1 0x008C50A0 XB1.2.1 0x827D87A0 PC1.2 0x0071D380 PC1.1 0x00796060 PC1.0 0x00796270 XB1.0 ?.
    virtual ~bhkPackedNiTriStripsShape();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C5110 XB1.2.1 0x827D8818 PC1.2 0x0071D3F0 PC1.1 0x007960C0 PC1.0 0x007962D0 XB1.0 ?.
    void GetCinfo(hkPackedNiTriStripsShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA8120 XB1.2.1 ? PC1.2 0x00B9CB20 PC1.1 0x00B6574C PC1.0 0x00B4BAD4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C5430 XB1.2.1 ? PC1.2 F0x0071D710 PC1.1 F0x007963B0 PC1.0 F0x00797640 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
};

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5070 XB1.2.1 ? PC1.2 0x0071D350 PC1.1 - PC1.0 - XB1.0 ?.
inline float bhkPackedNiTriStripsShape::GetScale()
{
    hkPackedNiTriStripsShape* pm = this ? (hkPackedNiTriStripsShape*)phkObject : 0;
    return pm ? pm->vScale(0) : 1.0f;
}

#endif
