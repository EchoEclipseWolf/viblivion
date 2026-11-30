// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkObjectCopier.obj).
// Copies an object between two structure layouts.
#ifndef HK_SDK_COMMON_HKSERIALIZE_COPIER_HKOBJECTCOPIER_H
#define HK_SDK_COMMON_HKSERIALIZE_COPIER_HKOBJECTCOPIER_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkserialize/util/hkStructureLayout.h>
#include <hkbase/stream/hkStreamWriter.h>

class hkClass;
class hkClassMember;
class hkRelocationInfo;
class hkOArchive;

// Type location src: FNV PDB.
class hkObjectCopier : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00953580 XB1.2.1 ? PC1.2 F0x007AB8D0 PC1.1 F0x0074C690 PC1.0 F0x007C8CD0 XB1.0 ?.
    hkObjectCopier(const hkStructureLayout& layoutIn, const hkStructureLayout& layoutOut);
    // FUNCTION PC1.2.1 F0x004BFC40 XB1.2.1 ? PC1.2 F0x0070B960 PC1.1 F0x00758160 PC1.0 F0x007A4020 XB1.0 ?.
    virtual ~hkObjectCopier();
    virtual hkResult copyObject(const void* dataIn, const hkClass& klassIn, hkStreamWriter* dataOut, const hkClass& klassOut, hkRelocationInfo& reloc);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 ? PC1.2 F0x004BCE60 PC1.1 F0x007D7910 PC1.0 F0x00846440 XB1.0 ?.
    virtual const hkClass* lookupClass(const hkClass& klass) { return &klass; }  // Name src: TH1 PDB.
protected:
    void writeZero(hkOArchive& oa, const hkClassMember& memberOut);  // Name src: TH1 PDB.
    // The two copy passes copyObject runs.
    int saveBody(const void* dataIn, const hkClass& klassIn, hkOArchive& oa, const hkClass& klassOut);
    // Name src: OR PDB. Writes the out-of-line data (strings, arrays, pointed objects) and records fix-ups. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00953E10 XB1.2.1 0x82881930 PC1.2 0x007AC160 PC1.1 0x00846DD0 PC1.0 0x00846CD0 XB1.0 ?.
    void saveExtras(const void* dataIn, const hkClass& klassIn, hkOArchive& dataOut, const hkClass& klassOut, int classStart, hkRelocationInfo& fixups);
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkStructureLayout& getLayoutOut() const { return m_layoutOut; }
    // Name src: TH1 PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkStructureLayout& getLayoutIn() const { return m_layoutIn; }
    hkStructureLayout m_layoutIn;   // +0x8. Name src: FNV PDB
    hkStructureLayout m_layoutOut;  // +0xC. Name src: FNV PDB
    hkBool m_byteSwap;              // +0x10. Name src: FNV PDB
};


#endif
