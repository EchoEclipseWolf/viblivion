// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObject.h).
#ifndef GAMEBRYO_NIOBJECT_H
#define GAMEBRYO_NIOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Types.h"

class NiStream;
class NiCloningProcess;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class NiNode;
class NiGeometry;
class NiTriBasedGeom;
class NiParticles;
class NiObjectGroup;

// Gamebryo 2.0 base of all streamable scene objects. The virtual interface is
// still partial; the original vtable has 19 slots (config/vtables.csv).
// Type location src: OR PDB.
// CLASS NiObject. Name src: EXE
class NiObject : public NiRefObject
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007005D0 XB1.2.1 0x825F6328 PC1.2 0x008CBEC0 PC1.1 0x006F0F00 PC1.0 0x006F10B0 XB1.0 ?.
    NiObject();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0055ACE0 XB1.2.1 0x825F6370 PC1.2 0x008CBEF0 PC1.1 0x006F0F30 PC1.0 F0x0054F970 XB1.0 ?.
    virtual ~NiObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00700600 XB1.2.1 0x825C5C88 PC1.2 0x008A6F90 PC1.1 0x006D2EA0 PC1.0 0x006D2F50 XB1.0 ?.
    NiDeclareRootRTTI(NiObject);

    // The original interface has four virtuals between RTTI and cloning.
    // Their signatures are not recovered yet; retaining the slots is
    // important because all streamable methods follow them in the ABI.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiNode* IsNode() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiGeometry* IsGeometry() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiTriBasedGeom* IsTriBasedGeom() { return 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiParticles* IsParticlesGeom() { return 0; }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 0x006F0F80 PC1.0 0x006F1110 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700710 XB1.2.1 0x825F63A8 PC1.2 0x008CC000 PC1.1 0x006F1030 PC1.0 0x006F11C0 XB1.0 ?.
    NiObject* CreateSharedClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700610 XB1.2.1 0x825F62B8 PC1.2 0x008CBF10 PC1.1 0x006F0F50 PC1.0 0x006F10E0 XB1.0 ?.
    NiObject* Clone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700900 XB1.2.1 0x825F6628 PC1.2 0x008CC1F0 PC1.1 0x006F1200 PC1.0 0x006F1390 XB1.0 ?.
    NiObject* Clone();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (int -> SInt32; -bool bSuccessful=; -);assert(bSuccessful; NiObjectPtr -> NiPointer<NiObject>).
    // FUNCTION PC1.2.1 0x00700790 XB1.2.1 0x825F6568 PC1.2 0x008CC080 PC1.1 0x006F10A0 PC1.0 0x006F1230 XB1.0 ?.
    NiPointer<NiObject> CreateDeepCopy();

    // Streaming virtuals (slots 07-0B).
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007008A0 XB1.2.1 0x825F66D8 PC1.2 0x008CC190 PC1.1 0x006F11A0 PC1.0 0x006F1330 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700650 XB1.2.1 0x825F6308 PC1.2 0x008CBF40 PC1.1 0x006F0F90 PC1.0 0x006F1120 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700670 XB1.2.1 0x825F6448 PC1.2 0x008CBF60 PC1.1 0x006F0FA0 PC1.0 0x006F1130 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007009A0 XB1.2.1 0x825F6768 PC1.2 0x008CC290 PC1.1 0x006F1280 PC1.0 0x006F1410 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* strings)
    {
    }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700750 XB1.2.1 0x825F6418 PC1.2 0x008CC040 PC1.1 0x006F1060 PC1.0 0x006F11F0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 GetBlockAllocationSize() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiObjectGroup* GetGroup() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetGroup(NiObjectGroup* pkGroup);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* ViewerStringUInt(const char* value, UInt32 number)
    {
        return NiGetViewerString(value, number);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* ViewerStringUShort(const char* value, UInt16 number)
    {
        return NiGetViewerString(value, number);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* ViewerStringUChar(const char* value, UInt8 number)
    {
        return NiGetViewerString(value, number);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char* ViewerStringPointer(const char* value, const void* pointer)
    {
        return NiGetViewerString(value, pointer);
    }

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700770 XB1.2.1 0x825F6430 PC1.2 0x008CC060 PC1.1 0x006F1080 PC1.0 0x006F1210 XB1.0 ?.
    void CopyMembers(NiObject* dest, NiCloningProcess& cloning);
private:
    // Name src: OR PDB
    NiObject(const NiObject&);
    NiObject& operator=(const NiObject&);
};

#endif
