// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkStreamStatisticsCollector.obj).
// Serialises memory statistics into a byte stream for the visual debugger. 1. Name src: Havok 5.
#ifndef HK_SDK_COMMON_HKBASE_DEBUGUTIL_HKSTREAMSTATISTICSCOLLECTOR_H
#define HK_SDK_COMMON_HKBASE_DEBUGUTIL_HKSTREAMSTATISTICSCOLLECTOR_H
#include <hkbase/hkBase.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/htl/hkPointerMapBase.h>

// Type location src: FNV PDB.
class hkStreamStatisticsCollector : public hkReferencedObject, public hkStatisticsCollector
{
public:
    // Stream record header.
    // Type location src: inferred.
    struct Command
    {
        char cmd;  // Name src: FNV PDB
        hkUint8 slen;  // Name src: FNV PDB
        hkUint16 memSize;  // Name src: FNV PDB
        hkUint16 allocSize;  // Name src: FNV PDB
    };

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948D00 XB1.2.1 0x82875370 PC1.2 0x007A10A0 PC1.1 0x0083BD40 PC1.0 0x0083BC30 XB1.0 ?.
    hkStreamStatisticsCollector(int memSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void beginObject(const char* name, StatisticClass statisticClass, const hkReferencedObject* object) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948E80 XB1.2.1 0x82875598 PC1.2 0x007A1220 PC1.1 0x0083BEC0 PC1.0 0x0083BDB0 XB1.0 ?.
    virtual void addChunk(const char* name, StatisticClass statisticClass, const void* chunkAddress, int usedSize, int allocatedSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948F60 XB1.2.1 0x828756C0 PC1.2 0x007A1300 PC1.1 0x0083BFA0 PC1.0 0x0083BE90 XB1.0 ?.
    virtual void addChildObject(const char* name, StatisticClass statisticClass, const hkReferencedObject* object);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00949070 XB1.2.1 0x82875850 PC1.2 0x007A1410 PC1.1 0x0083C0B0 PC1.0 0x0083BFA0 XB1.0 ?.
    virtual void pushDir(const char* dirName);
    virtual void popDir();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void endObject() {}
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00948CB0 XB1.2.1 0x828752F0 PC1.2 0x007A1050 PC1.1 0x0083BCF0 PC1.0 0x0083BBE0 XB1.0 ?.
    void beginSnapshot(int statisticClasses);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948CD0 XB1.2.1 ? PC1.2 0x007A1070 PC1.1 0x0083BD10 PC1.0 0x0083BC00 XB1.0 ?.
    void endSnapshot();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948CE0 XB1.2.1 0x82875338 PC1.2 0x007A1080 PC1.1 0x0083BD20 PC1.0 0x0083BC10 XB1.0 ?.
    void reset();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getDataStream() { return m_stream.getSize() > 0 ? m_stream.begin() : HK_NULL; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getDataStreamSize() { return m_stream.getSize(); }
    // Name src: FNV PDB; body: the record-size check of addChunk/pushDir/popDir.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkBool hasSpace() { return m_stream.getCapacity() > m_stream.getSize() + 70; }

    hkArray<char> m_stream;            // +0x0C. Name src: FNV PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00948D90 XB1.2.1 0x82875430 PC1.2 0x007A1130 PC1.1 0x0083BDD0 PC1.0 0x0083BCC0 XB1.0 ?.
    virtual ~hkStreamStatisticsCollector();
    hkPointerMapBase<hkUlong> m_objectsWritten;  // +0x18. Name src: inferred
    int m_enabledStatisticClasses;  // +0x24. Name src: inferred
};


#endif
