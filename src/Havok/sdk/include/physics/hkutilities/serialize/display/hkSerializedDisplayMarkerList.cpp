// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkSerializedDisplayMarkerList.obj).
#include <hkutilities/serialize/display/hkSerializedDisplayMarkerList.h>

// FUNCTION PC1.2.1 0x00926D90 XB1.2.1 ? PC1.2 0x0077F080 PC1.1 0x00813910 PC1.0 0x00813870 XB1.0 ?.
hkSerializedDisplayMarkerList::~hkSerializedDisplayMarkerList()
{
    for (int i = 0; i < m_markers.m_size; i++)
    {
        m_markers.m_data[i]->removeReference();
    }
}
