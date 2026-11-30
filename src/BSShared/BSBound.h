// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSBound.h).
#ifndef GAMEBRYO_BSBOUND_H
#define GAMEBRYO_BSBOUND_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiObjectNET;

// Type location src: OR PDB.
// CLASS BSBound. Name src: EXE
class BSBound : public NiExtraData
{
public:
    static const char pTag[];
protected:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSBound* pDest, NiCloningProcess& arCloneData);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00700640 XB1.2.1 ? PC1.2 F0x007B3420 PC1.1 F0x006F0F80 PC1.0 F0x006F1110 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FBA20 XB1.2.1 0x825A7FF0 PC1.2 0x007B46A0 PC1.1 0x00751D70 PC1.0 0x00751D80 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 0x005568E0 XB1.2.1 0x822B1FE0 PC1.2 0x00556D70 PC1.1 0x0054B240 PC1.0 0x0054B810 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FB900 XB1.2.1 0x825A7F20 PC1.2 0x007B4580 PC1.1 0x00751C50 PC1.0 0x00751C60 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB910 XB1.2.1 0x825A7DC8 PC1.2 0x007B4590 PC1.1 0x00751C60 PC1.0 0x00751C70 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FAEC0 XB1.2.1 0x8267EB70 PC1.2 F0x0090E1A0 PC1.1 0x007DE810 PC1.0 F0x007E7370 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB940 XB1.2.1 0x825A7E18 PC1.2 0x007B45C0 PC1.1 0x00751C90 PC1.0 0x00751CA0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB960 XB1.2.1 0x825A7E48 PC1.2 0x007B45E0 PC1.1 0x00751CB0 PC1.0 0x00751CC0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FB990 XB1.2.1 0x825A7F30 PC1.2 0x007B4610 PC1.1 0x00751CE0 PC1.0 0x00751CF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FBAC0 XB1.2.1 0x825A8130 PC1.2 0x007B4740 PC1.1 0x00751E10 PC1.0 0x00751E20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // FUNCTION PC1.2.1 0x006FB8B0 XB1.2.1 0x825A7E98 PC1.2 0x007B4530 PC1.1 0x00751C00 PC1.0 0x00751C10 XB1.0 ?.
    BSBound();
    // Not reached by 1.x code. Name src: OR PDB
    BSBound(const NiPoint3& arCenter, const NiPoint3& arExtents);

    // Finds the bound extra data of an object.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006FBA90 XB1.2.1 0x825A8098 PC1.2 0x007B4710 PC1.1 0x00751DE0 PC1.0 0x00751DF0 XB1.0 ?.
    static BSBound* Find(NiObjectNET* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCenter(const NiPoint3& arCenter) { Center = arCenter; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetExtents(const NiPoint3& arExtents) { Extents = arExtents; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetCenter() const { return Center; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetExtents() const { return this->Extents; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetBoundMin(NiPoint3& arMin) const
    {
        arMin.x = -Extents.x;
        arMin.y = -Extents.y;
        arMin.z = -Extents.z;
        arMin += Center;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetBoundMax(NiPoint3& arMax) const
    {
        arMax.x = Extents.x;
        arMax.y = Extents.y;
        arMax.z = Extents.z;
        arMax += Center;
    }
    // Bound corner: 0 = min, otherwise max.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3& GetPoint(UInt32 auiIndex, NiPoint3& arPoint) const
    {
        if (auiIndex)
            GetBoundMax(arPoint);
        else
            GetBoundMin(arPoint);
        return arPoint;
    }

protected:
    NiPoint3 Center;                    // 0C. Name src: OR PDB
    NiPoint3 Extents;             // 18. Name src: OR PDB
};

#endif
