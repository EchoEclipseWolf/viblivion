// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h).
#ifndef GAMEBRYO_NICOLLISIONOBJECT_H
#define GAMEBRYO_NICOLLISIONOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

class NiAVObject;

// Type location src: OR PDB.
// CLASS NiCollisionObject. Name src: EXE
class NiCollisionObject : public NiObject
{
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711C50 XB1.2.1 0x82607E88 PC1.2 0x008DD2B0 PC1.1 0x0070CF10 PC1.0 0x0070D0F0 XB1.0 ?.
    NiCollisionObject();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711D90 XB1.2.1 0x826080E0 PC1.2 0x008DD3F0 PC1.1 0x0070D060 PC1.0 0x0070D230 XB1.0 ?.
    explicit NiCollisionObject(NiAVObject* pkSceneObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00711C70 XB1.2.1 0x826080A0 PC1.2 0x008DD2D0 PC1.1 0x0070CF30 PC1.0 0x0070D110 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711C80 XB1.2.1 0x82607ED0 PC1.2 0x008DD2E0 PC1.1 0x0070CF40 PC1.0 0x0070D120 XB1.0 ?.
    virtual ~NiCollisionObject() = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711C90 XB1.2.1 0x82607EE0 PC1.2 0x008DD2F0 PC1.1 0x0070CF60 PC1.0 0x0070D130 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711CB0 XB1.2.1 0x82607F18 PC1.2 0x008DD310 PC1.1 0x0070CF80 PC1.0 0x0070D150 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711CD0 XB1.2.1 0x82607F60 PC1.2 0x008DD330 PC1.1 0x0070CFA0 PC1.0 0x0070D170 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711D00 XB1.2.1 0x82607FD8 PC1.2 0x008DD360 PC1.1 0x0070CFD0 PC1.0 0x0070D1A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711D20 XB1.2.1 0x82608028 PC1.2 0x008DD380 PC1.1 0x0070CFF0 PC1.0 0x0070D1C0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00711E00 XB1.2.1 0x82608150 PC1.2 0x008DD460 PC1.1 0x0070D0C0 PC1.0 0x0070D290 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00711E60 XB1.2.1 0x826081C8 PC1.2 0x008DD4C0 PC1.1 0x0070D120 PC1.0 0x0070D2F0 XB1.0 ?.
    virtual void AddViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711D60 XB1.2.1 0x826080B0 PC1.2 0x008DD3C0 PC1.1 0x0070D030 PC1.0 0x0070D200 XB1.0 ?.
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void UpdateWorldData() = 0;
    virtual void RecreateWorldData() = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Initialize(void* pkData) {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void Convert(UInt32, void* = 0) {}
    // Slot 24 (Bethesda addition, pure here): both subclasses return the zero vector.
    virtual NiPoint3 GetVelocity() = 0;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    NiAVObject* GetSceneGraphObject() const;

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00733850 XB1.2.1 ? PC1.2 F0x008FE110 PC1.1 0x0070CF50 PC1.0 F0x007B70B0 XB1.0 ?.
    void CopyMembers(NiCollisionObject* destination,
        NiCloningProcess& cloning);
    NiAVObject* m_pkSceneObject;         // 08. Name src: Gamebryo 1.2.2.6
};

#endif
