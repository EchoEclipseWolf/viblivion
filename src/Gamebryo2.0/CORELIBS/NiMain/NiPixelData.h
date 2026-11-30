// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h).
#ifndef GAMEBRYO_NIPIXELDATA_H
#define GAMEBRYO_NIPIXELDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <stddef.h>

namespace ScreenShot { void TakeScreenShot(const char* apFilename); }

// Type location src: OR PDB.
// CLASS NiPixelData. Name src: EXE
class NiPixelData : public NiObject
{
    friend void ScreenShot::TakeScreenShot(const char* apFilename);
    friend void __cdecl TintUncompressedPixelDataByMipMap(NiPixelData* apData);
    friend class TESSaveLoadGame;
    friend class BSFaceGenImage;
    friend class NiDX9SourceTextureData;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPointer<NiPalette>& GetPalette() const { return m_spPalette; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070E870 XB1.2.1 0x82601F70 PC1.2 0x008D9ED0 PC1.1 0x00708F30 PC1.0 0x00709110 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070E340 XB1.2.1 0x82601A08 PC1.2 0x008D99A0 PC1.1 0x007089D0 PC1.0 0x00708BB0 XB1.0 ?.
    NiPixelData();
public:
    // Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070E560 XB1.2.1 0x82601C00 PC1.2 0x008D9BC0 PC1.1 0x00708C20 PC1.0 0x00708E00 XB1.0 ?.
    NiPixelData(unsigned int uiWidth, unsigned int uiHeight,
        const NiPixelFormat& kDesc, unsigned int uiMipmapLevels = 1,
        unsigned int uiFaces = 1);
    // Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0070E3D0 XB1.2.1 0x82601A88 PC1.2 0x008D9A30 PC1.1 0x00708A50 PC1.0 0x00708C30 XB1.0 ?.
    NiPixelData(const NiPixelData& kSrc);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070E2F0 XB1.2.1 ? PC1.2 0x008D9950 PC1.1 0x00708980 PC1.0 0x00708B60 XB1.0 ?.
    static unsigned int ComputeMipmapLevels(unsigned int uiWidth,
        unsigned int uiHeight);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetWidth(UInt32 uiMipmapLevel = 0, UInt32 uiFace = 0) const
    { return m_puiWidth[uiMipmapLevel]; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHeight(UInt32 uiMipmapLevel = 0, UInt32 uiFace = 0) const
    { return m_puiHeight[uiMipmapLevel]; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPixelFormat& GetPixelFormat() const { return m_kPixelFormat; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPixelStride() const { return m_uiPixelStride; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumMipmapLevels() const { return m_uiMipmapLevels; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumFaces() const { return m_uiFaces; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTotalSizeInBytes() const
    { return m_puiOffsetInBytes[m_uiMipmapLevels] * m_uiFaces; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFaceSizeInBytes() const
    { return m_puiOffsetInBytes[m_uiMipmapLevels]; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSizeInBytes(UInt32 level = 0, UInt32 face = 0) const
    {
        (void)face;
        return m_puiOffsetInBytes[level + 1] - m_puiOffsetInBytes[level];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00411030 PC1.0 0x00411190 XB1.0 ?.
    UInt8* GetPixels(UInt32 level = 0, UInt32 face = 0) const
    {
        return m_pucPixels +
            face * m_puiOffsetInBytes[m_uiMipmapLevels] +
            m_puiOffsetInBytes[level];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPalette(NiPalette* palette) { m_spPalette = palette; }

protected:
    NiPixelFormat m_kPixelFormat;        // 08..4B. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPalette> m_spPalette;    // 4C. Name src: Gamebryo 1.2.2.6
    UInt8* m_pucPixels;                  // 50. Name src: Gamebryo 1.2.2.6
    UInt32* m_puiWidth;                  // 54. Name src: Gamebryo 1.2.2.6
    UInt32* m_puiHeight;                 // 58. Name src: Gamebryo 1.2.2.6
    UInt32* m_puiOffsetInBytes;          // 5C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMipmapLevels;             // 60. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPixelStride;               // 64. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRevID;                     // 68. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFaces;                     // 6C. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070E3C0 XB1.2.1 0x82601A78 PC1.2 0x008D9A20 PC1.1 0x00708A40 PC1.0 0x00708C20 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0070EAF0 XB1.2.1 0x82602008 PC1.2 0x008DA150 PC1.1 0x00709120 PC1.0 0x00709300 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070E8E0 XB1.2.1 0x826017B0 PC1.2 0x008D9F40 PC1.1 0x00708F90 PC1.0 0x00709170 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070E940 XB1.2.1 0x82601800 PC1.2 0x008D9FA0 PC1.1 0x00708FF0 PC1.0 0x007091D0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070ECD0 XB1.2.1 0x82602238 PC1.2 0x008DA330 PC1.1 0x00709300 PC1.0 0x007094E0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070E970 XB1.2.1 0x82601870 PC1.2 0x008D9FD0 PC1.1 0x00709020 PC1.0 0x00709200 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070EE40 XB1.2.1 0x82602400 PC1.2 0x008DA4A0 PC1.1 0x00709460 PC1.0 0x00709640 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070E7B0 XB1.2.1 0x82601EC0 PC1.2 0x008D9E10 PC1.1 0x00708E80 PC1.0 0x00709060 XB1.0 ?.
    virtual ~NiPixelData();

protected:
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x00732280 XB1.2.1 0x8262B208 PC1.2 0x00901EE0 PC1.1 0x007A09E0 PC1.0 0x007A0B90 XB1.0 ?.
    void AllocateData(unsigned int uiLevels, unsigned int uiFaces,
        unsigned int uiBytes);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007322D0 XB1.2.1 0x8262B268 PC1.2 0x00901F30 PC1.1 0x007A0A30 PC1.0 0x007A0BE0 XB1.0 ?.
    void FreeData();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkAsChanged();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetRevisionID() const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiPixelData::GetRevisionID() const
{
    return m_uiRevID;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPixelData::MarkAsChanged()
{
    m_uiRevID++;
}

// Type location src: inferred.
struct NiPixelDataLayoutCheck
{
};

#endif
