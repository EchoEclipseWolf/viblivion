// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkBSHeightFieldShape.h).
#ifndef BSHAVOK_HKBSHEIGHTFIELDSHAPE_H
#define BSHAVOK_HKBSHEIGHTFIELDSHAPE_H

#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldBaseCinfo.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.h>
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldShape.inl>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkmath/linear/hkVector4.h>

// Bethesda's height field data: the Havok cinfo plus the sample pointer (0x30 bytes).
// Type location src: OR PDB.
// CLASS hkBSHeightFieldShapeCinfo. Name src: OR PDB
class hkBSHeightFieldShapeCinfo : public hkSampledHeightFieldBaseCinfo
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBSHeightFieldShapeCinfo() { pData = 0; }

    // Sets m_minHeight/m_maxHeight from the heights (z) of the sample grid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0C60 XB1.2.1 ? PC1.2 0x007090B0 PC1.1 0x007584E0 PC1.0 0x007584D0 XB1.0 ?.
    void CalcMinMax();

    NiPoint3* pData;                    // 20. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS hkBSHeightFieldShape. Name src: EXE
class hkBSHeightFieldShape : public hkSampledHeightFieldShape
{
	friend class bhkTriSampledHeightFieldBvTreeShape;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B0550 XB1.2.1 ? PC1.2 F0x00709AD0 PC1.1 F0x00757DD0 PC1.0 F0x00757E00 XB1.0 ?.
    virtual hkBool getTriangleFlip() const { return false; }
    // getType etc. are inherited from hkSampledHeightFieldShape (Bethesda adds no overrides recovered so far).
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkBSHeightFieldShape(const hkBSHeightFieldShapeCinfo& arInfo) : hkSampledHeightFieldShape(arInfo) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B08F0 XB1.2.1 0x827BCE38 PC1.2 0x00708D40 PC1.1 0x00758170 PC1.0 0x00758160 XB1.0 ?.
    virtual void collideSpheres(const hkHeightFieldShape::CollideSpheresInput& arInput, hkVector4* apOutputArray) const
    {
        hkSampledHeightFieldShape_collideSpheres(*this, arInput, apOutputArray);
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0C30 XB1.2.1 ? PC1.2 0x00709080 PC1.1 0x007584B0 PC1.0 0x007584A0 XB1.0 ?.
    virtual float getHeightAt(int aiX, int aiZ) const;

protected:
    NiPoint3* pData;  // 60. Name src: OR PDB
public:
	NiPoint3* QData();
};

#endif
