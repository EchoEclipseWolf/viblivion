// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/shaderbuffer.h).
#ifndef BSSHADER_SHADERBUFFER_H
#define BSSHADER_SHADERBUFFER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Types.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "TESShared/TESTerrainLODQuad.h" // BackgroundTask
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x00401F00 XB1.2.1 ? PC1.2 0x00401F10 PC1.1 0x00401FA0 PC1.0 0x00401EA0 XB1.0 ?.
extern void* FormHeap_Allocate(size_t auiSize);

// Entry of a loaded shader package: name, size and the compiled code that follows it in the package blob.
// CLASS ShaderBufferEntry. Name src: FNV PDB
class ShaderBufferEntry;

// Precompiled shader package (shaderpackageNNN.sdp) loaded at render init and searched by shader name.
// CLASS ShaderBuffer. Name src: FNV PDB
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1: the shader package is loaded as a background task (base fields 00-13).
class ShaderBuffer : public BackgroundTask
#else
class ShaderBuffer
#endif
{
public:
    ShaderBuffer(SInt32 aeBufferType);
    ~ShaderBuffer();
    // Loads the package file and indexes its entries by name.
    bool Load(const char* apFileName);
    ShaderBufferEntry* Get(const char* apName);

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }

    char* pcFileName;                                   // 00. Name src: inferred
    void* pData;                                        // 04. Name src: inferred
    NiTStringPointerMap<ShaderBufferEntry*> kEntries;  // 08. Name src: inferred
public:
    static UInt32 GetShaderBufferLevel();
};

// One compiled shader queued for writing into a shader package.
// Type location src: FNV PDB.
// CLASS ShaderBufferData. Name src: FNV PDB
class ShaderBufferData
{
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DAB00 XB1.2.1 0x8271DC48 PC1.2 0x007E9B40 PC1.1 0x0087EC20 PC1.0 0x00880820 XB1.0 ?.
    ShaderBufferData(const char* apName, const void* apData, UInt32 aiSize);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* p) {}

    char pName[0x100];                 // 00. Name src: FNV PDB
    UInt32 uiSize;                      // 100. Name src: FNV PDB
    void* pData;                        // 104. Name src: FNV PDB
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QSize() const { return uiSize; }
};

// Collects compiled shaders and writes them out as a shader package.
// Type location src: FNV PDB.
// CLASS ShaderBufferCreator. Name src: FNV PDB
class ShaderBufferCreator : public NiTArray<ShaderBufferData*>
{
public:
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DAF50 XB1.2.1 0x8271DEF0 PC1.2 0x007E9F50 PC1.1 0x0087F190 PC1.0 0x00880D20 XB1.0 ?.
    void Add(const char* apName, const void* apShader, UInt32 aiSize);
};

#endif
