// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSFurnitureMarker.h).
#ifndef GAMEBRYO_BSFURNITUREMARKER_H
#define GAMEBRYO_BSFURNITUREMARKER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Type location src: OR PDB.
// CLASS FurnitureMark. Name src: EXE
class FurnitureMark
{
public:
    // Default entries are invalid; NiTArray's T(0) is the empty element.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit FurnitureMark(UInt32 markerType = 0xFF) : sHeading(0), cNumber(markerType) {}
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB3B0 XB1.2.1 0x825A7B10 PC1.2 0x007B4030 PC1.1 0x00743EC0 PC1.0 0x00744060 XB1.0 ?.
    void LoadBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB460 XB1.2.1 0x825A7BE0 PC1.2 0x007B40E0 PC1.1 0x00743F60 PC1.0 0x007440C0 XB1.0 ?.
    void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAEE0 XB1.2.1 0x825A70C8 PC1.2 0x007B3B60 PC1.1 0x00743A50 PC1.0 0x00743BF0 XB1.0 ?.
    void SetHeading(float afHeading);
    bool operator==(const FurnitureMark& other) const;
    bool operator!=(const FurnitureMark& other) const;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QNumber() const { return this->cNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNumber(UInt32 auiNumber) { cNumber = (UInt8)auiNumber; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& QPosition() const { return Position; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPosition(const NiPoint3& arPosition) { this->Position = arPosition; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetHeading() const { return this->sHeading / 1000.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator<(const FurnitureMark& other) const { return cNumber < other.cNumber; }

    NiPoint3 Position;              // 00. Name src: OR PDB
    UInt16 sHeading;                 // 0C, thousandths of a turn. Name src: OR PDB
    UInt8 cNumber;                     // 0E. Name src: OR PDB
    UInt8 pad0F;                    // 0F. Name src: inferred
};

template <> NiTArray<FurnitureMark>::~NiTArray();

// Type location src: OR PDB.
// CLASS BSFurnitureMarker. Name src: EXE
class BSFurnitureMarker : public NiExtraData
{
    friend class MiddleHighProcess;
    friend class TESObjectREFR;
public:
    static const char pTag[];
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSFurnitureMarker* pDest, NiCloningProcess& arCloneData);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB0A0 XB1.2.1 0x825A7348 PC1.2 0x007B3D20 PC1.1 0x00743C10 PC1.0 0x00743DB0 XB1.0 ?.
    static BSFurnitureMarker* Find(NiObjectNET* apObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FB340 XB1.2.1 0x825A76F0 PC1.2 0x007B3FC0 PC1.1 0x00743E50 PC1.0 0x00743FF0 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x006FB280 XB1.2.1 ? PC1.2 0x007B3F00 PC1.1 0x00743DC0 PC1.0 0x00743F60 XB1.0 ?.
    BSFurnitureMarker();
protected:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 0x00743BE0 XB1.0 ?.
    void Init();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FB090 XB1.2.1 0x825A7198 PC1.2 0x007B3D10 PC1.1 0x00743C00 PC1.0 0x00743DA0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB4E0 XB1.2.1 0x825A7C78 PC1.2 0x007B4160 PC1.1 0x00743FD0 PC1.0 0x00744100 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00716BC0 XB1.2.1 0x8267EB78 PC1.2 F0x008FB5E0 PC1.1 0x007DE820 PC1.0 0x00728DD0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB590 XB1.2.1 0x825A7D40 PC1.2 0x007B4210 PC1.1 0x00744080 PC1.0 0x00744190 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAED0 XB1.2.1 0x825A70C0 PC1.2 F0x00714D60 PC1.1 F0x0078DFF0 PC1.0 0x00743BD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB600 XB1.2.1 0x825A7770 PC1.2 0x007B4280 PC1.1 0x007440F0 PC1.0 0x007441E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00743BD0 PC1.0 0x00743D70 XB1.0 ?.
    virtual ~BSFurnitureMarker();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QNumMarks() { return aMarks.GetEffectiveSize(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FurnitureMark& QMark(UInt32 auiIndex) { return aMarks.m_pBase[auiIndex]; }

protected:
    NiTArray<FurnitureMark> aMarks; // 0C. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FAEC0 XB1.2.1 ? PC1.2 F0x0090E1A0 PC1.1 F0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
