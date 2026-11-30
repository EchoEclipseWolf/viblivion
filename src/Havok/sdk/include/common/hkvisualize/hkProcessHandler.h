// File src: inferred.
/* Havok 3.1 hkProcessHandler (common/hkvisualize/hkProcessHandler.h): the abstract process-management interface hkServerProcessHandler implements.
   Not a hkReferencedObject: a bare vptr class (hkServerProcessHandler places it at +8, after hkReferencedObject), vtable 0xA9D1D8 =
   ~dtor (??_G 0x918520, see hkProcess_G.cpp, which now uses this class) plus six pure slots.
   Slot order from hkServerProcessHandler's vtable 0xA9D214: registerProcess 0x9185F0, getProcessId 0x918980, getProcessName 0x918990,
   selectProcess 0x918660, createProcess 0x918AA0, deleteProcess 0x918710. Name src: Havok 5.1. */
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKPROCESSHANDLER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKPROCESSHANDLER_H
#include <hkbase/hkBase.h>

// Type location src: FNV PDB.
class hkProcessHandler
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~hkProcessHandler() {}
    virtual hkResult registerProcess(const char* name, int id) = 0;
    virtual int getProcessId(const char* name) = 0;
    virtual const char* getProcessName(int id) = 0;
    virtual hkResult selectProcess(int id) = 0;
    virtual hkResult createProcess(int id) = 0;
    virtual hkResult deleteProcess(int id) = 0;
};

#endif
