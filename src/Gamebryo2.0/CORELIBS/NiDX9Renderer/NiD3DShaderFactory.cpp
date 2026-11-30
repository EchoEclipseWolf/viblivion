// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderFactory.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderLibrary.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"

// FUNCTION PC1.2.1 0x0077CC30 XB1.2.1 ? PC1.2 0x008BC470 PC1.1 0x006E13C0 PC1.0 0x006E1490 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiShader * >, NiShader * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiShader * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiShader * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x0077CCA0 XB1.2.1 ? PC1.2 0x008BC500 PC1.1 0x006E1530 PC1.0 0x006E1580 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiShaderLibrary > >, NiPointer<NiShaderLibrary > >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPointer<NiShaderLibrary > >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPointer<NiShaderLibrary > >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// GLOBAL PC1.2.1 0x00B42898 XB1.2.1 0x82A8481C PC1.2 0x00BA3CAC PC1.1 0x00B00EB8 PC1.0 0x00AE7238 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiD3DShaderFactory* NiD3DShaderFactory::ms_pkD3DShaderFactory = 0;

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C0F0 XB1.2.1 ? PC1.2 0x008BB8C0 PC1.1 0x006E0E50 PC1.0 0x006E0EA0 XB1.0 ?.
NiD3DShaderFactory* NiD3DShaderFactory::GetD3DShaderFactory()
{
    return ms_pkD3DShaderFactory;
}

// GLOBAL PC1.2.1 0x00B42894 XB1.2.1 ? PC1.2 0x00BA3CA8 PC1.1 0x00B00EB4 PC1.0 0x00AE7234 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DShaderFactory::ms_uiNewShaderValue = 0;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077BFB0 XB1.2.1 0x825E04F0 PC1.2 0x008BB780 PC1.1 0x006E0D10 PC1.0 0x006E0D60 XB1.0 ?.
NiShader* NiD3DShaderFactory::RetrieveShader(const char* pcName,
    UInt32 uiImplementation, bool bReportNotFound)
{
    assert(IsActiveFactory());

    if (!m_pkRenderer)
    {
        OutputDebugString("Attempting to RetrieveShader w/out a valid "
            "renderer!\n");
        return 0;
    }

    if (!pcName || pcName[0] == '\0')
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Attempting to RetrieveShader w/out a valid name!\n");
        return 0;
    }

    NiShader* shader = FindShader(pcName, uiImplementation);
    if (!shader)
    {
        NiShaderLibrary* pkLibrary = GetFirstLibrary();
        while (pkLibrary)
        {
            shader = pkLibrary->GetShader(m_pkRenderer, pcName, uiImplementation);
            if (shader)
            {
                InsertShader(shader, uiImplementation);
                m_pkRenderer->RegisterD3DShader(static_cast<NiD3DShaderInterface*>(shader));
                static_cast<NiD3DShaderInterface*>(shader)->SetD3DRenderer(
                    m_pkRenderer);
                break;
            }

            pkLibrary = GetNextLibrary();
        }
    }
    if (bReportNotFound && !shader)
    {
        NiShaderFactory::ReportError(1, 0, "Failed to find shader %s, Implementation %d\n",
            pcName, uiImplementation);
    }
    return shader;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C450 XB1.2.1 0x825E0958 PC1.2 0x008BBC20 PC1.1 0x006E11D0 PC1.0 0x006E1280 XB1.0 ?.
