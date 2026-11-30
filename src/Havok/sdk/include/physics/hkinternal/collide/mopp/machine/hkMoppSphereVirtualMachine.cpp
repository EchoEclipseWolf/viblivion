// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppSphereVirtualMachine.obj).
// Quantises the sphere onto the MOPP grid and starts the tree walk. Name src: TDU map.

#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/collide/mopp/machine/hkMoppObbVirtualMachine.h>
#include <hkinternal/collide/mopp/machine/hkMoppSphereVirtualMachine.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00943F80 XB1.2.1 0x8286EE70 PC1.2 0x0079C300 PC1.1 0x00836F10 PC1.0 0x00836E10 XB1.0 ?.
void hkMoppSphereVirtualMachine::querySphere(const hkMoppCode* code, const hkSphere& sphere, hkArray<hkShapeKey>* hits)
{
    const unsigned char* data = code->m_data.m_data;
    m_hits = hits;
    const float* position = (const float*)&sphere;
    const float* offset = (const float*)&code->m_info.m_offset;
    m_queryX = hkMath::hkToIntFast((position[0] - offset[0]) * offset[3]) - 1;
    m_queryY = hkMath::hkToIntFast((position[1] - offset[1]) * offset[3]) - 1;
    m_queryZ = hkMath::hkToIntFast((position[2] - offset[2]) * offset[3]) - 1;
    m_queryRadius = hkMath::hkToIntFast(position[3] * offset[3]) + 2;
    QueryState state;
    state.m_cellX = (short)(m_queryX >> 16);
    state.m_cellY = (short)(m_queryY >> 16);
    state.m_cellZ = (short)(m_queryZ >> 16);
    state.m_cellRadius = (m_queryRadius >> 16) + 1;
    state.m_offsetX = 0; state.m_offsetY = 0; state.m_offsetZ = 0; state.m_primitiveOffset = 0;
    state.m_properties[0] = 0;
    state.m_shift = 0x10;
    querySphereOnTree(&state, data);
}

extern "C" bool processFlyingColors(int component);
/* set once the MOPP keycode component (4) has been validated */
// GLOBAL PC1.2.1 0x00BA94E4 XB1.2.1 ? PC1.2 0x00B9DEE4 PC1.1 0x00B68750 PC1.0 0x00B4EAD0 XB1.0 ?. Name src: inferred
bool hkMoppSphereVirtualMachine_licensed;

