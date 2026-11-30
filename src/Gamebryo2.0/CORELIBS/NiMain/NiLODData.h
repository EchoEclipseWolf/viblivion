// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLODData.h).
#ifndef GAMEBRYO_NILODDATA_H
#define GAMEBRYO_NILODDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

class NiCamera;
class NiLODNode;

// Type location src: OR PDB.
// CLASS NiLODData. Name src: EXE
class NiLODData : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00738780 XB1.2.1 0x82632740 PC1.2 0x00907DD0 PC1.1 0x007A1EE0 PC1.0 0x007A2090 XB1.0 ?.
    NiDeclareRTTI;

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738760 XB1.2.1 0x82619778 PC1.2 0x00907DB0 PC1.1 0x007A1EC0 PC1.0 0x007A2070 XB1.0 ?.
    NiLODData();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738790 XB1.2.1 0x82632728 PC1.2 0x00907DE0 PC1.1 0x007A1EF0 PC1.0 0x007A20A0 XB1.0 ?.
    virtual ~NiLODData();

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);

    virtual int GetLODLevel(const NiCamera* camera, NiLODNode* lod) const = 0;
    virtual void UpdateWorldData(NiLODNode* pkLOD) = 0;
    virtual NiLODData* Duplicate() = 0;
    virtual int GetLODIndex(int iLODLevel) const = 0;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
