// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h).
#ifndef GAMEBRYO_NIPROPERTYSTATE_H
#define GAMEBRYO_NIPROPERTYSTATE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiTexturingProperty;
class NiVertexColorProperty;
class NiMaterialProperty;
class NiAlphaProperty;
class NiFogProperty;
class NiRendererSpecificProperty;
class NiShadeProperty;
class NiStencilProperty;
class NiWireframeProperty;
class NiZBufferProperty;

// Oblivion's embedded property state owns ten intrusive property pointers.
// Type location src: OR PDB.
// CLASS NiPropertyState. Name src: EXE
class NiPropertyState : public NiRefObject
{
public:
    enum
    {
        PROPERTY_COUNT = 10,
        ALPHA = 0,
        MATERIAL = 2,
        SHADE = 4,
        TEXTURING = 6,
        VERTEX_COLOR = 7
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMaterialProperty* GetMaterial() const
    {
        return reinterpret_cast<NiMaterialProperty*>(
            static_cast<NiProperty*>(m_aspProps[MATERIAL]));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAlphaProperty* GetAlpha() const
    {
        return reinterpret_cast<NiAlphaProperty*>(
            static_cast<NiProperty*>(m_aspProps[ALPHA]));
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiFogProperty* GetFog() const
    {
        return reinterpret_cast<NiFogProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::FOG]));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiRendererSpecificProperty* GetRendererSpecific() const
    {
        return reinterpret_cast<NiRendererSpecificProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::REND_SPEC]));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiShadeProperty* GetShade() const
    {
        return reinterpret_cast<NiShadeProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::SHADE]));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiStencilProperty* GetStencil() const
    {
        return reinterpret_cast<NiStencilProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::STENCIL]));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiWireframeProperty* GetWireframe() const
    {
        return reinterpret_cast<NiWireframeProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::WIREFRAME]));
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiZBufferProperty* GetZBuffer() const
    {
        return reinterpret_cast<NiZBufferProperty*>(
            static_cast<NiProperty*>(m_aspProps[NiProperty::ZBUFFER]));
    }

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007319E0 XB1.2.1 0x826285D8 PC1.2 0x008FFFA0 PC1.1 0x00772500 PC1.0 0x00772780 XB1.0 ?.
    NiPropertyState();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00731620 XB1.2.1 0x82628300 PC1.2 0x008FFBE0 PC1.1 0x00772160 PC1.0 0x007723E0 XB1.0 ?.
    NiPropertyState(const NiPropertyState& kState);
    // FUNCTION PC1.2.1 0x00731700 XB1.2.1 ? PC1.2 0x008FFCC0 PC1.1 0x00772230 PC1.0 0x007724B0 XB1.0 ?.
    virtual ~NiPropertyState();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiProperty* GetAt(UInt32 index) const
    { return index < PROPERTY_COUNT ? m_aspProps[index].m_pObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiProperty>& operator[](SInt32 index)
    { return m_aspProps[index]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAt(UInt32 index, NiProperty* property)
    { if (index < PROPERTY_COUNT) m_aspProps[index] = property; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00707470 XB1.2.1 0x825B6C68 PC1.2 0x0089CF10 PC1.1 0x006C8C50 PC1.0 0x006C8B20 XB1.0 ?.
    void SetProperty(NiProperty* property)
    {
        if (property && property->Type() <= PROPERTY_COUNT)
            m_aspProps[property->Type()] = property;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007317B0 XB1.2.1 0x82628520 PC1.2 0x008FFD70 PC1.1 0x007722E0 PC1.0 0x00772560 XB1.0 ?.
    void Reset();
    friend class NiScreenPolygon;
    friend class NiAVObject;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturingProperty* GetTexturing() const
    {
        return reinterpret_cast<NiTexturingProperty*>(
            static_cast<NiProperty*>(m_aspProps[TEXTURING]));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiVertexColorProperty* GetVertexColor() const
    {
        return reinterpret_cast<NiVertexColorProperty*>(
            static_cast<NiProperty*>(m_aspProps[VERTEX_COLOR]));
    }

protected:
    NiPointer<NiProperty> m_aspProps[PROPERTY_COUNT]; // 08..2F. Name src: Gamebryo 1.2.2.6
};

#endif
