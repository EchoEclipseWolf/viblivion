// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMoppBvTreeShape.h).
#ifndef BSHAVOK_BHKMOPPBVTREESHAPE_H
#define BSHAVOK_BHKMOPPBVTREESHAPE_H

#include "BSHavok/bhkBvTreeShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

class hkMoppCode;

// Havok cinfo of a MOPP tree shape.
// Type location src: FNV PDB.
// CLASS hkMoppBvTreeShapeCinfo. Name src: OR PDB
struct hkMoppBvTreeShapeCinfo : public hkBvTreeShapeCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppBvTreeShapeCinfo() : m_code(0), fScale(1.0f) {}

    const hkMoppCode* m_code;           // 08. Name src: OR PDB
    float fScale;                       // 0C. Name src: OR PDB
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkMoppBvTreeShape. Name src: EXE
class hkMoppBvTreeShape;

// Type location src: OR PDB.
class bhkMoppBvTreeShape : public bhkBvTreeShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppBvTreeShape* operator*() { return (hkMoppBvTreeShape*)phkObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkMoppCode* GethkMoppCode();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x827CD820 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GetCinfo(hkMoppBvTreeShapeCinfo& arInfo);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x10; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C3340 XB1.2.1 0x827CD710 PC1.2 0x0071B620 PC1.1 0x00794560 PC1.0 0x00794790 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008C33C0 XB1.2.1 0x827CD880 PC1.2 0x0071B6A0 PC1.1 0x007945D0 PC1.0 0x00794800 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3B30 XB1.2.1 0x827CDFE8 PC1.2 0x0071BE10 PC1.1 0x00794CD0 PC1.0 0x00794F00 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C36C0 XB1.2.1 0x827CD690 PC1.2 0x0071B9A0 PC1.1 0x007948A0 PC1.0 0x00794AD0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C36D0 XB1.2.1 0x827CD698 PC1.2 0x0071B9B0 PC1.1 0x007948B0 PC1.0 0x00794AE0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3730 XB1.2.1 0x827CDCF0 PC1.2 0x0071BA10 PC1.1 0x00794910 PC1.0 0x00794B40 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkMoppBvTreeShape() { ++iCount; }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3470 XB1.2.1 0x827CD8F8 PC1.2 0x0071B750 PC1.1 0x00794660 PC1.0 0x00794890 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3640 XB1.2.1 0x827CDC38 PC1.2 0x0071B920 PC1.1 0x00794820 PC1.0 0x00794A50 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C36E0 XB1.2.1 0x827CD6A0 PC1.2 0x0071B9C0 PC1.1 0x007948C0 PC1.0 0x00794AF0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3560 XB1.2.1 0x827CD9B8 PC1.2 0x0071B840 PC1.1 0x00794740 PC1.0 0x00794970 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C35B0 XB1.2.1 0x827CDA30 PC1.2 0x0071B890 PC1.1 0x00794790 PC1.0 0x007949C0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppBvTreeShapeCinfo* QCinfoPtr() { bool bCreated; return (hkMoppBvTreeShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C38B0 XB1.2.1 0x827CDAD8 PC1.2 0x0071BB90 PC1.1 0x00794AA0 PC1.0 0x00794CD0 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008C3A10 XB1.2.1 0x827CDEE8 PC1.2 0x0071BCF0 PC1.1 0x00794BE0 PC1.0 0x00794E10 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008C37B0 XB1.2.1 0x827CDD88 PC1.2 0x0071BA90 PC1.1 0x00794990 PC1.0 0x00794BC0 XB1.0 ?.
    virtual void PostInit(hkSerializableCinfo* arInfo);
public:
    // FUNCTION PC1.2.1 0x008C3350 XB1.2.1 0x827CD720 PC1.2 0x0071B630 PC1.1 0x00794570 PC1.0 0x007947A0 XB1.0 ?.
    virtual ~bhkMoppBvTreeShape();

    // GLOBAL PC1.2.1 0x00BA80F4 XB1.2.1 ? PC1.2 0x00B9CAF4 PC1.1 0x00B65720 PC1.0 0x00B4BAA8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
