// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/filter/group/hkGroupFilter.h).
#ifndef HK_SDK_HKCOLLIDE_FILTER_GROUP_HKGROUPFILTER_H
#define HK_SDK_HKCOLLIDE_FILTER_GROUP_HKGROUPFILTER_H
#include <hkbase/hkBase.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkmath/hkMath.h>
class hkCdBody;
class hkCollidable;
struct hkCollisionInput;
class hkFinishLoadedObjectFlag;
class hkShapeCollection;
struct hkShapeRayCastInput;
struct hkWorldRayCastInput;

// Type location src: TDU PDB.
class hkGroupFilter : public hkCollisionFilter
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CDINFO)  /* ??_G deallocates with class 0x24 */
    // Type location src: inferred.
    struct DefaultStruct
    {
    public:
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkGroupFilter(hkFinishLoadedObjectFlag);
    // FUNCTION PC1.2.1 0x0092A4E0 XB1.2.1 ? PC1.2 0x00782810 PC1.1 0x00817010 PC1.0 0x00816FD0 XB1.0 ?.
    hkGroupFilter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A2E0 XB1.2.1 ? PC1.2 0x00782620 PC1.1 0x00816E20 PC1.0 0x00816DE0 XB1.0 ?.
    hkBool isCollisionEnabled(unsigned int,unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkGroupFilter() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A3B0 XB1.2.1 ? PC1.2 0x007826E0 PC1.1 0x00816EE0 PC1.0 0x00816EA0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollidable&,const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A3E0 XB1.2.1 0x8285B3F0 PC1.2 0x00782710 PC1.1 0x00816F10 PC1.0 0x00816ED0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkCollisionInput&,const hkCdBody&,const hkCdBody&,const hkShapeCollection&,unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A350 XB1.2.1 0x8285B380 PC1.2 0x00782690 PC1.1 0x00816E90 PC1.0 0x00816E50 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput&,const hkShapeCollection&,unsigned int) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0092A4B0 XB1.2.1 ? PC1.2 0x007827E0 PC1.1 0x00816FE0 PC1.0 0x00816FA0 XB1.0 ?.
    virtual hkBool isCollisionEnabled(const hkWorldRayCastInput&,const hkCollidable&) const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual int dummyUnused() { return 0; }
    int m_nextFreeSystemGroup;  // x64 +0x30. Name src: OR PDB
    unsigned int m_collisionLookupTable[32];  // x64 +0x34. Name src: OR PDB
};

#endif
