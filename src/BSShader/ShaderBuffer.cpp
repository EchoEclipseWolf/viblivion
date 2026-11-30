// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shaderbuffer.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>

class ShaderBufferEntry;

// FUNCTION PC1.2.1 0x007DAE10 XB1.2.1 ? PC1.2 0x007E9E50 PC1.1 0x0087EF40 PC1.0 0x00880AD0 XB1.0 ?.
template <>
NiTPointerMap<char const *,ShaderBufferEntry *>::~NiTPointerMap()
{
    this->RemoveAll();
}

class ShaderBufferEntry;

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007DAC70 XB1.2.1 0x8271DCD8 PC1.2 0x007E9CB0 PC1.1 0x0087EE10 PC1.0 0x008809A0 XB1.0 ?.
ShaderBufferEntry* ShaderBuffer::Get(const char* apName)
{
    ShaderBufferEntry* pentry = 0;
    kEntries.GetAt(apName, pentry);
    return pentry;
}

// FUNCTION PC1.2.1 0x007DADE0 XB1.2.1 ? PC1.2 0x007E9E20 PC1.1 0x0087F060 PC1.0 0x00880BF0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, ShaderBufferEntry * >;

// FUNCTION PC1.2.1 0x007DADC0 XB1.2.1 ? PC1.2 0x007E9E00 PC1.1 0x0087EF20 PC1.0 0x00880AB0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, ShaderBufferEntry * >;

// FUNCTION PC1.2.1 0x007DAF10 XB1.2.1 ? PC1.2 0x007E9F10 PC1.1 0x0087F0C0 PC1.0 0x00880C50 XB1.0 ?.
template class NiTPointerMap<char const *, ShaderBufferEntry * >;

// FUNCTION PC1.2.1 0x007DAE80 XB1.2.1 ? PC1.2 0x007E9EC0 PC1.1 0x0087EFB0 PC1.0 0x00880B40 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,ShaderBufferEntry *>, ShaderBufferEntry * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, ShaderBufferEntry * >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, ShaderBufferEntry * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x007DAF30 XB1.2.1 ? PC1.2 0x007E9F30 PC1.1 0x0087F0A0 PC1.0 0x00880C30 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00412D30 XB1.2.1 ? PC1.2 F0x00584350 PC1.1 F0x00676DF0 PC1.0 F0x006E3B90 XB1.0 ?.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007DACA0 XB1.2.1 0x8271DD78 PC1.2 0x007E9CE0 PC1.1 0x0087EE40 PC1.0 0x008809D0 XB1.0 ?.
bool ShaderBuffer::Load(const char* apFileName)
{
    UInt32 hdr[3];
    bool bgood = false;
    if (apFileName)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.2 change: the package name no longer carries the Data\Shaders folder; Load adds it.
        BSFile* pfile = FileFinder::GetBSFile(apFileName, NiFile::READ_ONLY, 0);
#else
        char pfullPath[260];
        sprintf(pfullPath, "\\Data\\Shaders\\%s", apFileName);
        BSFile* pfile = FileFinder::GetBSFile(pfullPath, NiFile::READ_ONLY, 0);
#endif
        if (pfile)
        {
            UInt32 iread = pfile->NiBinaryStream::Read(hdr, sizeof(hdr));
            if (iread == 0xC && hdr[0] == 0x64)
            {
                pData = FormHeap_Allocate(hdr[2]);
                iread = pfile->NiBinaryStream::Read(pData, hdr[2]);
                if (iread == hdr[2])
                {
                    char* ptempBuffer = (char*)pData;
                    bgood = true;
                    for (UInt32 i = 0; i < hdr[1]; i++)
                    {
                        kEntries.SetAt(ptempBuffer, (ShaderBufferEntry*)ptempBuffer);
                        ptempBuffer += *(UInt32*)(ptempBuffer + 0x100) + 0x104;
                    }
                }
                else
                {
                    delete pData;
                    pData = 0;
                }
            }
            delete pfile;
        }
    }
    return bgood;
}

