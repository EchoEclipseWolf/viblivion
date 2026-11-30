// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h).
#ifndef GAMEBRYO_NIBACKTOFRONTACCUMULATOR_H
#define GAMEBRYO_NIBACKTOFRONTACCUMULATOR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

// Type location src: OR PDB.
// CLASS NiBackToFrontAccumulator. Name src: EXE
class NiBackToFrontAccumulator : public NiAccumulator
{
public:
    typedef NiTPointerList<NiGeometry*> GeometryList;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00733590 XB1.2.1 0x8262CC20 PC1.2 0x008FE400 PC1.1 0x007B6EB0 PC1.0 0x007B6E00 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00733710 XB1.2.1 0x8262CE00 PC1.2 0x008FE580 PC1.1 0x007B7030 PC1.0 0x007B6F80 XB1.0 ?.
    NiBackToFrontAccumulator();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733770 XB1.2.1 0x8262CEC0 PC1.2 0x008FE5E0 PC1.1 0x007B7090 PC1.0 0x007B6FE0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E8550 XB1.2.1 ? PC1.2 F0x0096F530 PC1.1 F0x00788290 PC1.0 F0x00788520 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733290 XB1.2.1 0x8262C8C8 PC1.2 0x008FE1C0 PC1.1 0x007B6BF0 PC1.0 0x007B6B40 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007335A0 XB1.2.1 0x8262CC30 PC1.2 0x008FE410 PC1.1 0x007B6EC0 PC1.0 0x007B6E10 XB1.0 ?.
    virtual void RegisterObjectArray(NiVisibleArray& kArray);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00733600 XB1.2.1 0x8262CCC8 PC1.2 0x008FE470 PC1.1 0x007B6F20 PC1.0 0x007B6E70 XB1.0 ?.
    virtual void Sort();
public:
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007332E0 XB1.2.1 0x8262C968 PC1.2 0x008FE1E0 PC1.1 0x007B6C40 PC1.0 0x007B6B90 XB1.0 ?.
    virtual void FinishAccumulating();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007331B0 XB1.2.1 ? PC1.2 0x008FE0C0 PC1.1 0x007B6B00 PC1.0 0x007B6A50 XB1.0 ?.
    virtual ~NiBackToFrontAccumulator();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2A0 XB1.2.1 ? PC1.2 F0x00986AE0 PC1.1 F0x007B6BD0 PC1.0 F0x007B6B20 XB1.0 ?.
    void CopyMembers(NiBackToFrontAccumulator* destination,
        NiCloningProcess& cloning);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733380 XB1.2.1 0x8262CA70 PC1.2 0x008FE280 PC1.1 0x007B6CD0 PC1.0 0x007B6C20 XB1.0 ?.
    void SortObjectsByDepth(SInt32 l, SInt32 r);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733200 XB1.2.1 ? PC1.2 0x008FE120 PC1.1 0x007B6B40 PC1.0 0x007B6A90 XB1.0 ?.
    float ChoosePivot(SInt32 l, SInt32 r) const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void RemoveAllItems();

    GeometryList m_kItems;              // 0C. Name src: Gamebryo 1.2.2.6
    GeometryList* m_kItemsToSortAndRender;            // 1C. Name src: OR PDB
    SInt32 m_iNumItems;                 // 20. Name src: Gamebryo 1.2.2.6
    SInt32 m_iMaxItems;                 // 24. Name src: Gamebryo 1.2.2.6
    NiGeometry** m_ppkItems;            // 28. Name src: Gamebryo 1.2.2.6
    float* m_pfDepths;                  // 2C. Name src: Gamebryo 1.2.2.6
    SInt32 m_iCurrItem;                 // 30. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

#endif
