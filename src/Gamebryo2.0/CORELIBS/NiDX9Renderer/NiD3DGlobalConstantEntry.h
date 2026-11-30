// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DGlobalConstantEntry.h).
#ifndef GAMEBRYO_NID3DGLOBALCONSTANTENTRY_H
#define GAMEBRYO_NID3DGLOBALCONSTANTENTRY_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiD3DGlobalConstantEntry. Name src: EXE
class NiD3DGlobalConstantEntry : public NiRefObject
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DGlobalConstantEntry()
        : m_pszKey(0), m_uiKeyLength(0), m_eType(NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED), m_uiDataSize(0),
          m_pvDataSource(0) {}
    // Args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0077C1B0 XB1.2.1 0x825E0B08 PC1.2 0x008BB980 PC1.1 0x006E0F70 PC1.0 0x006E1020 XB1.0 ?.
    NiD3DGlobalConstantEntry(const char* pszKey, NiShaderAttributeDesc::AttributeType eType,
        unsigned int uiDataSize, void* pvDataSource);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825E0BB8 PC1.2 - PC1.1 0x006E1000 PC1.0 0x006E10B0 XB1.0 ?.
    virtual ~NiD3DGlobalConstantEntry();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetKey() const { return m_pszKey; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiShaderAttributeDesc::AttributeType GetType() const { return m_eType; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDataSize() const { return m_uiDataSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetDataSource() const { return m_pvDataSource; }

private:
    char* m_pszKey;            // 08. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiKeyLength;// 0C, key buffer size (NiD3DUtility::SetString). Name src: inferred
    NiShaderAttributeDesc::AttributeType m_eType; // 10. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiDataSize;// 14, capacity of the data buffer (SetData). Name src: Gamebryo 1.2.2.6
    void* m_pvDataSource;     // 18. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetData(unsigned int& uiDataSize, void*& pvDataSource) const;

public:
    // Donor API declarations (NiD3DGlobalConstantEntry; Gamebryo 2.3.0.1 / 1.2.2.6).
    void SetKey(const char* pszKey);
    bool IsBool() const;
    bool IsString() const;
    bool IsUnsignedInt() const;
    bool IsFloat() const;
    bool IsPoint2() const;
    bool IsPoint3() const;
    bool IsPoint4() const;
    bool IsMatrix3() const;
    bool IsMatrix4() const;
    bool IsColor() const;
    bool IsTexture() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00782680 XB1.2.1 0x825EDD98 PC1.2 0x008C3790 PC1.1 0x006E73F0 PC1.0 0x006E7550 XB1.0 ?.
    void SetData(unsigned int uiDataSize, void* pvDataSource);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DGlobalConstantEntry::GetData(unsigned int& uiDataSize, 
    void*& pvDataSource) const
{
    uiDataSize = m_uiDataSize;
    pvDataSource = m_pvDataSource;
}

NI_TMAP_INLINE_DTOR(const char*, NiD3DGlobalConstantEntry*)

#endif
