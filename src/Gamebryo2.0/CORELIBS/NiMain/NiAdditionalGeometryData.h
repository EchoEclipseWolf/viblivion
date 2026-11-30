// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h).
#ifndef GAMEBRYO_NIADDITIONALGEOMETRYDATA_H
#define GAMEBRYO_NIADDITIONALGEOMETRYDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// Type location src: OR PDB.
// CLASS NiAdditionalGeometryData. Name src: EXE
class NiAdditionalGeometryData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007263C0 XB1.2.1 0x8261F198 PC1.2 0x008F1CF0 PC1.1 0x007458C0 PC1.0 0x007459B0 XB1.0 ?.
    static NiObject* CreateObject();

    // Data types. Name src: Gamebryo 2.3.0.1
    enum
    {
        AGD_NITYPE_INVALID = 0,
        AGD_NITYPE_FLOAT1 = 1,
        AGD_NITYPE_FLOAT2,
        AGD_NITYPE_FLOAT3,
        AGD_NITYPE_FLOAT4,
        AGD_NITYPE_LONG1,
        AGD_NITYPE_LONG2,
        AGD_NITYPE_LONG3,
        AGD_NITYPE_LONG4,
        AGD_NITYPE_ULONG1,
        AGD_NITYPE_ULONG2,
        AGD_NITYPE_ULONG3,
        AGD_NITYPE_ULONG4,
        AGD_NITYPE_SHORT1,
        AGD_NITYPE_SHORT2,
        AGD_NITYPE_SHORT3,
        AGD_NITYPE_SHORT4,
        AGD_NITYPE_USHORT1,
        AGD_NITYPE_USHORT2,
        AGD_NITYPE_USHORT3,
        AGD_NITYPE_USHORT4,
        AGD_NITYPE_BYTE1,
        AGD_NITYPE_BYTE2,
        AGD_NITYPE_BYTE3,
        AGD_NITYPE_BYTE4,
        AGD_NITYPE_UBYTE1,
        AGD_NITYPE_UBYTE2,
        AGD_NITYPE_UBYTE3,
        AGD_NITYPE_UBYTE4,
        AGD_NITYPE_BLEND1,
        AGD_NITYPE_BLEND2,
        AGD_NITYPE_BLEND3,
        AGD_NITYPE_BLEND4,
        AGD_NITYPE_COUNT,
        AGD_NITYPE_CUSTOM
    };

    // Type location src: OR PDB.
    // CLASS NiAGDDataStream. Name src: Gamebryo 2.3.0.1
    class NiAGDDataStream
    {
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x0053D910 XB1.2.1 ? PC1.2 0x0053D980 PC1.1 0x00532210 PC1.0 0x005327C0 XB1.0 ?.
        NiAGDDataStream()
            : m_uiType(AGD_NITYPE_INVALID), m_uiUnitSize(0), m_uiTotalSize(0),
              m_uiStride(0), m_uiBlockIndex(0), m_uiBlockOffset(0)
        {
            m_uFlags = 0;
            SetConsistency(NiGeometryData::MUTABLE);
        }

        NiDeclareFlags(UInt8);             // 00
        UInt32 m_uiType;            // 04. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiUnitSize;        // 08. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiTotalSize;       // 0C. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiStride;          // 10. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiBlockIndex;      // 14. Name src: Gamebryo 2.3.0.1
        UInt32 m_uiBlockOffset;     // 18. Name src: Gamebryo 2.3.0.1

        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetConsistency(NiGeometryData::Consistency consistency)
        {
            UInt8 flags = ConvertFromConsistency(consistency);
            SetField(flags, AGD_CONSISTENCY_MASK, 0);
        }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiGeometryData::Consistency GetConsistency() const
        { return ConvertToConsistency(GetField(AGD_CONSISTENCY_MASK, 0)); }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetKeep(bool keep)
        {
            SetBit(keep, AGD_KEEP_MASK);
        }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetKeep() const { return GetBit(AGD_KEEP_MASK); }

        // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00726510 XB1.2.1 0x8261F1E0 PC1.2 0x008F1E40 PC1.1 0x00745A30 PC1.0 0x00745B20 XB1.0 ?.
        void LoadBinary(NiStream& kStream);
        // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x007265F0 XB1.2.1 0x8261F300 PC1.2 0x008F1F20 PC1.1 0x00745B10 PC1.0 0x00745C00 XB1.0 ?.
        void SaveBinary(NiStream& kStream);
        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00726F90 XB1.2.1 0x8261F420 PC1.2 0x008F28C0 PC1.1 0x00746450 PC1.0 0x00746540 XB1.0 ?.
        void GetViewerStrings(NiViewerStringsArray* pkStrings);
        // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsEqual(const NiAGDDataStream* pkOther);
        // Name & args & locals src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x00725DE0 XB1.2.1 ? PC1.2 0x008F1710 PC1.1 0x00745370 PC1.0 0x00745460 XB1.0 ?.
        void FillInByteSizeArray(UInt32* pauiDataArray, UInt32& uiIndex,
            UInt32 uiArraySize);

    protected:
        enum
        {
            AGD_KEEP_MASK = 0x0001,
            AGD_MUTABLE = 0x0002,
            AGD_STATIC = 0x0003,
            AGD_VOLATILE = 0x0004,
            AGD_CONSISTENCY_MASK = 0x0006
        };

        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiGeometryData::Consistency ConvertToConsistency(UInt8 flags) const
        {
            switch (flags)
            {
            case AGD_MUTABLE:
                return NiGeometryData::MUTABLE;
            case AGD_STATIC:
                return NiGeometryData::STATIC;
            case AGD_VOLATILE:
                return NiGeometryData::VOLATILE;
            }
            return NiGeometryData::STATIC;
        }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt8 ConvertFromConsistency(
            NiGeometryData::Consistency consistency) const
        {
            switch (consistency)
            {
            case NiGeometryData::MUTABLE:
                return AGD_MUTABLE;
            case NiGeometryData::STATIC:
                return AGD_STATIC;
            case NiGeometryData::VOLATILE:
                return AGD_VOLATILE;
            default:
                return AGD_STATIC;
            }
        }
    };

    // CLASS NiAGDDataBlock. Name src: Gamebryo 2.3.0.1
    // The Oblivion build routes buffer allocation through virtuals so that
    // BSPackedAdditionalGeometryData can place its data in renderer memory.
    // Type location src: OR PDB.
    class NiAGDDataBlock
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiAGDDataBlock()
            : m_uiDataBlockSize(0), m_pucDataBlock(0), m_bOwnData(false) {}

        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00725FA0 XB1.2.1 0x825B4330 PC1.2 0x008F18D0 PC1.1 0x00745490 PC1.0 0x00745580 XB1.0 ?.
        virtual UInt8* AllocateBuffer(UInt32 size);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
        virtual void ProtectBuffer(void* pvBuffer, UInt32 uiBufferSize) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
        virtual void UnprotectBuffer(void* pvBuffer, UInt32 uiBufferSize) {}
        // Name & args src: OR PDB.
        // FUNCTION PC1.2.1 0x00725FC0 XB1.2.1 ? PC1.2 0x008F18F0 PC1.1 0x007454B0 PC1.0 0x007455A0 XB1.0 ?.
        virtual void FreeBuffer(void* buffer);

        UInt32 m_uiDataBlockSize;   // 04. Name src: Gamebryo 2.3.0.1
        UInt8* m_pucDataBlock;      // 08. Name src: Gamebryo 2.3.0.1
        bool m_bOwnData;            // 0C. Name src: OR PDB
        bool m_bBSHeap;             // 0D. Name src: OR PDB

        // Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
        // FUNCTION PC1.2.1 0x007266D0 XB1.2.1 0x8261FCC0 PC1.2 0x008F2000 PC1.1 0x00745BF0 PC1.0 0x00745CE0 XB1.0 ?.
        void LoadBinary(NiStream& kStream, UInt32 uiBlockIdx,
            NiAGDDataStream* pkDataStreams, UInt32 uiNumStreams,
            UInt16 usVertexCount);
        // Name & args & locals src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x00726850 XB1.2.1 0x8261EE08 PC1.2 0x008F2180 PC1.1 0x00745D60 PC1.0 0x00745E50 XB1.0 ?.
        void SaveBinary(NiStream& kStream, UInt32 uiBlockIdx,
            NiAGDDataStream* pkDataStreams, UInt32 uiNumStreams,
            UInt16 usVertexCount);
        // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00725EF0 XB1.2.1 ? PC1.2 0x008F1820 PC1.1 - PC1.0 - XB1.0 ?.
        bool IsEqual(const NiAGDDataBlock* pkOther);
        // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00727820 XB1.2.1 0x8261FE78 PC1.2 0x008F3150 PC1.1 0x00746CE0 PC1.0 0x00746DD0 XB1.0 ?.
        void GetViewerStrings(NiViewerStringsArray* pkStrings);
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004C1580 XB1.2.1 0x821FF290 PC1.2 0x004C1590 PC1.1 0x004B7510 PC1.0 0x004B7660 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00726C30 XB1.2.1 0x8261FFD8 PC1.2 0x008F2560 PC1.1 0x00746100 PC1.0 0x007461F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00726E70 XB1.2.1 0x82620298 PC1.2 0x008F27A0 PC1.1 0x00746330 PC1.0 0x00746420 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00726430 XB1.2.1 0x8261ECB0 PC1.2 0x008F1D60 PC1.1 0x00745920 PC1.0 0x00745A10 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007278B0 XB1.2.1 0x82620408 PC1.2 0x008F31E0 PC1.1 0x00746D70 PC1.0 0x00746E60 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Slot 0x13. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetVBReady() const { return false; }
protected:
    virtual NiAGDDataBlock* CreateAGDDataBlock();
