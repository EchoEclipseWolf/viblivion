// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.inl).
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class IMPL>
HK_FORCE_INLINE void HK_CALL hkSampledHeightFieldShape_collideSpheres(const IMPL& shape, const hkHeightFieldShape::CollideSpheresInput& input, hkVector4* outputArray)
{
    const hkSphere* spheres = input.m_spheres;
    hkVector4* output = outputArray;

    hkVector4 defNormal;
    defNormal.set(0, 1, 0, HK_REAL_MAX);

    for (int i = input.m_numSpheres - 1; i >= 0; output++, spheres++, i--)
    {
        output[0] = defNormal;

        hkVector4 pos; pos.setMul4(spheres->getPositionAndRadius(), shape.m_floatToIntScale);

        hkIntUnion64 out;
        hkVector4Util::convertToUint16(spheres->getPositionAndRadius(), shape.m_floatToIntOffsetFloorCorrected, shape.m_floatToIntScale, out);
        hkInt32 x = out.u16[0];
        hkInt32 z = out.u16[2];

        if ((x >= (shape.m_xRes - 1)) || (z >= (shape.m_zRes - 1)))
        {
            continue;
        }

        hkReal subX = pos(0) - hkReal(x);
        hkReal subZ = pos(2) - hkReal(z);

        hkReal height;
        if (shape.IMPL::getTriangleFlip())
        {
            hkReal h00 = shape.IMPL::getHeightAt(x + 0, z);
            hkReal h11 = shape.IMPL::getHeightAt(x + 1, z + 1);
            if (subX > subZ)
            {
                hkReal h10 = shape.IMPL::getHeightAt(x + 1, z);

                hkReal dx = h10 - h00;
                hkReal dz = h11 - h10;

                height = h00 + subZ * dz + subX * dx;

                output[0](0) = -dx;
                output[0](2) = -dz;
            }
            else
            {
                hkReal h01 = shape.IMPL::getHeightAt(x, z + 1);

                hkReal dx = h11 - h01;
                hkReal dz = h01 - h00;

                height = h00 + subZ * dz + subX * dx;

                output[0](0) = -dx;
                output[0](2) = -dz;
            }
        }
        else
        {
            hkReal h10 = shape.IMPL::getHeightAt(x + 1, z);
            hkReal h01 = shape.IMPL::getHeightAt(x, z + 1);
            if (subX + subZ > 1.0f)
            {
                hkReal h11 = shape.IMPL::getHeightAt(x + 1, z + 1);

                hkReal dx = h11 - h01;
                hkReal dz = h11 - h10;

                height = h10 + subZ * dz + (subX - 1.0f) * dx;

                output[0](0) = -dx;
                output[0](2) = -dz;
            }
            else
            {
                hkReal h00 = shape.IMPL::getHeightAt(x + 0, z);

                hkReal dx = h10 - h00;
                hkReal dz = h01 - h00;

                height = h00 + subZ * dz + subX * dx;

                output[0](0) = -dx;
                output[0](2) = -dz;
            }
        }

        output->mul4(shape.m_floatToIntScale);
        output->normalize3();

        output[0](3) = (pos(1) - height) * shape.m_intToFloatScale(1) - spheres->getPositionAndRadius()(3);
    }
}
