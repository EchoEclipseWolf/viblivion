// File src: FNV PDB (d:/_fallout3/platforms/common/code/fallout/misc/screenshot.cpp).
#include <fcntl.h>
#include <math.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include <io.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <windows.h>

// INIT PC1.2.1 0x009D9C40 XB1.2.1 ? PC1.2 0x009D9960 PC1.1 0x0099A490 PC1.0 0x009996B0 XB1.0 ?.
// DEST PC1.2.1 0x00A173C0 XB1.2.1 ? PC1.2 0x00A170E0 PC1.1 0x009EF660 PC1.0 0x009DE010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03164 XB1.2.1 ? PC1.2 0x00B03164 PC1.1 0x00AEAEFC PC1.0 0x00AD55F4 XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> ini_sScreenShotBaseName_Display("sScreenShotBaseName:Display", "ScreenShot");
// INIT PC1.2.1 0x009D9CA0 XB1.2.1 ? PC1.2 0x009D99C0 PC1.1 0x0099A4B0 PC1.0 0x009996D0 XB1.0 ?.
// DEST PC1.2.1 0x00A173F0 XB1.2.1 ? PC1.2 0x00A17110 PC1.1 0x009EF670 PC1.0 0x009DE020 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0316C XB1.2.1 ? PC1.2 0x00B0316C PC1.1 0x00AEAEE4 PC1.0 0x00AD55DC XB1.0 ?. Name src: EXE
SettingT<INISettingCollection> ini_iScreenShotIndex_Display("iScreenShotIndex:Display", 0);

// Saves the back buffer as a 24-bit BMP, to the given file or to the next numbered screenshot file.
#ifndef XENON // no Xbox counterpart (PC-only API)
// Convert one binary16 HDR channel to the BMP's 0..255 range.
static UInt8 HalfToColorByte(UInt16 bits)
{
    if ((bits & 0x8000) || bits < 0x0400 || bits > 0x7C00)
        return 0; // Negative, subnormal and NaN values all map to zero.
    if (bits >= 0x3C00)
        return 255; // 1.0 or greater.
    float value = ldexpf((float)(1024 + (bits & 1023)), (bits >> 10) - 25);
    return (UInt8)(value * 255.0f + 0.5f);
}

