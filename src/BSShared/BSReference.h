// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSReference.h).

#ifndef GAMEBRYO_BSREFERENCE_H
#define GAMEBRYO_BSREFERENCE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

// Type location src: OR PDB.
// CLASS BSReference. Name src: EXE
class BSReference : public NiObject
{
    friend class BSStream;
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE000 XB1.2.1 ? PC1.2 F0x008ECE80 PC1.1 0x0079F6F0 PC1.0 F0x0073F760 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FDF70 XB1.2.1 0x825ABC20 PC1.2 0x007B6C40 PC1.1 0x0079F680 PC1.0 0x0079F8D0 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x006F9800 XB1.2.1 0x825A4470 PC1.2 0x007B2490 PC1.1 0x00705D80 PC1.0 0x00706010 XB1.0 ?.
    BSReference(const char* apName);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSReference() : pName(0) {}
    // FUNCTION PC1.2.1 0x006F9870 XB1.2.1 ? PC1.2 0x007B2500 PC1.1 0x00705E10 PC1.0 0x007060A0 XB1.0 ?.
    virtual ~BSReference();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006F9860 XB1.2.1 0x825A44D0 PC1.2 0x007B24F0 PC1.1 0x00705DE0 PC1.0 0x00706070 XB1.0 ?.
    NiDeclareRTTI;

    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE090 XB1.2.1 0x825ABDA8 PC1.2 0x007B6D20 PC1.1 0x0079F770 PC1.0 0x0079F9A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE020 XB1.2.1 0x825ABC90 PC1.2 0x007B6CC0 PC1.1 0x0079F710 PC1.0 0x0079F940 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);

protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FDF10 XB1.2.1 0x825ABB40 PC1.2 0x007B6BE0 PC1.1 0x0079F620 PC1.0 0x0079F870 XB1.0 ?.
    void SetName(const char* apName);
    // Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() { return pName; }

    char* pName; // 08. Name src: OR PDB
};

#endif

#ifndef GAMEBRYO_BSNODEREFERENCES_H
#define GAMEBRYO_BSNODEREFERENCES_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS BSNodeReferences. Name src: EXE
class BSNodeReferences : public NiObject
{
    friend class BSStream;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FE0F0 XB1.2.1 0x825ABE38 PC1.2 0x007B6D80 PC1.1 0x0079F7D0 PC1.0 0x0079FA00 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 0x006F9A40 XB1.2.1 0x825A4670 PC1.2 0x007B26D0 PC1.1 0x00705FE0 PC1.0 0x00706270 XB1.0 ?.
    BSNodeReferences();
    // FUNCTION PC1.2.1 0x006F9AB0 XB1.2.1 0x825A46E8 PC1.2 0x007B2740 PC1.1 0x00706070 PC1.0 0x00706300 XB1.0 ?.
    virtual ~BSNodeReferences();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006F9AA0 XB1.2.1 ? PC1.2 0x007B2730 PC1.1 0x00706040 PC1.0 0x007062D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE060 XB1.2.1 0x825ABBE8 PC1.2 0x007B6D00 PC1.1 0x0079F750 PC1.0 0x0079F980 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE160 XB1.2.1 0x825ABD08 PC1.2 0x007B6DF0 PC1.1 0x0079F830 PC1.0 0x0079FA60 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE1D0 XB1.2.1 0x825ABE80 PC1.2 0x007B6E60 PC1.1 0x0079F890 PC1.0 0x0079FAC0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
protected:
    // Records an object saved in place of a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE260 XB1.2.1 0x825ABF88 PC1.2 0x007B6EF0 PC1.1 0x0079F960 PC1.0 0x0079FB30 XB1.0 ?.
    bool AddParentRef(class BSStream& arStream, NiObject* apObject);

    NiTArray<NiAVObject*> RefNodeA; // 08. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
};

#endif
