// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkInspectProcess.obj).
// The "ObjectInspection" process; mirrors the visual debugger's tracked objects to the client and answers its object
// queries. ): hkReferencedObject +0x00 (vtable 0xAA2950), hkProcess +0x08 (vtable 0xAA2938), m_addedObjects +0x20,
// m_vdb +0x2C; size 0x30. Name src: TDU PDB from ctor 0x009463E0 / dtor 0x00946470.
#ifndef HK_VISUALIZE_HKINSPECTPROCESS_H
#define HK_VISUALIZE_HKINSPECTPROCESS_H
#include <hkbase/hkBase.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/hkProcessContext.h>

class hkClass;
class hkVisualDebugger;

// Type location src: FNV PDB.
// CLASS hkInspectProcess. Name src: TDU PDB
class hkInspectProcess : public hkReferencedObject, public hkProcess
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)

    // Type location src: inferred.
    struct ObjectPair
    {
        const void* m_object;  // Name src: inferred
        const hkClass* m_class;  // Name src: inferred
    };

    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00946520 XB1.2.1 0x82871EA0 PC1.2 0x0079E8D0 PC1.1 0x008394E0 PC1.0 0x008393E0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00946550 XB1.2.1 0x82871F08 PC1.2 0x0079E900 PC1.1 0x00839510 PC1.0 0x00839410 XB1.0 ?.
    static void HK_CALL registerProcess();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "ObjectInspection"; }

    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009463E0 XB1.2.1 0x82871CB0 PC1.2 0x0079E790 PC1.1 0x008393A0 PC1.0 0x008392A0 XB1.0 ?.
    hkInspectProcess(const hkArray<hkProcessContext*>& contexts);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00946470 XB1.2.1 0x82871D88 PC1.2 0x0079E820 PC1.1 0x00839430 PC1.0 0x00839330 XB1.0 ?.
    virtual ~hkInspectProcess();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00946450 XB1.2.1 0x82871D70 PC1.2 0x0079E800 PC1.1 0x00839410 PC1.0 0x00839310 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: TDU PDB. The five inspection commands (0x21..0x25) at 0x00B305B0. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00946110 XB1.2.1 0x828718F8 PC1.2 0x0079E4C0 PC1.1 0x008390D0 PC1.0 0x00838FD0 XB1.0 ?.
    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands);
    virtual void consumeCommand(hkUint8 command);
    virtual void init();
    virtual void step(float frameTimeInMs);

    int addTopLevelObject(void* object, const hkClass& klass);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00946340 XB1.2.1 0x82871BB0 PC1.2 0x0079E6F0 PC1.1 0x00839300 PC1.0 0x00839200 XB1.0 ?.
    int removeTopLevelObject(void* ptr);
    int writeObject(const void* ptr, const hkClass& klass, hkBool recurse, hkArray<ObjectPair>& recursionStack);

    hkArray<ObjectPair> m_addedObjects;  // +0x20. Name src: inferred
    hkVisualDebugger* m_vdb;  // +0x2C. Name src: FNV PDB
    static int m_tag;
};


#endif
