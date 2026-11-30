// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppObbVirtualMachine.obj).

#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkinternal/collide/mopp/builder/hkMoppCostFunction.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/collide/mopp/machine/hkMoppObbVirtualMachine.h>
#include <hkinternal/collide/mopp/machine/hkMoppSphereVirtualMachine.h>
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkTransform.h>

extern const hkQuadReal hkQuadrealAbsMask;

extern "C" bool processFlyingColors(int component);
/* set once the MOPP keycode component (4) has been validated */
// GLOBAL PC1.2.1 0x00BA94E5 XB1.2.1 ? PC1.2 0x00B9DEE5 PC1.1 0x00B68751 PC1.0 0x00B4EAD1 XB1.0 ?. Name src: inferred
bool hkMoppAabbVirtualMachine_licensed;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00944950 XB1.2.1 0x8286F990 PC1.2 0x0079CCD0 PC1.1 0x008378E0 PC1.0 0x008377E0 XB1.0 ?.
void hkMoppObbVirtualMachine::queryAabb(const hkMoppCode* code, const hkAabb& aabb, hkArray<hkMoppPrimitiveInfo>* primitives_out)
{
    initQuery(primitives_out);
    m_code = code;
    m_xLo = toIntMin((aabb.m_min(0) - m_code->m_info.m_offset(0)) * m_code->m_info.m_offset(3));
    m_xHi = toIntMax((aabb.m_max(0) - m_code->m_info.m_offset(0)) * m_code->m_info.m_offset(3));
    m_yLo = toIntMin((aabb.m_min(1) - m_code->m_info.m_offset(1)) * m_code->m_info.m_offset(3));
    m_yHi = toIntMax((aabb.m_max(1) - m_code->m_info.m_offset(1)) * m_code->m_info.m_offset(3));
    m_zLo = toIntMin((aabb.m_min(2) - m_code->m_info.m_offset(2)) * m_code->m_info.m_offset(3));
    m_zHi = toIntMax((aabb.m_max(2) - m_code->m_info.m_offset(2)) * m_code->m_info.m_offset(3));
    HK_ALIGN16( hkMoppObbVirtualMachineQuery state );
    state.m_xLo = (short)(m_xLo >> 16);
    state.m_xHi = (short)(m_xHi >> 16) + 1;
    state.m_yLo = (short)(m_yLo >> 16);
    state.m_yHi = (short)(m_yHi >> 16) + 1;
    state.m_zLo = (short)(m_zLo >> 16);
    state.m_zHi = (m_zHi >> 16) + 1;
    state.m_offset_x = 0; state.m_offset_y = 0; state.m_offset_z = 0; state.m_primitiveOffset = 0; state.m_shift = 0; state.m_properties[0] = 0;
    queryAabbOnTree(&state, m_code->m_data.m_data);
}

