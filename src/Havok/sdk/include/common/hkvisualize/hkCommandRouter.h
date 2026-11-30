// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkCommandRouter.obj).
// Routes visual-debugger command bytes to the hkProcess that consumes them: m_commandMap (an hkPointerMap<hkUint8,
// hkProcess*>, i.e. hkPointerMapBase<hkUlong>) at +0x08.
#ifndef HK_SDK_COMMON_HKVISUALIZE_HKCOMMANDROUTER_H
#define HK_SDK_COMMON_HKVISUALIZE_HKCOMMANDROUTER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/htl/hkPointerMapBase.h>
class hkDisplaySerializeIStream;
class hkProcess;

// Type location src: FNV PDB.
class hkCommandRouter : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947EE0 XB1.2.1 0x82873FB0 PC1.2 0x007A0290 PC1.1 0x0083AF30 PC1.0 0x0083AE20 XB1.0 ?.
    void registerProcess(hkProcess* handler);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947F40 XB1.2.1 0x82874028 PC1.2 0x007A02F0 PC1.1 0x0083AF90 PC1.0 0x0083AE80 XB1.0 ?.
    void unregisterProcess(hkProcess* handler);
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
    hkPointerMapBase<unsigned long> m_commandMap;  // +0x08. Name src: FNV PDB
};

#endif
