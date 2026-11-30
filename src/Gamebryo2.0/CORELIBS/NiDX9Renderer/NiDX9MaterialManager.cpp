// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9MaterialManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9MaterialManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"

// Inlined into SetCurrentMaterial.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDX9MaterialManager::MaterialEntry::MaterialEntry(
    const NiMaterialProperty& kMat)
{
    m_uiRevID = 0;

    Update(kMat);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007616D0 XB1.2.1 ? PC1.2 F0x008FB380 PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
NiDX9MaterialManager::NiDX9MaterialManager()
{
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007808C0 XB1.2.1 ? PC1.2 0x008C1C30 PC1.1 0x006E5720 PC1.0 0x006E58B0 XB1.0 ?.
bool NiDX9MaterialManager::MaterialEntry::Update(
    const NiMaterialProperty& kMat)
{
    unsigned int uiRevID = kMat.GetRevisionID();

    if (m_uiRevID != uiRevID)
    {
        m_uiRevID = uiRevID;

        const NiColor& kEmissive = kMat.GetEmittance();
        const NiColor& kAmbient = kMat.GetAmbientColor();
        const NiColor& kDiffuse = kMat.GetDiffuseColor();
        const NiColor& kSpecular = kMat.GetSpecularColor();
        float fAlpha = kMat.GetAlpha();

        m_kD3DMat.Emissive.r = kEmissive.r;
        m_kD3DMat.Emissive.g = kEmissive.g;
        m_kD3DMat.Emissive.b = kEmissive.b;
        m_kD3DMat.Emissive.a = fAlpha;

        m_kD3DMat.Ambient.r = kAmbient.r;
        m_kD3DMat.Ambient.g = kAmbient.g;
        m_kD3DMat.Ambient.b = kAmbient.b;
        m_kD3DMat.Ambient.a = fAlpha;

        m_kD3DMat.Diffuse.r = kDiffuse.r;
        m_kD3DMat.Diffuse.g = kDiffuse.g;
        m_kD3DMat.Diffuse.b = kDiffuse.b;
        m_kD3DMat.Diffuse.a = fAlpha;

        m_kD3DMat.Specular.r = kSpecular.r;
        m_kD3DMat.Specular.g = kSpecular.g;
        m_kD3DMat.Specular.b = kSpecular.b;
        m_kD3DMat.Specular.a = fAlpha;

        m_kD3DMat.Power = kMat.GetShineness();

        return true;
    }
    else
        return false;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780990 XB1.2.1 ? PC1.2 0x008C1D00 PC1.1 0x006E5820 PC1.0 0x006E59B0 XB1.0 ?.
NiDX9MaterialManager::~NiDX9MaterialManager()
{
    PurgeMaterial(NiMaterialProperty::GetDefault());
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780A20 XB1.2.1 ? PC1.2 0x008C1D90 PC1.1 0x006E58B0 PC1.0 0x006E5A40 XB1.0 ?.
void NiDX9MaterialManager::Initialize()
{
    m_pkCurrentMaterial = NULL;

    SetCurrentMaterial(*NiMaterialProperty::GetDefault());

    m_bChanged = true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
D3DMATERIAL9* NiDX9MaterialManager::GetCurrentMaterial()
{
    return m_pkCurrentMaterial->GetD3DMaterial();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007809C0 XB1.2.1 ? PC1.2 0x008C1D30 PC1.1 0x006E5850 PC1.0 0x006E59E0 XB1.0 ?.
void NiDX9MaterialManager::SetCurrentMaterial(NiMaterialProperty& kMat)
{
    MaterialEntry* pkNew = (MaterialEntry*)kMat.GetRendererData();

    if (pkNew == NULL)
    {
        pkNew = new MaterialEntry(kMat);

        kMat.SetRendererData(pkNew);
        m_bChanged = true;
    }

    assert(pkNew);

    if (pkNew->Update(kMat))
        m_bChanged = true;

    if (pkNew != m_pkCurrentMaterial)
    {
        D3DMATERIAL9* pkMat = pkNew->GetD3DMaterial();

        m_bChanged = true;
        m_pkCurrentMaterial = pkNew;
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780940 XB1.2.1 ? PC1.2 0x008C1CB0 PC1.1 0x006E57D0 PC1.0 0x006E5960 XB1.0 ?.
void NiDX9MaterialManager::UpdateToDevice(LPDIRECT3DDEVICE9 pkD3DDevice9)
{
    if (m_bChanged)
    {
        assert(m_pkCurrentMaterial);
    
        m_bChanged = false;

        pkD3DDevice9->SetMaterial(m_pkCurrentMaterial->GetD3DMaterial());
    }
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780960 XB1.2.1 ? PC1.2 0x008C1CD0 PC1.1 0x006E57F0 PC1.0 0x006E5980 XB1.0 ?.
void NiDX9MaterialManager::PurgeMaterial(NiMaterialProperty* pkMaterial)
{
    if (pkMaterial)
    {
        MaterialEntry* pkEntry = 
            (MaterialEntry*)pkMaterial->GetRendererData();

        if (pkEntry)
        {
            pkMaterial->SetRendererData(NULL);

            if (pkEntry == m_pkCurrentMaterial)
                m_pkCurrentMaterial = NULL;

            delete pkEntry;
        }
    }
}