NiShader* NiD3DShaderFactory::FindShader(const char* pcName,
    UInt32 uiImplementation)
{
    char acFullName[0x104];
    NiShader* pkShader = 0;
    NiSprintf(acFullName, 0x104, "%s%d", pcName, uiImplementation);
    return m_pkShaderMap->GetAt(acFullName, pkShader) ? pkShader : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C7C0 XB1.2.1 0x825E14F8 PC1.2 0x008BC000 PC1.1 0x006E1850 PC1.0 0x006E18A0 XB1.0 ?.
bool NiD3DShaderFactory::AttachShader(NiGeometry* geometry, NiShader* shader)
{
    const char* name = shader->GetName();
    if (!name)
    {
        char buffer[0x20];
        NiSprintf(buffer, 0x20, "NiD3DShader%d", ms_uiNewShaderValue++);
        shader->SetName(buffer);
        name = shader->GetName();
    }
    UInt32 implementation = shader->GetImplementation();
    NiShader* existing = RetrieveShader(name, implementation, false);
    if (existing)
    {
        if (existing != shader)
            return false;
    }
    else
    {
        m_pkRenderer->RegisterD3DShader(static_cast<NiD3DShaderInterface*>(shader));
        if (static_cast<NiD3DShaderInterface*>(shader)->GetIsBestImplementation())
            implementation = 0xFFFFFFFF;
        InsertShader(shader, implementation);
    }
    return AttachShaderToGeometry(geometry, shader);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C750 XB1.2.1 0x825E1450 PC1.2 0x008BBF90 PC1.1 0x006E17F0 PC1.0 0x006E1840 XB1.0 ?.
bool NiD3DShaderFactory::AttachShader(NiGeometry* geometry,
    const char* name, UInt32 implementation)
{
    NiShader* shader = RetrieveShader(name, implementation, true);
    if (!shader)
    {
        NiShaderFactory::ReportError(0x100, 0,
            "Cannot find shader %s, Implementation %d\n", name,
            implementation);
        return false;
    }
    if (implementation == 0xFFFFFFFF)
        static_cast<NiD3DShaderInterface*>(shader)->SetIsBestImplementation(1);
    return AttachShaderToGeometry(geometry, shader);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C2A0 XB1.2.1 0x825E0E78 PC1.2 0x008BBA70 PC1.1 0x006E1070 PC1.0 0x006E1120 XB1.0 ?.
bool NiD3DShaderFactory::AttachShaderToGeometry(NiGeometry* geometry,
    NiShader* shader)
{
    NiPointer<NiShader> holder = shader;
    NiD3DShader* d3dShader = static_cast<NiD3DShader*>(shader);
    if (!d3dShader->Initialize(m_pkRenderer))
    {
        NiShaderFactory::ReportError(1, 0, "Initialize on %s failed\n",
            shader->GetName());
        return false;
    }
    if (!d3dShader->SetupGeometry(geometry))
    {
        NiShaderFactory::ReportError(1, 0, "SetupGeometry on %s failed\n",
            shader->GetName());
        return false;
    }
    geometry->SetShader(shader);
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C370 XB1.2.1 0x825E0FD8 PC1.2 0x008BBB40 PC1.1 0x006E1110 PC1.0 0x006E11C0 XB1.0 ?.
bool NiD3DShaderFactory::DetachShader(NiGeometry* geometry)
{
    if (!geometry)
        return false;
    NiShader* pShader = geometry->GetShader();
    if (pShader)
    {
        pShader->GetName();
        geometry->m_spShader = 0;
    }
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0077C3D0 XB1.2.1 0x825E08F8 PC1.2 0x008BBBA0 PC1.1 0x006E1170 PC1.0 0x006E1220 XB1.0 ?.
void NiD3DShaderFactory::InsertShader(NiShader* pkShader,
    UInt32 uiImplementation)
{
    char acFullName[0x104];
    if (pkShader)
    {
        NiSprintf(acFullName, 0x104, "%s%d", pkShader->GetName(), uiImplementation);
        m_pkShaderMap->SetAt(acFullName, pkShader);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x0077C4D0 XB1.2.1 0x825E09C8 PC1.2 0x008BBCA0 PC1.1 0x006E1230 PC1.0 0x006E12E0 XB1.0 ?.
void NiD3DShaderFactory::RemoveShader(const char* pcName,
    UInt32 uiImplementation)
{
    char acFullName[0x104];
    NiSprintf(acFullName, 0x104, "%s%d", pcName, uiImplementation);
    m_pkShaderMap->RemoveAt(acFullName);
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; -if(m_pkShaderMap)).
// FUNCTION PC1.2.1 0x0077C540 XB1.2.1 0x825E0A18 PC1.2 0x008BBD10 PC1.1 0x006E1280 PC1.0 0x006E1330 XB1.0 ?.
void NiD3DShaderFactory::RemoveAllShaders()
{
    assert(IsActiveFactory() || m_pkShaderMap == NULL || 
        m_pkShaderMap->IsEmpty());

    m_pkShaderMap->RemoveAll();
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077C5E0 XB1.2.1 0x82689978 PC1.2 0x008BBDB0 PC1.1 0x006E1440 PC1.0 0x006CD390 XB1.0 ?.
// FUNCTION PC1.2.1 0x0077C8B0 XB1.2.1 0x825E1610 PC1.2 0x008BC0F0 PC1.1 0x006E1900 PC1.0 0x006E1950 XB1.0 ?.
void NiD3DShaderFactory::InsertLibrary(NiShaderLibrary* pkLibrary)
{
    assert(IsActiveFactory());

    if (!pkLibrary)
        return;

    assert(m_pkLibraryMap);

    m_pkLibraryMap->SetAt(pkLibrary->GetName(), pkLibrary);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
// FUNCTION PC1.2.1 0x0077C8E0 XB1.2.1 0x825E1688 PC1.2 0x008BC120 PC1.1 0x006E1930 PC1.0 0x006E1980 XB1.0 ?.
NiShaderLibrary* NiD3DShaderFactory::FindLibrary(const char* pcName)
{
    assert(IsActiveFactory());

    assert(m_pkLibraryMap);

    NiPointer<NiShaderLibrary> spLibrary = 0;

    if (m_pkLibraryMap->GetAt(pcName, spLibrary))
        return spLibrary;

    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>; -m_kLibraryIter=NULL;).
// FUNCTION PC1.2.1 0x0077C950 XB1.2.1 0x825E1788 PC1.2 0x008BC190 PC1.1 0x006E19A0 PC1.0 0x006E19F0 XB1.0 ?.
void NiD3DShaderFactory::RemoveLibrary(const char* pcName)
{
    assert(IsActiveFactory());

    assert(m_pkLibraryMap);

    NiPointer<NiShaderLibrary> spLibrary = 0;

    if (m_pkLibraryMap->GetAt(pcName, spLibrary))
    {
        if (spLibrary->GetRefCount() == 2)
        {
            m_pkLibraryMap->RemoveAt(pcName);
            // This doesn't have to be here, as it will occur when the
            // function exits. For testing purposes, it is here.
            spLibrary = 0;
        }
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077CEC0 XB1.2.1 0x825E1AD0 PC1.2 0x008BC720 PC1.1 0x006E1C10 PC1.0 0x006E1C60 XB1.0 ?.
void NiD3DShaderFactory::RemoveAllLibraries()
{
    NiShaderLibrary* pkLibrary = NiD3DShaderFactory::GetFirstLibrary();
    while (pkLibrary)
    {
        m_pkLibraryMap->RemoveAt(pkLibrary->GetName());
        pkLibrary = NiD3DShaderFactory::GetNextLibrary();
    }

    m_pkLibraryMap->RemoveAll();
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
// FUNCTION PC1.2.1 0x0077C9C0 XB1.2.1 0x825E1850 PC1.2 0x008BC200 PC1.1 0x006E1A10 PC1.0 0x006E1A60 XB1.0 ?.
NiShaderLibrary* NiD3DShaderFactory::GetFirstLibrary()
{
    assert(IsActiveFactory() || m_pkLibraryMap->IsEmpty());

    if (!m_pkLibraryMap)
        return 0;

    m_kLibraryIter = m_pkLibraryMap->GetFirstPos();
    if (m_kLibraryIter)
    {
        const char* pcName;
        NiPointer<NiShaderLibrary> spLibrary;
        m_pkLibraryMap->GetNext(m_kLibraryIter, pcName, spLibrary);
        return spLibrary;
    }

    return 0;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
// FUNCTION PC1.2.1 0x0077CA50 XB1.2.1 0x825E1908 PC1.2 0x008BC290 PC1.1 0x006E1AA0 PC1.0 0x006E1AF0 XB1.0 ?.
NiShaderLibrary* NiD3DShaderFactory::GetNextLibrary()
{
    assert(IsActiveFactory() || m_pkLibraryMap->IsEmpty());

    if (!m_pkLibraryMap)
        return 0;

    if (m_kLibraryIter)
    {
        const char* pcName;
        NiPointer<NiShaderLibrary> spLibrary;
        m_pkLibraryMap->GetNext(m_kLibraryIter, pcName, spLibrary);
        return spLibrary;
    }
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C090 XB1.2.1 ? PC1.2 0x008BB860 PC1.1 0x006E0E20 PC1.0 0x006E0E40 XB1.0 ?.
UInt32 NiD3DShaderFactory::GetMinorPixelShaderVersion(UInt32 uiVersion)
{
    assert(IsActiveFactory());

    return D3DSHADER_VERSION_MINOR(uiVersion);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C0C0 XB1.2.1 ? PC1.2 0x008BB890 PC1.1 0x006E0DF0 PC1.0 0x006E0E50 XB1.0 ?.
UInt32 NiD3DShaderFactory::GetMajorPixelShaderVersion(UInt32 uiVersion)
{
    assert(IsActiveFactory());

    return D3DSHADER_VERSION_MAJOR(uiVersion);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C0A0 XB1.2.1 ? PC1.2 0x008BB870 PC1.1 0x006E0E00 PC1.0 0x006E0E60 XB1.0 ?.
UInt32 NiD3DShaderFactory::CreatePixelShaderVersion(UInt32 uiMajorVersion, UInt32 uiMinorVersion)
{
    assert(IsActiveFactory());

    return D3DPS_VERSION(uiMajorVersion, uiMinorVersion);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0077C090 XB1.2.1 ? PC1.2 F0x008BB860 PC1.1 F0x006E0E20 PC1.0 F0x006E0E40 XB1.0 ?.
UInt32 NiD3DShaderFactory::GetMinorVertexShaderVersion(UInt32 version)
{
    return version & 0xFF;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0077C0C0 XB1.2.1 ? PC1.2 F0x008BB890 PC1.1 F0x006E0DF0 PC1.0 F0x006E0E50 XB1.0 ?.
UInt32 NiD3DShaderFactory::GetMajorVertexShaderVersion(UInt32 version)
{
    return (version >> 8) & 0xFF;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C0D0 XB1.2.1 ? PC1.2 0x008BB8A0 PC1.1 0x006E0E30 PC1.0 0x006E0E80 XB1.0 ?.
UInt32 NiD3DShaderFactory::CreateVertexShaderVersion(UInt32 uiMajorVersion, UInt32 uiMinorVersion)
{
    assert(IsActiveFactory());

    return D3DVS_VERSION(uiMajorVersion, uiMinorVersion);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077C1A0 XB1.2.1 0x825E0800 PC1.2 0x008BB970 PC1.1 0x006E0F00 PC1.0 0x006E0F50 XB1.0 ?.
const char* NiD3DShaderFactory::GetRendererString() const
{
    return "DX9";
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C100 XB1.2.1 0x825E06B0 PC1.2 0x008BB8D0 PC1.1 0x006E0E60 PC1.0 0x006E0EB0 XB1.0 ?.
const char* NiD3DShaderFactory::GetFirstProgramDirectory(NiTListIterator& kIter)
{
    NiD3DShaderProgramFactory* pkSPFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (!pkSPFactory)
        return 0;

    return pkSPFactory->GetFirstProgramDirectory(kIter);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C120 XB1.2.1 0x825E0700 PC1.2 0x008BB8F0 PC1.1 0x006E0E80 PC1.0 0x006E0ED0 XB1.0 ?.
const char* NiD3DShaderFactory::GetNextProgramDirectory(NiTListIterator& kIter)
{
    NiD3DShaderProgramFactory* pkSPFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (!pkSPFactory)
        return 0;

    return pkSPFactory->GetNextProgramDirectory(kIter);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C140 XB1.2.1 0x825E0750 PC1.2 0x008BB910 PC1.1 0x006E0EA0 PC1.0 0x006E0EF0 XB1.0 ?.
void NiD3DShaderFactory::AddProgramDirectory(const char* pacDirectory)
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->AddProgramDirectory(pacDirectory);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C160 XB1.2.1 0x825E0790 PC1.2 0x008BB930 PC1.1 0x006E0EC0 PC1.0 0x006E0F10 XB1.0 ?.
void NiD3DShaderFactory::RemoveProgramDirectory(const char* pacDirectory)
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->RemoveProgramDirectory(pacDirectory);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077C180 XB1.2.1 0x825E07D0 PC1.2 0x008BB950 PC1.1 0x006E0EE0 PC1.0 0x006E0F30 XB1.0 ?.
void NiD3DShaderFactory::RemoveAllProgramDirectories()
{
    NiD3DShaderProgramFactory* pkFactory = 
        NiD3DShaderProgramFactory::GetInstance();
    if (pkFactory)
        pkFactory->RemoveAllProgramDirectories();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiD3DShaderLibrary -> NiShaderLibrary; -(NiD3DShaderLibrary*); -(NiD3DShaderLibrary*)).
// FUNCTION PC1.2.1 0x0077BF70 XB1.2.1 0x825E0460 PC1.2 0x008BB740 PC1.1 0x006E0CD0 PC1.0 0x006E0D20 XB1.0 ?.
void NiD3DShaderFactory::SetRenderer(NiD3DRenderer* pkRenderer)
{
    if (m_pkRenderer != pkRenderer)
    {
        m_pkRenderer = pkRenderer;
        NiShaderLibrary* pkLibrary = GetFirstLibrary();
        while (pkLibrary)
        {
            pkLibrary->SetRenderer(pkRenderer);
            pkLibrary = GetNextLibrary();
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C080 XB1.2.1 0x825E0658 PC1.2 0x008BB850 PC1.1 0x006E0DE0 PC1.0 0x006E0E30 XB1.0 ?.
void NiD3DShaderFactory::PurgeAllShaderRendererData()
{
    assert(IsActiveFactory());

    // PurgeAllShaderRendererData is called when the application wishes to
    // destroy the renderer, but retain the currently 'loaded' shader list.
    // This will call NiD3DRenderer::PurgeAllD3DShaders to destroy the
    // renderer specific data contained in them. However, the 'shell' of the
    // shader will still exist to allow for recreation of the data and reuse
    // of the shader.
    if (!m_pkRenderer)
        return;

    m_pkRenderer->PurgeAllD3DShaders();
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077C550 XB1.2.1 0x825E0A20 PC1.2 0x008BBD20 PC1.1 0x006E1290 PC1.0 0x006E1340 XB1.0 ?.
void NiD3DShaderFactory::RestoreAllShaderRendererData()
{
    assert(IsActiveFactory());

    if (!m_pkRenderer || !m_pkShaderMap)
        return;

    // The shader map will be walked, with each shader being 'recreated'.
    NiShader* pkShader = 0;
    const char* pcName;
    NiTMapIterator kIter = m_pkShaderMap->GetFirstPos();
    while (kIter)
    {
        m_pkShaderMap->GetNext(kIter, pcName, pkShader);
        if (pkShader)
        {
            // Set the renderer pointer
            NiD3DShaderInterface* pkD3DShader = 
                (NiD3DShaderInterface*)pkShader;
            if (pkD3DShader->IsInitialized() == false)
            {
                pkD3DShader->SetD3DRenderer(m_pkRenderer);
                pkD3DShader->RecreateRendererData();
                m_pkRenderer->RegisterD3DShader(pkD3DShader);
            }
        }
    }
}

// FUNCTION PC1.2.1 0x0077D090 XB1.2.1 0x825E1C30 PC1.2 0x008BC8F0 PC1.1 0x006E1E10 PC1.0 0x006E1E60 XB1.0 ?.
NiD3DShaderFactory::~NiD3DShaderFactory()
{
    // We could call the PurgeAllShaderRendererData() function here to 
    // guarantee that all renderer data is released. We will assume that if 
    // the renderer has been deleted this will have already occured, and if
    // it hasn't, the renderer will take care of it.

    RemoveAllShaders();
    RemoveAllLibraries();
    
    delete m_pkShaderMap;
    delete m_pkLibraryMap;

    // Release the global constants still registered.
    NiTMapIterator kIter = m_kGlobalConstantMap.GetFirstPos();
    while (kIter)
    {
        const char* pcKey;
        NiD3DGlobalConstantEntry* pvEntry = 0;
        m_kGlobalConstantMap.GetNext(kIter, pcKey, pvEntry);
        if (pvEntry)
            ReleaseGlobalShaderConstant(pcKey);
    }

    m_pkRenderer = 0;
}

// FUNCTION PC1.2.1 0x0077CF60 XB1.2.1 0x825E1978 PC1.2 0x008BC7C0 PC1.1 0x006E1CF0 PC1.0 0x006E1D40 XB1.0 ?.
NiD3DShaderFactory::NiD3DShaderFactory() :
    NiShaderFactory(), 
    m_pkRenderer(NULL)
{
    m_pkShaderMap = new NiTStringPointerMap<NiShader*>(59, true);
    assert(m_pkShaderMap);
    m_pkLibraryMap = 
        new NiTStringPointerMap<NiPointer<NiShaderLibrary> >(37, false);
    assert(m_pkLibraryMap);
}

extern void NiDX9Warning(const char* format, ...);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077D180 XB1.2.1 0x825E1D48 PC1.2 0x008BC9E0 PC1.1 0x006E1F00 PC1.0 0x006E1F50 XB1.0 ?.
void NiD3DShaderFactory::_SDMInit()
{
    if (!Create())
        NiDX9Warning("Failed to create shader factory!");
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiShaderFactory* NiD3DShaderFactory::Create()
{
    if (!ms_pkD3DShaderFactory)
    {
        ms_pkD3DShaderFactory = new NiD3DShaderFactory;
        ms_pkShaderFactory = ms_pkD3DShaderFactory;
    }
    return ms_pkShaderFactory;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C270 XB1.2.1 0x825E0890 PC1.2 0x008BBA40 PC1.1 0x006E1040 PC1.0 0x006E10F0 XB1.0 ?.
void NiD3DShaderFactory::_SDMShutdown()
{
    if (ms_pkD3DShaderFactory)
    {
        if (ms_pkShaderFactory == ms_pkD3DShaderFactory)
            ms_pkShaderFactory = 0;
        delete ms_pkD3DShaderFactory;
        ms_pkD3DShaderFactory = 0;
    }
}

// FUNCTION PC1.2.1 0x0077CE20 XB1.2.1 ? PC1.2 0x008BC660 PC1.1 0x006E1730 PC1.0 0x006E1780 XB1.0 ?.
template class NiTPointerMap<char const *,NiShader *>;

// FUNCTION PC1.2.1 0x0077CE60 XB1.2.1 ? PC1.2 0x008BC6C0 PC1.1 0x006E17B0 PC1.0 0x006E1800 XB1.0 ?.
template class NiTPointerMap<char const *,NiPointer<NiShaderLibrary> >;

// Name src: EXE.
// FUNCTION PC1.2.1 0x0077CD10 XB1.2.1 ? PC1.2 0x008BC570 PC1.1 0x006E15B0 PC1.0 0x006E1600 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077C720 XB1.2.1 0x825E1388 PC1.2 0x008BBF60 PC1.1 0x006E1770 PC1.0 0x006E17C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiPointer<NiShaderLibrary > >;

// FUNCTION PC1.2.1 0x0077C6F0 XB1.2.1 0x825E0DB0 PC1.2 0x008BBF30 PC1.1 0x006E16F0 PC1.0 0x006E1740 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiShader * >;

// FUNCTION PC1.2.1 0x0077CEA0 XB1.2.1 0x825E1400 PC1.2 0x008BC700 PC1.1 0x0093F1C0 PC1.0 0x006E5F20 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077CF40 XB1.2.1 ? PC1.2 0x008BC7A0 PC1.1 0x006E1CB0 PC1.0 0x006E1D00 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077CAB0 XB1.2.1 0x825E1040 PC1.2 0x008BC2F0 PC1.1 0x006E1B00 PC1.0 0x006E1B50 XB1.0 ?.
bool NiShaderFactory::RegisterGlobalShaderConstant(const char* kKey, NiShaderAttributeDesc::AttributeType eType, UInt32 uiDataSize, void* pvInitialData)
{
    if (!NiD3DShaderFactory::ms_pkD3DShaderFactory)
        return false;

    NiD3DGlobalConstantEntry* pvEntry;
    NiD3DGlobalConstantEntry* pkEntry = 0;
    if (NiD3DShaderFactory::ms_pkD3DShaderFactory->m_kGlobalConstantMap.GetAt(
        kKey, pvEntry))
    {
        pkEntry = (NiD3DGlobalConstantEntry*)pvEntry;
    }

    if (pkEntry)
    {
        // Ensure that it is the same type!
        if (pkEntry->GetType() != eType)
            return false;

        pkEntry->IncRefCount();
        return true;
    }

    pkEntry = new NiD3DGlobalConstantEntry(kKey, eType, uiDataSize,
        pvInitialData);
    if (!pkEntry)
        return false;

    pkEntry->IncRefCount();

    NiD3DShaderFactory::ms_pkD3DShaderFactory->m_kGlobalConstantMap.SetAt(
        pkEntry->GetKey(), pkEntry);

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077CB50 XB1.2.1 0x825E1148 PC1.2 0x008BC390 PC1.1 0x006E1BA0 PC1.0 0x006E1BF0 XB1.0 ?.
bool NiShaderFactory::ReleaseGlobalShaderConstant(const char* kKey)
{
    if (!NiD3DShaderFactory::ms_pkD3DShaderFactory)
        return false;

    NiD3DGlobalConstantEntry* pvEntry;
    NiD3DGlobalConstantEntry* pkEntry = 0;
    if (NiD3DShaderFactory::ms_pkD3DShaderFactory->m_kGlobalConstantMap.GetAt(
        kKey, pvEntry))
    {
        pkEntry = (NiD3DGlobalConstantEntry*)pvEntry;
    }

    if (!pkEntry)
        return false;

    if (pkEntry->GetRefCount() == 1)
        NiD3DShaderFactory::ms_pkD3DShaderFactory->m_kGlobalConstantMap.RemoveAt(kKey);

    pkEntry->DecRefCount();

    return true;
}

