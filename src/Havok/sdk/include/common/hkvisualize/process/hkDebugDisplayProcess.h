// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/process/hkDebugDisplayProcess.h).
// The "DebugDisplay" process; registered as a debug display handler, it forwards every call to the process's display
// handler under its own tag.: hkReferencedObject +0x00 (vtable 0xAA2A04), hkProcess +0x08 (vtable 0xAA29EC),
// hkDebugDisplayHandler +0x20 (vtable 0xAA29B8); size 0x24. Name src: TDU PDB publics.
#ifndef HK_VISUALIZE_HKDEBUGDISPLAYPROCESS_H
#define HK_VISUALIZE_HKDEBUGDISPLAYPROCESS_H
#include <hkbase/hkBase.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/hkProcessContext.h>
#include <hkvisualize/hkDebugDisplayHandler.h>

// Type location src: FNV PDB.
// CLASS hkDebugDisplayProcess. Name src: TDU PDB
class hkDebugDisplayProcess : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947860 XB1.2.1 0x82873560 PC1.2 0x0079FC10 PC1.1 0x0083A820 PC1.0 0x0083A720 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009478F0 XB1.2.1 0x82873620 PC1.2 0x0079FCA0 PC1.1 0x0083A8B0 PC1.0 0x0083A7B0 XB1.0 ?.
    static void HK_CALL registerProcess();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "DebugDisplay"; }
    hkDebugDisplayProcess();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x828734D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~hkDebugDisplayProcess();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00947830 XB1.2.1 0x828734B0 PC1.2 0x0079FBE0 PC1.1 0x0083A7F0 PC1.0 0x0083A6F0 XB1.0 ?.
    virtual int getProcessTag();
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947670 XB1.2.1 ? PC1.2 0x0079FA20 PC1.1 0x0083A630 PC1.0 0x0083A530 XB1.0 ?.
    virtual hkResult addGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009476D0 XB1.2.1 ? PC1.2 0x0079FA80 PC1.1 0x0083A690 PC1.0 0x0083A590 XB1.0 ?.
    virtual hkResult setGeometryColor(int color, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009476F0 XB1.2.1 ? PC1.2 0x0079FAA0 PC1.1 0x0083A6B0 PC1.0 0x0083A5B0 XB1.0 ?.
    virtual hkResult updateGeometry(const hkTransform& transform, hkUlong id, int tag);
    // Name src: TDU PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947710 XB1.2.1 ? PC1.2 0x0079FAC0 PC1.1 0x0083A6D0 PC1.0 0x0083A5D0 XB1.0 ?.
    virtual hkResult removeGeometry(hkUlong id, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947730 XB1.2.1 ? PC1.2 0x0079FAE0 PC1.1 0x0083A6F0 PC1.0 0x0083A5F0 XB1.0 ?.
    virtual hkResult updateCamera(const hkVector4& from, const hkVector4& to, const hkVector4& up, hkReal nearPlane, hkReal farPlane, hkReal fov, const char* name);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947740 XB1.2.1 ? PC1.2 0x0079FAF0 PC1.1 0x0083A700 PC1.0 0x0083A600 XB1.0 ?.
    virtual hkResult displayPoint(const hkVector4& position, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947760 XB1.2.1 ? PC1.2 0x0079FB10 PC1.1 0x0083A720 PC1.0 0x0083A620 XB1.0 ?.
    virtual hkResult displayLine(const hkVector4& start, const hkVector4& end, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947780 XB1.2.1 ? PC1.2 0x0079FB30 PC1.1 0x0083A740 PC1.0 0x0083A640 XB1.0 ?.
    virtual hkResult displayText(const char* text, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947690 XB1.2.1 ? PC1.2 0x0079FA40 PC1.1 0x0083A650 PC1.0 0x0083A550 XB1.0 ?.
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, const hkTransform& transform, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009476B0 XB1.2.1 ? PC1.2 0x0079FA60 PC1.1 0x0083A670 PC1.0 0x0083A570 XB1.0 ?.
    virtual hkResult displayGeometry(const hkArray<hkDisplayGeometry*>& geometries, int color, int tag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x009477A0 XB1.2.1 ? PC1.2 0x0079FB50 PC1.1 0x0083A760 PC1.0 0x0083A660 XB1.0 ?.
    virtual hkResult sendMemStatsDump(const char* data, int length);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x009477B0 XB1.2.1 ? PC1.2 0x0079FB60 PC1.1 0x0083A770 PC1.0 0x0083A670 XB1.0 ?.
    virtual hkResult holdImmediate();
    static int m_tag;
};


#endif
