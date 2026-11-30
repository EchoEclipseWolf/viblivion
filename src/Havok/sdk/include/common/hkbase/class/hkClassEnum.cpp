// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/class/hkclassenum.h).

#include <hkbase/class/hkClassEnum.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00953160 XB1.2.1 ? PC1.2 0x007AB4B0 PC1.1 0x00846150 PC1.0 0x00846040 XB1.0 ?.
hkResult hkClassEnum::getNameOfValue(int val, const char** name) const
{
    for (int i = 0; i < m_numItems; ++i)
    {
        if (m_items[i].getValue() == val)
        {
            *name = m_items[i].getName();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
