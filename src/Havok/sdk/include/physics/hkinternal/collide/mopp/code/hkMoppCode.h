// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/mopp/code/hkMoppCode.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_CODE_HKMOPPCODE_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_MOPP_CODE_HKMOPPCODE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: OR PDB.
// CLASS hkMoppCode. Name src: TDU PDB
class hkMoppCode : public hkReferencedObject
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    enum 
    {
        MAX_PRIMITIVE_PROPERTIES = 1
    };
    enum 
    {
        MIN_PROPERTY_VALUE = 0, MAX_PROPERTY_VALUE = -1
    };
    // Type location src: inferred.
    struct CodeInfo
    {
	public:
		HK_DECLARE_REFLECTION();
	public:
    public:
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE float getScale() const { return m_offset(3); }
        void setScale(float);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE CodeInfo() {}
        hkVector4 m_offset;  // +0x0. Name src: OR PDB
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_MOPP)
    virtual ~hkMoppCode() {}
    // Name src: TDU map; body from 5.1 donor hkpMoppCode.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getCodeSize() const { return m_data.getSize(); }
    hkMoppCode(const hkMoppCode::CodeInfo&, const unsigned char*, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkMoppCode(hkFinishLoadedObjectFlag);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkMoppCode();
    hkMoppCode::CodeInfo m_info;  // +0x10. Name src: OR PDB
    hkArray<unsigned char> m_data;  // +0x20. Name src: OR PDB
};


// FUNCTION PC1.2.1 0x004C1750 XB1.2.1 ? PC1.2 0x004C1760 PC1.1 0x004BC420 PC1.0 0x004BC5F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004C1780 XB1.2.1 0x821F3450 PC1.2 0x004C1790 PC1.1 0x004BC480 PC1.0 0x004BC650 XB1.0 ?.

// FUNCTION PC1.2.1 0x004C1810 XB1.2.1 0x821F34D0 PC1.2 0x004C1820 PC1.1 0x004BC450 PC1.0 0x004BC620 XB1.0 ?.

#include <hkinternal/collide/mopp/code/hkMoppCode.inl>

#endif