// Name src: Skyrim map.
// FUNCTION PC1.2.1 0x00411750 XB1.2.1 - PC1.2 0x00411720 PC1.1 0x00411060 PC1.0 0x004111C0 XB1.0 -.
void ScreenShot::TakeScreenShot(const char* apFilename)
{
    const char* pFilename = apFilename;
    NiDX9Renderer* pRenderer = Renderer::spRenderer.m_pObject;
    NiPixelFormat kFormat;
    rhi::Device* pDevice = pRenderer->GetD3DDevice();
    rhi::Surface* pSurface;
    if (pDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pSurface))
    {
        Warning("ScreenShot: Unable to get back buffer.");
        return;
    }
    D3DSURFACE_DESC kDesc;
    if (pSurface->GetDesc(&kDesc))
    {
        Warning("ScreenShot: Unable to aquire BackBuffer Description");
        pSurface->Release();
        return;
    }
    // HDR with MSAA can override the format requested by the renderer.
    bool bHDR = kDesc.Format == D3DFMT_A16B16G16R16F;
    bool bRGB = kDesc.Format == D3DFMT_A8B8G8R8 || kDesc.Format == D3DFMT_X8B8G8R8;
    if (!bHDR && !bRGB && kDesc.Format != D3DFMT_A8R8G8B8 && kDesc.Format != D3DFMT_X8R8G8B8 && kDesc.Format != D3DFMT_R8G8B8)
    {
        Warning("ScreenShot: Unsupported back buffer format %u.", (UInt32)kDesc.Format);
        pSurface->Release();
        return;
    }
    NiDX9PixelFormat::InitFromD3DFormat(kDesc.Format, kFormat);
    D3DLOCKED_RECT kRect;
    if (pSurface->LockRect(&kRect, 0, D3DLOCK_NOSYSLOCK | D3DLOCK_READONLY))
    {
        if (Renderer::eMode >= 2)
            Warning("ScreenShot: Not enabled. Can't lock the backbuffer when multisampling is enabled.");
        else
            Warning("ScreenShot: Not enabled. Add 'bAllowScreenShot = 1' to the [Display] section of Oblivion.INI file.");
        pSurface->Release();
        return;
    }
    NiPixelData* pData = new NiPixelData(kDesc.Width, kDesc.Height, kFormat, 1, 1);
    UInt32 uiRow = pData->m_puiWidth[0] * pData->GetPixelStride();
    UInt8* pTo = pData->m_pucPixels + pData->m_puiOffsetInBytes[0];
    UInt8* pFrom = (UInt8*)kRect.pBits;
    for (UInt32 i = 0; i < kDesc.Height; i++)
    {
        memcpy(pTo, pFrom, uiRow);
        pFrom += kRect.Pitch;
        pTo += uiRow;
    }
    pSurface->UnlockRect();
    pSurface->Release();
    char acName[260];
    if (pFilename)
        strcpy(acName, pFilename);
    else
        sprintf(acName, "%s%d.bmp", ini_sScreenShotBaseName_Display.uValue.str, ini_iScreenShotIndex_Display.uValue.i);
    int iFile = _open(acName, _O_BINARY | _O_CREAT | _O_TRUNC | _O_WRONLY, _S_IREAD | _S_IWRITE);
    if (iFile != -1)
    {
        UInt32 uiWidth = pData->m_puiWidth[0];
        UInt8* pPixels = pData->m_pucPixels + pData->m_puiOffsetInBytes[0];
        SInt32 iHeight = kDesc.Height;
        UInt32 uiStride = pData->GetPixelStride();
        UInt32 uiPadding = (4 - (uiWidth * 3) % 4) % 4;
        UInt32 uiSize = iHeight * (uiWidth * 3 + uiPadding);
        UInt8* pBits = (UInt8*)g_formHeap.AllocateMemory(uiSize, 1);
        UInt32 uiOut = 0;
        for (SInt32 y = iHeight - 1; y >= 0; y--)
        {
            for (UInt32 x = 0; x < uiWidth; x++)
            {
                UInt32 offset = (y * uiWidth + x) * uiStride;
                if (bHDR)
                {
                    const UInt16* pRGBA = (const UInt16*)(pPixels + offset);
                    pBits[uiOut] = HalfToColorByte(pRGBA[2]);
                    pBits[uiOut + 1] = HalfToColorByte(pRGBA[1]);
                    pBits[uiOut + 2] = HalfToColorByte(pRGBA[0]);
                }
                else
                {
                    pBits[uiOut] = pPixels[offset + (bRGB ? 2 : 0)];
                    pBits[uiOut + 1] = pPixels[offset + 1];
                    pBits[uiOut + 2] = pPixels[offset + (bRGB ? 0 : 2)];
                }
                uiOut += 3;
            }
            memset(pBits + uiOut, 0, uiPadding);
            uiOut += uiPadding;
        }
#pragma pack(push, 2)
        struct
        {
            BITMAPFILEHEADER kFile;
            BITMAPINFOHEADER kInfo;
        } kHeader;
#pragma pack(pop)
        kHeader.kFile.bfReserved1 = 0;
        kHeader.kFile.bfReserved2 = 0;
        kHeader.kInfo.biCompression = 0;
        kHeader.kInfo.biXPelsPerMeter = 0;
        kHeader.kInfo.biYPelsPerMeter = 0;
        kHeader.kInfo.biClrUsed = 0;
        kHeader.kInfo.biClrImportant = 0;
        kHeader.kFile.bfType = 0x4D42;
        kHeader.kFile.bfSize = uiSize + 0x36;
        kHeader.kFile.bfOffBits = 0x36;
        kHeader.kInfo.biSize = 0x28;
        kHeader.kInfo.biWidth = uiWidth;
        kHeader.kInfo.biHeight = iHeight;
        kHeader.kInfo.biPlanes = 1;
        kHeader.kInfo.biBitCount = 0x18;
        kHeader.kInfo.biSizeImage = uiSize;
        _write(iFile, &kHeader, 0x36);
        _write(iFile, pBits, uiSize);
        _close(iFile);
        g_formHeap.FreeIfNotNull(pBits);
        if (!pFilename)
        {
            char acMessage[260];
            sprintf(acMessage, "ScreenShot: File '%s' created.", acName);
            Interface::ShowText(acMessage, 0, 1, 5.0f);
            ini_iScreenShotIndex_Display.uValue.i++;
        }
    }
    else
        Warning("ScreenShot: Unable to create file '%s'.", acName);
    delete pData;
}
#endif // !XENON
