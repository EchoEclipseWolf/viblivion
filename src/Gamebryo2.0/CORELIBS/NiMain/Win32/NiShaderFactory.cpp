// File src: Gamebryo 1.2.2.6 (CoreLibs/NiMain/Win32/NiShaderFactory.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <stdarg.h>
#include <stdio.h>

// GLOBAL PC1.2.1 0x00B40120 XB1.2.1 0x82A857DC PC1.2 0x00BA4F20 PC1.1 0x00B63B60 PC1.0 0x00B49EE8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiShaderFactory* NiShaderFactory::ms_pkShaderFactory;

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007383C0 XB1.2.1 ? PC1.2 0x009009A0 PC1.1 0x00772C40 PC1.0 0x00772EC0 XB1.0 ?.
NiShaderFactory::NiShaderFactory()
    : m_pfnClassCreate(0), m_pfnRunParser(0), m_pfnErrorCallback(0)
{
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738440 XB1.2.1 ? PC1.2 0x00900A20 PC1.1 0x00772CC0 PC1.0 0x00772F40 XB1.0 ?.
void NiShaderFactory::ReleaseAllShaders()
{
    if (!ms_pkShaderFactory)
        return;

    ms_pkShaderFactory->RemoveAllShaders();
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00738460 XB1.2.1 0x82628CE0 PC1.2 0x00900A40 PC1.1 0x00772CD0 PC1.0 0x00772F50 XB1.0 ?.
unsigned int NiShaderFactory::ReportError(unsigned int eError,
    bool bRecoverable, const char* pacFmt, ...)
{
    if (!ms_pkShaderFactory)
        return false;

    char acError[2048];
    va_list args;
    va_start(args, pacFmt);
    vsprintf_s(acError, 2048, pacFmt, args);
    va_end(args);

    if (ms_pkShaderFactory->m_pfnErrorCallback)
    {
        return ms_pkShaderFactory->m_pfnErrorCallback(acError, eError,
            bRecoverable);
    }

    // The 2.3 NiOutputDebugString fallback is absent in this build.
    ((void)0);
    ((void)0);
    if (!bRecoverable)
        ((void)0);
    ((void)0);

    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007383F0 XB1.2.1 ? PC1.2 0x009009D0 PC1.1 0x00772C70 PC1.0 0x00772EF0 XB1.0 ?.
bool NiShaderFactory::AttachShaderByName(NiGeometry* geometry,
    const char* name, UInt32 implementation)
{
    if (!geometry)
        return false;
    if (!ms_pkShaderFactory)
        return false;
    return ms_pkShaderFactory->AttachShader(geometry, name, implementation);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00738420 XB1.2.1 ? PC1.2 0x00900A00 PC1.1 0x00772CA0 PC1.0 0x00772F20 XB1.0 ?.
bool NiShaderFactory::DetachShaderByGeometry(NiGeometry* geometry)
{
    if (!geometry)
        return false;
    if (!ms_pkShaderFactory)
        return false;
    return ms_pkShaderFactory->DetachShader(geometry);
}

// FUNCTION PC1.2.1 0x00738590 XB1.2.1 0x82628E70 PC1.2 0x00900B70 PC1.1 0x00772DB0 PC1.0 0x00773050 XB1.0 ?.
namespace
{
// NiShaderFactory is abstract; a concrete derived type forces its vtable and
// scalar deleting destructor to be emitted.
// Type location src: inferred.
struct ShaderFactoryEmit : public NiShaderFactory
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetMinorPixelShaderVersion(UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetMajorPixelShaderVersion(UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 CreatePixelShaderVersion(UInt32, UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetMinorVertexShaderVersion(UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 GetMajorVertexShaderVersion(UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual UInt32 CreateVertexShaderVersion(UInt32, UInt32) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual const char* GetRendererString() const { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual const char* GetFirstProgramDirectory(
        NiTListIterator&) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual const char* GetNextProgramDirectory(
        NiTListIterator&) { return 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void AddProgramDirectory(const char*) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void RemoveProgramDirectory(const char*) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void RemoveAllProgramDirectories() {}
};
}

// FUNCTION PC1.2.1 0x0077D160 XB1.2.1 0x825E1D80 PC1.2 0x008BC9C0 PC1.1 0x006E1EE0 PC1.0 0x006E1F30 XB1.0 ?.

// FUNCTION PC1.2.1 0x00738510 XB1.2.1 0x82628DC8 PC1.2 0x00900AF0 PC1.1 0x00772D40 PC1.0 0x00772FE0 XB1.0 ?.
NiShaderFactory::~NiShaderFactory()
{
    if (ms_pkShaderFactory)
        ms_pkShaderFactory->RemoveAllShaders();
    if (ms_pkShaderFactory)
        ms_pkShaderFactory->RemoveAllLibraries();
}
