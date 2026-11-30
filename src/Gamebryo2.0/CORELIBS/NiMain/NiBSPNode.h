// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.h).
#ifndef GAMEBRYO_NIBSPNODE_H
#define GAMEBRYO_NIBSPNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPlane.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiBSPNode. Name src: EXE
class NiBSPNode : public NiNode
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741BB0 XB1.2.1 0x8263D5C8 PC1.2 0x0090DFD0 PC1.1 0x007E7330 PC1.0 0x007E71C0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00741AD0 XB1.2.1 0x8263D4F0 PC1.2 0x0090DF10 PC1.1 0x007E7280 PC1.0 0x007E70F0 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741A50 XB1.2.1 0x8263D488 PC1.2 0x0090DE90 PC1.1 0x007E7210 PC1.0 0x007E7080 XB1.0 ?.
    NiBSPNode();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741B00 XB1.2.1 0x8263D550 PC1.2 0x0090DF20 PC1.1 0x007E72A0 PC1.0 0x007E7130 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007416D0 XB1.2.1 0x8263CE10 PC1.2 0x0090DB20 PC1.1 0x007E6E70 PC1.0 0x007E6CD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007416F0 XB1.2.1 0x826164B0 PC1.2 F0x008EF870 PC1.1 0x007E6E90 PC1.0 0x007E6CF0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00721A50 XB1.2.1 0x8263CE58 PC1.2 F0x0090B120 PC1.1 F0x007E46A0 PC1.0 0x007E6D00 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741700 XB1.2.1 0x8263CE60 PC1.2 0x0090DB40 PC1.1 0x007E6EA0 PC1.0 0x007E6D10 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741720 XB1.2.1 0x8263D210 PC1.2 0x0090DB60 PC1.1 0x007E6EC0 PC1.0 0x007E6D30 XB1.0 ?.
    virtual bool IsEqual(NiObject* pObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741760 XB1.2.1 0x8263CF68 PC1.2 0x0090DBA0 PC1.1 0x007E6F00 PC1.0 0x007E6D70 XB1.0 ?.
    virtual void ApplyTransform(const NiMatrix3& kMat,
        const NiPoint3& kTrn, bool bOnLeft);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007416C0 XB1.2.1 0x8263CF30 PC1.2 0x0090DB10 PC1.1 0x007E6E60 PC1.0 0x007E6CC0 XB1.0 ?.
    virtual void UpdateWorldData();
public:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007419B0 XB1.2.1 0x8263D278 PC1.2 0x0090DDF0 PC1.1 0x007E7110 PC1.0 0x007E6F80 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00741C20 XB1.2.1 0x8263D3A0 PC1.2 0x0090E040 PC1.1 0x007E7390 PC1.0 0x007E7220 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModelPlane(const NiPlane& kPlane);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetModelPlane() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPlane& GetWorldPlane() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiAVObject> GetLeft();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiAVObject> GetRight();
protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741630 XB1.2.1 0x8263CEA8 PC1.2 0x0090DA80 PC1.1 0x007E6DE0 PC1.0 0x007E6C40 XB1.0 ?.
    void UpdateWorldPlane();

    NiPlane m_kModelPlane;              // DC. Name src: Gamebryo 1.2.2.6
    NiPlane m_kWorldPlane;              // EC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AttachLeft(NiAVObject* pkChild);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AttachRight(NiAVObject* pkChild);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiAVObject> DetachLeft();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiAVObject> DetachRight();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int WhichSide(const NiPoint3& kP) const;
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiBSPNode* dest, NiCloningProcess& cloning);
};

// Type location src: inferred.
struct NiBSPNodeLayoutCheck
{
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
    #if OBLIVION_VERSION < OBLIVION_1_2_0214  // NiObjectNET carries a 128-byte aligned lock in 1.0 and 1.1
    #else
    #endif
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiBSPNode.inl"

#endif
