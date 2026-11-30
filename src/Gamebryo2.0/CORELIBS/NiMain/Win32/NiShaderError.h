// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderError.h).
#ifndef GAMEBRYO_NISHADERERROR_H
#define GAMEBRYO_NISHADERERROR_H

typedef unsigned int NiShaderError;

// Type location src: Gamebryo 1.2.2.6.
enum NiShaderErrorPrefix
{
    NISHADERERR_GLOBALPREFIX        = 0x0000,
    NISHADERERR_D3DPREFIX           = 0x8000,
    NISHADERERROR_DX8PREFIX         = 0x4000,
    NISHADERERROR_DX9PREFIX         = 0x2000,
    NISHADERERROR_XENONPREFIX        = 0x1000
};

#define NiDeclareShaderError(name, prefix, value)     const NiShaderError name = (NiShaderError)(((prefix) << 16) | (value))
#define NiDeclareGenericShaderError(name, value)     NiDeclareShaderError(name, NISHADERERR_GLOBALPREFIX, (value))

NiDeclareGenericShaderError(NISHADERERR_OK,             0x0000);
NiDeclareGenericShaderError(NISHADERERR_UNKNOWN,        0x0001);
NiDeclareGenericShaderError(NISHADERERR_SHADERNOTFOUND, 0x0100);
// Gamebryo 2.3.0.1 constant-map entry errors.
NiDeclareGenericShaderError(NISHADERERR_ENTRYNOTFOUND,        0x0010);
NiDeclareGenericShaderError(NISHADERERR_DUPLICATEENTRYKEY,    0x0020);
NiDeclareGenericShaderError(NISHADERERR_ENTRYNOTADDED,        0x0030);
NiDeclareGenericShaderError(NISHADERERR_INVALIDMAPPING,       0x0040);
NiDeclareGenericShaderError(NISHADERERR_SETCONSTANTFAILED,    0x0050);
NiDeclareGenericShaderError(NISHADERERR_DYNEFFECTNOTFOUND,    0x0060);

// Type location src: FNV PDB.
// CLASS NiShaderErrorSettings. Name src: Gamebryo 2.3.0.1
class NiShaderErrorSettings
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetAllowDynEffectNotFound() { return ms_bAllowDynEffectNotFound; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetAllowDynEffectNotFound(bool bAllow) { ms_bAllowDynEffectNotFound = bAllow; }

private:
    static bool ms_bAllowDynEffectNotFound;
};

#endif
