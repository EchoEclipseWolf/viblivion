// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramFactory.cpp).
#include <assert.h>
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "SDK/DirectX9/D3D9Device.h"

// FUNCTION PC1.2.1 0x0077F140 XB1.2.1 ? PC1.2 0x008BD0A0 PC1.1 0x006E3D70 PC1.0 0x006E3F60 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiD3DVertexShader * >, NiD3DVertexShader * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiD3DVertexShader * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiD3DVertexShader * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x0077F1B0 XB1.2.1 ? PC1.2 0x008BD110 PC1.1 0x006E3E70 PC1.0 0x006E4010 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiD3DPixelShader * >, NiD3DPixelShader * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiD3DPixelShader * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiD3DPixelShader * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B428B0 XB1.2.1 ? PC1.2 0x00BA3CB8 PC1.1 0x00B00ED0 PC1.0 0x00AE7250 XB1.0 ?. Name src: Gamebryo 2.3.0.1
D3DDevicePtr NiD3DShaderProgramFactory::ms_pkD3DDevice = 0;
// GLOBAL PC1.2.1 0x00B428B4 XB1.2.1 ? PC1.2 0x00BA3CBC PC1.1 0x00B00ED4 PC1.0 0x00AE7254 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderer* NiD3DShaderProgramFactory::ms_pkD3DRenderer = 0;
// GLOBAL PC1.2.1 0x00B428B8 XB1.2.1 ? PC1.2 0x00BA3CC0 PC1.1 0x00B00ED8 PC1.0 0x00AE7258 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiD3DRenderState* NiD3DShaderProgramFactory::ms_pkD3DRenderState = 0;

