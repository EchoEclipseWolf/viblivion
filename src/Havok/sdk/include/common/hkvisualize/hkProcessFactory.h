// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/hkprocessFactory.h).
// Registry mapping process names to creation functions. Name src: Havok 5.
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKPROCESSFACTORY_H
#define HK_SDK_COMMON_HKVISUALIZE_HKPROCESSFACTORY_H
#include <hkbase/hkBase.h>
#include <hkbase/singleton/hkSingleton.h>
#include <hkvisualize/hkProcess.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkbase/string/hkString.h>
#include <hkbase/htl/hkObjectArray.h>

class hkProcessContext;

// A reference-counted singleton.
// Type location src: FNV PDB.
class hkProcessFactory : public hkSingleton<hkProcessFactory>
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: Havok 5.1.
    // FUNCTION PC1.2.1 0x00947B00 XB1.2.1 0x82873A80 PC1.2 0x0079FEB0 PC1.1 0x0083AB50 PC1.0 0x0083AA40 XB1.0 ?.
    hkProcessFactory();
    // Name src: Havok 5.1.
    // FUNCTION PC1.2.1 0x00947B60 XB1.2.1 0x82873B08 PC1.2 0x0079FF10 PC1.1 0x0083ABB0 PC1.0 0x0083AAA0 XB1.0 ?.
    virtual ~hkProcessFactory();
    typedef hkProcess* (HK_CALL *ProcessCreationFunction)(const hkArray<hkProcessContext*>& contexts);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947C50 XB1.2.1 0x82873C80 PC1.2 0x007A0000 PC1.1 0x0083ACA0 PC1.0 0x0083AB90 XB1.0 ?.
    int registerProcess(const char* viewerName, ProcessCreationFunction creationFunction);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00947A50 XB1.2.1 0x828739A0 PC1.2 0x0079FE00 PC1.1 0x0083AAA0 PC1.0 0x0083A990 XB1.0 ?.
    int getProcessId(const char* processName);  /* 0x947A50 */
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947A20 XB1.2.1 0x82873948 PC1.2 0x0079FDD0 PC1.1 0x0083AA70 PC1.0 0x0083A960 XB1.0 ?.
    const char* getProcessName(int id);  /* 0x947A20 */
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947AC0 XB1.2.1 0x82873A28 PC1.2 0x0079FE70 PC1.1 0x0083AB10 PC1.0 0x0083AA00 XB1.0 ?.
    hkProcess* createProcess(int tag, hkArray<hkProcessContext*>& contexts);  /* 0x947AC0 */
    struct ProcessIdPair  /* 0xC bytes (hkServerProcessHandler::registerAllAvailableProcesss 0x918B40 strides by 0xC, reads +0) */
    {
        hkString m_name;  // +0x0. Name src: FNV PDB
        ProcessCreationFunction m_processCreationFunction;  // +0x4. Name src: FNV PDB
        int m_tag;  // +0x8
    };
    int m_freeTag;  // +0x8 (zeroed by the ctor; Name src: TH1 PDB)
    hkObjectArray<ProcessIdPair> m_name2creationFunction;  // +0xC. Name src: FNV PDB
    hkCriticalSection* m_criticalSection;  // +0x18 (enter/leave in getProcessName 0x947A20). Name src: FNV PDB
};

#endif
