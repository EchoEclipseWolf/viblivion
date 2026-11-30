// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantMapEntry.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include <string.h>

namespace
{
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* Duplicate(const char* source)
    {
        if (!source) return 0;
        size_t length = strlen(source) + 1;
        char* result = new char[length];
        memcpy(result, source, length);
        return result;
    }
}

// FUNCTION PC1.2.1 0x009A84B0 XB1.2.1 0x829D7EE0 PC1.2 0x008BD950 PC1.1 0x00933630 PC1.0 0x00933130 XB1.0 ?.
NiD3DShaderConstantMapEntry::NiD3DShaderConstantMapEntry()
    : m_bActive(true), m_pszKey(0), m_uiFlags(0), m_uiExtra(0),
      m_uiShaderRegister(0), m_uiRegisterCount(0), m_pszVariableName(0),
      m_uiDataSize(0), m_uiDataStride(0), m_pvDataSource(0), m_bOwnData(false)
{
    if (!ms_bAttributeTablesInitialized)
        InitializeAttributeTables();
    if (!ms_bObjectTablesInitialized)
        InitializeObjectTables();
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiD3DShaderConstantMapEntry::NiD3DShaderConstantMapEntry(const char* key,
    UInt32 flags, UInt32 extra, UInt32 shaderRegister, UInt32 registerCount,
    UInt32 dataSize, UInt32 dataStride, void* data, bool copyData)
    : m_bActive(true), m_pszKey(Duplicate(key)), m_uiInternal(0), m_uiFlags(flags),
      m_uiExtra(extra), m_uiShaderRegister(shaderRegister),
      m_uiRegisterCount(registerCount), m_pszVariableName(0),
      m_uiDataSize(0), m_uiDataStride(0), m_pvDataSource(0), m_bOwnData(false)
{
    SetData(dataSize, dataStride, data, copyData);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x829D7FA8 PC1.2 - PC1.1 0x00933C80 PC1.0 0x00933780 XB1.0 ?.
NiD3DShaderConstantMapEntry::~NiD3DShaderConstantMapEntry()
{
    delete[] m_pszKey;
    delete[] m_pszVariableName;
    if (m_bOwnData) delete[] static_cast<UInt8*>(m_pvDataSource);
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A85C0 XB1.2.1 0x829D8110 PC1.2 0x008BDA60 PC1.1 0x00933730 PC1.0 0x00933230 XB1.0 ?.
void NiD3DShaderConstantMapEntry::SetVariableName(const char* name)
{
    if (name && name[0])
    {
        size_t length = strlen(name) + 1;
        if (m_pszVariableName && strlen(m_pszVariableName) < length)
        {
            delete[] m_pszVariableName;
            m_pszVariableName = 0;
        }
        if (!m_pszVariableName)
            m_pszVariableName = new char[length];
        NiStrcpy(m_pszVariableName, length, name);
    }
    else
    {
        // This is likely a very bad thing...
        delete [] m_pszVariableName;
        m_pszVariableName = NULL;
    }
}

// FUNCTION PC1.2.1 0x009A8B70 XB1.2.1 ? PC1.2 0x008BE010 PC1.1 0x00933C60 PC1.0 0x00933760 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B428D8 XB1.2.1 ? PC1.2 0x00BA3CD0 PC1.1 0x00B00EF8 PC1.0 0x00AE7278 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt32 NiD3DShaderConstantMapEntry::ms_auiAttributeTypeMap[14];
// GLOBAL PC1.2.1 0x00B4294C XB1.2.1 ? PC1.2 0x00BA3D44 PC1.1 0x00B00F6C PC1.0 0x00AE72EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt8 NiD3DShaderConstantMapEntry::ms_aucAttributeIndexMap[14];
// GLOBAL PC1.2.1 0x00B4295B XB1.2.1 ? PC1.2 0x00BA3D53 PC1.1 0x00B00F7B PC1.0 0x00AE72FB XB1.0 ?. Name src: Gamebryo 1.2.2.6
bool NiD3DShaderConstantMapEntry::ms_bAttributeTablesInitialized;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00783C70 XB1.2.1 0x825EE8F8 PC1.2 0x008BD7A0 PC1.1 0x006E8A20 PC1.0 0x006E8B80 XB1.0 ?.
void NiD3DShaderConstantMapEntry::InitializeAttributeTables()
{
    ms_auiAttributeTypeMap[0x00] = 0;
    ms_auiAttributeTypeMap[0x01] = 1;
    ms_auiAttributeTypeMap[0x02] = 2;
    ms_auiAttributeTypeMap[0x03] = 3;
    ms_auiAttributeTypeMap[0x04] = 4;
    ms_auiAttributeTypeMap[0x05] = 5;
    ms_auiAttributeTypeMap[0x06] = 6;
    ms_auiAttributeTypeMap[0x07] = 7;
    ms_auiAttributeTypeMap[0x08] = 8;
    ms_auiAttributeTypeMap[0x09] = 9;
    ms_auiAttributeTypeMap[0x0A] = 10;
    ms_auiAttributeTypeMap[0x0B] = 11;
    ms_auiAttributeTypeMap[0x0C] = 12;
    ms_auiAttributeTypeMap[0x0D] = 13;

    ms_aucAttributeIndexMap[0x00] = 0;
    ms_aucAttributeIndexMap[0x01] = 1;
    ms_aucAttributeIndexMap[0x02] = 2;
    ms_aucAttributeIndexMap[0x03] = 3;
    ms_aucAttributeIndexMap[0x04] = 4;
    ms_aucAttributeIndexMap[0x05] = 5;
    ms_aucAttributeIndexMap[0x06] = 6;
    ms_aucAttributeIndexMap[0x07] = 7;
    ms_aucAttributeIndexMap[0x08] = 8;
    ms_aucAttributeIndexMap[0x09] = 9;
    ms_aucAttributeIndexMap[0x0A] = 10;
    ms_aucAttributeIndexMap[0x0B] = 11;
    ms_aucAttributeIndexMap[0x0C] = 12;
    ms_aucAttributeIndexMap[0x0D] = 13;

    ms_bAttributeTablesInitialized = true;
}

// GLOBAL PC1.2.1 0x00B42914 XB1.2.1 ? PC1.2 0x00BA3D0C PC1.1 0x00B00F34 PC1.0 0x00AE72B4 XB1.0 ?. Name src: inferred
UInt32 NiD3DShaderConstantMapEntry::ms_auiObjectTypeMap[9];
// GLOBAL PC1.2.1 0x00B42938 XB1.2.1 0x82A84D1C PC1.2 0x00BA3D30 PC1.1 0x00B00F58 PC1.0 0x00AE72D8 XB1.0 ?. Name src: inferred
UInt16 NiD3DShaderConstantMapEntry::ms_ausObjectFlagMap[9];
// GLOBAL PC1.2.1 0x00B4295C XB1.2.1 ? PC1.2 0x00BA3D54 PC1.1 0x00B00F7C PC1.0 0x00AE72FC XB1.0 ?. Name src: inferred
bool NiD3DShaderConstantMapEntry::ms_bObjectTablesInitialized;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00783D70 XB1.2.1 0x825EE9F8 PC1.2 0x008BD8A0 PC1.1 0x006E8B20 PC1.0 0x006E8C80 XB1.0 ?.
void NiD3DShaderConstantMapEntry::InitializeObjectTables()
{
    ms_auiObjectTypeMap[0] = 0;
    ms_auiObjectTypeMap[1] = 1;
    ms_auiObjectTypeMap[2] = 2;
    ms_auiObjectTypeMap[3] = 3;
    ms_auiObjectTypeMap[4] = 4;
    ms_auiObjectTypeMap[5] = 5;
    ms_auiObjectTypeMap[6] = 6;
    ms_auiObjectTypeMap[7] = 7;
    ms_auiObjectTypeMap[8] = 8;

    ms_ausObjectFlagMap[0] = 0x0;
    ms_ausObjectFlagMap[1] = 0x100;
    ms_ausObjectFlagMap[2] = 0x200;
    ms_ausObjectFlagMap[3] = 0x300;
    ms_ausObjectFlagMap[4] = 0x400;
    ms_ausObjectFlagMap[5] = 0x500;
    ms_ausObjectFlagMap[6] = 0x600;
    ms_ausObjectFlagMap[7] = 0x700;
    ms_ausObjectFlagMap[8] = 0x800;

    ms_bObjectTablesInitialized = true;
}

