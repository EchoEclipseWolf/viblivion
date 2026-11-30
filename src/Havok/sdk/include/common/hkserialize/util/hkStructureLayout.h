// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkserialize/util/hkStructureLayout.h).
#ifndef HK_SDK_COMMON_HKSERIALIZE_UTIL_HKSTRUCTURELAYOUT_H
#define HK_SDK_COMMON_HKSERIALIZE_UTIL_HKSTRUCTURELAYOUT_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkClass;
class hkClassMember;

// Type location src: FNV PDB.
// CLASS hkStructureLayout. Name src: TDU PDB
class hkStructureLayout
{
public:
    // Type location src: FNV PDB.
    struct LayoutRules
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE hkBool operator==(const hkStructureLayout::LayoutRules& o) const
        {
            return m_bytesInPointer == o.m_bytesInPointer && m_littleEndian == o.m_littleEndian && m_reusePaddingOptimization == o.m_reusePaddingOptimization && m_emptyBaseClassOptimization == o.m_emptyBaseClassOptimization;
        }
        unsigned char m_bytesInPointer;  // +0x0. Name src: TDU PDB
        unsigned char m_littleEndian;  // +0x1. Name src: TDU PDB
        unsigned char m_reusePaddingOptimization;  // +0x2. Name src: TDU PDB
        unsigned char m_emptyBaseClassOptimization;  // +0x3. Name src: TDU PDB
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_SERIALIZE, hkStructureLayout)
    hkStructureLayout(const hkStructureLayout::LayoutRules&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090BB90 XB1.2.1 ? PC1.2 0x00763D70 PC1.1 0x007FDB30 PC1.0 0x007FD9B0 XB1.0 ?.
    hkStructureLayout();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0090C020 XB1.2.1 0x8282DCB8 PC1.2 0x007642D0 PC1.1 0x007FDFC0 PC1.0 0x007FDE40 XB1.0 ?.
    int computeMemberOffsets(const hkClass&, int*, int*) const;
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0090C290 XB1.2.1 0x8282DFE0 PC1.2 0x00764540 PC1.1 0x007FE230 PC1.0 0x007FE0B0 XB1.0 ?.
    void computeMemberOffsetsInplace(hkClass&) const;
    int getMemberSize(const hkClassMember&);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE const hkStructureLayout::LayoutRules& getRules() const { return m_rules; }
    static const hkStructureLayout::LayoutRules HostLayoutRules;  // 0x00B2FDE4
    static const hkStructureLayout::LayoutRules MsvcWin32LayoutRules;
    static const hkStructureLayout::LayoutRules MsvcXboxLayoutRules;
    static const hkStructureLayout::LayoutRules MsvcAmd64LayoutRules;
    static const hkStructureLayout::LayoutRules MsvcPowerPc32LayoutRules;
    static const hkStructureLayout::LayoutRules CwPs2LayoutRules;
    static const hkStructureLayout::LayoutRules CwNgcLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc32Ps2LayoutRules;
    static const hkStructureLayout::LayoutRules Gcc151PspLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc295LinuxLayoutRules;
    static const hkStructureLayout::LayoutRules Gcc33LinuxLayoutRules;
    static const hkStructureLayout::LayoutRules Sn31Ps2LayoutRules;
    static const hkStructureLayout::LayoutRules Sn10PspLayoutRules;
    static const hkStructureLayout::LayoutRules Sn393NgcLayoutRules;
    hkStructureLayout::LayoutRules m_rules;  // +0x0. Name src: TDU PDB
};


#endif
