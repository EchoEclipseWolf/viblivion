// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/NiDX9SystemDesc.h).
#ifndef GAMEBRYO_NIDX9SYSTEMDESC_H
#define GAMEBRYO_NIDX9SYSTEMDESC_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "Types.h"

// The device and adapter descriptions follow NiDX9SystemDesc.h of Gamebryo
// 2.3. Their allocation sizes in the executable (0x148 and 0x468) confirm
// the layouts below.

// Type location src: inferred.
// CLASS NiDX9DeviceDesc. Name src: Gamebryo 1.2.2.6
class NiDX9DeviceDesc
{
public:
    // Type location src: inferred.
    // CLASS NiDX9DeviceDesc::DisplayFormatInfo. Name src: Gamebryo 1.2.2.6
    class DisplayFormatInfo
    {
    public:
        enum
        {
            DEPTH_STENCIL_NUM = 9,
            DFI_MAX_MULTISAMPLE_TYPES = 16
        };

        // CLASS NiDX9DeviceDesc::DisplayFormatInfo::DepthStencilInfo.
        // Name src: Gamebryo 2.3.0.1
        // Type location src: inferred.
        class DepthStencilInfo
        {
        public:
            // No ctor in this build: owners value-initialize it.

            bool m_bValid;                                       // 00. Name src: Gamebryo 1.2.2.6
            UInt8 m_ucMultiSampleQuality;                        // 01. Name src: Gamebryo 1.2.2.6
            UInt16 m_usMultiSampleTypes;                          // 02. Name src: Gamebryo 1.2.2.6
        };

        // CLASS NiDX9DeviceDesc::DisplayFormatInfo::RenderTargetInfo.
        // Name src: Gamebryo 1.2.2.6
        // Type location src: inferred.
        class RenderTargetInfo
        {
        public:
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            RenderTargetInfo()
            {
                memset(m_akWindowedDSFormats, 0, sizeof(m_akWindowedDSFormats));
                memset(m_akFullscreenDSFormats, 0, sizeof(m_akFullscreenDSFormats));
            }

            DepthStencilInfo m_akWindowedDSFormats[DEPTH_STENCIL_NUM];  // Name src: Gamebryo 1.2.2.6
            DepthStencilInfo m_akFullscreenDSFormats[DEPTH_STENCIL_NUM];  // Name src: Gamebryo 1.2.2.6
        
public:
    // Donor API declarations (RenderTargetInfo; Gamebryo 2.3.0.1 / 1.2.2.6).
};

        // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007756F0 XB1.2.1 ? PC1.2 0x008B6910 PC1.1 0x006DA200 PC1.0 0x006DA250 XB1.0 ?.
        ~DisplayFormatInfo() throw();
        // FUNCTION PC1.2.1 0x007753F0 XB1.2.1 ? PC1.2 0x008B6610 PC1.1 0x006DA320 PC1.0 0x006DA370 XB1.0 ?.
        DisplayFormatInfo(rhi::Instance* d3d, UInt32 adapter, UInt32 deviceType,
            _D3DFORMAT format, bool fullscreen, bool windowed) throw();
        // Name src: inferred.
        // FUNCTION PC1.2.1 0x007750F0 XB1.2.1 ? PC1.2 0x008B6310 PC1.1 0x006D9F20 PC1.0 0x006D9F70 XB1.0 ?.
        UInt32 GetNearestDepthStencilFormat(UInt32 renderTargetFormat,
            UInt32 depthBits, UInt32 stencilBits);