// Name src: OR PDB. Integer MOPP walk: rescale commands requantise the sphere at.
// FUNCTION PC1.2.1 0x00943900 XB1.2.1 0x8286E7A8 PC1.2 0x0079BC80 PC1.1 0x00836890 PC1.0 0x00836790 XB1.0 ?.
// Integer MOPP walk: rescale commands requantise the sphere at
// the finer resolution, splits test the sphere's extent against the child bounds (recursing into the near child when both overlap),
// cuts reject the subtree and terminals append the primitive key to the hit list.
void hkMoppSphereVirtualMachine::querySphereOnTree(QueryState* query, const unsigned char* PC)
{
    QueryState scaledQuery;
    if (!hkMoppSphereVirtualMachine_licensed && !(hkMoppSphereVirtualMachine_licensed = processFlyingColors(4)))
    {
        return;
    }
    for (;;)
    {
        const unsigned int command = *PC;
        int pos;
        int radius;
        int leftMax;
        int rightMin;
        unsigned int id;
        switch (command)
        {
        case 0x13:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellY + query->m_cellZ;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x14:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellY - query->m_cellZ + 0xff;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x15:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellX + query->m_cellZ;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x16:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellX - query->m_cellZ + 0xff;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x17:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellX + query->m_cellY;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x18:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            pos = query->m_cellX - query->m_cellY + 0xff;
            radius = query->m_cellRadius + (query->m_cellRadius >> 1) + 1;
            goto split;

        case 0x19:
            leftMax = PC[1] * 3;
            rightMin = PC[2] * 3;
            pos = query->m_cellZ + query->m_cellY + query->m_cellX;
            radius = query->m_cellRadius << 2;
            goto split;

        case 0x1a:
            leftMax = PC[1] * 3;
            rightMin = PC[2] * 3;
            pos = query->m_cellY - query->m_cellZ + query->m_cellX + 0xff;
            radius = query->m_cellRadius << 2;
            goto split;

        case 0x1b:
            leftMax = PC[1] * 3;
            rightMin = PC[2] * 3;
            pos = query->m_cellZ - query->m_cellY + query->m_cellX + 0xff;
            radius = query->m_cellRadius << 2;
            goto split;

        case 0x1c:
            leftMax = PC[1] * 3;
            rightMin = PC[2] * 3;
            pos = query->m_cellX - query->m_cellZ - query->m_cellY + 0x1fe;
            radius = query->m_cellRadius << 2;
            goto split;

        case 0x10: case 0x11: case 0x12:
            leftMax = PC[1];
            rightMin = PC[2];
            pos = (&query->m_cellX)[command - 0x10];
            radius = query->m_cellRadius;
split:
            /* single split: the right child is PC[3] bytes on, the left one directly follows */
            PC += 4;
            if (pos + radius < rightMin)
            {
                continue;
            }
            {
                const unsigned int rightOffset = PC[-1];
                PC += rightOffset;
                if (pos > radius + leftMax)
                {
                    continue;
                }
                querySphereOnTree(query, PC - rightOffset);
            }
            continue;

        case 0x20: case 0x21: case 0x22:
        {
            const int split = PC[1];
            const int r = query->m_cellRadius;
            pos = (&query->m_cellX)[command - 0x20];
            PC += 3;
            if (pos + r < split)
            {
                continue;
            }
            const unsigned int rightOffset = PC[-1];
            PC += rightOffset;
            if (pos > r + split + 1)
            {
                continue;
            }
            querySphereOnTree(query, PC - rightOffset);
            continue;
        }

        case 0x23: case 0x24: case 0x25:
        {
            const int max = PC[1];
            const int min = PC[2];
            pos = (&query->m_cellX)[command - 0x23];
            const int r = query->m_cellRadius;
            const int leftOffset = (PC[3] << 8) + PC[4];
            PC += 7;
            if (pos + r < min)
            {
                PC += leftOffset;
                continue;
            }
            const int rightOffset = (PC[-2] << 8) + PC[-1];
            PC += rightOffset;
            if (pos > r + max)
            {
                continue;
            }
            querySphereOnTree(query, PC + (leftOffset - rightOffset));
            continue;
        }

        case 0x26: case 0x27: case 0x28:
            pos = (&query->m_cellX)[command - 0x26];
            radius = query->m_cellRadius;
            if (pos + radius < PC[1] || pos > PC[2] + radius)
            {
                return;
            }
            PC += 3;
            continue;

        case 0x29: case 0x2a: case 0x2b:
            pos = (&m_queryX)[command - 0x29];
            radius = m_queryRadius;
            if (pos + radius < (((PC[1] << 8) + PC[2]) << 8) + PC[3] || pos > PC[6] + ((((PC[4] << 8) + PC[5]) << 8) + radius))
            {
                return;
            }
            PC += 7;
            continue;

        case 5:
            PC += PC[1] + 2;
            continue;

        case 6:
            PC += (PC[1] << 8) + PC[2] + 3;
            continue;

        case 7:
            PC += (((PC[1] << 8) + PC[2]) << 8) + PC[3] + 4;
            continue;

        case 1: case 2: case 3: case 4:
        {
            const int shift = query->m_shift - command;
            scaledQuery.m_shift = shift;
            scaledQuery.m_offsetX = (PC[1] + query->m_offsetX) << command;
            scaledQuery.m_cellX = (m_queryX >> shift) - scaledQuery.m_offsetX;
            scaledQuery.m_offsetY = (PC[2] + query->m_offsetY) << command;
            scaledQuery.m_cellY = (m_queryY >> shift) - scaledQuery.m_offsetY;
            scaledQuery.m_offsetZ = (PC[3] + query->m_offsetZ) << command;
            scaledQuery.m_cellZ = (m_queryZ >> shift) - scaledQuery.m_offsetZ;
            scaledQuery.m_cellRadius = (m_queryRadius >> shift) + 1;
            scaledQuery.m_primitiveOffset = query->m_primitiveOffset;
            scaledQuery.m_properties[0] = query->m_properties[0];
            query = &scaledQuery;
            PC += 4;
            continue;
        }

        case 9:
        {
            const unsigned int add = PC[1];
            if (query != &scaledQuery)
            {
                scaledQuery = *query;
                query = &scaledQuery;
            }
            scaledQuery.m_primitiveOffset += add;
            PC += 2;
            continue;
        }

        case 10:
        {
            const unsigned int add = (PC[1] << 8) + PC[2];
            if (query != &scaledQuery)
            {
                scaledQuery = *query;
                query = &scaledQuery;
            }
            scaledQuery.m_primitiveOffset += add;
            PC += 3;
            continue;
        }

        case 11:
        {
            const unsigned int offset = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
            if (query != &scaledQuery)
            {
                scaledQuery = *query;
                query = &scaledQuery;
            }
            scaledQuery.m_primitiveOffset = offset;
            PC += 5;
            continue;
        }

        case 0x60: case 0x61: case 0x62: case 0x63:
        {
            const int value = PC[1];
            PC += 2;
            scaledQuery.m_properties[command - 0x60] = value;
        }
            goto copyQuery;

        case 0x64: case 0x65: case 0x66: case 0x67:
            scaledQuery.m_properties[command - 0x64] = (PC[1] << 8) + PC[2];
            PC += 3;
            goto copyQuery;

        case 0x68: case 0x69: case 0x6a: case 0x6b:
            scaledQuery.m_properties[command - 0x68] = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
            PC += 5;
copyQuery:
            {
                const int property = scaledQuery.m_properties[0];
                if (query != &scaledQuery)
                {
                    scaledQuery = *query;
                    query = &scaledQuery;
                }
                scaledQuery.m_properties[0] = property;
            }
            continue;

        default:
        {
            char buffer[512];
            hkOstream error(buffer, sizeof(buffer), true);
            error << "Unknown command.\n";
            hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buffer, ".\\collide\\mopp\\machine\\hkMoppSphereVirtualMachine.cpp", 0x124);
            continue;
        }

        case 0x50:
            id = PC[1];
            goto addHit;

        case 0x51:
            id = (PC[1] << 8) + PC[2];
            goto addHit;

        case 0x52:
            id = (((PC[1] << 8) + PC[2]) << 8) + PC[3];
            goto addHit;

        case 0x53:
            id = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
            goto addHit;

        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            id = command - 0x30;
addHit:
            m_hits->pushBack(query->m_primitiveOffset + id);
            return;

        case 0:
            return;

        }
    }
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009438E0 XB1.2.1 ? PC1.2 0x0079BC60 PC1.1 0x00836870 PC1.0 0x00836770 XB1.0 ?.
hkMoppCostFunction::hkMoppSplitCostParams::hkMoppSplitCostParams(int)
    : m_weightPrimitiveSplit(1.0f),
      m_weightPlaneDistance(1.0f),
      m_weightNumUnbalancedTriangles(1.0f),
      m_weightPlanePosition(1.0f),
      m_weightPrimitiveIdSpread(1.0f),
      m_queryErrorTolerance(0.5f)
{
}
