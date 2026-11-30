// File src: inferred.
// Contact point id allocator; one inplace byte array of 8.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONTACT_HKDYNAMICSCPIDMGR_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_CONTACT_HKDYNAMICSCPIDMGR_H
#include <hkbase/hkBase.h>
#include <hkbase/htl/hkArray.h>
#include <hkmath/hkMath.h>

// Type location src: TDU PDB.
class hkDynamicsCpIdMgr
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_DYNAMICS, hkDynamicsCpIdMgr)
    enum { HK_MAX_IDS_PER_OBJECT = 8 };
    enum { FREE_VALUE = 0xff };
    typedef hkUint8 hkValueType;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x00925A80 XB1.2.1 0x8284D068 PC1.2 0x0077DD80 PC1.1 0x0081D780 PC1.0 0x0081D710 XB1.0 ?.
    int newId(int value);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 0x008DBBE0 XB1.2.1 ? PC1.2 0x00733E20 PC1.1 0x007C4ED0 PC1.0 0x007C4E40 XB1.0 ?.
    void getAllUsedIds(hkArray<hkUint16>& ids);
    // Name src: TDU PDB; body: 5.1 hkpDynamicsCpIdMgr.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void freeId(int id)
    {
        m_values[id] = FREE_VALUE;
    }
    // Name src: TDU PDB; body: 5.1 hkpDynamicsCpIdMgr.inl.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void decrementValuesGreater(int relIndex)
    {
        for (int i = m_values.getSize() - 1; i >= 0; i--)
        {
            if (m_values[i] == FREE_VALUE)
            {
                continue;
            }
            if (m_values[i] > relIndex)
            {
                m_values[i]--;
            }
        }
    }
    hkInplaceArray<hkValueType, HK_MAX_IDS_PER_OBJECT> m_values;  // Name src: inferred
};

#endif