public:
    // Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00726AE0 XB1.2.1 0x8261F100 PC1.2 0x008F2410 PC1.1 0x00745FE0 PC1.0 0x007460D0 XB1.0 ?.
    virtual ~NiAdditionalGeometryData();

protected:
    // FUNCTION PC1.2.1 0x00726010 XB1.2.1 0x8261E018 PC1.2 0x008F1940 PC1.1 0x00745500 PC1.0 0x007455F0 XB1.0 ?.
    NiAdditionalGeometryData();
public:
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004C14D0 XB1.2.1 0x821FF198 PC1.2 0x004C14E0 PC1.1 0x004B7480 PC1.0 0x004B75D0 XB1.0 ?.
    NiAdditionalGeometryData(UInt16 usVertexCount);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3AE0 XB1.2.1 0x826FF060 PC1.2 0x007F2B10 PC1.1 0x00887D40 PC1.0 0x00889880 XB1.0 ?.
    NiAdditionalGeometryData(UInt16 usVertexCount, UInt32 uiDataStreamCount);
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0053D930 XB1.2.1 ? PC1.2 0x0053D9A0 PC1.1 0x00532230 PC1.0 0x005327E0 XB1.0 ?.
    NiAdditionalGeometryData(UInt16 vertexCount, UInt32 numStreams, UInt32 d3dStream);

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetVertexCount() { return m_usVertexCount; }

    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007260B0 XB1.2.1 0x8261E780 PC1.2 0x008F19E0 PC1.1 0x00745590 PC1.0 0x00745680 XB1.0 ?.
    bool SetDataBlock(UInt32 uiIndex, UInt8* pucData, UInt32 uiTotalSize,
        bool bCopyData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00726190 XB1.2.1 0x8261E928 PC1.2 0x008F1AC0 PC1.1 0x007456A0 PC1.0 0x00745790 XB1.0 ?.
    UInt8* LockDataBlock(UInt32 uiIndex, UInt32& uiBlockSize);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007261D0 XB1.2.1 0x8261E9B8 PC1.2 0x008F1B00 PC1.1 0x007456E0 PC1.0 0x007457D0 XB1.0 ?.
    void UnlockDataBlock(UInt32 uiIndex);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00726200 XB1.2.1 0x8261EA28 PC1.2 0x008F1B30 PC1.1 0x00745710 PC1.0 0x00745800 XB1.0 ?.
    bool RemoveDataBlock(UInt32 uiIndex, bool bRemoveAssociatedStreams = true);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool RemoveDataStream(UInt32 streamIndex)
    {
        if (streamIndex >= m_uiDataStreamCount)
            return false;
        if (m_pkDataStreamEntries == 0)
            return false;

        NiAGDDataStream* dataStream = &m_pkDataStreamEntries[streamIndex];
        dataStream->m_uiType = AGD_NITYPE_INVALID;
        dataStream->m_uiTotalSize = 0;
        dataStream->m_uiUnitSize = 0;
        dataStream->m_uiStride = 0;
        dataStream->m_uiBlockIndex = 0;
        dataStream->m_uiBlockOffset = 0;
        return true;
    }
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
    // FUNCTION PC1.2.1 0x007263B0 XB1.2.1 0x8261EC48 PC1.2 0x008F1CE0 PC1.1 0x007458B0 PC1.0 0x007459A0 XB1.0 ?.
    void SetDataBlockCount(UInt32 uiCount);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00726B80 XB1.2.1 0x8261FF20 PC1.2 0x008F24B0 PC1.1 0x00746070 PC1.0 0x00746160 XB1.0 ?.
    void SetDataStreamCount(UInt32 uiCount);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007262A0 XB1.2.1 0x8261EB20 PC1.2 0x008F1BD0 PC1.1 0x007457B0 PC1.0 0x007458A0 XB1.0 ?.
    bool SetDataStream(UInt32 uiStreamIndex, UInt32 uiBlockIndex,
        UInt32 uiBlockOffset, UInt32 uiType, UInt16 usCount, UInt32 uiUnitSize,
        UInt32 uiStride);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00726320 XB1.2.1 0x8261EB98 PC1.2 0x008F1C50 PC1.1 0x00745820 PC1.0 0x00745910 XB1.0 ?.
    bool GetDataStream(UInt32 uiStreamIndex, UInt8*& pucData, UInt32& uiType,
        UInt16& usCount, UInt32& uiTotalSize, UInt32& uiUnitSize, UInt32& uiStride);

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncRevisionID() { ++m_uiRevID; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRevisionID() const { return m_uiRevID; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRevisionID(UInt32 revID) { m_uiRevID = revID; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetD3DStream() { return m_uiD3DStream; }

protected:
    UInt32 m_uiRevID;                   // 08. Name src: Gamebryo 2.3.0.1
    UInt16 m_usVertexCount;             // 0C. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiDataStreamCount;         // 10. Name src: Gamebryo 2.3.0.1
    NiAGDDataStream* m_pkDataStreamEntries; // 14. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiD3DStream;               // 18. Name src: OR PDB
    NiTArray<NiAGDDataBlock*> m_aDataBlocks; // 1C. Name src: Gamebryo 2.3.0.1

public:
    // Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const unsigned char* GetDataBlock(unsigned int uiIndex, 
            unsigned int& uiBlockSize);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDataBlockCount();
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDataStreamCount();
};

// Name src: OR PDB. Args src: FNV PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const unsigned char* NiAdditionalGeometryData::GetDataBlock(
    unsigned int uiIndex, unsigned int& uiBlockSize)
{
    uiBlockSize = 0;

    if (uiIndex >= m_aDataBlocks.GetSize())
        return 0;

    NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uiIndex);
    if (pkBlock == 0)
        return 0;

    uiBlockSize = pkBlock->m_uiDataBlockSize;

    return pkBlock->m_pucDataBlock;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiAdditionalGeometryData::GetDataBlockCount()
{
    return m_aDataBlocks.GetEffectiveSize();
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiAdditionalGeometryData::GetDataStreamCount()
{
    if (m_pkDataStreamEntries == NULL)
        return 0;
    unsigned int uiCount = 0;
    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ++ui)
    {
        if (m_pkDataStreamEntries[ui].m_uiType != AGD_NITYPE_INVALID)
            ++uiCount;
    }
    return uiCount;
}

#endif
