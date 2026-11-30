// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/class/hkClassEnum.h).
#ifndef HK_SDK_COMMON_HKBASE_CLASS_HKCLASSENUM_H
#define HK_SDK_COMMON_HKBASE_CLASS_HKCLASSENUM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

// Type location src: FNV PDB.
// CLASS hkClassEnum. Name src: TDU PDB
class hkClassEnum
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    // Type location src: FNV PDB.
    class Item
    {
	public:
		HK_DECLARE_REFLECTION();
	private:
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_HKCLASS, hkClassEnum)
        Item(int, const char*);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE const char* getName() const { return m_name; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE int getValue() const { return m_value; }
    private:
        int m_value;  // +0x0. Name src: OR PDB
        const char* m_name;  // +0x4. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const char* getName() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getNumItems() const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00953160 XB1.2.1 ? PC1.2 0x007AB4B0 PC1.1 0x00846150 PC1.0 0x00846040 XB1.0 ?.
    hkResult getNameOfValue(int val, const char** name) const;
private:
    const char* m_name;  // +0x0. Name src: OR PDB
    const hkClassEnum::Item* m_items;  // +0x4. Name src: OR PDB
    int m_numItems;  // +0x8. Name src: OR PDB
};


#include <hkbase/class/hkClassEnum.inl>

#endif