        _D3DFORMAT m_eFormat;                                  // 00. Name src: Gamebryo 1.2.2.6
        bool m_bWindowed;                                      // 04. Name src: Gamebryo 1.2.2.6
        bool m_bFullscreen;                                    // 05. Name src: Gamebryo 1.2.2.6
        NiTPointerMap<_D3DFORMAT, RenderTargetInfo*> m_kRenderTargets; // 08. Name src: Gamebryo 1.2.2.6
    
public:
    // Donor API declarations (DisplayFormatInfo; Gamebryo 2.3.0.1 / 1.2.2.6).
    bool CanRenderFullscreen() const;
    bool CanRenderWindowed() const;
    D3DFORMAT GetFormat() const;
    bool IsDepthStencilValid(bool bWindowed, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const;
    static void GetDepthStencilBPPFromFormat(D3DFORMAT eD3DFormat, unsigned int& uiDepthBPP, unsigned int& uiStencilBPP);
    unsigned int GetMultiSampleQualityLevels( D3DMULTISAMPLE_TYPE eMultiSampleType, bool bWindowed, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const;
    D3DMULTISAMPLE_TYPE GetHighestMultiSampleType(bool bWindowed, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const;
    bool IsMultiSampleValid(bool bWindowed, D3DMULTISAMPLE_TYPE eMultiSampleType, D3DFORMAT eRenderFormat, D3DFORMAT eDepthFormat) const;
    static unsigned int GetDepthStencilIndex(D3DFORMAT eDepthFormat);
    void Dump();
    static D3DFORMAT ms_aeDepthStencilFormats[DEPTH_STENCIL_NUM];
};

    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00775DA0 XB1.2.1 ? PC1.2 0x008B6FC0 PC1.1 0x006DA830 PC1.0 0x006DA880 XB1.0 ?.
    ~NiDX9DeviceDesc() throw();
    // FUNCTION PC1.2.1 0x00775780 XB1.2.1 ? PC1.2 0x008B69A0 PC1.1 0x006DA620 PC1.0 0x006DA670 XB1.0 ?.
    NiDX9DeviceDesc(rhi::Instance* d3d, UInt32 adapter, UInt32 deviceType,
        UInt32 renderFormat, NiTPointerList<UInt32>* formats) throw();

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007751F0 XB1.2.1 0x825CEAD8 PC1.2 0x008B6410 PC1.1 0x006DA020 PC1.0 0x006DA070 XB1.0 ?.
    UInt32 GetDisplayFormatIndex(bool windowed, UInt32 bits);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00775280 XB1.2.1 ? PC1.2 0x008B64A0 PC1.1 0x006DA0B0 PC1.0 0x006DA100 XB1.0 ?.
    UInt32 GetNearestDepthStencilFormat(UInt32 backBufferFormat,
        UInt32 frontBufferFormat, UInt32 depthBits, UInt32 stencilBits);

#ifndef XENON
    UInt32 m_kD3DDevType;                                      // 000. Name src: Gamebryo 1.2.2.6
#endif
    D3DCAPS9 m_kD3DCaps9;                                      // 004. Name src: Gamebryo 1.2.2.6
    NiTPointerList<DisplayFormatInfo*> m_kScreenFormats;       // 134. Name src: Gamebryo 1.2.2.6
    bool m_bRenderWindowed;                                    // 144. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiDX9DeviceDesc; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DCAPS9& GetCaps() const;
    D3DDEVTYPE GetDeviceType() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDeviceValid() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanRenderWindowed() const;
    const DisplayFormatInfo* GetFormatInfo(D3DFORMAT eFormat) const;
    void Dump();
};

// Type location src: inferred.
// CLASS NiDX9AdapterDesc. Name src: Gamebryo 1.2.2.6
class NiDX9AdapterDesc
{
public:
    // Type location src: inferred.
    // CLASS NiDX9AdapterDesc::ModeDesc. Name src: Gamebryo 1.2.2.6
    class ModeDesc
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007759A0 XB1.2.1 ? PC1.2 0x008B6BC0 PC1.1 0x006DA880 PC1.0 0x006DA8D0 XB1.0 ?.
        ModeDesc(D3DDISPLAYMODE& kD3DMode) throw();

        UInt32 m_uiWidth;                                      // 00. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiHeight;                                     // 04. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBPP;                                        // 08. Name src: Gamebryo 1.2.2.6
        _D3DFORMAT m_eD3DFormat;                               // 0C. Name src: Gamebryo 1.2.2.6
        NiTPointerList<UInt32> m_kRefreshRates;                // 10. Name src: Gamebryo 1.2.2.6

        // Name src: inferred.
        // FUNCTION PC1.2.1 0x00775090 XB1.2.1 ? PC1.2 0x008B62B0 PC1.1 0x006D9EC0 PC1.0 0x006D9F10 XB1.0 ?.
        UInt32 GetNearestRefreshRate(UInt32 rate);
    
public:
    // Donor API declarations (ModeDesc; Gamebryo 2.3.0.1 / 1.2.2.6).
    unsigned int GetClosestRefreshRate(unsigned int uiRefreshRate) const;
    void Dump();
};

    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00775E30 XB1.2.1 ? PC1.2 0x008B7050 PC1.1 0x006DAC40 PC1.0 0x006DAC90 XB1.0 ?.
    ~NiDX9AdapterDesc() throw();
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00775A20 XB1.2.1 0x825CF0A8 PC1.2 0x008B6C40 PC1.1 0x006DA900 PC1.0 0x006DA950 XB1.0 ?.
    NiDX9AdapterDesc(rhi::Instance* d3d, UInt32 adapter,
        NiTPointerList<UInt32>* formats) throw();

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00775320 XB1.2.1 ? PC1.2 0x008B6540 PC1.1 0x006DA150 PC1.0 0x006DA1A0 XB1.0 ?.
    ModeDesc* GetMatchingMode(UInt32 format, UInt32 width, UInt32 height,
        UInt32* refreshRate);

    UInt32 m_uiAdapter;                                        // 000. Name src: Gamebryo 1.2.2.6
    D3DADAPTER_IDENTIFIER9 m_kAdapterIdentifier;               // 004. Name src: Gamebryo 1.2.2.6
    NiTArray<ModeDesc*> m_kModeList;                           // 450. Name src: Gamebryo 1.2.2.6
    NiDX9DeviceDesc* m_pkHALDeviceDesc;                        // 460. Name src: Gamebryo 1.2.2.6
    NiDX9DeviceDesc* m_pkREFDeviceDesc;                        // 464. Name src: Gamebryo 1.2.2.6

    // Donor API declarations (NiDX9AdapterDesc; Gamebryo 2.3.0.1 / 1.2.2.6).
    unsigned int GetAdapterIndex() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetStringDescription() const;
    const D3DADAPTER_IDENTIFIER9& GetAdapterIdentifier() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiDX9DeviceDesc* GetDevice(D3DDEVTYPE kDevType) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const D3DCAPS9* GetDeviceCaps(D3DDEVTYPE kDevType) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool CanDeviceRenderWindowed(D3DDEVTYPE kDevType) const;
    ModeDesc* ValidateFullscreenMode(D3DFORMAT eFormat, unsigned uiWidth, unsigned uiHeight, unsigned int& uiRefreshRate) const;
    void Dump();
};

// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX9SystemDesc. Name src: Gamebryo 1.2.2.6
class NiDX9SystemDesc
{
public:
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00775DF0 XB1.2.1 ? PC1.2 0x008B7010 PC1.1 0x006DAD20 PC1.0 0x006DAD70 XB1.0 ?.
    NiDX9SystemDesc(rhi::Instance* d3d, NiTPointerList<UInt32>* formats) throw();
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00775F10 XB1.2.1 ? PC1.2 0x008B7130 PC1.1 0x006DAD60 PC1.0 0x006DADB0 XB1.0 ?.
    ~NiDX9SystemDesc() throw();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00775CC0 XB1.2.1 0x825CF2B8 PC1.2 0x008B6EE0 PC1.1 0x006DABA0 PC1.0 0x006DABF0 XB1.0 ?.
    void Enumerate(rhi::Instance* d3d, NiTPointerList<UInt32>* formats);

