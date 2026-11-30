// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9MaterialManager.h).
#ifndef GAMEBRYO_NIDX9MATERIALMANAGER_H
#define GAMEBRYO_NIDX9MATERIALMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Types.h"

class NiMaterialProperty;

// CLASS NiDX9MaterialManager. Name src: Gamebryo 2.3.0.1
// Embedded by value in NiD3DRenderState at +F8.
// Type location src: Gamebryo 2.3.0.1.
class NiDX9MaterialManager
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
    NiDX9MaterialManager();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780990 XB1.2.1 ? PC1.2 0x008C1D00 PC1.1 0x006E5820 PC1.0 0x006E59B0 XB1.0 ?.
    ~NiDX9MaterialManager();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    D3DMATERIAL9* GetCurrentMaterial();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007809C0 XB1.2.1 ? PC1.2 0x008C1D30 PC1.1 0x006E5850 PC1.0 0x006E59E0 XB1.0 ?.
    void SetCurrentMaterial(NiMaterialProperty& kMat);

    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780940 XB1.2.1 ? PC1.2 0x008C1CB0 PC1.1 0x006E57D0 PC1.0 0x006E5960 XB1.0 ?.
    void UpdateToDevice(LPDIRECT3DDEVICE9 pkD3DDevice9);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780960 XB1.2.1 ? PC1.2 0x008C1CD0 PC1.1 0x006E57F0 PC1.0 0x006E5980 XB1.0 ?.
    void PurgeMaterial(NiMaterialProperty* pkMaterial);

    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780A20 XB1.2.1 ? PC1.2 0x008C1D90 PC1.1 0x006E58B0 PC1.0 0x006E5A40 XB1.0 ?.
    void Initialize();

protected:
    // Type location src: inferred.
    class MaterialEntry
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MaterialEntry(const NiMaterialProperty& kMat);

        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x007808C0 XB1.2.1 ? PC1.2 0x008C1C30 PC1.1 0x006E5720 PC1.0 0x006E58B0 XB1.0 ?.
        bool Update(const NiMaterialProperty& kMat);

        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        D3DMATERIAL9* GetD3DMaterial() { return &m_kD3DMat; }

    protected:
        D3DMATERIAL9 m_kD3DMat;  // 00. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiRevID;        // 44. Name src: Gamebryo 1.2.2.6
    };

    MaterialEntry* m_pkCurrentMaterial; // 00. Name src: Gamebryo 1.2.2.6
    bool m_bChanged;                    // 04. Name src: Gamebryo 1.2.2.6
};

#endif
