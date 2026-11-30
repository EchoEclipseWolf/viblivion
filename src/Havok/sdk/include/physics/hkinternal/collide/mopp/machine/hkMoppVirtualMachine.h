// File src: inferred.
// Common base of the MOPP query machines: the hit list and padding to 16. Name src: TDU PDB.
#ifndef HK_INTERNAL_HKMOPPVIRTUALMACHINE_H
#define HK_INTERNAL_HKMOPPVIRTUALMACHINE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>

// One MOPP hit: the primitive (shape key) id. Name src: OR PDB.
// Type location src: inferred.
class hkMoppPrimitiveInfo
{
public:
    hkUint32 ID;  // +0x0. Name src: inferred
};

// Type location src: TDU PDB.
// CLASS hkMoppVirtualMachine. Name src: TDU PDB
class hkMoppVirtualMachine
{
protected:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void addHit(unsigned int id, const unsigned int properties[1])
    {
        hkMoppPrimitiveInfo info;
        info.ID = id;
        m_primitives_out->pushBack(info);
    }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void initQuery(hkArray<hkMoppPrimitiveInfo>* primitives_out) { m_primitives_out = primitives_out; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int HK_CALL read24(const unsigned char* PC) { return (((PC[0] << 8) + PC[1]) << 8) + PC[2]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int HK_CALL toIntMax(hkReal x) { return hkMath::hkToIntFast(x) + 1; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE int HK_CALL toIntMin(hkReal x) { return hkMath::hkToIntFast(x) - 1; }
public:
    hkArray<hkMoppPrimitiveInfo>* m_primitives_out;  // +0x0. Name src: inferred
    int padding[3];                                  // +0x4. Name src: inferred
};


#endif
