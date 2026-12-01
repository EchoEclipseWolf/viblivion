// File src: Gamebryo 2.6.0.0 (CoreLibs/NiDX9Renderer/NiD3DUtility.h).
#ifndef GAMEBRYO_NID3DUTILITY_H
#define GAMEBRYO_NID3DUTILITY_H

#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"

// Type location src: FNV PDB.
class NiD3DUtility
{
public:
    // Name src: Gamebryo 2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00761AE0 XB1.2.1 ? PC1.2 0x007D7230 PC1.1 0x006C66A0 PC1.0 0x006C6580 XB1.0 ?.
    static void GetD3DFromNi(D3DMATRIX& kD3D, const NiMatrix3& kNiRot,
        const NiPoint3& kNiTrans, float fNiScale);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007640A0 XB1.2.1 ? PC1.2 0x007D7690 PC1.1 0x006C8DC0 PC1.0 0x006C8C90 XB1.0 ?.
    static void GetD3DFromNi(D3DMATRIX& kD3D, const NiTransform& kNi);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00761B60 XB1.2.1 ? PC1.2 0x0089AA60 PC1.1 0x006C6730 PC1.0 0x006C6610 XB1.0 ?.
    static void GetD3DTransposeFromNi(D3DMATRIX& kD3D, const NiMatrix3& kNiRot,
        const NiPoint3& kNiTrans, float fNiScale);
    // World-space variant without the camera-relative offset.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00761BE0 XB1.2.1 ? PC1.2 0x0089AAE0 PC1.1 0x006C67C0 PC1.0 0x006C66A0 XB1.0 ?.
    static void GetD3DFromNiAbsolute(D3DMATRIX& kD3D, const NiMatrix3& kNiRot,
        const NiPoint3& kNiTrans, float fNiScale);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007825B0 XB1.2.1 0x825EDC90 PC1.2 0x008C3660 PC1.1 0x006E7310 PC1.0 0x006E7470 XB1.0 ?.
    static bool GetSplitPath(const char* pcFilename, char* pcDrive,
        char* pcDir, char* pcFname, char* pcExt);
    // Copies pcSrc into pcDest, reusing the buffer when it is large enough;
    // returns the buffer size.
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007825F0 XB1.2.1 0x825EDCD8 PC1.2 0x008C36A0 PC1.1 0x006E7340 PC1.0 0x006E74A0 XB1.0 ?.
    static unsigned int SetString(char*& pcDest, unsigned int uiDestSize,
        const char* pcSrc);
};

#endif
