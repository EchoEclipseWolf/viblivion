// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramFactory.h).
#ifndef GAMEBRYO_NID3DSHADERPROGRAMFACTORY_H
#define GAMEBRYO_NID3DSHADERPROGRAMFACTORY_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

// Type location src: FNV PDB.
// CLASS NiD3DShaderProgramFactory. Name src: EXE
class NiD3DShaderProgramFactory : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 0x0077F500 XB1.2.1 0x825E5060 PC1.2 0x008BD460 PC1.1 0x006E44A0 PC1.0 0x006E4640 XB1.0 ?.
    NiD3DShaderProgramFactory();
    __declspec(nothrow) virtual ~NiD3DShaderProgramFactory();

    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0077EAF0 XB1.2.1 0x825E4488 PC1.2 0x008BCA40 PC1.1 0x006E3990 PC1.0 0x006E3AF0 XB1.0 ?.
    static void Destroy();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077EBB0 XB1.2.1 0x825E4808 PC1.2 0x008BCB10 PC1.1 0x006E3A50 PC1.0 0x006E3C40 XB1.0 ?.
    static void SetD3DRenderer(NiD3DRenderer* pkD3DRenderer);
    // GLOBAL PC1.2.1 0x00B428B0 XB1.2.1 ? PC1.2 0x00BA3CB8 PC1.1 0x00B00ED0 PC1.0 0x00AE7250 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static D3DDevicePtr ms_pkD3DDevice;
    // GLOBAL PC1.2.1 0x00B428B4 XB1.2.1 ? PC1.2 0x00BA3CBC PC1.1 0x00B00ED4 PC1.0 0x00AE7254 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiD3DRenderer* ms_pkD3DRenderer;
    // GLOBAL PC1.2.1 0x00B428B8 XB1.2.1 ? PC1.2 0x00BA3CC0 PC1.1 0x00B00ED8 PC1.0 0x00AE7258 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiD3DRenderState* ms_pkD3DRenderState;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EAE0 XB1.2.1 0x825E4478 PC1.2 0x008BCA30 PC1.1 0x006E3980 PC1.0 0x006E3AE0 XB1.0 ?.
    static NiD3DShaderProgramFactory* GetInstance();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EC20 XB1.2.1 ? PC1.2 0x008BCB80 PC1.1 0x006E3AC0 PC1.0 0x006E3CB0 XB1.0 ?.
    const char* GetFirstProgramDirectory(
        NiTListIterator& kIter);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EC40 XB1.2.1 ? PC1.2 0x008BCBA0 PC1.1 0x006E3AE0 PC1.0 0x006E3CD0 XB1.0 ?.
    const char* GetNextProgramDirectory(
        NiTListIterator& kIter);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiStricmp -> stricmp; NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077F000 XB1.2.1 0x825E4D08 PC1.2 0x008BCF60 PC1.1 0x006E4180 PC1.0 0x006E4320 XB1.0 ?.
    void AddProgramDirectory(const char* pcDirectory);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiStricmp -> stricmp).
    // FUNCTION PC1.2.1 0x0077F370 XB1.2.1 0x825E4EC0 PC1.2 0x008BD2F0 PC1.1 0x006E42E0 PC1.0 0x006E4480 XB1.0 ?.
    void RemoveProgramDirectory(const char* pcDirectory);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077F460 XB1.2.1 0x825E5008 PC1.2 0x008BD3E0 PC1.1 0x006E43E0 PC1.0 0x006E4580 XB1.0 ?.
    void RemoveAllProgramDirectories();

    NiTPointerList<char*> m_kProgramDirectories; // 08. Name src: Gamebryo 1.2.2.6
    NiTStringPointerMap<NiD3DVertexShader*>* m_pkVertexShaderMap; // 18. Name src: Gamebryo 1.2.2.6
    NiTStringPointerMap<NiD3DPixelShader*>* m_pkPixelShaderMap; // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderProgramFactory; Gamebryo 2.3.0.1 / 1.2.2.6).
    static void SetD3DDevice(D3DDevicePtr pkD3DDevice);
    static void SetD3DRenderState(NiD3DRenderState* pkRS);
    static NiD3DShaderProgramFactory* Create();
    static NiD3DVertexShader* CreateVertexShaderFromFile(const char* pcFileName, const char* pcShaderName, const char* pcEntryPoint, const char* pcShaderTarget, NiD3DVertexDeclaration hDecl, unsigned int uiUsage, bool bSoftwareVP = false, bool bRecoverable = false);
    static NiD3DVertexShader* CreateVertexShaderFromBuffer(const void* pvBuffer, unsigned int uiBufferSize, const char* pcExt, const char* pcShaderName, const char* pcEntryPoint, const char* pcShaderTarget, NiD3DVertexDeclaration hDecl, unsigned int uiUsage, bool bSoftwareVP = false, bool bRecoverable = false);
    static NiD3DPixelShader* CreatePixelShaderFromFile(const char* pcFileName, const char* pcShaderName, const char* pcEntryPoint, const char* pcShaderTarget, bool bRecoverable = false);
    static NiD3DPixelShader* CreatePixelShaderFromBuffer(const void* pvBuffer, unsigned int uiBufferSize, const char* pcExt, const char* pcShaderName, const char* pcEntryPoint, const char* pcShaderTarget, bool bRecoverable = false);
    static unsigned int GetUniversalShaderCreationFlags();
    static void SetUniversalShaderCreationFlags(unsigned int uiFlags);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077F720 XB1.2.1 0x825E53C0 PC1.2 0x008BD680 PC1.1 0x006E46B0 PC1.0 0x006E4850 XB1.0 ?.
    static bool RegisterShaderCreator(const char* pcExt, NiD3DShaderProgramCreator* pkCreator);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EE20 XB1.2.1 0x825E4B00 PC1.2 0x008BCD80 PC1.1 0x006E3CB0 PC1.0 0x006E3EA0 XB1.0 ?.
    static void UnregisterShaderCreator(NiD3DShaderProgramCreator* pkCreator);
    static NiD3DShaderProgramCreator* GetShaderCreator(const char* pcFilename);
    static void Shutdown();
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EB10 XB1.2.1 0x825E44D8 PC1.2 0x008BCA60 PC1.1 0x006E39B0 PC1.0 0x006E3B10 XB1.0 ?.
    static bool RecreateVertexShader(NiD3DVertexShader* pkVertexShader);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EB50 XB1.2.1 0x825E4590 PC1.2 0x008BCAA0 PC1.1 0x006E39F0 PC1.0 0x006E3B50 XB1.0 ?.
    static bool RecreatePixelShader(NiD3DPixelShader* pkPixelShader);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077EFA0 XB1.2.1 0x825E4C28 PC1.2 0x008BCF00 PC1.1 0x006E4120 PC1.0 0x006E42C0 XB1.0 ?.
    static void ReleaseVertexShader(NiD3DVertexShader* pkShader);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x0077EFD0 XB1.2.1 0x825E4C98 PC1.2 0x008BCF30 PC1.1 0x006E4150 PC1.0 0x006E42F0 XB1.0 ?.
    static void ReleasePixelShader(NiD3DPixelShader* pkShader);
    NiD3DVertexShader* GetVertexShader(const char* pcShaderName);
    NiD3DPixelShader* GetPixelShader(const char* pcShaderName);
    void InsertVertexShaderIntoMap(NiD3DVertexShader* pkShader);
    void RemoveVertexShaderFromMap(const char* pcShaderName);
    void InsertPixelShaderIntoMap(NiD3DPixelShader* pkShader);
    void RemovePixelShaderFromMap(const char* pcShaderName);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077EC60 XB1.2.1 0x825E48E8 PC1.2 0x008BCBC0 PC1.1 0x006E3B00 PC1.0 0x006E3CF0 XB1.0 ?.
    static bool NiD3DShaderProgramFactory::ResolveShaderFileName( const char* pcOriginalName, char* pcTrueName, unsigned int uiStringLen);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077F6F0 XB1.2.1 ? PC1.2 0x008BD650 PC1.1 0x006E4680 PC1.0 0x006E4820 XB1.0 ?.
    static void _SDMInit();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077EEB0 XB1.2.1 0x825E4BC0 PC1.2 0x008BCE10 PC1.1 0x006E3D40 PC1.0 0x006E3F30 XB1.0 ?.
    static void _SDMShutdown();
    static NiD3DShaderProgramFactory* ms_pkFactory;
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077F680 XB1.2.1 0x825E52A8 PC1.2 0x008BD5E0 PC1.1 0x006E4610 PC1.0 0x006E47B0 XB1.0 ?.
    static void CreateShaderCreatorMap();
    static NiTStringPointerMap<NiD3DShaderProgramCreator*>* ms_pkShaderCreators;
    void ClearFFShaderList();
};

#endif
