// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h).
#ifndef GAMEBRYO_NIACCUMULATOR_H
#define GAMEBRYO_NIACCUMULATOR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

class NiCamera;
class NiGeometry;

// Type location src: OR PDB.
// CLASS NiAccumulator. Name src: EXE
class NiAccumulator : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007331C0 XB1.2.1 0x8262C8F8 PC1.2 0x008FE0B0 PC1.1 0x007B6B10 PC1.0 0x007B6A60 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733810 XB1.2.1 0x8262CF10 PC1.2 0x008FE090 PC1.1 0x007B7120 PC1.0 0x007B7070 XB1.0 ?.
    NiAccumulator();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiAccumulator() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00468230 XB1.2.1 ? PC1.2 F0x004680E0 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
    virtual void StartAccumulating(const NiCamera* pkCamera);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00733830 XB1.2.1 0x8262CF60 PC1.2 0x008ECDA0 PC1.1 0x007B7140 PC1.0 0x007B7090 XB1.0 ?.
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray(NiVisibleArray& kArray) = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool RegisterObject(class NiGeometry * apGeometry) { return false; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00733840 XB1.2.1 ? PC1.2 0x008FE100 PC1.1 0x007B7150 PC1.0 0x007B70A0 XB1.0 ?.
    bool IsAccumulating() const;
protected:
    const NiCamera* m_pkCamera;             // 08. Name src: Gamebryo 1.2.2.6

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00733850 XB1.2.1 ? PC1.2 F0x008FE110 PC1.1 F0x0070CF50 PC1.0 F0x007B70B0 XB1.0 ?.
    void CopyMembers(NiAccumulator* pkDest,
        NiCloningProcess& kCloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

#endif
