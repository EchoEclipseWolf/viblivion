// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h).
#ifndef GAMEBRYO_NI2DBUFFER_H
#define GAMEBRYO_NI2DBUFFER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiPixelFormat;
template <class T> class NiRect;

// Target-measured Ni2DBuffer owner.
// Type location src: FNV PDB.
// CLASS Ni2DBuffer. Name src: EXE
class Ni2DBuffer : public NiObject
{
    friend class NiDX9Renderer;
public:
    typedef UInt16 MultiSamplePreference;

    // Type location src: FNV PDB.
    // CLASS RendererData. Name src: Gamebryo 1.2.2.6
    class RendererData : public NiRefObject
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~RendererData() {}
        virtual UInt32 GetWidth() const = 0;
        virtual UInt32 GetHeight() const = 0;
        virtual const NiPixelFormat* GetPixelFormat() const = 0;
    protected:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        RendererData() {}
    };

protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00731EA0 XB1.2.1 0x82629268 PC1.2 0x00900370 PC1.1 0x00772910 PC1.0 0x00772B90 XB1.0 ?.
    Ni2DBuffer();

public:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x00732050 XB1.2.1 0x82629370 PC1.2 0x00900520 PC1.1 0x00772AB0 PC1.0 0x00772D30 XB1.0 ?.
    static Ni2DBuffer* Create(UInt32 uiWidth, UInt32 uiHeight);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
    // FUNCTION PC1.2.1 0x007320D0 XB1.2.1 0x826293E0 PC1.2 0x009005A0 PC1.1 0x00772B20 PC1.0 0x00772DA0 XB1.0 ?.
    static Ni2DBuffer* Create(UInt32 width, UInt32 height,
        RendererData* rendererData);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0070BD60 XB1.2.1 ? PC1.2 F0x0089CEC0 PC1.1 F0x006C8C00 PC1.0 F0x006C8AD0 XB1.0 ?.
    void SetRendererData(RendererData* pkRendererData);

    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00731E40 XB1.2.1 ? PC1.2 0x00900350 PC1.1 0x007728B0 PC1.0 0x00772B30 XB1.0 ?.
    void ResetDimensions(UInt32 uiWidth, UInt32 uiHeight);

    // Type location src: Gamebryo 2.3.0.1.
    enum CopyFilterPreference
    {
        COPY_FILTER_NONE = 0,
        COPY_FILTER_POINT = 1,
        COPY_FILTER_LINEAR = 2,
        COPY_FILTER_MAX
    };
    static const MultiSamplePreference MULTISAMPLE_NONE = 0x0100;
    static const MultiSamplePreference MULTISAMPLE_2 = 0x0200;
    static const MultiSamplePreference MULTISAMPLE_4 = 0x0400;
    static const MultiSamplePreference MULTISAMPLE_4_ROTATE = 0x0401;

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetWidth() const { return m_uiWidth; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHeight() const { return m_uiHeight; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPixelFormat* GetPixelFormat() const
    {
        return m_spRendererData ? m_spRendererData->GetPixelFormat() : 0;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RendererData* GetRendererData() const { return m_spRendererData; }

    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00731FB0 XB1.2.1 0x826291B8 PC1.2 0x00900480 PC1.1 0x00772A10 PC1.0 0x00772C90 XB1.0 ?.
    virtual bool FastCopy(Ni2DBuffer* pkDest,
        const NiRect<UInt32>* pkSrcRect, UInt32 uiDestX,
        UInt32 uiDestY) const;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00732000 XB1.2.1 0x82629210 PC1.2 0x009004D0 PC1.1 0x00772A60 PC1.0 0x00772CE0 XB1.0 ?.
    virtual bool Copy(Ni2DBuffer* destination,
        const NiRect<UInt32>* sourceRect,
        const NiRect<UInt32>* destinationRect,
        CopyFilterPreference preference) const;

protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00731F80 XB1.2.1 0x82629150 PC1.2 0x00900450 PC1.1 0x007729E0 PC1.0 0x00772C60 XB1.0 ?.
    virtual bool CreateRendererData(const NiPixelFormat& format);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00731EC0 XB1.2.1 ? PC1.2 0x00900390 PC1.1 0x00772930 PC1.0 0x00772BB0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006EBA80 XB1.2.1 0x82632738 PC1.2 F0x00907DF0 PC1.1 F0x00771CD0 PC1.0 F0x00771F60 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007321B0 XB1.2.1 0x826294C8 PC1.2 0x00900680 PC1.1 0x00772BF0 PC1.0 0x00772E70 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // FUNCTION PC1.2.1 0x00731ED0 XB1.2.1 0x826292C8 PC1.2 0x009003A0 PC1.1 0x00772940 PC1.0 0x00772BC0 XB1.0 ?.
    virtual ~Ni2DBuffer();

protected:
    UInt32 m_uiWidth;               // 08. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiHeight;              // 0C. Name src: Gamebryo 2.3.0.1
    NiPointer<RendererData> m_spRendererData; // 10. Name src: Gamebryo 2.3.0.1

public:
    static void GetMSAACountAndQualityFromPref(MultiSamplePreference ePref, 
            unsigned int& uiCount, unsigned int& uiQuality);
    typedef NiPointer<RendererData> RendererDataPtr;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB. Body src: Gamebryo 2.3.0.1 (+{; +}).
    // FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 F0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00731E80 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x007728F0 PC1.0 F0x00772B70 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void Ni2DBuffer::GetMSAACountAndQualityFromPref(
    Ni2DBuffer::MultiSamplePreference ePref, 
    unsigned int& uiCount, unsigned int& uiQuality)
{
    // Count of 0 is not valid.
    uiCount = NiMax((ePref & 0xFF00) >> 8, 1);
    uiQuality = ePref & 0x00FF;
}

#endif
