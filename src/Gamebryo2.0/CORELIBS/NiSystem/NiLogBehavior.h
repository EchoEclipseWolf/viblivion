// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiLogBehavior.h).
#ifndef GAMEBRYO_NILOGBEHAVIOR_H
#define GAMEBRYO_NILOGBEHAVIOR_H

// Type location src: OR PDB.
// CLASS NiLogBehavior. Name src: EXE
class NiLogBehavior
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void Initialize();

    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748A30 XB1.2.1 ? PC1.2 0x008C5650 PC1.1 0x007B4F90 PC1.0 0x007B4EC0 XB1.0 ?.
    static NiLogBehavior* Get();
private:
    // GLOBAL PC1.2.1 0x00B27EEC XB1.2.1 ? PC1.2 0x00B2C200 PC1.1 0x00AE6BAC PC1.0 0x00AD159C XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiLogBehavior* ms_pkSingleton;
};

// Type location src: OR PDB.
// CLASS NiMemoryLogBehavior. Name src: EXE
class NiMemoryLogBehavior : public NiLogBehavior
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748A40 XB1.2.1 0x8263FF00 PC1.2 0x008C5660 PC1.1 0x007B4FA0 PC1.0 0x007B4ED0 XB1.0 ?.
    virtual void Initialize();
};

// Type location src: OR PDB.
// CLASS NiProfileLogBehavior. Name src: EXE
class NiProfileLogBehavior : public NiLogBehavior
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00748A80 XB1.2.1 0x8263FF60 PC1.2 0x008C56A0 PC1.1 0x007B4FE0 PC1.0 0x007B4F10 XB1.0 ?.
    virtual void Initialize();
};

#endif
