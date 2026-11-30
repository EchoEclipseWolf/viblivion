// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DUtility.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"

// Name src: Gamebryo 2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00761AE0 XB1.2.1 ? PC1.2 0x007D7230 PC1.1 0x006C66A0 PC1.0 0x006C6580 XB1.0 ?.
void NiD3DUtility::GetD3DFromNi(D3DMATRIX& kD3D, const NiMatrix3& kNiRot,
    const NiPoint3& kNiTrans, float fNiScale)
{
    // 2.0 renders camera-relative: the translation is offset by the camera
    // location and the fourth column is left to the caller.
    kD3D._11 = kNiRot.GetEntry(0, 0) * fNiScale;
    kD3D._12 = kNiRot.GetEntry(1, 0) * fNiScale;
    kD3D._13 = kNiRot.GetEntry(2, 0) * fNiScale;
    kD3D._21 = kNiRot.GetEntry(0, 1) * fNiScale;
    kD3D._22 = kNiRot.GetEntry(1, 1) * fNiScale;
    kD3D._23 = kNiRot.GetEntry(2, 1) * fNiScale;
    kD3D._31 = kNiRot.GetEntry(0, 2) * fNiScale;
    kD3D._32 = kNiRot.GetEntry(1, 2) * fNiScale;
    kD3D._33 = kNiRot.GetEntry(2, 2) * fNiScale;
    kD3D._41 = kNiTrans.x - NiRenderer::PosAdjust.x;
    kD3D._42 = kNiTrans.y - NiRenderer::PosAdjust.y;
    kD3D._43 = kNiTrans.z - NiRenderer::PosAdjust.z;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00761B60 XB1.2.1 ? PC1.2 0x0089AA60 PC1.1 0x006C6730 PC1.0 0x006C6610 XB1.0 ?.
void NiD3DUtility::GetD3DTransposeFromNi(D3DMATRIX& kD3D, const NiMatrix3& kNiRot, const NiPoint3& kNiTrans, float fNiScale)
{
    kD3D._11 = kNiRot.GetEntry(0, 0) * fNiScale;
    kD3D._12 = kNiRot.GetEntry(0, 1) * fNiScale;
    kD3D._13 = kNiRot.GetEntry(0, 2) * fNiScale;
    kD3D._21 = kNiRot.GetEntry(1, 0) * fNiScale;
    kD3D._22 = kNiRot.GetEntry(1, 1) * fNiScale;
    kD3D._23 = kNiRot.GetEntry(1, 2) * fNiScale;
    kD3D._31 = kNiRot.GetEntry(2, 0) * fNiScale;
    kD3D._32 = kNiRot.GetEntry(2, 1) * fNiScale;
    kD3D._33 = kNiRot.GetEntry(2, 2) * fNiScale;
    kD3D._14 = kNiTrans.x - NiRenderer::PosAdjust.x;
    kD3D._24 = kNiTrans.y - NiRenderer::PosAdjust.y;
    kD3D._34 = kNiTrans.z - NiRenderer::PosAdjust.z;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00761BE0 XB1.2.1 ? PC1.2 0x0089AAE0 PC1.1 0x006C67C0 PC1.0 0x006C66A0 XB1.0 ?.
void NiD3DUtility::GetD3DFromNiAbsolute(D3DMATRIX& kD3D,
    const NiMatrix3& kNiRot, const NiPoint3& kNiTrans, float fNiScale)
{
    kD3D._11 = kNiRot.GetEntry(0, 0) * fNiScale;
    kD3D._12 = kNiRot.GetEntry(1, 0) * fNiScale;
    kD3D._13 = kNiRot.GetEntry(2, 0) * fNiScale;
    kD3D._21 = kNiRot.GetEntry(0, 1) * fNiScale;
    kD3D._22 = kNiRot.GetEntry(1, 1) * fNiScale;
    kD3D._23 = kNiRot.GetEntry(2, 1) * fNiScale;
    kD3D._31 = kNiRot.GetEntry(0, 2) * fNiScale;
    kD3D._32 = kNiRot.GetEntry(1, 2) * fNiScale;
    kD3D._33 = kNiRot.GetEntry(2, 2) * fNiScale;
    kD3D._41 = kNiTrans.x;
    kD3D._42 = kNiTrans.y;
    kD3D._43 = kNiTrans.z;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007825B0 XB1.2.1 0x825EDC90 PC1.2 0x008C3660 PC1.1 0x006E7310 PC1.0 0x006E7470 XB1.0 ?.
bool NiD3DUtility::GetSplitPath(const char* pcFilename, char* pcDrive, char* pcDir, char* pcFname, char* pcExt)
{
#if _MSC_VER >= 1400
    _splitpath_s(pcFilename, pcDrive, _MAX_DRIVE, pcDir, _MAX_PATH,
        pcFname, _MAX_PATH, pcExt, _MAX_EXT);
#else //#if _MSC_VER >= 1400
    _splitpath(pcFilename, pcDrive, pcDir, pcFname, pcExt);
#endif //#if _MSC_VER >= 1400
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007825F0 XB1.2.1 0x825EDCD8 PC1.2 0x008C36A0 PC1.1 0x006E7340 PC1.0 0x006E74A0 XB1.0 ?.
unsigned int NiD3DUtility::SetString(char*& pcDest, unsigned int uiDestSize, const char* pcSrc)
{
    if (pcSrc && pcSrc[0] != '\0')
    {
        unsigned int uiSrcSize = strlen(pcSrc) + 1;
        if (pcDest)
        {
            // See if the length is ok
            if (uiDestSize <= uiSrcSize)
            {
                NiFree(pcDest);
                pcDest = 0;
            }
        }

        if (!pcDest)
        {
            pcDest = NiAlloc(char, uiSrcSize);
            uiDestSize = uiSrcSize;
        }

        NiStrcpy(pcDest, uiDestSize, pcSrc);
        return uiDestSize;
    }
    else
    {
        NiFree(pcDest);
        pcDest = 0;
        return 0;
    }
}
