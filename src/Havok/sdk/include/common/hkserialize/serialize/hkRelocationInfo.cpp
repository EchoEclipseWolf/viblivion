// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkserialize/hkRelocationInfo.obj).

#include <hkbase/class/hkClass.h>
#include <hkserialize/serialize/hkRelocationInfo.h>

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0090D920 XB1.2.1 0x8282FEC8 PC1.2 0x00765BA0 PC1.1 0x007FF850 PC1.0 0x007FF6C0 XB1.0 ?.
void hkRelocationInfo::addLocal(int fromOffset, int toOffset)
{
    m_local.pushBack(Local(fromOffset, toOffset));
}

struct hkRelocationInfo::StringPool
{
    virtual ~StringPool();
};
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00941400 XB1.2.1 0x8286B678 PC1.2 0x00799770 PC1.1 0x00834360 PC1.0 0x008342A0 XB1.0 ?.
hkRelocationInfo::~hkRelocationInfo()
{
    delete m_pool;
}