    UInt32 m_uiAdapterCount;                                   // 00. Name src: Gamebryo 1.2.2.6
    NiTArray<NiDX9AdapterDesc*> m_kAdapterList;                // 04. Name src: Gamebryo 1.2.2.6

    // Donor API declarations (NiDX9SystemDesc; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetAdapterCount() const { return m_uiAdapterCount; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiDX9AdapterDesc* GetAdapter(unsigned int uiAdapter) const
    {
        if (uiAdapter < m_kAdapterList.GetSize())
            return m_kAdapterList.GetAt(uiAdapter);
        return 0;
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00774BD0 XB1.2.1 0x825E9BE8 PC1.2 0x008B5DF0 PC1.1 0x006D99D0 PC1.0 0x006D9A20 XB1.0 ?.
    static char* GetD3D9FormatString(D3DFORMAT eD3DFormat);
    // Name src: Gamebryo 1.2. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00774EE0 XB1.2.1 ? PC1.2 F0x008B6100 PC1.1 F0x006D9CE0 PC1.0 F0x006D9D30 XB1.0 ?.
    static unsigned int GetBPPFromFormat(D3DFORMAT eD3DFormat);
    void FillAdapterInformation(rhi::Instance* pkD3D9, NiTPointerList<unsigned int>& kFormats);
    void Dump();
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* NiDX9AdapterDesc::GetStringDescription() const
{
    return m_kAdapterIdentifier.Description;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDX9DeviceDesc::IsDeviceValid() const
{
    return m_kD3DCaps9.DeviceType ? true : false;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiDX9DeviceDesc* NiDX9AdapterDesc::GetDevice(D3DDEVTYPE devType) const
{
    if (devType == D3DDEVTYPE_HAL)
    {
        if (m_pkHALDeviceDesc->IsDeviceValid())
            return m_pkHALDeviceDesc;
        else
            return NULL;
    }
    else
    {
        if (m_pkREFDeviceDesc->IsDeviceValid())
            return m_pkREFDeviceDesc;
        else
            return NULL;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDX9DeviceDesc::CanRenderWindowed() const
{
    return m_bRenderWindowed;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const D3DCAPS9& NiDX9DeviceDesc::GetCaps() const
{
    return m_kD3DCaps9;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiDX9AdapterDesc::CanDeviceRenderWindowed(D3DDEVTYPE devType) const
{
    const NiDX9DeviceDesc* pkDevice = GetDevice(devType);

    if (!pkDevice)
        return false;

    return pkDevice->CanRenderWindowed();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const D3DCAPS9* NiDX9AdapterDesc::GetDeviceCaps(D3DDEVTYPE devType) const
{
    const NiDX9DeviceDesc* pkDevice = GetDevice(devType);

    if (pkDevice)
        return &(pkDevice->GetCaps());
    else
        return NULL;
}

#endif
