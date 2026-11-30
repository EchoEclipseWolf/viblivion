// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h).
#ifndef GAMEBRYO_NISHADERFACTORY_H
#define GAMEBRYO_NISHADERFACTORY_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderLibrary.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Types.h"

class NiGeometry;
class NiShaderLibrary;
class NiShader;
class NiD3DGlobalConstantEntry;

// Type location src: FNV PDB.
// CLASS NiShaderFactory. Name src: EXE
class NiShaderFactory : public NiRefObject
{
public:
    // Names are from Gamebryo 1.2 NiShaderFactory.h.
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007383C0 XB1.2.1 ? PC1.2 0x009009A0 PC1.1 0x00772C40 PC1.0 0x00772EC0 XB1.0 ?.
    NiShaderFactory();
    // FUNCTION PC1.2.1 0x00738510 XB1.2.1 0x82628DC8 PC1.2 0x00900AF0 PC1.1 0x00772D40 PC1.0 0x00772FE0 XB1.0 ?.
    virtual ~NiShaderFactory();
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00592A60 XB1.2.1 ? PC1.2 F0x00591CA0 PC1.1 F0x00584CF0 PC1.0 F0x00573E00 XB1.0 ?.
    virtual NiShader* RetrieveShader(const char* pacName, UInt32 implementation,
        bool bReportNotFound = true) { return 0; }
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual NiShader* FindShader(const char*, UInt32) { return 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0076E420 XB1.2.1 ? PC1.2 F0x00900AE0 PC1.1 F0x006D3010 PC1.0 F0x006D30C0 XB1.0 ?.
    virtual bool AttachShader(NiGeometry*, const char*, UInt32) { return true; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00738500 XB1.2.1 ? PC1.2 F0x00694900 PC1.1 F0x0044A7A0 PC1.0 F0x00772FC0 XB1.0 ?.
    virtual bool AttachShader(NiGeometry*, NiShader*) { return true; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006FDFF0 XB1.2.1 ? PC1.2 F0x00986350 PC1.1 F0x00905740 PC1.0 F0x00905580 XB1.0 ?.
    virtual bool DetachShader(NiGeometry*) { return true; }
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void InsertShader(NiShader*, UInt32) {}
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void RemoveShader(const char*, UInt32) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void RemoveAllShaders() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void InsertLibrary(NiShaderLibrary* pkLibrary) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiShaderLibrary* FindLibrary(const char* pacName) { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RemoveLibrary(const char* pacName) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void RemoveAllLibraries() {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiShaderLibrary* GetFirstLibrary() { return 0; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiShaderLibrary* GetNextLibrary() { return 0; }
    virtual UInt32 GetMinorPixelShaderVersion(UInt32 version) = 0;
    virtual UInt32 GetMajorPixelShaderVersion(UInt32 version) = 0;
    virtual UInt32 CreatePixelShaderVersion(UInt32 majorVersion,
        UInt32 minorVersion) = 0;
    virtual UInt32 GetMinorVertexShaderVersion(UInt32 version) = 0;
    virtual UInt32 GetMajorVertexShaderVersion(UInt32 version) = 0;
    virtual UInt32 CreateVertexShaderVersion(UInt32 majorVersion,
        UInt32 minorVersion) = 0;
    virtual const char* GetRendererString() const = 0;
    virtual const char* GetFirstProgramDirectory(
        NiTListIterator& kIter) = 0;
    virtual const char* GetNextProgramDirectory(
        NiTListIterator& kIter) = 0;
    virtual void AddProgramDirectory(const char* pcDirectory) = 0;
    virtual void RemoveProgramDirectory(const char* pcDirectory) = 0;
    virtual void RemoveAllProgramDirectories() = 0;
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077CB50 XB1.2.1 0x825E1148 PC1.2 0x008BC390 PC1.1 0x006E1BA0 PC1.0 0x006E1BF0 XB1.0 ?.
    static bool ReleaseGlobalShaderConstant(const char* kKey);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077CAB0 XB1.2.1 0x825E1040 PC1.2 0x008BC2F0 PC1.1 0x006E1B00 PC1.0 0x006E1B50 XB1.0 ?.
    static bool RegisterGlobalShaderConstant(const char* key, NiShaderAttributeDesc::AttributeType type,
        UInt32 dataSize, void* initialData);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00738420 XB1.2.1 ? PC1.2 0x00900A00 PC1.1 0x00772CA0 PC1.0 0x00772F20 XB1.0 ?.
    static bool DetachShaderByGeometry(NiGeometry* geometry);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007383F0 XB1.2.1 ? PC1.2 0x009009D0 PC1.1 0x00772C70 PC1.0 0x00772EF0 XB1.0 ?.
    static bool AttachShaderByName(NiGeometry* geometry, const char* name,
        UInt32 implementation);
    // Callback signatures follow NISHADERFACTORY_* in Gamebryo 1.2.2.6.
    typedef bool (*ClassCreationCallback)(const char*, class NiRenderer*, int,
        char*[], bool, NiShaderLibrary**);
    typedef UInt32 (*RunParserCallback)(const char*, class NiRenderer*,
        const char*, bool);
    typedef UInt32 (*ErrorCallback)(const char*, UInt32 error, bool);
    // Gamebryo 1.2.2.6 NiShaderFactory error reporting.
    static bool RegisterErrorCallback(ErrorCallback callback);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00738460 XB1.2.1 0x82628CE0 PC1.2 0x00900A40 PC1.1 0x00772CD0 PC1.0 0x00772F50 XB1.0 ?.
    static unsigned int ReportError(unsigned int error, bool recoverable, const char* format, ...);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738440 XB1.2.1 ? PC1.2 0x00900A20 PC1.1 0x00772CC0 PC1.0 0x00772F40 XB1.0 ?.
    static void ReleaseAllShaders();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiShaderFactory* GetInstance() { return ms_pkShaderFactory; }
    static NiShaderFactory* ms_pkShaderFactory;

    ClassCreationCallback m_pfnClassCreate; // 08. Name src: Gamebryo 1.2.2.6
    RunParserCallback m_pfnRunParser;       // 0C. Name src: Gamebryo 1.2.2.6
    ErrorCallback m_pfnErrorCallback;       // 10. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiD3DShaderFactory. Name src: EXE
class NiD3DShaderFactory : public NiShaderFactory
{
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077BFB0 XB1.2.1 0x825E04F0 PC1.2 0x008BB780 PC1.1 0x006E0D10 PC1.0 0x006E0D60 XB1.0 ?.
    virtual NiShader* RetrieveShader(const char* pcName, UInt32 uiImplementation,
        bool bReportNotFound = true);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C450 XB1.2.1 0x825E0958 PC1.2 0x008BBC20 PC1.1 0x006E11D0 PC1.0 0x006E1280 XB1.0 ?.
    virtual NiShader* FindShader(const char* pcName, UInt32 uiImplementation);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C750 XB1.2.1 0x825E1450 PC1.2 0x008BBF90 PC1.1 0x006E17F0 PC1.0 0x006E1840 XB1.0 ?.
    virtual bool AttachShader(NiGeometry* geometry, const char* name,
        UInt32 implementation);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C7C0 XB1.2.1 0x825E14F8 PC1.2 0x008BC000 PC1.1 0x006E1850 PC1.0 0x006E18A0 XB1.0 ?.
    virtual bool AttachShader(NiGeometry* geometry, NiShader* shader);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C370 XB1.2.1 0x825E0FD8 PC1.2 0x008BBB40 PC1.1 0x006E1110 PC1.0 0x006E11C0 XB1.0 ?.
    virtual bool DetachShader(NiGeometry* geometry);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077C3D0 XB1.2.1 0x825E08F8 PC1.2 0x008BBBA0 PC1.1 0x006E1170 PC1.0 0x006E1220 XB1.0 ?.
    virtual void InsertShader(NiShader* pkShader, UInt32 uiImplementation);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077C4D0 XB1.2.1 0x825E09C8 PC1.2 0x008BBCA0 PC1.1 0x006E1230 PC1.0 0x006E12E0 XB1.0 ?.
    virtual void RemoveShader(const char* pcName, UInt32 uiImplementation);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; -if(m_pkShaderMap)).
    // FUNCTION PC1.2.1 0x0077C540 XB1.2.1 0x825E0A18 PC1.2 0x008BBD10 PC1.1 0x006E1280 PC1.0 0x006E1330 XB1.0 ?.
    virtual void RemoveAllShaders();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0077C5E0 XB1.2.1 0x82689978 PC1.2 0x008BBDB0 PC1.1 0x006E1440 PC1.0 0x006CD390 XB1.0 ?.
    virtual void InsertLibrary(NiShaderLibrary* pkLibrary);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
    // FUNCTION PC1.2.1 0x0077C8E0 XB1.2.1 0x825E1688 PC1.2 0x008BC120 PC1.1 0x006E1930 PC1.0 0x006E1980 XB1.0 ?.
    virtual NiShaderLibrary* FindLibrary(const char* pcName);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>; -m_kLibraryIter=NULL;).
    // FUNCTION PC1.2.1 0x0077C950 XB1.2.1 0x825E1788 PC1.2 0x008BC190 PC1.1 0x006E19A0 PC1.0 0x006E19F0 XB1.0 ?.
    virtual void RemoveLibrary(const char* pcName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077CEC0 XB1.2.1 0x825E1AD0 PC1.2 0x008BC720 PC1.1 0x006E1C10 PC1.0 0x006E1C60 XB1.0 ?.
    virtual void RemoveAllLibraries();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
    // FUNCTION PC1.2.1 0x0077C9C0 XB1.2.1 0x825E1850 PC1.2 0x008BC200 PC1.1 0x006E1A10 PC1.0 0x006E1A60 XB1.0 ?.
    virtual NiShaderLibrary* GetFirstLibrary();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiShaderLibraryPtr -> NiPointer<NiShaderLibrary>).
    // FUNCTION PC1.2.1 0x0077CA50 XB1.2.1 0x825E1908 PC1.2 0x008BC290 PC1.1 0x006E1AA0 PC1.0 0x006E1AF0 XB1.0 ?.
    virtual NiShaderLibrary* GetNextLibrary();
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C090 XB1.2.1 ? PC1.2 0x008BB860 PC1.1 0x006E0E20 PC1.0 0x006E0E40 XB1.0 ?.
    virtual UInt32 GetMinorPixelShaderVersion(UInt32 version);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C0C0 XB1.2.1 ? PC1.2 0x008BB890 PC1.1 0x006E0DF0 PC1.0 0x006E0E50 XB1.0 ?.
    virtual UInt32 GetMajorPixelShaderVersion(UInt32 version);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C0A0 XB1.2.1 ? PC1.2 0x008BB870 PC1.1 0x006E0E00 PC1.0 0x006E0E60 XB1.0 ?.
    virtual UInt32 CreatePixelShaderVersion(UInt32 majorVersion,
        UInt32 minorVersion);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0077C090 XB1.2.1 ? PC1.2 F0x008BB860 PC1.1 F0x006E0E20 PC1.0 F0x006E0E40 XB1.0 ?.
    virtual UInt32 GetMinorVertexShaderVersion(UInt32 version);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0077C0C0 XB1.2.1 ? PC1.2 F0x008BB890 PC1.1 F0x006E0DF0 PC1.0 F0x006E0E50 XB1.0 ?.
    virtual UInt32 GetMajorVertexShaderVersion(UInt32 version);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C0D0 XB1.2.1 ? PC1.2 0x008BB8A0 PC1.1 0x006E0E30 PC1.0 0x006E0E80 XB1.0 ?.
    virtual UInt32 CreateVertexShaderVersion(UInt32 majorVersion,
        UInt32 minorVersion);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0077C1A0 XB1.2.1 0x825E0800 PC1.2 0x008BB970 PC1.1 0x006E0F00 PC1.0 0x006E0F50 XB1.0 ?.
    virtual const char* GetRendererString() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C100 XB1.2.1 0x825E06B0 PC1.2 0x008BB8D0 PC1.1 0x006E0E60 PC1.0 0x006E0EB0 XB1.0 ?.
    virtual const char* GetFirstProgramDirectory(
        NiTListIterator& kIter);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C120 XB1.2.1 0x825E0700 PC1.2 0x008BB8F0 PC1.1 0x006E0E80 PC1.0 0x006E0ED0 XB1.0 ?.
    virtual const char* GetNextProgramDirectory(
        NiTListIterator& kIter);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C140 XB1.2.1 0x825E0750 PC1.2 0x008BB910 PC1.1 0x006E0EA0 PC1.0 0x006E0EF0 XB1.0 ?.
    virtual void AddProgramDirectory(const char* pacDirectory);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C160 XB1.2.1 0x825E0790 PC1.2 0x008BB930 PC1.1 0x006E0EC0 PC1.0 0x006E0F10 XB1.0 ?.
    virtual void RemoveProgramDirectory(const char* pacDirectory);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C180 XB1.2.1 0x825E07D0 PC1.2 0x008BB950 PC1.1 0x006E0EE0 PC1.0 0x006E0F30 XB1.0 ?.
    virtual void RemoveAllProgramDirectories();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiD3DShaderLibrary -> NiShaderLibrary; -(NiD3DShaderLibrary*); -(NiD3DShaderLibrary*)).
    // FUNCTION PC1.2.1 0x0077BF70 XB1.2.1 0x825E0460 PC1.2 0x008BB740 PC1.1 0x006E0CD0 PC1.0 0x006E0D20 XB1.0 ?.
    virtual void SetRenderer(NiD3DRenderer* pkRenderer);
    // Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C080 XB1.2.1 0x825E0658 PC1.2 0x008BB850 PC1.1 0x006E0DE0 PC1.0 0x006E0E30 XB1.0 ?.
    virtual void PurgeAllShaderRendererData();
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x0077C550 XB1.2.1 0x825E0A20 PC1.2 0x008BBD20 PC1.1 0x006E1290 PC1.0 0x006E1340 XB1.0 ?.
    virtual void RestoreAllShaderRendererData();
    // FUNCTION PC1.2.1 0x0077D090 XB1.2.1 0x825E1C30 PC1.2 0x008BC8F0 PC1.1 0x006E1E10 PC1.0 0x006E1E60 XB1.0 ?.
    virtual ~NiD3DShaderFactory();
    // FUNCTION PC1.2.1 0x0077CF60 XB1.2.1 0x825E1978 PC1.2 0x008BC7C0 PC1.1 0x006E1CF0 PC1.0 0x006E1D40 XB1.0 ?.
    NiD3DShaderFactory();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077D180 XB1.2.1 0x825E1D48 PC1.2 0x008BC9E0 PC1.1 0x006E1F00 PC1.0 0x006E1F50 XB1.0 ?.
    static void _SDMInit();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C270 XB1.2.1 0x825E0890 PC1.2 0x008BBA40 PC1.1 0x006E1040 PC1.0 0x006E10F0 XB1.0 ?.
    static void _SDMShutdown();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiShaderFactory* Create();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C2A0 XB1.2.1 0x825E0E78 PC1.2 0x008BBA70 PC1.1 0x006E1070 PC1.0 0x006E1120 XB1.0 ?.
    bool AttachShaderToGeometry(NiGeometry* geometry, NiShader* shader);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0077C0F0 XB1.2.1 ? PC1.2 0x008BB8C0 PC1.1 0x006E0E50 PC1.0 0x006E0EA0 XB1.0 ?.
    static NiD3DShaderFactory* GetD3DShaderFactory();
    // GLOBAL PC1.2.1 0x00B42898 XB1.2.1 0x82A8481C PC1.2 0x00BA3CAC PC1.1 0x00B00EB8 PC1.0 0x00AE7238 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiD3DShaderFactory* ms_pkD3DShaderFactory;
    // GLOBAL PC1.2.1 0x00B42894 XB1.2.1 ? PC1.2 0x00BA3CA8 PC1.1 0x00B00EB4 PC1.0 0x00AE7234 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_uiNewShaderValue;

    NiD3DRenderer* m_pkRenderer; // 14. Name src: Gamebryo 1.2.2.6
    NiTStringPointerMap<NiShader*>* m_pkShaderMap; // 18. Name src: Gamebryo 1.2.2.6
    NiTMapIterator m_kLibraryIter; // 1C. Name src: Gamebryo 1.2.2.6
    NiTStringPointerMap<NiPointer<NiShaderLibrary> >* m_pkLibraryMap; // 20. Name src: Gamebryo 1.2.2.6
    NiTStringMap<NiD3DGlobalConstantEntry*> m_kGlobalConstantMap; // 24. Name src: Gamebryo 1.2.2.6
};

#endif
