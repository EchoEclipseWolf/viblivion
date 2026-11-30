// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTransformShape.h).
#ifndef BSHAVOK_BHKTRANSFORMSHAPE_H
#define BSHAVOK_BHKTRANSFORMSHAPE_H

#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

class hkShape;

// Havok cinfo of a transform shape: the wrapped shape and its transform.
// Type location src: FNV PDB.
// CLASS hkTransformShapeCinfo. Name src: OR PDB
struct hkTransformShapeCinfo : public hkShapeCinfo
{
    // FUNCTION PC1.2.1 0x00564B70 XB1.2.1 ? PC1.2 0x00564AD0 PC1.1 0x00557E00 PC1.0 0x00558450 XB1.0 ?.
    hkTransformShapeCinfo();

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

    const hkShape* m_childShape;        // 04. Name src: OR PDB
    bhkTransform m_transform;            // 10. Name src: OR PDB
};

// CLASS bhkTransformShape. Name src: EXE
class hkTransformShape;

class hkShape;
class hkTransform;

// Type location src: OR PDB.
class bhkTransformShape : public bhkShape
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkShape* GetChildhkShape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const hkTransform& GethkTransform();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTransformShape* operator*() { return this ? (hkTransformShape*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetTransform(hkTransform& arTransform);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00563B70 XB1.2.1 0x822BBD90 PC1.2 0x00563AF0 PC1.1 0x00557570 PC1.0 0x00557BC0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00563B80 XB1.2.1 0x827DD1D8 PC1.2 0x00563B00 PC1.1 0x00557580 PC1.0 0x00557BD0 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2430 XB1.2.1 0x827C7140 PC1.2 0x006FA880 PC1.1 0x00734420 PC1.0 0x007345D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkTransformShape() { ++iCount; }
    // .
    // FUNCTION PC1.2.1 0x00563AF0 XB1.2.1 0x827C6730 PC1.2 0x00563A70 PC1.1 0x00557500 PC1.0 0x00557B50 XB1.0 ?.
    bhkTransformShape(hkTransformShapeCinfo* arInfo);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008A1B80 XB1.2.1 ? PC1.2 0x006F9FE0 PC1.1 0x00733CA0 PC1.0 0x00733E50 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1C20 XB1.2.1 0x827DD360 PC1.2 0x006FA080 PC1.1 0x00733D30 PC1.0 0x00733EE0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1DB0 XB1.2.1 ? PC1.2 0x006FA210 PC1.1 0x00733EA0 PC1.0 0x00734050 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1DF0 XB1.2.1 0x827C6A40 PC1.2 0x006FA250 PC1.1 0x00733EE0 PC1.0 0x00734090 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1E50 XB1.2.1 0x827C6AA8 PC1.2 0x006FA2B0 PC1.1 0x00733F30 PC1.0 0x007340E0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1E90 XB1.2.1 0x827C6B30 PC1.2 0x006FA2F0 PC1.1 0x00733F70 PC1.0 0x00734120 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1EE0 XB1.2.1 0x827C6C28 PC1.2 0x006FA330 PC1.1 0x00733FB0 PC1.0 0x00734160 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A23D0 XB1.2.1 0x827C70A0 PC1.2 0x006FA820 PC1.1 0x007343C0 PC1.0 0x00734570 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkTransformShapeCinfo* QCinfoPtr() { bool bCreated; return (hkTransformShapeCinfo*)CreateCinfo(bCreated); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2160 XB1.2.1 0x827C6E30 PC1.2 0x006FA5B0 PC1.1 0x00734190 PC1.0 0x00734340 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1D00 XB1.2.1 0x827C6890 PC1.2 0x006FA160 PC1.1 0x00733E00 PC1.0 0x00733FB0 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1F70 XB1.2.1 0x827C6CD8 PC1.2 0x006FA3C0 PC1.1 0x00734040 PC1.0 0x007341F0 XB1.0 ?.
    virtual bool CanShare(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A2260 XB1.2.1 0x827C6F40 PC1.2 0x006FA6B0 PC1.1 0x00734270 PC1.0 0x00734420 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 0x008A1B10 XB1.2.1 0x827C6618 PC1.2 0x006F9F70 PC1.1 0x00733C40 PC1.0 0x00733DF0 XB1.0 ?.
    virtual ~bhkTransformShape();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A20A0 XB1.2.1 ? PC1.2 0x006FA4F0 PC1.1 0x007340F0 PC1.0 0x007342A0 XB1.0 ?.
    void GetCinfo(hkTransformShapeCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape* GetChildShape();

    // GLOBAL PC1.2.1 0x00BA7D64 XB1.2.1 ? PC1.2 0x00B9C764 PC1.1 0x00B62F5C PC1.0 0x00B492DC XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A1ED0 XB1.2.1 ? PC1.2 F0x006F9520 PC1.1 F0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
protected:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddbhkShapeRef();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RembhkShapeRef();
};

// .
// FUNCTION PC1.2.1 0x00563AF0 XB1.2.1 0x827C6730 PC1.2 0x00563A70 PC1.1 0x00557500 PC1.0 0x00557B50 XB1.0 ?.
inline bhkTransformShape::bhkTransformShape(hkTransformShapeCinfo* arInfo)
{
    Init((hkSerializableCinfo*)arInfo);
    ++iCount;
}

#endif
