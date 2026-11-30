// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkWorldMemoryViewer.obj).
// Visual-debugger viewer reporting world memory statistics ("WorldMemory", process name string 0xA9D244). 1. Name
// src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKWORLDMEMORYVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_DYNAMICS_HKWORLDMEMORYVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>
#include <hkbase/debugutil/hkStreamStatisticsCollector.h>

// Type location src: TDU PDB.
class hkWorldMemoryViewer : public hkWorldViewerBase
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8283DC58 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    hkWorldMemoryViewer(const hkArray<hkProcessContext*>& contexts);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkWorldMemoryViewer() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918D10 XB1.2.1 0x8283DCD8 PC1.2 0x00771010 PC1.1 0x0080AA20 PC1.0 0x0080A920 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918DF0 XB1.2.1 0x8283DEB8 PC1.2 0x00771130 PC1.1 0x0080AB00 PC1.0 0x0080AA00 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918CF0 XB1.2.1 ? PC1.2 F0x00770FF0 PC1.1 0x0080AA00 PC1.0 0x0080A900 XB1.0 ?.
    virtual int getProcessTag();
    virtual void init();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918D60 XB1.2.1 0x8283DDD0 PC1.2 0x007710A0 PC1.1 0x0080AA70 PC1.0 0x0080A970 XB1.0 ?.
    virtual void step(float frameTimeInMs);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "WorldMemory"; }
    static int m_tag;
    hkStreamStatisticsCollector m_collector;  // +0x28. Name src: inferred
};


#endif
