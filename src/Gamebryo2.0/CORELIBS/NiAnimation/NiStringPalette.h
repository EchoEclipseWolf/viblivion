// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.h).
#ifndef GAMEBRYO_NISTRINGPALETTE_H
#define GAMEBRYO_NISTRINGPALETTE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiStringPalette. Name src: EXE
class NiStringPalette : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7AD0 XB1.2.1 0x8267F3D8 PC1.2 0x00974170 PC1.1 0x00777BF0 PC1.0 0x00777E80 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStringPalette();
public:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006C5D80 XB1.2.1 0x826675E8 PC1.2 0x00960B20 PC1.1 0x00711500 PC1.0 0x00711750 XB1.0 ?.
    explicit NiStringPalette(UInt32 uiAllocatedSize);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00711980 PC1.0 0x00711B80 XB1.0 ?.
    virtual ~NiStringPalette();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C5E10 XB1.2.1 ? PC1.2 0x00960BB0 PC1.1 0x00711580 PC1.0 0x007117D0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006D7CF0 XB1.2.1 0x8267F4F8 PC1.2 0x00974370 PC1.1 0x00777D40 PC1.0 0x00777FD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7C50 XB1.2.1 0x8267F450 PC1.2 0x009742D0 PC1.1 0x00777CB0 PC1.0 0x00777F40 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D7B50 XB1.2.1 0x8267F328 PC1.2 0x00974200 PC1.1 0x00777C60 PC1.0 0x00777EF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetBasePointer() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (uiStringLocation -> const unsigned int uiNewOffset; uiStringLocation -> uiNewOffset; uiStringLocation -> uiNewOffset).
    // FUNCTION PC1.2.1 0x006C6270 XB1.2.1 0x82668620 PC1.2 0x00960FC0 PC1.1 0x007119A0 PC1.0 0x00711BA0 XB1.0 ?.
    UInt32 AddString(const char* pcString);

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006C5E20 XB1.2.1 ? PC1.2 0x00960BC0 PC1.1 0x00711590 PC1.0 0x007117E0 XB1.0 ?.
    bool FindString(const char* string, UInt32& offset);
    // Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x006C5EA0 XB1.2.1 ? PC1.2 0x00960C40 PC1.1 0x00711610 PC1.0 0x00711860 XB1.0 ?.
    void ReallocateBuffer();

    char* m_pcBuffer;                   // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiAllocatedSize;           // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiEndOfBuffer;             // 10. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

// Type location src: inferred.
struct NiStringPaletteLayoutCheck
{
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiStringPalette.inl"

#endif
