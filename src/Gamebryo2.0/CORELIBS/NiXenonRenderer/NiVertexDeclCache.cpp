// File src: FNV PDB (d:/_fallout3/platforms/common/code/gamebryo2.2/corelibs/nixenonrenderer/nivertexdeclcache.cpp).
// Xbox-only: FUNCTION annotations in this library are Xbox 360 addresses.
#include "Gamebryo2.0/CORELIBS/NiXenonRenderer/NiXenonRenderer.h"

// Compares two vertex elements field by field.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static inline bool ElementsEqual(const _D3DVERTEXELEMENT9& kA, const _D3DVERTEXELEMENT9& kB)
{
    return kA.Stream == kB.Stream && kA.Offset == kB.Offset && kA.Type == kB.Type &&
        kA.Method == kB.Method && kA.Usage == kB.Usage && kA.UsageIndex == kB.UsageIndex;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CCB58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool NiVertexDeclCache::Entry::Matches(const _D3DVERTEXELEMENT9* pakVertexElements)
{
    UInt32 i;
    for (i = 0; pakVertexElements[i].Stream != 0xFF; i++)
    {
        if (m_pakVertexElements[i].Stream == 0xFF)
            break;
        if (!ElementsEqual(pakVertexElements[i], m_pakVertexElements[i]))
            return false;
    }
    if (pakVertexElements[i].Stream == m_pakVertexElements[i].Stream)
        return true;
    return false;
}

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CCD00 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 NiVertexDeclCache::HashVertexElements(const _D3DVERTEXELEMENT9* pakVertexElements)
{
    UInt32 uiHashValue = 0;
    for (UInt32 i = 0; pakVertexElements[i].Stream != 0xFF; i++)
    {
        const _D3DVERTEXELEMENT9* pkElement = &pakVertexElements[i];
        uiHashValue += (pkElement->Offset ^ pkElement->Type ^ pkElement->Stream) +
            pkElement->Usage;
    }
    return uiHashValue % m_uiNumBuckets;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CCD70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiVertexDeclCache::~NiVertexDeclCache()
{
    delete[] m_pakBuckets;
}

// Widens every bucket by m_uiGrowBy entries, keeping the existing entries.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CCDE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiVertexDeclCache::GrowHash()
{
    UInt32 uiNewEntriesPerBucket = m_uiEntriesPerBucket + m_uiGrowBy;
    Entry* pakNewBuckets = new Entry[m_uiNumBuckets * uiNewEntriesPerBucket];
    for (UInt32 i = 0; i < m_uiNumBuckets; i++)
    {
        memcpy(&pakNewBuckets[i * (m_uiEntriesPerBucket + m_uiGrowBy)],
            &m_pakBuckets[i * m_uiEntriesPerBucket], m_uiEntriesPerBucket * sizeof(Entry));
    }
    memset(m_pakBuckets, 0, m_uiNumBuckets * m_uiEntriesPerBucket * sizeof(Entry));
    delete[] m_pakBuckets;
    m_pakBuckets = pakNewBuckets;
    m_uiEntriesPerBucket += m_uiGrowBy;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CCF58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiD3DVertexDeclaration NiVertexDeclCache::RetrieveVertexDecl(
    const _D3DVERTEXELEMENT9* pakVertexElements, UInt32 uiHashValue, LPDIRECT3DDEVICE9 pkDevice)
{
    Entry* pkEntry = &m_pakBuckets[uiHashValue * m_uiEntriesPerBucket];
    UInt32 i;
    for (i = 0; pkEntry->m_pakVertexElements && i < m_uiEntriesPerBucket; i++)
    {
        if (pkEntry->Matches(pakVertexElements))
        {
            pkEntry->m_pkDecl->AddRef();
            return pkEntry->m_pkDecl;
        }
        pkEntry++;
    }

    if (i == m_uiEntriesPerBucket)
    {
        GrowHash();
        pkEntry = &m_pakBuckets[(uiHashValue + 1) * m_uiEntriesPerBucket - m_uiGrowBy];
    }

    NiD3DVertexDeclaration pkDecl = NULL;
    pkDevice->CreateVertexDeclaration(pakVertexElements, &pkDecl);
    if (pkDecl)
    {
        m_uiNumDecls++;
        UInt32 uiNumElements = 0;
        while (pakVertexElements[uiNumElements].Stream != 0xFF)
            uiNumElements++;
        uiNumElements++;
        pkEntry->m_pakVertexElements = new _D3DVERTEXELEMENT9[uiNumElements];
        memcpy(pkEntry->m_pakVertexElements, pakVertexElements,
            uiNumElements * sizeof(_D3DVERTEXELEMENT9));
        pkEntry->m_pkDecl = pkDecl;
        pkDecl->AddRef();
        return pkDecl;
    }
    return NULL;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CD0C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
NiD3DVertexDeclaration NiVertexDeclCache::CreateVertexDecl(
    const _D3DVERTEXELEMENT9* pakVertexElements, LPDIRECT3DDEVICE9 pkDevice)
{
    return RetrieveVertexDecl(pakVertexElements, HashVertexElements(pakVertexElements), pkDevice);
}
