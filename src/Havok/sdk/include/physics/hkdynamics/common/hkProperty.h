// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkdynamics/common/hkProperty.h).
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_COMMON_HKPROPERTY_H
#define HK_SDK_PHYSICS_HKDYNAMICS_COMMON_HKPROPERTY_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

// Type location src: inferred.
struct hkPropertyValue
{
public:
	HK_DECLARE_REFLECTION();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkPropertyValue() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkPropertyValue(void* p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkPropertyValue(float r);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkPropertyValue(int i);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void setReal(float r);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void setInt(int i);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void setPtr(void* p);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float getReal() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline int getInt() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void* getPtr() const;
    unsigned __int64 m_data;  // +0x0. Name src: OR PDB
};



// Type location src: TDU PDB.
// CLASS hkProperty. Name src: TDU PDB
class hkProperty
{
public:
	HK_DECLARE_REFLECTION();
private:
public:
    unsigned int m_key;  // +0x0. Name src: OR PDB
    unsigned int m_alignmentPadding;  // +0x4. Name src: OR PDB
    hkPropertyValue m_value;  // +0x8. Name src: OR PDB
};


#include <hkdynamics/common/hkProperty.inl>

#endif
