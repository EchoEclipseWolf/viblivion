// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h).
#ifndef GAMEBRYO_NIGEOMETRYDATA_H
#define GAMEBRYO_NIGEOMETRYDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiPoint2;
class NiColorA;
class NiQuaternion;
class NiAdditionalGeometryData;
class NiAVObject;
class NiNode;
class NiObjectGroup;

// Strided view of one vertex stream; compressed streams hold packed data.
// Type location src: inferred.
// CLASS NiTConvertingStrideIterator. Name src: FNV PDB
template <class T> class NiTConvertingStrideIterator
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTConvertingStrideIterator() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTConvertingStrideIterator(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : m_pvCurrentPosition(pvData), m_iStride(iStride), m_bCompressed(bCompressed) {}
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetCurrentPosition() { return m_pvCurrentPosition; }

    void* m_pvCurrentPosition;  // 00. Name src: OR PDB
    int m_iStride;              // 04. Name src: OR PDB
    bool m_bCompressed;         // 08. Name src: OR PDB
};

// Type location src: inferred.
// CLASS NiBlendWeights. Name src: OR PDB
struct NiBlendWeights
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBlendWeights() { fWeights[0] = fWeights[1] = fWeights[2] = fWeights[3] = 0.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float& operator[](int i) { return fWeights[i]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const float& operator[](int i) const { return fWeights[i]; }

    float fWeights[4];  // 00. Name src: OR PDB
};
class NiBlendIndices;

// Type location src: inferred.
// CLASS NiGeometryDataIteratorNiPoint3. Name src: FNV PDB
class NiGeometryDataIteratorNiPoint3 : public NiTConvertingStrideIterator<NiPoint3>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiPoint3() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiPoint3(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : NiTConvertingStrideIterator<NiPoint3>(pvData, uiNumElements, iStride, bCompressed) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004B7450 PC1.0 0x004B75A0 XB1.0 ?.
    void Get(ptrdiff_t i, NiPoint3& kPoint) const
    {
#ifdef XENON // the stream holds a GPU address (mapped back to the cached CPU view); compressed streams are half floats
        UInt32 uiAddress = (UInt32)m_pvCurrentPosition;
        char* pcData = (char*)((uiAddress & 0x1FFFFFFF) + (((uiAddress >> 20) + 0x200) & 0x1000) + 0xC0000000)
            + i * m_iStride;
        if (m_bCompressed)
            XMStoreFloat3((XMFLOAT3*)&kPoint, XMLoadHalf4((const XMHALF4*)pcData));
        else
            kPoint = *(NiPoint3*)pcData;
#else
        kPoint = *(NiPoint3*)((char*)m_pvCurrentPosition + i * m_iStride);
#endif
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Set(ptrdiff_t i, const NiPoint3& kPoint)
    {
        *(NiPoint3*)((char*)m_pvCurrentPosition + i * m_iStride) = kPoint;
    }
};

// Type location src: inferred.
// CLASS NiGeometryDataIteratorNiPoint2. Name src: FNV PDB
class NiGeometryDataIteratorNiPoint2 : public NiTConvertingStrideIterator<NiPoint2>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiPoint2() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiPoint2(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : NiTConvertingStrideIterator<NiPoint2>(pvData, uiNumElements, iStride, bCompressed) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Get(ptrdiff_t iIndex, NiPoint2& kPoint) const
    {
        kPoint = *(NiPoint2*)((char*)m_pvCurrentPosition + iIndex * m_iStride);
    }
};

// Type location src: inferred.
// CLASS NiGeometryDataIteratorNiColorA. Name src: FNV PDB
class NiGeometryDataIteratorNiColorA : public NiTConvertingStrideIterator<NiColorA>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiColorA() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiColorA(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : NiTConvertingStrideIterator<NiColorA>(pvData, uiNumElements, iStride, bCompressed) {}
    // Reads element i; compressed streams hold BGRA bytes scaled to 0..1.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004C1440 XB1.2.1 ? PC1.2 0x004C1450 PC1.1 0x004B73C0 PC1.0 0x004B7510 XB1.0 ?.
    void Get(ptrdiff_t iIndex, NiColorA& kValue) const;
};

// Type location src: inferred.
// CLASS NiGeometryDataIteratorNiBlendWeights. Name src: FNV PDB
class NiGeometryDataIteratorNiBlendWeights : public NiTConvertingStrideIterator<NiBlendWeights>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiBlendWeights() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiBlendWeights(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : NiTConvertingStrideIterator<NiBlendWeights>(pvData, uiNumElements, iStride, bCompressed) {}
};

// Type location src: inferred.
// CLASS NiGeometryDataIteratorNiBlendIndices. Name src: FNV PDB
class NiGeometryDataIteratorNiBlendIndices : public NiTConvertingStrideIterator<NiBlendIndices>
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiBlendIndices() {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryDataIteratorNiBlendIndices(void* pvData, size_t uiNumElements, ptrdiff_t iStride, bool bCompressed)
        : NiTConvertingStrideIterator<NiBlendIndices>(pvData, uiNumElements, iStride, bCompressed) {}
};

// Type location src: OR PDB.
// CLASS NiGeometryData. Name src: EXE
class NiGeometryData : public NiObject
{
protected:
    // GLOBAL PC1.2.1 0x00B3FE00 XB1.2.1 0x82A85600 PC1.2 0x00BA4D00 PC1.1 0x00B63180 PC1.0 0x00B49500 XB1.0 ?. Name src: OR PDB
    static NiObjectGroup* m_pkGroup;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCompressFlags() const { return m_ucCompressFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetKeepFlags() const { return m_ucKeepFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCompressFlags(UInt32 v) { m_ucCompressFlags = v; }
    // Type location src: OR PDB.
    enum DataFlags
    {
        NBT_METHOD_NONE = 0x0000,
        NBT_METHOD_NDL = 0x1000,
        NBT_METHOD_DEPRECATED = 0x2000,
        NBT_METHOD_ATI = 0x3000,
        NBT_METHOD_MASK = 0xF000,
        TEXTURE_SET_MASK = 0x003F
    };
    enum
    {
        VERTEX_MASK = 0x0001,
        NORMAL_MASK = 0x0002,
        COLOR_MASK = 0x0004,
        TEXTURE_MASK = 0x0008,
        DIRTY_MASK = 0x0FFF
    };
    // Type location src: OR PDB.
    enum Consistency
    {
        MUTABLE = 0x0000,
        STATIC = 0x4000,
        VOLATILE = 0x8000,
        CONSISTENCY_MASK = 0xF000
    };
    // Type location src: FNV PDB.
    // CLASS RendererData. Name src: Gamebryo 1.2.2.6
    class RendererData
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~RendererData() {}
        bool ContainsVertexData(UInt32 shaderParameter) const;
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetVertexCount() const { return m_usVertices; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Consistency GetConsistency() const
    { return static_cast<Consistency>(m_usDirtyFlags & CONSISTENCY_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetVertices() { return m_pkVertex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetVertices() const { return m_pkVertex; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetNormals() { return m_pkNormal; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3* GetNormals() const { return m_pkNormal; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA* GetColors() { return m_pkColor; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColorA* GetColors() const { return m_pkColor; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2* GetTextures() { return m_pkTexture; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint2* GetTextures() const { return m_pkTexture; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-&; [ -> +; -]).
    // FUNCTION PC1.2.1 0x007282F0 XB1.2.1 0x8261B908 PC1.2 0x008F3C20 PC1.1 0x00747780 PC1.0 0x00747870 XB1.0 ?.
    NiPoint2* GetTextureSet(UInt16 usSet);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline const NiPoint2* GetTextureSet(UInt16 set) const
    { return const_cast<NiGeometryData*>(this)->GetTextureSet(set); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetTextureSets() const { return m_usDataFlags & TEXTURE_SET_MASK; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    DataFlags GetNormalBinormalTangentMethod() const
    {
        return static_cast<DataFlags>(m_usDataFlags & NBT_METHOD_MASK);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetDataFlags() const { return m_usDataFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RendererData* GetRendererData() const { return m_pkBuffData; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAdditionalGeometryData* GetAdditionalGeometryData()
    { return m_spAdditionalGeomData; }
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 F0x006C61E0 XB1.2.1 ? PC1.2 0x008F4330 PC1.1 0x00747E30 PC1.0 F0x006F1D80 XB1.0 ?.
    void SetAdditionalGeometryData(NiAdditionalGeometryData* pkAddData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiBound& GetBound() const { return m_kBound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBound& GetBound() { return m_kBound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBound(const NiBound& bound) { m_kBound = bound; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererData(RendererData* data) { m_pkBuffData = data; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConsistency(Consistency consistency)
    {
        m_usDirtyFlags = (m_usDirtyFlags & 0x0FFF) | consistency;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkAsChanged(UInt16 flags) { m_usDirtyFlags |= flags; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetDirtyFlags() const { return m_usDirtyFlags; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearChanges() { m_usDirtyFlags &= 0xF000; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddKeepFlags(UInt8 flags) { m_ucKeepFlags |= flags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetKeepFlags(UInt32 flags) { m_ucKeepFlags = flags; }

protected:
    // Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00728670 XB1.2.1 0x8261BD78 PC1.2 0x008F3FA0 PC1.1 0x00747AD0 PC1.0 0x00747BC0 XB1.0 ?.
    NiGeometryData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod);
    // FUNCTION PC1.2.1 0x00728770 XB1.2.1 0x8261BE60 PC1.2 0x008F40A0 PC1.1 0x00747BC0 PC1.0 0x00747CB0 XB1.0 ?.
    NiGeometryData();
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728280 XB1.2.1 0x8261B868 PC1.2 0x008F3BB0 PC1.1 0x007476D0 PC1.0 0x007477C0 XB1.0 ?.
    void CreateNormals(bool bInitialize);
    void SetData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00728390 XB1.2.1 0x8261B9C8 PC1.2 0x008F3CC0 PC1.1 0x00747830 PC1.0 0x00747920 XB1.0 ?.
    void ReplaceData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728AB0 XB1.2.1 0x8261C2B8 PC1.2 0x008F4430 PC1.1 0x00747F40 PC1.0 0x00747FE0 XB1.0 ?.
    bool LockPackedVertexData(bool bWriteAccess);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728B20 XB1.2.1 0x8261C358 PC1.2 0x008F44A0 PC1.1 0x00747FB0 PC1.0 0x00748050 XB1.0 ?.
    void UnlockPackedVertexData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728B60 XB1.2.1 0x8261C3E0 PC1.2 0x008F44E0 PC1.1 0x00747FF0 PC1.0 0x00748090 XB1.0 ?.
    void GetVerticesIterator(NiGeometryDataIteratorNiPoint3& arIterator);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00728C00 XB1.2.1 0x8261C4B8 PC1.2 0x008F4580 PC1.1 0x00748090 PC1.0 0x00748130 XB1.0 ?.
    void GetBlendWeightsIterator(NiGeometryDataIteratorNiBlendWeights& arIterator);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728C80 XB1.2.1 0x8261C578 PC1.2 0x008F4600 PC1.1 0x00748110 PC1.0 0x007481B0 XB1.0 ?.
    void GetBlendIndicesIterator(NiGeometryDataIteratorNiBlendIndices& arIterator);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728D00 XB1.2.1 0x8261C628 PC1.2 0x008F4680 PC1.1 0x00748190 PC1.0 0x00748230 XB1.0 ?.
    void GetNormalsIterator(NiGeometryDataIteratorNiPoint3& arIterator);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00728DB0 XB1.2.1 0x8261C6F8 PC1.2 0x008F4730 PC1.1 0x00748240 PC1.0 0x007482E0 XB1.0 ?.
    void GetColorsIterator(NiGeometryDataIteratorNiColorA& arIterator);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00728E70 XB1.2.1 0x8261C7E0 PC1.2 0x008F47F0 PC1.1 0x00748300 PC1.0 0x007483A0 XB1.0 ?.
    void GetTextureSetIterator(unsigned short usSet, NiGeometryDataIteratorNiPoint2& arIterator);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007287C0 XB1.2.1 0x8261BEE0 PC1.2 0x008F40F0 PC1.1 0x00747C10 PC1.0 0x00747D00 XB1.0 ?.
    void CreateColors(bool bInitialize);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00728890 XB1.2.1 0x8261BFE0 PC1.2 0x008F41C0 PC1.1 0x00747CD0 PC1.0 0x00747DC0 XB1.0 ?.
    void Replace(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal,
        NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets,
        DataFlags eNBTMethod);
    typedef unsigned char VertexMask;
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728440 XB1.2.1 0x8261BA28 PC1.2 0x008F3D70 PC1.1 0x00747890 PC1.0 0x00747980 XB1.0 ?.
    int VertexCompare(unsigned short v0, unsigned short v1, VertexMask mask = ~0) const;
protected:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00729370 XB1.2.1 0x8261CDF0 PC1.2 0x008F4CF0 PC1.1 0x00748830 PC1.0 0x007488D0 XB1.0 ?.
    void IndexQSort(unsigned short* pusIndex, VertexMask mask, int l, int r) const;
public:
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00729C50 XB1.2.1 0x8261DCC0 PC1.2 0x008F55D0 PC1.1 0x00749120 PC1.0 0x007491C0 XB1.0 ?.
    void IndexSort(unsigned short*& pusIndex0, unsigned short*& pusIndex1, VertexMask mask) const;
protected:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728A00 XB1.2.1 0x8261C1D8 PC1.2 0x008F4380 PC1.1 0x00747E80 PC1.0 0x00747F20 XB1.0 ?.
    int ChoosePivot(unsigned short* pusIndex, VertexMask mask, int l, int r) const;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00728760 XB1.2.1 0x8261BE50 PC1.2 0x008F4090 PC1.1 0x00747BB0 PC1.0 0x00747CA0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00729450 XB1.2.1 0x8261CEF8 PC1.2 0x008F4DD0 PC1.1 0x00748900 PC1.0 0x007489A0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00728F20 XB1.2.1 0x8261C8C0 PC1.2 0x008F48A0 PC1.1 0x007483B0 PC1.0 0x00748450 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00728F50 XB1.2.1 0x8261BC30 PC1.2 0x008F48D0 PC1.1 0x00748410 PC1.0 0x007484B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007299A0 XB1.2.1 0x8261D5B8 PC1.2 0x008F5320 PC1.1 0x00748E90 PC1.0 0x00748F30 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00728F90 XB1.2.1 0x8261C920 PC1.2 0x008F4910 PC1.1 0x00748450 PC1.0 0x007484F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x00729D00 XB1.2.1 0x8261D8B0 PC1.2 0x008F5680 PC1.1 0x007491A0 PC1.0 0x00749240 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (0 -> NiGeometryData::NBT_METHOD_NONE).
    // FUNCTION PC1.2.1 0x007285E0 XB1.2.1 0x8261BCB0 PC1.2 0x008F3F10 PC1.1 0x00747A40 PC1.0 0x00747B30 XB1.0 ?.
    virtual UInt32 GetBlockAllocationSize() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728650 XB1.2.1 0x8261B848 PC1.2 0x008F3F80 PC1.1 0x00747AB0 PC1.0 0x00747BA0 XB1.0 ?.
    virtual NiObjectGroup* GetGroup() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00728660 XB1.2.1 0x8261B858 PC1.2 0x008F3F90 PC1.1 0x00747AC0 PC1.0 0x00747BB0 XB1.0 ?.
    virtual void SetGroup(NiObjectGroup* pkGroup);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16) {}
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0051A9F0 XB1.2.1 ? PC1.2 F0x0051AC50 PC1.1 F0x00517470 PC1.0 F0x004610F0 XB1.0 ?.
    virtual UInt16 GetActiveVertexCount() const { return m_usVertices; }
    virtual void CalculateNormals() = 0;
    // FUNCTION PC1.2.1 0x007291E0 XB1.2.1 0x8261CC50 PC1.2 0x008F4B60 PC1.1 0x007486A0 PC1.0 0x00748740 XB1.0 ?.
    virtual ~NiGeometryData();

protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNumTextureSets(UInt16 count)
    {
        m_usDataFlags = (m_usDataFlags & ~TEXTURE_SET_MASK) |
            (count & TEXTURE_SET_MASK);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNormalBinormalTangentMethod(DataFlags method)
    {
        m_usDataFlags = (m_usDataFlags & ~NBT_METHOD_MASK) | method;
    }

    UInt16 m_usVertices;                 // 08. Name src: Gamebryo 1.2.2.6
    UInt16 m_usID;                       // 0A. Name src: Gamebryo 1.2.2.6
    NiBound m_kBound;                    // 0C. Name src: Gamebryo 1.2.2.6
    NiPoint3* m_pkVertex;                // 1C. Name src: Gamebryo 1.2.2.6
    NiPoint3* m_pkNormal;                // 20. Name src: Gamebryo 1.2.2.6
    NiColorA* m_pkColor;                 // 24. Name src: Gamebryo 1.2.2.6
    NiPoint2* m_pkTexture;               // 28. Name src: Gamebryo 1.2.2.6
    UInt16 m_usDataFlags;                // 2C. Name src: Gamebryo 1.2.2.6
    UInt16 m_usDirtyFlags;               // 2E. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucKeepFlags;                 // 30. Name src: Gamebryo 1.2.2.6
    UInt8 m_ucCompressFlags;             // 31. Name src: Gamebryo 1.2.2.6
    NiPointer<NiAdditionalGeometryData> m_spAdditionalGeomData; // 34. Name src: Gamebryo 2.3.0.1
    RendererData* m_pkBuffData;          // 38. Name src: Gamebryo 1.2.2.6
    bool m_bVBLocked;                    // 3C. Name src: OR PDB
    bool m_bVBLockWrite;                 // 3D. Name src: OR PDB

    // GLOBAL PC1.2.1 0x00B27504 XB1.2.1 0x82A4FF10 PC1.2 0x00B2E1CC PC1.1 0x00AE646C PC1.0 0x00AD0E5C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt16 ms_usNextID;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetRevisionID() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearRevisionID();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetUniqueID() const;
public:
    enum
    {
        COMPRESS_NORM = 1,
        COMPRESS_COLOR = 2,
        COMPRESS_UV = 4,
        COMPRESS_WEIGHT = 8,
        COMPRESS_POSITION = 16,
        COMPRESS_ALL = 31,
    };
public:
    enum
    {
        KEEP_XYZ = 1,
        KEEP_NORM = 2,
        KEEP_COLOR = 4,
        KEEP_UV = 8,
        KEEP_INDICES = 16,
        KEEP_BONEDATA = 32,
        KEEP_ALL = 63,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiGeometryData::GetRevisionID() const
{
    return (m_usDirtyFlags & DIRTY_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometryData::ClearRevisionID()
{
    m_usDirtyFlags &= ~DIRTY_MASK;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiGeometryData::GetUniqueID() const
{
    return m_usID;
}

#endif
