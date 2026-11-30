// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h).
#ifndef GAMEBRYO_NIRENDERTARGETGROUP_H
#define GAMEBRYO_NIRENDERTARGETGROUP_H

#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"

class NiRenderer;

// Type location src: OR PDB.
// CLASS NiRenderTargetGroup. Name src: EXE
class NiRenderTargetGroup : public NiObject
{
public:
    // Type location src: FNV PDB.
    // CLASS RendererData. Name src: Gamebryo 1.2.2.6
    class RendererData
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~RendererData() {}
    };

protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A20A0 XB1.2.1 0x82627AD8 PC1.2 0x008FF860 PC1.1 0x00771F40 PC1.0 0x007721C0 XB1.0 ?.
    NiRenderTargetGroup();
public:
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A2130 XB1.2.1 0x82627E10 PC1.2 0x008FF8F0 PC1.1 0x00771FD0 PC1.0 0x00772250 XB1.0 ?.
    static NiRenderTargetGroup* Create(UInt32 uiNumBuffers,
        NiRenderer* pkRenderer);
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A21D0 XB1.2.1 0x82627EA0 PC1.2 0x008FF990 PC1.1 0x00772060 PC1.0 0x007722E0 XB1.0 ?.
    static NiRenderTargetGroup* Create(Ni2DBuffer* pkBuffer,
        NiRenderer* pkRenderer, NiDepthStencilBuffer* pkDepthStencilBuffer);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A1F10 XB1.2.1 0x82627B38 PC1.2 0x008FF6D0 PC1.1 0x00771D80 PC1.0 0x00772010 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A2290 XB1.2.1 0x82627FB0 PC1.2 0x008FFA50 PC1.1 0x00772110 PC1.0 0x00772390 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A1F20 XB1.2.1 0x82627A28 PC1.2 0x008FF6E0 PC1.1 0x00771D90 PC1.0 0x00772020 XB1.0 ?.
    virtual UInt32 GetWidth(UInt32 uiIndex) const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A1F40 XB1.2.1 0x82627A50 PC1.2 0x008FF700 PC1.1 0x00771DB0 PC1.0 0x00772040 XB1.0 ?.
    virtual UInt32 GetHeight(UInt32 uiIndex) const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A1F60 XB1.2.1 0x82627A78 PC1.2 0x008FF720 PC1.1 0x00771DD0 PC1.0 0x00772060 XB1.0 ?.
    virtual UInt32 GetDepthStencilWidth() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A1F70 XB1.2.1 0x82627A98 PC1.2 0x008FF730 PC1.1 0x00771DE0 PC1.0 0x00772070 XB1.0 ?.
    virtual UInt32 GetDepthStencilHeight() const;
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A1F80 XB1.2.1 0x82627C50 PC1.2 0x008FF740 PC1.1 0x00771DF0 PC1.0 0x00772080 XB1.0 ?.
    virtual const NiPixelFormat* GetPixelFormat(UInt32 uiIndex) const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A1FB0 XB1.2.1 0x82627CB0 PC1.2 0x008FF770 PC1.1 0x00771E10 PC1.0 0x007720A0 XB1.0 ?.
    virtual const NiPixelFormat* GetDepthStencilPixelFormat() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 ? PC1.2 F0x004BCE80 PC1.1 F0x0061B8B0 PC1.0 F0x0061BB20 XB1.0 ?.
    virtual UInt32 GetBufferCount() const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x009A1FD0 XB1.2.1 0x82627D08 PC1.2 0x008FF790 PC1.1 0x00771E30 PC1.0 0x007720C0 XB1.0 ?.
    virtual bool AttachBuffer(Ni2DBuffer* pkBuffer, UInt32 uiIndex);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x009A2000 XB1.2.1 0x82627D70 PC1.2 0x008FF7C0 PC1.1 0x00771EA0 PC1.0 0x00772130 XB1.0 ?.
    virtual bool AttachDepthStencilBuffer(NiDepthStencilBuffer* pkDepthBuffer);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A2060 XB1.2.1 ? PC1.2 0x008FF820 PC1.1 0x00771EF0 PC1.0 0x00772180 XB1.0 ?.
    virtual Ni2DBuffer* GetBuffer(UInt32 uiIndex) const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x004D9B40 XB1.2.1 0x82627AD0 PC1.2 0x004D9B40 PC1.1 0x00771F00 PC1.0 F0x007FF0E0 XB1.0 ?.
    virtual NiDepthStencilBuffer* GetDepthStencilBuffer() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool HasDepthStencil() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x004B2360 XB1.2.1 0x8285A2A8 PC1.2 0x004A6BB0 PC1.1 0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
    virtual const RendererData* GetRendererData() const;
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x009A1E30 XB1.2.1 0x826279A0 PC1.2 0x008FF5E0 PC1.1 0x00771CA0 PC1.0 0x00771F30 XB1.0 ?.
    virtual void SetRendererData(RendererData* pkRendererData);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A2070 XB1.2.1 0x82627DC8 PC1.2 0x008FF830 PC1.1 0x00771F10 PC1.0 0x00772190 XB1.0 ?.
    virtual Ni2DBuffer::RendererData* GetBufferRendererData(UInt32 uiIndex) const;
    // Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NULL -> 0).
    // FUNCTION PC1.2.1 0x009A2090 XB1.2.1 0x82627DF0 PC1.2 0x008FF850 PC1.1 0x00771F30 PC1.0 0x007721B0 XB1.0 ?.
    virtual Ni2DBuffer::RendererData* GetDepthStencilBufferRendererData() const;
    // FUNCTION PC1.2.1 0x009A1E60 XB1.2.1 0x82627B48 PC1.2 0x008FF620 PC1.1 0x00771CE0 PC1.0 0x00771F70 XB1.0 ?.
    virtual ~NiRenderTargetGroup();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00731E80 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x007728F0 PC1.0 F0x00772B70 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 ? PC1.2 F0x00907DF0 PC1.1 0x00771CD0 PC1.0 0x00771F60 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);

protected:
    NiPointer<Ni2DBuffer> m_aspBuffers[4];  // Name src: Gamebryo 2.3.0.1
    UInt32 m_uiNumBuffers;  // Name src: Gamebryo 2.3.0.1
    NiPointer<NiDepthStencilBuffer> m_spDepthStencilBuffer;  // Name src: Gamebryo 2.3.0.1
    RendererData* m_pkRendererData;  // Name src: Gamebryo 2.3.0.1
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (+{; +}).
    // FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 F0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
public:
    enum
    {
        MAX_RENDER_BUFFERS = 4,
    };
};

#endif
