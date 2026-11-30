// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkvisualize/hkStatisticsProcess.obj).
// The "Statistics" process that streams the monitor (timer) data to the client. ): hkReferencedObject +0x00 (vtable
// 0xAA297C), hkProcess +0x08 (vtable 0xAA2964), three arrays +0x20/+0x2C/+0x38; size 0x44. Name src: TDU PDB
// 0x00946CB0.
#ifndef HK_VISUALIZE_HKSTATISTICSPROCESS_H
#define HK_VISUALIZE_HKSTATISTICSPROCESS_H
#include <hkbase/hkBase.h>
#include <hkvisualize/hkProcess.h>
#include <hkvisualize/hkProcessContext.h>

// Type location src: FNV PDB.
// CLASS hkStatisticsProcess. Name src: TDU PDB
class hkStatisticsProcess : public hkReferencedObject, public hkProcess
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_VDB)
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00947600 XB1.2.1 0x828731B0 PC1.2 0x0079F9B0 PC1.1 0x0083A5C0 PC1.0 0x0083A4C0 XB1.0 ?.
    static hkProcess* HK_CALL create(const hkArray<hkProcessContext*>& contexts);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00947630 XB1.2.1 0x82873218 PC1.2 0x0079F9E0 PC1.1 0x0083A5F0 PC1.0 0x0083A4F0 XB1.0 ?.
    static void HK_CALL registerProcess();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline const char* getName() { return "Statistics"; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00946D70 XB1.2.1 0x82872940 PC1.2 0x0079F120 PC1.1 0x00839D30 PC1.0 0x00839C30 XB1.0 ?.
    virtual int getProcessTag();
    virtual void step(float frameTimeInMs);
protected:
    // Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00946D90 XB1.2.1 0x82872958 PC1.2 0x0079F140 PC1.1 0x00839D50 PC1.0 0x00839C50 XB1.0 ?.
    hkStatisticsProcess(const hkArray<hkProcessContext*>& contexts);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00946CB0 XB1.2.1 0x82872830 PC1.2 0x0079F060 PC1.1 0x00839C70 PC1.0 0x00839B70 XB1.0 ?.
    virtual ~hkStatisticsProcess();
public:
    hkArray<hkProcessContext*> m_contexts;  // +0x20. Name src: FNV PDB
    hkArray<char> m_infoBuffer;  // +0x2C. Name src: FNV PDB
    hkArray<char> m_strBuffer;  // +0x38. Name src: FNV PDB
    static int m_tag;
};


#endif
