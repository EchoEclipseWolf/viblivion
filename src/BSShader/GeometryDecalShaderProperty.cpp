// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/geometrydecalshaderproperty.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/GeometryDecalShaderProperty.h"
#include "BSShader/SkyShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// INIT PC1.2.1 0x00A11FE0 XB1.2.1 ? PC1.2 0x00A055B0 PC1.1 0x009EEC20 PC1.0 0x009DD590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B47884 XB1.2.1 0x82A8BD84 PC1.2 0x00BA3404 PC1.1 0x00B6D834 PC1.0 0x00B53B9C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(GeometryDecalShaderProperty, BSShaderLightingProperty);

// FUNCTION PC1.2.1 0x00864780 XB1.2.1 0x8276E650 PC1.2 0x00873BE0 PC1.1 0x0090BCC0 PC1.0 0x0090B7F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00864750 XB1.2.1 0x8276E600 PC1.2 0x00873BB0 PC1.1 0x0090BC80 PC1.0 0x0090B7B0 XB1.0 ?.
GeometryDecalShaderProperty::GeometryDecalShaderProperty()
{
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864900 XB1.2.1 0x8276E7C0 PC1.2 0x00873D60 PC1.1 0x0090BE30 PC1.0 0x0090B960 XB1.0 ?.
void GeometryDecalShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderLightingProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(SkyShaderProperty::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008647B0 XB1.2.1 0x8276E6B0 PC1.2 0x00873C10 PC1.1 0x0090BCE0 PC1.0 0x0090B810 XB1.0 ?.
NiObject* GeometryDecalShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    GeometryDecalShaderProperty* pClone = new GeometryDecalShaderProperty;
    BSShaderLightingProperty::CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00864830 XB1.2.1 0x8276E710 PC1.2 0x00873C90 PC1.1 0x0090BD60 PC1.0 0x0090B890 XB1.0 ?.
BSShaderProperty::RenderPassList* GeometryDecalShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if ((UInt16)BSShaderManager::usRenderMode == 5)
        return 0;
    if (iLastRenderPassState != aiEnabledPasses)
    {
        ClearRenderPasses();
        RenderPass* pPass = new RenderPass(apGeom, BSSM_GEOMDECAL, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
        iLastRenderPassState = ((UInt16)BSShaderManager::usRenderMode << 8) | aiEnabledPasses;
    }
    return &pRenderPassList;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0073FD50 XB1.2.1 ? PC1.2 F0x004A5520 PC1.1 F0x0081E460 PC1.0 F0x00632E30 XB1.0 ?.
SInt32 GeometryDecalShaderProperty::GetShaderPropertyType()
{
    return 3;
}
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
bool GeometryDecalShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    return true;
}
