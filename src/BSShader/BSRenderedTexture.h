// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSRenderedTexture.h).
#ifndef GAMEBRYO_BSRENDEREDTEXTURE_H
#define GAMEBRYO_BSRENDEREDTEXTURE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Types.h"

class NiRenderTargetGroup;
class NiRenderedTexture;
class NiDepthStencilBuffer;

// Type location src: FNV PDB.
// CLASS BSRenderedTexture. Name src: EXE
class BSRenderedTexture : public NiRefObject
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D6BD0 XB1.2.1 0x826DD118 PC1.2 0x007E5C00 PC1.1 0x0087AC90 PC1.0 0x0087AAC0 XB1.0 ?.
    BSRenderedTexture(NiRenderedTexture* apTexture = 0, bool abCreateDepth = false, NiDepthStencilBuffer* apDepth = 0);
    // FUNCTION PC1.2.1 0x007D6E40 XB1.2.1 0x826DD3B8 PC1.2 0x007E5E70 PC1.1 0x0087AF50 PC1.0 0x0087AD80 XB1.0 ?.
    virtual ~BSRenderedTexture();

    // Frame helpers that start or finish a frame around the render target
    // group stack.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D71C0 XB1.2.1 0x826DD900 PC1.2 0x007E61F0 PC1.1 0x0087B300 PC1.0 0x0087B130 XB1.0 ?.
    static void Start(UInt32 clearMode, NiRenderTargetGroup* group);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7280 XB1.2.1 0x826DD990 PC1.2 0x007E62B0 PC1.1 0x0087B3D0 PC1.0 0x0087B200 XB1.0 ?.
    static void StartOffscreen(UInt32 clearMode, NiRenderTargetGroup* group);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007D72D0 XB1.2.1 0x826DD9E0 PC1.2 0x007E6300 PC1.1 0x0087B420 PC1.0 0x0087B250 XB1.0 ?.
    static void StopOffscreen();

    // Null-safe: callers pass a possibly null texture.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00405A30 XB1.2.1 0x8211B598 PC1.2 0x004059E0 PC1.1 0x00405390 PC1.0 0x004053A0 XB1.0 ?.
    NiRenderedTexture* GetTexture();
    // Returns the group for the cube face being rendered, or the only group.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007D6FE0 XB1.2.1 0x826DD5F0 PC1.2 0x007E6010 PC1.1 0x0087B0D0 PC1.0 0x0087AF00 XB1.0 ?.
    NiRenderTargetGroup* GetRenderTargetGroup();
    // Null-safe size of the rendered texture.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetWidth() { return m_spRenderedTexture ? m_spRenderedTexture->GetWidth() : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHeight() { return m_spRenderedTexture ? m_spRenderedTexture->GetHeight() : 0; }

    NiPointer<NiRenderTargetGroup> aspRenderTargetGroups[6]; // 08. Name src: inferred
    NiPointer<NiRenderedTexture> m_spRenderedTexture;         // 20. Name src: inferred
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D6F40 XB1.2.1 0x826DD588 PC1.2 0x007E5F70 PC1.1 0x0087B040 PC1.0 0x0087AE70 XB1.0 ?.
    static BSRenderedTexture* Create(UInt32 aiWidth, UInt32 aiHeight, NiTexture::FormatPrefs& arPrefs, bool abDepthBuffer, NiDepthStencilBuffer* apSharedDepthBuffer);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007D7150 XB1.2.1 0x826DD848 PC1.2 0x007E6180 PC1.1 0x0087B290 PC1.0 0x0087B0C0 XB1.0 ?.
    static void EndAll();
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007D70A0 XB1.2.1 0x826DD6E0 PC1.2 0x007E60D0 PC1.1 0x0087B1F0 PC1.0 0x0087B020 XB1.0 ?.
void PushRenderTargetGroup(NiRenderTargetGroup* apGroup, UInt32 auiClearMode);
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D7110 XB1.2.1 0x826DD7A0 PC1.2 0x007E6140 PC1.1 0x0087B250 PC1.0 0x0087B080 XB1.0 ?.
void PopRenderTargetGroups();
// Name src: inferred.
// FUNCTION PC1.2.1 0x007D7210 XB1.2.1 0x826DD950 PC1.2 0x007E6240 PC1.1 0x0087B350 PC1.0 0x0087B180 XB1.0 ?.
void EndAndDisplayFrame();

#endif
