// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayRbTransforms.obj).
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkutilities/serialize/display/hkSerializedDisplayRbTransforms.h>

// FUNCTION PC1.2.1 0x00926CA0 XB1.2.1 ? PC1.2 0x0077EF90 PC1.1 0x00813820 PC1.0 0x00813780 XB1.0 ?.
hkSerializedDisplayRbTransforms::~hkSerializedDisplayRbTransforms()
{
    const int n = m_transforms.m_size;
    for (int i = 0; i < n; i++)
    {
        m_transforms.m_data[i].m_rb->removeReference();
    }
}
