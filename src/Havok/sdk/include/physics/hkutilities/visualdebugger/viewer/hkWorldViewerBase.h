// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkWorldViewerBase.obj).
// Base of the world visual-debugger viewers. Vtables: primary 0xAA2BBC (~dtor ??_G 0x9492A0, calcStatistics),
// hkProcess part 0xAA2BA4 (dtor thunk 0x9491E0, pure getProcessTag, hkProcess defaults), listener part 0xA9D250. 1.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKWORLDVIEWERBASE_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKWORLDVIEWERBASE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/hkProcessContext.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>

class hkWorld;

// Type location src: TDU PDB.
class hkWorldViewerBase : public hkReferencedObject, public hkProcess, protected hkPhysicsContextWorldListener
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009491F0 XB1.2.1 0x82875AD0 PC1.2 0x007A1590 PC1.1 0x0083C230 PC1.0 0x0083C120 XB1.0 ?.
    hkWorldViewerBase(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00949180 XB1.2.1 0x82875A10 PC1.2 0x007A1520 PC1.1 0x0083C1C0 PC1.0 0x0083C0B0 XB1.0 ?.
    virtual ~hkWorldViewerBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00918CD0 XB1.2.1 ? PC1.2 F0x00770800 PC1.1 F0x0079E670 PC1.0 F0x0079E8E0 XB1.0 ?.
    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands) { commands = HK_NULL; numCommands = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void consumeCommand(hkUint8 command) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void step(float frameTimeInMs) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldAddedCallback(hkWorld* world) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world) {}
public:
    hkPhysicsContext* m_context;  // +0x24. Name src: inferred
};


#endif
