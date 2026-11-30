// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppSphereVirtualMachine.obj).
#ifndef HK_INTERNAL_HKMOPPSPHEREVIRTUALMACHINE_H
#define HK_INTERNAL_HKMOPPSPHEREVIRTUALMACHINE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkcollide/shape/hkShape.h>
class hkMoppCode;
class hkSphere;
HK_CLASSALIGN16(class) hkMoppSphereVirtualMachine
{
public:
    void querySphere(const hkMoppCode* code, const hkSphere& sphere, hkArray<hkShapeKey>* hits);
    // Traversal state handed to querySphereOnTree.
    // Type location src: inferred.
    struct QueryState
    {
        int m_cellX;  // Name src: inferred
        int m_cellY;  // Name src: inferred
        int m_cellZ;  // Name src: inferred
        int m_cellRadius;  // Name src: inferred
        int m_offsetX;  // Name src: inferred
        int m_offsetY;  // Name src: inferred
        int m_offsetZ;  // Name src: inferred
        int m_primitiveOffset;  // Name src: inferred
        int m_shift;  // Name src: inferred
        int m_properties[1];  // Name src: inferred
    };
    void querySphereOnTree(QueryState* state, const unsigned char* code);
private:
    hkArray<hkShapeKey>* m_hits;
    const unsigned char* m_currentCode;
    int m_currentPrimitive;
    int m_primitiveOffset;
    int m_queryX;
    int m_queryY;
    int m_queryZ;
    int m_queryRadius;
};

#endif