// Name src: OR PDB. Integer MOPP walk of the quantised box: rescale commands requantise.
// FUNCTION PC1.2.1 0x00944060 XB1.2.1 0x8286EF90 PC1.2 0x0079C3E0 PC1.1 0x00836FF0 PC1.0 0x00836EF0 XB1.0 ?.
// Integer MOPP walk of the quantised box: rescale commands requantise
// it at the finer resolution, splits compare the box's projected min/max with the child bounds (recursing into one child when both
// overlap), cuts reject the subtree and terminals append the primitive key to the hit list.
void hkMoppObbVirtualMachine::queryAabbOnTree(const hkMoppObbVirtualMachineQuery* query, const unsigned char* PC)
{
    hkMoppObbVirtualMachineQuery scaledQuery;
    if (!hkMoppAabbVirtualMachine_licensed && !(hkMoppAabbVirtualMachine_licensed = processFlyingColors(4)))
    {
        return;
    }
    for (;;)
    {
        const unsigned int command = *PC;
        int minV;
        int maxV;
        int leftMax;
        int rightMin;
        unsigned int id;
        switch (command)
        {
        case 0x13:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            minV = query->m_zLo + query->m_yLo;
            maxV = query->m_zHi + query->m_yHi;
            goto split;
        case 0x14:
            leftMax = PC[1] * 2 - 0xff;
            rightMin = PC[2] * 2 - 0xff;
            minV = query->m_yLo - query->m_zHi;
            maxV = query->m_yHi - query->m_zLo;
            goto split;
        case 0x15:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            minV = query->m_zLo + query->m_xLo;
            maxV = query->m_zHi + query->m_xHi;
            goto split;
        case 0x16:
            leftMax = PC[1] * 2 - 0xff;
            rightMin = PC[2] * 2 - 0xff;
            minV = query->m_xLo - query->m_zHi;
            maxV = query->m_xHi - query->m_zLo;
            goto split;
        case 0x17:
            leftMax = PC[1] << 1;
            rightMin = PC[2] << 1;
            minV = query->m_yLo + query->m_xLo;
            maxV = query->m_yHi + query->m_xHi;
            goto split;
        case 0x18:
            minV = query->m_xLo - query->m_yHi;
            leftMax = PC[1] * 2 - 0xff;
            maxV = query->m_xHi - query->m_yLo;
            rightMin = PC[2] * 2 - 0xff;
            goto split;
        case 0x19:
            leftMax = PC[1] * 3;
            rightMin = PC[2] * 3;
            minV = query->m_zLo + query->m_yLo + query->m_xLo;
            maxV = query->m_zHi + query->m_yHi + query->m_xHi;
            goto split;
        case 0x1a:
            leftMax = (PC[1] - 0x55) * 3;
            rightMin = (PC[2] - 0x55) * 3;
            minV = query->m_yLo - query->m_zHi + query->m_xLo;
            maxV = query->m_yHi - query->m_zLo + query->m_xHi;
            goto split;
        case 0x1b:
            leftMax = (PC[1] - 0x55) * 3;
            rightMin = (PC[2] - 0x55) * 3;
            minV = query->m_zLo - query->m_yHi + query->m_xLo;
            maxV = query->m_zHi - query->m_yLo + query->m_xHi;
            goto split;
        case 0x1c:
            leftMax = (PC[1] - 0xaa) * 3;
            rightMin = (PC[2] - 0xaa) * 3;
            minV = query->m_xLo - query->m_zHi - query->m_yHi;
            maxV = query->m_xHi - query->m_zLo - query->m_yLo;

split:
        /* single split: the right child is PC[3] bytes on, the left one directly follows */
        PC += 4;
        if (maxV <= rightMin)
        {
            if (minV < leftMax)
            {
                continue;
            }
            return;
        }
        {
            const unsigned int rightOffset = PC[-1];
            if (minV >= leftMax)
            {
                PC += rightOffset;
                continue;
            }
            queryAabbOnTree(query, PC);
            PC += rightOffset;
            continue;
        }

        case 0x10: case 0x11: case 0x12:
        {
            const int min = (&query->m_xLo)[command - 0x10];
            leftMax = PC[1];
            PC += 4;
            if ((&query->m_xHi)[command - 0x10] <= PC[-2])
            {
                if (min < leftMax)
                {
                    continue;
                }
                return;
            }
            const unsigned int rightOffset = PC[-1];
            PC += rightOffset;
            if (min >= leftMax)
            {
                continue;
            }
            queryAabbOnTree(query, PC - rightOffset);
            continue;
        }
        case 0x20: case 0x21: case 0x22:
        {
            const int split = PC[1];
            const int max = (&query->m_xHi)[command - 0x20];
            PC += 3;
            if (max <= split)
            {
                continue;
            }
            const unsigned int rightOffset = PC[-1];
            const int min = (&query->m_xLo)[command - 0x20];
            PC += rightOffset;
            if (min > split)
            {
                continue;
            }
            queryAabbOnTree(query, PC - rightOffset);
            continue;
        }
        case 0x23: case 0x24: case 0x25:
        {
            const int max = PC[1];
            const int rightBound = PC[2];
            const int min = (&query->m_xLo)[command - 0x23];
            const int leftOffset = (PC[3] << 8) + PC[4];
            const int boxMax = (&query->m_xHi)[command - 0x23];
            PC += 7;
            if (boxMax <= rightBound)
            {
                if (min >= max)
                {
                    return;
                }
                PC += leftOffset;
                continue;
            }
            const int rightOffset = (PC[-2] << 8) + PC[-1];
            PC += rightOffset;
            if (min >= max)
            {
                continue;
            }
            queryAabbOnTree(query, PC + (leftOffset - rightOffset));
            continue;
        }

        case 0x26: case 0x27: case 0x28:
            if ((&query->m_xHi)[command - 0x26] < PC[1] || (&query->m_xLo)[command - 0x26] >= PC[2])
            {
                return;
            }
            PC += 3;
            continue;
        case 0x29: case 0x2a: case 0x2b:
            if ((&m_xHi)[command - 0x29] < read24(PC + 1) || (&m_xLo)[command - 0x29] > read24(PC + 4))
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
            PC += read24(PC + 1) + 4;
            continue;

        case 1: case 2: case 3: case 4:
        {
            scaledQuery.m_offset_x = (PC[1] + query->m_offset_x) << command;
            scaledQuery.m_offset_y = (PC[2] + query->m_offset_y) << command;
            scaledQuery.m_shift = query->m_shift + command;
            scaledQuery.m_offset_z = (PC[3] + query->m_offset_z) << command;
            const int shift = 0x10 - scaledQuery.m_shift;
            scaledQuery.m_xLo = (m_xLo >> shift) - scaledQuery.m_offset_x;
            scaledQuery.m_yLo = (m_yLo >> shift) - scaledQuery.m_offset_y;
            scaledQuery.m_zLo = (m_zLo >> shift) - scaledQuery.m_offset_z;
            scaledQuery.m_xHi = (m_xHi >> shift) + 1 - scaledQuery.m_offset_x;
            scaledQuery.m_yHi = (m_yHi >> shift) + 1 - scaledQuery.m_offset_y;
            scaledQuery.m_zHi = (m_zHi >> shift) + 1 - scaledQuery.m_offset_z;
            scaledQuery.m_properties[0] = query->m_properties[0];
            scaledQuery.m_primitiveOffset = query->m_primitiveOffset;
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
            scaledQuery.m_properties[command - 0x60] = PC[1];
            PC += 2;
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
            hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buffer, ".\\collide\\mopp\\machine\\hkMoppAabbVirtualMachine.cpp", 0x173);
            continue;
        }
        case 0x50:
            id = PC[1];
            goto addHit;
        case 0x51:
            id = (PC[1] << 8) + PC[2];
            goto addHit;
        case 0x52:
            id = read24(PC + 1);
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
            addHit(query->m_primitiveOffset + id, query->m_properties);
            return;

        case 0:
            return;

        }
    }
}