// Name src: inferred.
// FUNCTION PC1.2.1 0x0077EAF0 XB1.2.1 0x825E4488 PC1.2 0x008BCA40 PC1.1 0x006E3990 PC1.0 0x006E3AF0 XB1.0 ?.
void NiD3DShaderProgramFactory::Destroy()
{
    delete NiD3DShaderProgramFactory::ms_pkFactory;
    NiD3DShaderProgramFactory::ms_pkFactory = 0;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077EBB0 XB1.2.1 0x825E4808 PC1.2 0x008BCB10 PC1.1 0x006E3A50 PC1.0 0x006E3C40 XB1.0 ?.
void NiD3DShaderProgramFactory::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    ms_pkD3DRenderer = pkD3DRenderer;
    if (ms_pkD3DRenderer)
    {
        IDirect3DDevice9* device =
            static_cast<IDirect3DDevice9*>(pkD3DRenderer->m_pkD3DDevice);
        if (ms_pkD3DDevice)
            static_cast<IDirect3DDevice9*>(ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = device;
        if (device)
            device->AddRef();
        ms_pkD3DRenderState = ms_pkD3DRenderer->m_pkD3DRenderState;
    }
    else
    {
        ms_pkD3DRenderState = 0;
        if (ms_pkD3DDevice)
            static_cast<IDirect3DDevice9*>(ms_pkD3DDevice)->Release();
        ms_pkD3DDevice = 0;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EAE0 XB1.2.1 0x825E4478 PC1.2 0x008BCA30 PC1.1 0x006E3980 PC1.0 0x006E3AE0 XB1.0 ?.
NiD3DShaderProgramFactory* NiD3DShaderProgramFactory::GetInstance()
{
    return ms_pkFactory;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EC20 XB1.2.1 ? PC1.2 0x008BCB80 PC1.1 0x006E3AC0 PC1.0 0x006E3CB0 XB1.0 ?.
const char* NiD3DShaderProgramFactory::GetFirstProgramDirectory(NiTListIterator& kIter)
{
    kIter = m_kProgramDirectories.GetHeadPos();
    if (kIter)
    {
        return m_kProgramDirectories.GetNext(kIter);
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EC40 XB1.2.1 ? PC1.2 0x008BCBA0 PC1.1 0x006E3AE0 PC1.0 0x006E3CD0 XB1.0 ?.
const char* NiD3DShaderProgramFactory::GetNextProgramDirectory(NiTListIterator& kIter)
{
    if (kIter)
    {
        return m_kProgramDirectories.GetNext(kIter);
    }
    return 0;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077EC60 XB1.2.1 0x825E48E8 PC1.2 0x008BCBC0 PC1.1 0x006E3B00 PC1.0 0x006E3CF0 XB1.0 ?.
bool NiD3DShaderProgramFactory::ResolveShaderFileName(const char* originalName, char* resolvedName,
    UInt32 resolvedNameSize)
{
    if (NiFile::Access(originalName, NiFile::READ_ONLY))
    {
        NiStrcpy(resolvedName, resolvedNameSize, originalName);
        return true;
    }
    else
    {
        if (!NiD3DShaderProgramFactory::ms_pkFactory)
        {
            NiShaderFactory::ReportError(1, 0, "No valid shader program factory\n");
            return false;
        }

        char acDrive[4];
        char acDir[260];
        char acFileName[260];
        char acFileExt[256];

        NiD3DUtility::GetSplitPath(originalName, acDrive, acDir,
            acFileName, acFileExt);

        NiTListIterator kIter;
        const char* pacProgDir;

        kIter = NiD3DShaderProgramFactory::ms_pkFactory->m_kProgramDirectories.GetHeadPos();
        pacProgDir = kIter ? NiD3DShaderProgramFactory::ms_pkFactory->m_kProgramDirectories.GetNext(kIter) : 0;
        while (pacProgDir)
        {
            bool bGood = true;

            if (!pacProgDir || pacProgDir[0] == '\0')
            {
                NiShaderFactory::ReportError(1, 0,
                    "Invalid or no shader program directory\n");
                bGood = false;
            }
            else
            if ((pacProgDir[strlen(pacProgDir) - 1] != '/') &&
                (pacProgDir[strlen(pacProgDir) - 1] != '\\'))
            {
                NiSprintf(resolvedName, resolvedNameSize, "%s\\%s%s", pacProgDir,
                    acFileName, acFileExt);
            }
            else
            {
                NiSprintf(resolvedName, resolvedNameSize, "%s%s%s", pacProgDir,
                    acFileName, acFileExt);
            }

            if (bGood)
            {
                if (!NiFile::Access(resolvedName, NiFile::READ_ONLY))
                {
                    NiShaderFactory::ReportError(1, 1,
                        "Shader program file not found %s in directory %s\n",
                        originalName, pacProgDir);
                    bGood = false;
                }
            }

            if (!bGood)
            {
                pacProgDir = kIter ? NiD3DShaderProgramFactory::ms_pkFactory->m_kProgramDirectories.GetNext(kIter) : 0;
            }
            else
            {
                return true;
            }
        }
    }

    return false;
}

// FUNCTION PC1.2.1 0x0077F500 XB1.2.1 0x825E5060 PC1.2 0x008BD460 PC1.1 0x006E44A0 PC1.0 0x006E4640 XB1.0 ?.
NiD3DShaderProgramFactory::NiD3DShaderProgramFactory()
{
    // Maps for shader program names to shaders.
    m_pkVertexShaderMap = new NiTStringPointerMap<NiD3DVertexShader*>(59,
        false);
    assert(m_pkVertexShaderMap);
    m_pkPixelShaderMap = new NiTStringPointerMap<NiD3DPixelShader*>(59, 
        false);
    assert(m_pkPixelShaderMap);
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077F600 XB1.2.1 0x825E51B0 PC1.2 0x008BD560 PC1.1 0x006E45A0 PC1.0 0x006E4740 XB1.0 ?.
__declspec(nothrow)
NiD3DShaderProgramFactory::~NiD3DShaderProgramFactory()
{
    if (m_pkVertexShaderMap)
        m_pkVertexShaderMap->RemoveAll();
    delete m_pkVertexShaderMap;
    if (m_pkPixelShaderMap)
        m_pkPixelShaderMap->RemoveAll();
    delete m_pkPixelShaderMap;

    RemoveAllProgramDirectories();
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077EFA0 XB1.2.1 0x825E4C28 PC1.2 0x008BCF00 PC1.1 0x006E4120 PC1.0 0x006E42C0 XB1.0 ?.
void NiD3DShaderProgramFactory::ReleaseVertexShader(NiD3DVertexShader* pkShader)
{
    if (!NiD3DShaderProgramFactory::ms_pkFactory || !pkShader)
        return;
    const char* name = pkShader->GetName();
    if (!name)
        return;
    NiTStringPointerMap<NiD3DVertexShader*>* map =
        NiD3DShaderProgramFactory::ms_pkFactory->m_pkVertexShaderMap;
    if (map)
        map->RemoveAt(name);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0077EFD0 XB1.2.1 0x825E4C98 PC1.2 0x008BCF30 PC1.1 0x006E4150 PC1.0 0x006E42F0 XB1.0 ?.
void NiD3DShaderProgramFactory::ReleasePixelShader(NiD3DPixelShader* pkShader)
{
    if (!NiD3DShaderProgramFactory::ms_pkFactory || !pkShader)
        return;
    const char* name = pkShader->GetName();
    if (!name)
        return;
    NiTStringPointerMap<NiD3DPixelShader*>* map =
        NiD3DShaderProgramFactory::ms_pkFactory->m_pkPixelShaderMap;
    if (map)
        map->RemoveAt(name);
}

// FUNCTION PC1.2.1 0x0077F700 XB1.2.1 0x825E5370 PC1.2 0x008BD660 PC1.1 0x006E4690 PC1.0 0x006E4830 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077EF70 XB1.2.1 ? PC1.2 0x008BCED0 PC1.1 0x006E40F0 PC1.0 0x006E4290 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,char *>;

// FUNCTION PC1.2.1 0x0077F290 XB1.2.1 ? PC1.2 0x008BD1F0 PC1.1 F0x006E3FB0 PC1.0 0x006E4150 XB1.0 ?.
template class NiTPointerMap<char const *,NiD3DVertexShader *>;

// FUNCTION PC1.2.1 0x0077F2D0 XB1.2.1 ? PC1.2 0x008BD250 PC1.1 F0x006E4030 PC1.0 0x006E41D0 XB1.0 ?.
template class NiTPointerMap<char const *,NiD3DPixelShader *>;

// FUNCTION PC1.2.1 0x0077EF10 XB1.2.1 ? PC1.2 0x008BCE70 PC1.1 F0x006E3FF0 PC1.0 0x006E4190 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiD3DPixelShader * >;

// FUNCTION PC1.2.1 0x0077EEE0 XB1.2.1 ? PC1.2 0x008BCE40 PC1.1 F0x006E3F70 PC1.0 0x006E4110 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiD3DVertexShader * >;

// FUNCTION PC1.2.1 0x0077F310 XB1.2.1 ? PC1.2 F0x00584D60 PC1.1 0x00718FC0 PC1.0 0x0093F060 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077F4C0 XB1.2.1 ? PC1.2 0x008BD230 PC1.1 0x006E4440 PC1.0 0x006E45E0 XB1.0 ?.

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
template <>
char* NiTPointerListBase<NiTPointerAllocator<UInt32>, char*>::Remove(char* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiStricmp -> stricmp; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077F000 XB1.2.1 0x825E4D08 PC1.2 0x008BCF60 PC1.1 0x006E4180 PC1.0 0x006E4320 XB1.0 ?.
void NiD3DShaderProgramFactory::AddProgramDirectory(const char* pacDirectory)
{
    if (!pacDirectory || !strcmp(pacDirectory, ""))
        return;

    // First, check if it's already in there...
    char* pacCheckName;
    char acSourcePath[NI_MAX_PATH];

    NiStrcpy(acSourcePath, NI_MAX_PATH, pacDirectory);
    for (unsigned int ui = 0; ui < strlen(acSourcePath); ui++)
    {
        if (acSourcePath[ui] == '/')
            acSourcePath[ui] = '\\';
    }

    NiTListIterator kIter = m_kProgramDirectories.GetHeadPos();
    while (kIter)
    {
        pacCheckName = m_kProgramDirectories.GetNext(kIter);
        if (pacCheckName)
        {
            // We know that the stored one is correct as we convert it when
            // we add it...
            if (stricmp(pacCheckName, acSourcePath) == 0)
            {
                // Already in there...
                return;
            }
        }
    }

    // Not in there... add it!
    unsigned int uiLen = strlen(acSourcePath) + 1;
    char* pacNewAdd = NiAlloc(char, uiLen);
    assert(pacNewAdd);
    NiStrcpy(pacNewAdd, uiLen, acSourcePath);

    m_kProgramDirectories.AddHead(pacNewAdd);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiStricmp -> stricmp).
// FUNCTION PC1.2.1 0x0077F370 XB1.2.1 0x825E4EC0 PC1.2 0x008BD2F0 PC1.1 0x006E42E0 PC1.0 0x006E4480 XB1.0 ?.
void NiD3DShaderProgramFactory::RemoveProgramDirectory(const char* pcDirectory)
{
    if (!pcDirectory || !strcmp(pcDirectory, ""))
        return;

    // First, check if it's already in there...
    char* pcCheckName;
    char acSourcePath[NI_MAX_PATH];

    NiStrcpy(acSourcePath, NI_MAX_PATH, pcDirectory);
    for (unsigned int ui = 0; ui < strlen(acSourcePath); ui++)
    {
        if (acSourcePath[ui] == '/')
            acSourcePath[ui] = '\\';
    }

    NiTListIterator kIter = m_kProgramDirectories.GetHeadPos();
    while (kIter)
    {
        pcCheckName = m_kProgramDirectories.GetNext(kIter);
        if (pcCheckName)
        {
            // We know that the stored one is correct as we convert it when
            // we add it...
            if (stricmp(pcCheckName, acSourcePath) == 0)
            {
                m_kProgramDirectories.Remove(pcCheckName);
                return;
            }
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077F460 XB1.2.1 0x825E5008 PC1.2 0x008BD3E0 PC1.1 0x006E43E0 PC1.0 0x006E4580 XB1.0 ?.
void NiD3DShaderProgramFactory::RemoveAllProgramDirectories()
{
    // First, check if it's already in there...
    char* pcCheckName;

    NiTListIterator kIter = m_kProgramDirectories.GetHeadPos();
    while (kIter)
    {
        pcCheckName = m_kProgramDirectories.GetNext(kIter);
        if (pcCheckName)
        {
            m_kProgramDirectories.Remove(pcCheckName);
            NiFree(pcCheckName);
        }
    }
}

// GLOBAL PC1.2.1 0x00B428AC XB1.2.1 0x82A84934 PC1.2 0x00BA3CB4 PC1.1 0x00B00ECC PC1.0 0x00AE724C XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTStringPointerMap<NiD3DShaderProgramCreator*>* NiD3DShaderProgramFactory::ms_pkShaderCreators = 0;

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077F680 XB1.2.1 0x825E52A8 PC1.2 0x008BD5E0 PC1.1 0x006E4610 PC1.0 0x006E47B0 XB1.0 ?.
void NiD3DShaderProgramFactory::CreateShaderCreatorMap()
{
    assert (ms_pkShaderCreators == NULL);
    ms_pkShaderCreators = new NiTStringPointerMap<NiD3DShaderProgramCreator*>;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077F6F0 XB1.2.1 ? PC1.2 0x008BD650 PC1.1 0x006E4680 PC1.0 0x006E4820 XB1.0 ?.
void NiD3DShaderProgramFactory::_SDMInit()
{
    if (ms_pkShaderCreators == NULL)
        CreateShaderCreatorMap();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EEB0 XB1.2.1 0x825E4BC0 PC1.2 0x008BCE10 PC1.1 0x006E3D40 PC1.0 0x006E3F30 XB1.0 ?.
void NiD3DShaderProgramFactory::_SDMShutdown()
{
    ms_pkShaderCreators->RemoveAll();
    delete ms_pkShaderCreators;
    ms_pkShaderCreators = NULL;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077F720 XB1.2.1 0x825E53C0 PC1.2 0x008BD680 PC1.1 0x006E46B0 PC1.0 0x006E4850 XB1.0 ?.
bool NiD3DShaderProgramFactory::RegisterShaderCreator(const char* pcExt, NiD3DShaderProgramCreator* pkCreator)
{
    // Make sure pcExt refers to the extension only!
    if (pcExt == NULL || strchr(pcExt, '.') != NULL)
        return false;

    // Only store lowercase extension
    char acFileExt[_MAX_EXT];
    unsigned int i = 0;
    for (; i < _MAX_EXT; i++)
    {
        acFileExt[i] = tolower(pcExt[i]);
        if (pcExt[i] == '\0')
            break;
    }
    assert (i < _MAX_EXT);

    if (ms_pkShaderCreators == NULL)
        CreateShaderCreatorMap();
    ms_pkShaderCreators->SetAt(acFileExt, pkCreator);
    return true;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077EE20 XB1.2.1 0x825E4B00 PC1.2 0x008BCD80 PC1.1 0x006E3CB0 PC1.0 0x006E3EA0 XB1.0 ?.
void NiD3DShaderProgramFactory::UnregisterShaderCreator(NiD3DShaderProgramCreator* pkCreator)
{
    if (ms_pkShaderCreators == NULL)
        return;

    NiTMapIterator kIter = ms_pkShaderCreators->GetFirstPos();
    while (kIter)
    {
        const char* pcExt = NULL;
        NiD3DShaderProgramCreator* pkMapCreator = NULL;
        ms_pkShaderCreators->GetNext(kIter, pcExt, pkMapCreator);
        if (pkCreator == pkMapCreator)
            ms_pkShaderCreators->RemoveAt(pcExt);
    }
}

