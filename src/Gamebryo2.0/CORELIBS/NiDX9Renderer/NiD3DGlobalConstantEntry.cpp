// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DGlobalConstantEntry.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DGlobalConstantEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"

// FUNCTION PC1.2.1 0x0077CBC0 XB1.2.1 0x825E0C80 PC1.2 0x008BC400 PC1.1 0x006E1340 PC1.0 0x006E1410 XB1.0 ?.
template <>
inline NiTStringTemplateMap<NiTMap<char const *, NiD3DGlobalConstantEntry * >, NiD3DGlobalConstantEntry * >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiD3DGlobalConstantEntry * >* pkItem = m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiD3DGlobalConstantEntry * >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x0077C220 XB1.2.1 ? PC1.2 0x008BB9F0 PC1.1 0x006E0FE0 PC1.0 0x006E1090 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077C6C0 XB1.2.1 ? PC1.2 F0x00416640 PC1.1 0x006E1670 PC1.0 0x006E16C0 XB1.0 ?.
template class NiTMapBase<DFALL<NiD3DGlobalConstantEntry *>,char const *,NiD3DGlobalConstantEntry *>;

// FUNCTION PC1.2.1 0x0077CDC0 XB1.2.1 ? PC1.2 0x008BC620 PC1.1 0x006E16B0 PC1.0 0x006E1700 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077CE00 XB1.2.1 ? PC1.2 0x008BC6A0 PC1.1 0x006E1C90 PC1.0 0x006E1CE0 XB1.0 ?.
template class NiTStringTemplateMap<NiTMap<char const *, NiD3DGlobalConstantEntry * >, NiD3DGlobalConstantEntry * >;

template class NiTStringMap<NiD3DGlobalConstantEntry * >;

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077C1B0 XB1.2.1 0x825E0B08 PC1.2 0x008BB980 PC1.1 0x006E0F70 PC1.0 0x006E1020 XB1.0 ?.
NiD3DGlobalConstantEntry::NiD3DGlobalConstantEntry(const char* pszKey,
    NiShaderAttributeDesc::AttributeType eType, unsigned int uiDataSize, void* pvDataSource)
    : m_pszKey(0), m_uiKeyLength(0), m_eType(NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED), m_uiDataSize(0),
      m_pvDataSource(0)
{
    m_uiKeyLength = NiD3DUtility::SetString(m_pszKey, m_uiKeyLength, pszKey);
    m_eType = eType;
    SetData(uiDataSize, pvDataSource);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00782680 XB1.2.1 0x825EDD98 PC1.2 0x008C3790 PC1.1 0x006E73F0 PC1.0 0x006E7550 XB1.0 ?.
void NiD3DGlobalConstantEntry::SetData(unsigned int uiDataSize, void* pvDataSource)
{
    if (m_uiDataSize < uiDataSize)
    {
        delete [] m_pvDataSource;
        m_pvDataSource = 0;
        m_uiDataSize = uiDataSize;
    }

    if (!m_pvDataSource)
    {
        //m_uiDataSize is in bytes.  Allocation should be as such.
        m_pvDataSource = new unsigned char[m_uiDataSize];
        assert(m_pvDataSource);
    }

    if (pvDataSource)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiMemcpy(m_pvDataSource, m_uiDataSize, pvDataSource, uiDataSize);
#else
        memcpy(m_pvDataSource, pvDataSource, uiDataSize);
#endif
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825E0BB8 PC1.2 - PC1.1 0x006E1000 PC1.0 0x006E10B0 XB1.0 ?.
NiD3DGlobalConstantEntry::~NiD3DGlobalConstantEntry()
{
    operator delete[](m_pszKey);
    operator delete[](m_pvDataSource);
}
