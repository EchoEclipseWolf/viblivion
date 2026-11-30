// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAVObjectPalette.h).
#ifndef GAMEBRYO_NIAVOBJECTPALETTE_H
#define GAMEBRYO_NIAVOBJECTPALETTE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

class NiAVObject;
class NiStream;

// Type location src: OR PDB.
// CLASS NiAVObjectPalette. Name src: EXE
class NiAVObjectPalette : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObjectPalette() {}
    // FUNCTION PC1.2.1 0x006C3FD0 XB1.2.1 0x82609E48 PC1.2 0x008E1A80 PC1.1 0x00702CB0 PC1.0 0x00702F10 XB1.0 ?.
    virtual ~NiAVObjectPalette() {}
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C3FB0 XB1.2.1 0x82609E38 PC1.2 F0x0047DBB0 PC1.1 0x00702C90 PC1.0 0x00702EF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00731E80 XB1.2.1 0x826279F8 PC1.2 F0x009744E0 PC1.1 0x007728F0 PC1.0 0x00772B70 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0072FD30 XB1.2.1 0x8262BE68 PC1.2 F0x006F5C60 PC1.1 0x0079EAE0 PC1.0 0x0079ED40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    virtual NiAVObject* GetAVObject(const char* pcName) = 0;
    virtual void SetAVObject(const char* pcName, NiAVObject* pkObj) = 0;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 F0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00733850 XB1.2.1 ? PC1.2 F0x008FE110 PC1.1 F0x0070CF50 PC1.0 F0x007B70B0 XB1.0 ?.
    void CopyMembers(NiAVObjectPalette* dest, NiCloningProcess& cloning);
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

#endif
