// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DError.h).
#ifndef GAMEBRYO_NID3DERROR_H
#define GAMEBRYO_NID3DERROR_H

#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderError.h"

typedef NiShaderError NiD3DError;

#define NiDeclareD3DShaderError(name, value)     NiDeclareShaderError(name, NISHADERERR_D3DPREFIX, (value))

NiDeclareD3DShaderError(NID3DERR_ENTRYNOTFOUND,        0x0010);
NiDeclareD3DShaderError(NID3DERR_DUPLICATEENTRYKEY,    0x0020);
NiDeclareD3DShaderError(NID3DERR_ENTRYNOTADDED,        0x0030);
NiDeclareD3DShaderError(NID3DERR_INVALIDMAPPING,       0x0040);
NiDeclareD3DShaderError(NID3DERR_SETCONSTANTFAILED,    0x0050);

#endif