// FUNCTION PC1.2.1 0x007DB010 XB1.2.1 0x8271DD10 PC1.2 0x007EA010 PC1.1 0x004322B0 PC1.0 0x00432360 XB1.0 ?.
ShaderBuffer::~ShaderBuffer()
{
    if (pcFileName)
    {
        delete pcFileName;
        pcFileName = 0;
    }
    if (pData)
    {
        delete pData;
        pData = 0;
    }
}

// Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007DB050 XB1.2.1 0x8271DFC8 PC1.2 0x007EA050 PC1.1 0x0087F270 PC1.0 0x00880E00 XB1.0 ?.
ShaderBuffer::ShaderBuffer(SInt32 aeBufferType)
{
    pData = 0;
    pcFileName = 0;
    if (aeBufferType > 0)
    {
        char strfilename[100];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        sprintf(strfilename, "Data\\Shaders\\shaderpackage%03i.sdp", aeBufferType);
#else
        sprintf(strfilename, "shaderpackage%03i.sdp", aeBufferType);
#endif
        pcFileName = (char*)FormHeap_Allocate(strlen(strfilename) + 1);
        strcpy(pcFileName, strfilename);
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007DAF50 XB1.2.1 0x8271DEF0 PC1.2 0x007E9F50 PC1.1 0x0087F190 PC1.0 0x00880D20 XB1.0 ?.
void ShaderBufferCreator::Add(const char* apName, const void* apShader, UInt32 aiSize)
{
    NiTArray<ShaderBufferData*>::Add(new ShaderBufferData(apName, apShader, aiSize));
}

// FUNCTION PC1.2.1 0x007DB000 XB1.2.1 ? PC1.2 0x007EA000 PC1.1 0x0087F0E0 PC1.0 0x00880C70 XB1.0 ?.

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007DAB00 XB1.2.1 0x8271DC48 PC1.2 0x007E9B40 PC1.1 0x0087EC20 PC1.0 0x00880820 XB1.0 ?.
ShaderBufferData::ShaderBufferData(const char* apName, const void* apData, UInt32 aiSize)
{
    uiSize = aiSize;
    if (aiSize && apData)
    {
        pData = FormHeap_Allocate(uiSize);
        memcpy(pData, apData, uiSize);
    }
    else
    {
        pData = 0;
    }
    memset(pName, 0, sizeof(pName));
    if (apName)
        strcpy(pName, apName);
}

// Defined in BSShader/ShaderBuffer.cpp.
// Maps the shader quality mode to a shader package index.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DAB80 XB1.2.1 ? PC1.2 0x007E9BC0 PC1.1 0x0087ECA0 PC1.0 0x008808A0 XB1.0 ?.
UInt32 ShaderBuffer::GetShaderBufferLevel()
{
    UInt32 uiResult = 0;
    switch (BSShaderManager::eShaderLevel)
    {
    case 1:
        uiResult = 1;
        break;
    case 2:
        uiResult = 2;
        break;
    case 3:
        uiResult = 5;
        break;
    case 4:
        uiResult = 8;
        break;
    case 5:
        if (BSShaderManager::b30Shaders)
        {
            if (BSShaderManager::bHDR)
                uiResult = (BSShaderManager::bFPFiltering != 0) + 0xC;
            else
                uiResult = 4;
        }
        else if (BSShaderManager::bHDR)
            uiResult = (BSShaderManager::bFPFiltering != 0) + 0xA;
        else
            uiResult = 3;
        break;
    case 6:
        if (BSShaderManager::b30Shaders)
        {
            if (BSShaderManager::bHDR)
                uiResult = (BSShaderManager::bFPFiltering != 0) + 0x10;
            else
                uiResult = 7;
        }
        else if (BSShaderManager::bHDR)
            uiResult = (BSShaderManager::bFPFiltering != 0) + 0xE;
        else
            uiResult = 6;
        break;
    case 7:
        if (BSShaderManager::bHDR)
            uiResult = (BSShaderManager::bFPFiltering != 0) + 0x12;
        else
            uiResult = 9;
        break;
    }
    return uiResult;
}

