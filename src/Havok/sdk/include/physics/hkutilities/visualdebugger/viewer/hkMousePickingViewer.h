// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMousePickingViewer.obj).
// Lets the visual debugger pick and drag rigid bodies with a mouse spring. 1; process name "MousePicking" (string
// 0xA99A84), tag static 0xBA8414, command table {0xB0,0xB1,0xB2} at 0xB30060 (getConsumableCommands 0x918E70). Name
// src: Havok 5.
#ifndef HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_UTILITIES_HKMOUSEPICKINGVIEWER_H
#define HK_SDK_PHYSICS_HKUTILITIES_VISUALDEBUGGER_VIEWER_UTILITIES_HKMOUSEPICKINGVIEWER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>

class hkWorld;
class hkVector4;
class hkMouseSpringAction;

// Type location src: TDU PDB.
class hkMousePickingViewer : public hkWorldViewerBase
{
public:
    // Type location src: inferred.
    enum Command
    {
        HK_PICK_OBJECT = 0xB0,
        HK_DRAG_OBJECT,
        HK_RELEASE_OBJECT
    };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8283DF60 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    hkMousePickingViewer(const hkArray<hkProcessContext*>& contexts);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8283E288 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkMousePickingViewer() { releaseObject(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918FE0 XB1.2.1 0x8283E1C8 PC1.2 0x00771320 PC1.1 0x0080ACF0 PC1.0 0x0080ABF0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919030 XB1.2.1 0x8283E230 PC1.2 0x00771370 PC1.1 0x0080AD40 PC1.0 0x0080AC40 XB1.0 ?.
    static void HK_CALL registerViewer();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918E60 XB1.2.1 ? PC1.2 0x007711A0 PC1.1 0x0080AB70 PC1.0 0x0080AA70 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "MousePicking"; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918E70 XB1.2.1 ? PC1.2 0x007711B0 PC1.1 0x0080AB80 PC1.0 0x0080AA80 XB1.0 ?.
    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919070 XB1.2.1 0x8283E2E0 PC1.2 0x007713B0 PC1.1 0x0080AD80 PC1.0 0x0080AC80 XB1.0 ?.
    virtual void consumeCommand(hkUint8 command);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00919050 XB1.2.1 0x8283E270 PC1.2 0x00771390 PC1.1 0x0080AD60 PC1.0 0x0080AC60 XB1.0 ?.
    virtual void worldRemovedCallback(hkWorld* world);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00918E90 XB1.2.1 0x8283DFF8 PC1.2 0x007711D0 PC1.1 0x0080ABA0 PC1.0 0x0080AAA0 XB1.0 ?.
    hkBool pickObject(hkUint64 displayObject, const hkVector4& worldPosition);
    void dragObject(const hkVector4& newWorldSpacePoint);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918F80 XB1.2.1 0x8283E120 PC1.2 0x007712C0 PC1.1 0x0080AC90 PC1.0 0x0080AB90 XB1.0 ?.
    void releaseObject();
    hkWorld* m_currentWorld;  // Name src: inferred
    hkMouseSpringAction* m_mouseSpring;  // Name src: inferred
    hkReal m_mouseSpringMaxRelativeForce;  // Name src: inferred
    static int m_tag;
};

#endif
