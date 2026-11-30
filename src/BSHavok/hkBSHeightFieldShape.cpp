// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkBSHeightFieldShape.cpp).
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/hkBSHeightFieldShape.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <hkmath/basetypes/hkSphere.h>
#include <hkmath/linear/hkVector4Util.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0C30 XB1.2.1 ? PC1.2 0x00709080 PC1.1 0x007584B0 PC1.0 0x007584A0 XB1.0 ?.
float hkBSHeightFieldShape::getHeightAt(int aX, int aZ) const
{
    int iRow = (int)((m_zRes - 1.0f) - aZ);
    return pData[iRow * m_xRes + aX].z;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B0C60 XB1.2.1 ? PC1.2 0x007090B0 PC1.1 0x007584E0 PC1.0 0x007584D0 XB1.0 ?.
void hkBSHeightFieldShapeCinfo::CalcMinMax()
{
    if (!pData)
        return;
    NiPoint3* pd = pData;
    float fminH = FLT_MAX;
    float fmaxH = -FLT_MAX;
    for (int x = 0; x < m_xRes; x++)
    {
        for (int z = 0; z < m_zRes; z++)
        {
            float fHeight = pd->z;
            if (fHeight < fminH)
                fminH = fHeight;
            if (fHeight > fmaxH)
                fmaxH = fHeight;
            pd++;
        }
    }
    m_maxHeight = fmaxH;
    m_minHeight = fminH;
}
