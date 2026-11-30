// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/class/hkClass.h).
#ifndef HK_SDK_COMMON_HKBASE_CLASS_HKCLASS_H
#define HK_SDK_COMMON_HKBASE_CLASS_HKCLASS_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkClassEnum;
class hkClassMember;
struct hkInternalClassMember;
class hkStreamWriter;

// Type location src: FNV PDB.
// CLASS hkClass. Name src: TDU PDB
class hkClass
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_HKCLASS, hkClass)
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D190 XB1.2.1 0x8282F3E8 PC1.2 0x00765440 PC1.1 0x007FF130 PC1.0 0x007FEFB0 XB1.0 ?.
    hkClass(const char*, const hkClass*, int, const hkClass**, int, const hkClassEnum*, int, const hkClassMember*, int, const void*);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0090D1E0 XB1.2.1 ? PC1.2 F0x0042B220 PC1.1 F0x007FF180 PC1.0 INLINEE XB1.0 ?.
    const char* getName() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D1F0 XB1.2.1 ? PC1.2 0x007654A0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkClass* getParent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkClass* getParent() const { return m_parent; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D200 XB1.2.1 0x8282F430 PC1.2 0x007654B0 PC1.1 0x007FF190 PC1.0 0x007FF010 XB1.0 ?.
    int getInheritanceDepth() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D210 XB1.2.1 0x8282F458 PC1.2 0x007654C0 PC1.1 0x007FF1A0 PC1.0 0x007FF020 XB1.0 ?.
    hkBool isSuperClass(const hkClass& k) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 F0x00714430 PC1.1 F0x0078D6C0 PC1.0 0x007FF050 XB1.0 ?.
    int getNumInterfaces() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D2B0 XB1.2.1 ? PC1.2 0x00765560 PC1.1 0x007FF240 PC1.0 0x007FF0D0 XB1.0 ?.
    hkClassMember& getMember(int);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D260 XB1.2.1 ? PC1.2 0x00765510 PC1.1 0x007FF1F0 PC1.0 0x007FF080 XB1.0 ?.
    const hkClassMember& getMember(int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D240 XB1.2.1 ? PC1.2 0x007654F0 PC1.1 0x007FF1D0 PC1.0 0x007FF060 XB1.0 ?.
    int getNumMembers() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D2D0 XB1.2.1 ? PC1.2 0x00765580 PC1.1 0x007FF250 PC1.0 0x007FF0F0 XB1.0 ?.
    const hkClassMember& getDeclaredMember(int i) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0090D2C0 XB1.2.1 ? PC1.2 F0x00765570 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int getNumDeclaredMembers() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D2E0 XB1.2.1 0x8282F520 PC1.2 0x00765590 PC1.1 0x007FF260 PC1.0 0x007FF100 XB1.0 ?.
    const hkClassMember* getMemberByName(const char*) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00953130 XB1.2.1 ? PC1.2 F0x00798EB0 PC1.1 F0x0077DFD0 PC1.0 0x007FF190 XB1.0 ?.
    int getObjectSize() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090D370 XB1.2.1 ? PC1.2 0x00765620 PC1.1 F0x00461E50 PC1.0 F0x00668B30 XB1.0 ?.
    void setObjectSize(int size);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090D380 XB1.2.1 0x8282F5A0 PC1.2 0x00765630 PC1.1 0x007FF2F0 PC1.0 0x007FF1A0 XB1.0 ?.
    hkBool hasVtable() const;
    hkResult getDefault(int, hkStreamWriter*) const;
protected:
    const char* m_name;  // +0x0. Name src: OR PDB
    const hkClass* m_parent;  // +0x4. Name src: OR PDB
    int m_objectSize;  // +0x8. Name src: OR PDB
    int m_numImplementedInterfaces;  // +0xC. Name src: OR PDB
    const hkClassEnum* m_declaredEnums;  // +0x10. Name src: OR PDB
    int m_numDeclaredEnums;  // +0x14. Name src: OR PDB
    const hkClassMember* m_declaredMembers;  // +0x18. Name src: OR PDB
    int m_numDeclaredMembers;  // +0x1C. Name src: OR PDB
    const void* m_defaults;  // +0x20. Name src: OR PDB
};


#endif