// Name src: OR PDB; hkMoppBvTreeShape::queryObb caller (0x009143D0); ported from the parked b3/f944790.cpp. Bounds the oriented box by its.
// FUNCTION PC1.2.1 0x00944790 XB1.2.1 0x8286F748 PC1.2 0x0079CB10 PC1.1 0x00837720 PC1.0 0x00837620 XB1.0 ?.
// Bounds the oriented box by its world AABB, quantises it onto the MOPP grid and
// runs the shared AABB tree walk .
void hkMoppObbVirtualMachine::queryObb(const hkMoppCode* code, const hkTransform& transform, const hkVector4& extent, const float tolerance, hkArray<hkMoppPrimitiveInfo>* primitives_out)
{
	initQuery(primitives_out);
	m_code = code;
	hkVector4 ex; ex.setBroadcast(extent, 0); ex.mul4(transform.getColumn(0));
	hkVector4 ey; ey.setBroadcast(extent, 1); ey.mul4(transform.getColumn(1));
	hkVector4 ez; ez.setBroadcast(extent, 2); ez.mul4(transform.getColumn(2));
	ex.setAbs4(ex);
	ey.setAbs4(ey);
	ez.setAbs4(ez);
	hkVector4 tol; tol.setAll(tolerance);
	hkVector4 mx;
	mx.setAdd4(ex, ey);
	mx.add4(ez);
	mx.add4(tol);
	hkVector4 mn;
	mn.setNeg4(mx);
	mx.add4(transform.getTranslation());
	mn.add4(transform.getTranslation());
	m_xLo = toIntMin((mn(0) - m_code->m_info.m_offset(0)) * m_code->m_info.m_offset(3));
	m_xHi = toIntMax((mx(0) - m_code->m_info.m_offset(0)) * m_code->m_info.m_offset(3));
	m_yLo = toIntMin((mn(1) - m_code->m_info.m_offset(1)) * m_code->m_info.m_offset(3));
	m_yHi = toIntMax((mx(1) - m_code->m_info.m_offset(1)) * m_code->m_info.m_offset(3));
	m_zLo = toIntMin((mn(2) - m_code->m_info.m_offset(2)) * m_code->m_info.m_offset(3));
	m_zHi = toIntMax((mx(2) - m_code->m_info.m_offset(2)) * m_code->m_info.m_offset(3));
	HK_ALIGN16( hkMoppObbVirtualMachineQuery state );
	state.m_xLo = m_xLo >> 16;
	state.m_xHi = (m_xHi >> 16) + 1;
	state.m_yLo = m_yLo >> 16;
	state.m_yHi = (m_yHi >> 16) + 1;
	state.m_zLo = m_zLo >> 16;
	state.m_zHi = (m_zHi >> 16) + 1;
	state.m_offset_x = 0; state.m_offset_y = 0; state.m_offset_z = 0; state.m_primitiveOffset = 0; state.m_shift = 0; state.m_properties[0] = 0;
	queryAabbOnTree(&state, m_code->m_data.m_data);
}
