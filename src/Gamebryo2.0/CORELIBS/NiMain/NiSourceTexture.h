// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h).
#ifndef GAMEBRYO_NISOURCETEXTURE_H
#define GAMEBRYO_NISOURCETEXTURE_H

#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"

class NiPixelData;

class NiObject;

class NiStream;

// CLASS NiSourceTexture. Name src: EXE
class NiPersistentSrcTextureRendererData;

class NiTexture;
class NiDX9TextureData;
class NiDX9Renderer;
// Type location src: OR PDB.
class NiSourceTexture : public NiTexture
{
    friend class BSShaderManager;
    friend NiDX9TextureData* NiDX9SourceCubeMapData_Create(NiTexture* texture, NiDX9Renderer* renderer);
    friend NiSourceTexture* ConvertTexture(NiRefObject* apTex, const NiPixelFormat& arFormat);
    friend NiSourceTexture* __cdecl CopyRenderedTexture(NiTexture* apTexture, NiDX9Renderer* apRenderer, bool abAlpha);
    friend UInt32 GetGeometryShaderType(NiGeometry* apGeometry, bool abFlag, bool abSkipPreCache);
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend class HighProcess;
    friend class QueuedTexture;
    friend class Script;
    friend class Sky;
    friend class TESWaterSystem;
    friend class BSFaceGenImage;
    friend class BSFaceGenManager;
    friend class BSTreeManager;
    friend class CreditsMenu;
    friend class FaderManager;
    friend class NiTexturingProperty;
    friend class TES;
    friend class TESLandTexture;
    friend class TileImage;
    friend class NiXenonRenderer;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetUseMipmapping(bool a) { ms_bMipmap = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUseMipmapping() { return ms_bMipmap; }
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum LOOKFLAGS
    {
        LOOK_NORMAL = 0,
        LOOK_HAIR = 1,
    };
protected:
    // GLOBAL PC1.2.1 0x00B256D0 XB1.2.1 ? PC1.2 0x00B2C324 PC1.1 0x00AE4D78 PC1.0 0x00ACF768 XB1.0 ?. Name src: OR PDB
    static NiTexture::FormatPrefs ms_kDefaultPrefs;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFilename() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoadDirectToRendererHint() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetStatic() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLoadDirectToRendererHint(bool v);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStatic(bool v);
protected:
    // FUNCTION PC1.2.1 0x00701CD0 XB1.2.1 0x825EF048 PC1.2 0x008CD3B0 PC1.1 0x006F34A0 PC1.0 0x006F3680 XB1.0 ?.
    NiSourceTexture();
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701E00 XB1.2.1 0x825EF1D8 PC1.2 0x008CD4E0 PC1.1 0x006F3530 PC1.0 0x006F3710 XB1.0 ?.
    static NiSourceTexture* Create(const char* pcFilename, FormatPrefs& kPrefs = ms_kDefaultPrefs, bool bLoadDirectToRendererHint = true);
    // Name src: Gamebryo 2.3.0.1. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00701F00 XB1.2.1 0x825EF2E8 PC1.2 0x008CD5E0 PC1.1 0x006F3650 PC1.0 0x006F3830 XB1.0 ?.
    static NiSourceTexture* Create(
        NiPersistentSrcTextureRendererData* pkRendererData,
        FormatPrefs& kPrefs, bool bPersistent);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701FC0 XB1.2.1 0x825EF468 PC1.2 0x008CD6A0 PC1.1 0x006F3710 PC1.0 0x006F38F0 XB1.0 ?.
    static NiSourceTexture* Create(NiPixelData* pkRaw,
        FormatPrefs& kPrefs);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name & args src: inferred.
    static NiSourceTexture* Create(class NiFile* pkFile, FormatPrefs& kPrefs = ms_kDefaultPrefs, bool bLoadDirectToRendererHint = true);
#endif
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007021F0 XB1.2.1 0x825EF5F8 PC1.2 0x008CD8D0 PC1.1 0x006F3920 PC1.0 0x006F3B40 XB1.0 ?.
    static NiObject* CreateObject();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPixelData* GetSourcePixelData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPixelData* GetSourcePixelData() const { return m_spSrcPixelData; }
    char cLooked;                           // 30 (byte flag; the ctor stores a byte). Name src: OR PDB
    UInt8 m_ucPad31[3];                      // 31. Name src: inferred
protected:
    char* m_pcFilename;                      // 34. Name src: Gamebryo 1.2.2.6
    char* m_pcPlatformFilename;              // 38. Name src: Gamebryo 1.2.2.6
    NiPointer<NiPixelData> m_spSrcPixelData; // 3C. Name src: Gamebryo 1.2.2.6
    bool m_bStatic;      // 40. Name src: Gamebryo 1.2.2.6
    bool m_bLoadDirectToRendererHint;   // 41. Name src: Gamebryo 1.2.2.6
public:
    UInt8 m_bSrcRendererDataIsPersistent;                         // 42. Name src: Gamebryo 2.3.0.1
    NiPersistentSrcTextureRendererData* m_pkPersistentSrcRendererData; // 44. Name src: inferred

protected:
    // GLOBAL PC1.2.1 0x00B256CC XB1.2.1 0x82A4ED24 PC1.2 0x00B2C320 PC1.1 0x00AE4D74 PC1.0 0x00ACF764 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bPreload;
    // GLOBAL PC1.2.1 0x00B256CD XB1.2.1 ? PC1.2 0x00B2C321 PC1.1 0x00AE4D75 PC1.0 0x00ACF765 XB1.0 ?. Name src: OR PDB
    static bool ms_bMipmap;
    // GLOBAL PC1.2.1 0x00B3F958 XB1.2.1 0x82A84DBC PC1.2 0x00BA4858 PC1.1 0x00B01CB0 PC1.0 0x00AE8030 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bDestroyAppData;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701D30 XB1.2.1 0x825EF0E0 PC1.2 0x008CD410 PC1.1 0x006F3520 PC1.0 0x006F3700 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007023E0 XB1.2.1 0x825EF690 PC1.2 0x008CDAA0 PC1.1 0x006F3C30 PC1.0 0x006F3E50 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00702260 XB1.2.1 0x825EEE18 PC1.2 0x008CD940 PC1.1 0x006F3980 PC1.0 0x006F3BA0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00702290 XB1.2.1 0x825EEE78 PC1.2 0x008CD970 PC1.1 0x006F39F0 PC1.0 0x006F3C10 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007027A0 XB1.2.1 0x825EFB28 PC1.2 0x008CDE60 PC1.1 0x006F4010 PC1.0 0x006F4230 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007022D0 XB1.2.1 0x825EEEF0 PC1.2 0x008CD9B0 PC1.1 0x006F3A30 PC1.0 0x006F3C50 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007028C0 XB1.2.1 0x825EFC70 PC1.2 0x008CDF80 PC1.1 0x006F4140 PC1.0 0x006F4360 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 F0x007203F0 XB1.2.1 0x82615160 PC1.2 0x008CD350 PC1.1 0x006F3440 PC1.0 0x006F3620 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007020B0 XB1.2.1 0x825EED98 PC1.2 0x008CD790 PC1.1 0x006F3800 PC1.0 0x006F39E0 XB1.0 ?.
    virtual UInt32 GetWidth() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007020D0 XB1.2.1 0x825EEDD8 PC1.2 0x008CD7B0 PC1.1 0x006F3830 PC1.0 0x006F3A10 XB1.0 ?.
    virtual UInt32 GetHeight() const;
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPixelDataPtr -> NiPointer<NiPixelData>).
    // FUNCTION PC1.2.1 0x007020F0 XB1.2.1 0x825EF528 PC1.2 0x008CD7D0 PC1.1 0x006F3860 PC1.0 0x006F3A40 XB1.0 ?.
    virtual void LoadPixelDataFromFile();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007021B0 XB1.2.1 ? PC1.2 0x008CD890 PC1.1 0x0073E7A0 PC1.0 0x006F3B00 XB1.0 ?.
    virtual void DestroyAppPixelData();
protected:
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00701C00 XB1.2.1 0x825EECD8 PC1.2 0x008CD300 PC1.1 0x006F33F0 PC1.0 0x006F35D0 XB1.0 ?.
    virtual bool CreateRendererData();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00701D40 XB1.2.1 0x825EF0F0 PC1.2 0x008CD420 PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~NiSourceTexture();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetPlatformSpecificFilename() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPixelFormat* GetRendererPixelFormat() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetUsePreloading(bool bPreload);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUsePreloading();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDestroyAppDataFlag(bool bDestroy);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetDestroyAppDataFlag();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.inl"

#endif
