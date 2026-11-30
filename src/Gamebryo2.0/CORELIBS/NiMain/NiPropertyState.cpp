// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRendererSpecificProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiShadeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007319E0 XB1.2.1 0x826285D8 PC1.2 0x008FFFA0 PC1.1 0x00772500 PC1.0 0x00772780 XB1.0 ?.
NiPropertyState::NiPropertyState()
{
    Reset();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00731620 XB1.2.1 0x82628300 PC1.2 0x008FFBE0 PC1.1 0x00772160 PC1.0 0x007723E0 XB1.0 ?.
NiPropertyState::NiPropertyState(const NiPropertyState& kState) : NiRefObject()
{
    for (UInt32 i = 0; i < PROPERTY_COUNT; ++i)
        m_aspProps[i] = kState.m_aspProps[i];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007317B0 XB1.2.1 0x82628520 PC1.2 0x008FFD70 PC1.1 0x007722E0 PC1.0 0x00772560 XB1.0 ?.
void NiPropertyState::Reset()
{
    m_aspProps[0] = NiAlphaProperty::GetDefault();
    m_aspProps[2] = NiMaterialProperty::GetDefault();
    m_aspProps[3] = NiRendererSpecificProperty::GetDefault();
    m_aspProps[4] = NiShadeProperty::GetDefault();
    m_aspProps[5] = NiStencilProperty::GetDefault();
    m_aspProps[6] = NiTexturingProperty::GetDefault();
    m_aspProps[7] = NiVertexColorProperty::GetDefault();
    m_aspProps[8] = NiWireframeProperty::GetDefault();
    m_aspProps[9] = NiZBufferProperty::GetDefault();
}

// Donor destructors are empty. Oblivion's embedded version explicitly clears
// the ten smart pointers before their automatic array destruction.
// FUNCTION PC1.2.1 0x00731700 XB1.2.1 ? PC1.2 0x008FFCC0 PC1.1 0x00772230 PC1.0 0x007724B0 XB1.0 ?.
NiPropertyState::~NiPropertyState()
{
    for (UInt32 i = 0; i < PROPERTY_COUNT; ++i)
        m_aspProps[i] = 0;
}

// FUNCTION PC1.2.1 0x00731A70 XB1.2.1 ? PC1.2 0x00900030 PC1.1 ? PC1.0 ? XB1.0 ?.
