// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkServerProcessHandler.obj).
/* Havok 3.1 hkServerProcessHandler (common/hkvisualize): server side of the visual debugger's process management; owns the processes it creates
   and routes incoming command bytes to them. Layout (ctor 0x9187A0, dtor 0x9189A0): hkReferencedObject +0x00, hkProcessHandler +0x08,
   hkProcess +0x0C (m_selectable +0x10, m_inStream +0x14, m_outStream +0x18, m_displayHandler +0x1C, m_processHandler +0x20),
   m_commandRouter +0x24 (hkCommandRouter, 0x14), m_processList +0x38, m_contexts +0x44; size 0x50.
   Vtables: primary 0xA9D230 (~dtor ??_G 0x918B90), hkProcessHandler part 0xA9D214 (thunk ??_E 0x918960), hkProcess part 0xA9D1FC
   (getProcessTag 0x918950, getConsumableCommands 0x918540, consumeCommand 0x918560, init = default 0x918000, step 0x918760; thunk ??_E 0x918970).
   The interface-introduced virtuals (registerProcess ... deleteProcess) and the hkProcess ones compile with callee-adjusted `this` (no thunks).
   Name src: Havok 5.1. */
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKSERVERPROCESSHANDLER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKSERVERPROCESSHANDLER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/hkProcessHandler.h>
#include <hkvisualize/hkProcessContext.h>
#include <hkvisualize/hkCommandRouter.h>
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkStreamReader;
class hkStreamWriter;

// Type location src: FNV PDB.
class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009187A0 XB1.2.1 0x8283D568 PC1.2 0x00770AC0 PC1.1 0x0080A4D0 PC1.0 0x0080A3D0 XB1.0 ?.
    hkServerProcessHandler(hkArray<hkProcessContext*>& contexts, hkStreamReader* inStream, hkStreamWriter* outStream);
    // FUNCTION PC1.2.1 0x009189A0 XB1.2.1 0x8283D7E0 PC1.2 0x00770CC0 PC1.1 0x0080A6D0 PC1.0 0x0080A5D0 XB1.0 ?.
    virtual ~hkServerProcessHandler();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918540 XB1.2.1 ? PC1.2 0x00770860 PC1.1 0x0080A270 PC1.0 0x0080A170 XB1.0 ?.
    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918560 XB1.2.1 0x8283D1B8 PC1.2 0x00770880 PC1.1 0x0080A290 PC1.0 0x0080A190 XB1.0 ?.
    virtual void consumeCommand(hkUint8 command);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009185F0 XB1.2.1 0x8283D298 PC1.2 0x00770910 PC1.1 0x0080A320 PC1.0 0x0080A220 XB1.0 ?.
    virtual hkResult registerProcess(const char* name, int id);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918660 XB1.2.1 0x8283D320 PC1.2 0x00770980 PC1.1 0x0080A390 PC1.0 0x0080A290 XB1.0 ?.
    virtual hkResult selectProcess(int id);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918AA0 XB1.2.1 0x8283D978 PC1.2 0x00770DC0 PC1.1 0x0080A7D0 PC1.0 0x0080A6D0 XB1.0 ?.
    virtual hkResult createProcess(int id);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918710 XB1.2.1 0x8283D468 PC1.2 0x00770A30 PC1.1 0x0080A440 PC1.0 0x0080A340 XB1.0 ?.
    virtual hkResult deleteProcess(int id);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918980 XB1.2.1 0x8283D7C0 PC1.2 0x00770CA0 PC1.1 0x0080A6B0 PC1.0 0x0080A5B0 XB1.0 ?.
    virtual int getProcessId(const char* name);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918990 XB1.2.1 0x8283D7D0 PC1.2 0x00770CB0 PC1.1 0x0080A6C0 PC1.0 0x0080A5C0 XB1.0 ?.
    virtual const char* getProcessName(int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00918760 XB1.2.1 0x8283D4F8 PC1.2 0x00770A80 PC1.1 0x0080A490 PC1.0 0x0080A390 XB1.0 ?.
    virtual void step(float frameTimeInMs);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918950 XB1.2.1 0x8283D7A0 PC1.2 0x00770C70 PC1.1 0x0080A680 PC1.0 0x0080A580 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009186D0 XB1.2.1 0x8283D3F8 PC1.2 0x007709F0 PC1.1 0x0080A400 PC1.0 0x0080A300 XB1.0 ?.
    int findProcessByTag(int tag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918B40 XB1.2.1 0x8283DA60 PC1.2 0x00770E60 PC1.1 0x0080A870 PC1.0 0x0080A770 XB1.0 ?.
    hkResult registerAllAvailableProcesss();  // Sic. Name src: TDU map.

    hkCommandRouter m_commandRouter;  // +0x24. Name src: FNV PDB
    hkArray<hkProcess*> m_processList;  // +0x38. Name src: FNV PDB
    hkArray<hkProcessContext*> m_contexts;  // +0x44. Name src: FNV PDB
    static int m_tag;
};


#endif
