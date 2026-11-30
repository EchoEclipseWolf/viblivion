// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTriSampledHeightFieldBvTreeShape.h).
#ifndef BSHAVOK_BHKTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H
#define BSHAVOK_BHKTRISAMPLEDHEIGHTFIELDBVTREESHAPE_H

#include "BSHavok/bhkBvTreeShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkcollide/shape/sampledheightfield/hkSampledHeightFieldBaseCinfo.h>
#include <hkmath/linear/hkVector4.h>
#include "Types.h"

class NiPoint3;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

#include "BSHavok/hkBSHeightFieldShape.h"

// Construction info of the height field tree shape (0x40 bytes).
// Type location src: inferred.
// CLASS hkTriSampledHeightFieldBvTreeShapeCinfo. Name src: OR PDB
struct hkTriSampledHeightFieldBvTreeShapeCinfo : public hkBvTreeShapeCinfo, public hkBSHeightFieldShapeCinfo
{
};

// Type location src: OR PDB.
// CLASS bhkTriSampledHeightFieldBvTreeShape. Name src: EXE
class bhkTriSampledHeightFieldBvTreeShape : public bhkBvTreeShape
{
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00532D60 XB1.2.1 0x82287DD8 PC1.2 0x005329C0 PC1.1 0x005276D0 PC1.0 0x00527BC0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0BE0 XB1.2.1 0x827BD168 PC1.2 0x00709030 PC1.1 0x00758460 PC1.0 0x00758450 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B08E0 XB1.2.1 0x827BCD78 PC1.2 0x00708D30 PC1.1 0x00758150 PC1.0 0x00758150 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0630 XB1.2.1 0x827BCAE0 PC1.2 0x00708A80 PC1.1 0x00757EA0 PC1.0 0x00757ED0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0720 XB1.2.1 0x827BC9F0 PC1.2 0x00708B70 PC1.1 0x00757F80 PC1.0 0x00757FB0 XB1.0 ?.
    virtual void CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0B50 XB1.2.1 0x827BD080 PC1.2 0x00708FA0 PC1.1 0x007583E0 PC1.0 0x007583D0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // FUNCTION PC1.2.1 0x008B0560 XB1.2.1 0x827BC9A0 PC1.2 0x007089B0 PC1.1 0x00757DE0 PC1.0 0x00757E10 XB1.0 ?.
    virtual ~bhkTriSampledHeightFieldBvTreeShape();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkTriSampledHeightFieldBvTreeShape() { ++iCount; }
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00532CD0 XB1.2.1 ? PC1.2 0x00532930 PC1.1 0x00527650 PC1.0 0x00527B40 XB1.0 ?.
    explicit bhkTriSampledHeightFieldBvTreeShape(hkTriSampledHeightFieldBvTreeShapeCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B0750 XB1.2.1 0x827BCBA0 PC1.2 0x00708BA0 PC1.1 0x00757FE0 PC1.0 0x00757FE0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Fills a cinfo from the wrapped shape.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B05D0 XB1.2.1 0x827BCA38 PC1.2 0x00708A20 PC1.1 0x00757E40 PC1.0 0x00757E70 XB1.0 ?.
    void GetCinfo(hkTriSampledHeightFieldBvTreeShapeCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA7FA4 XB1.2.1 ? PC1.2 0x00B9C9A4 PC1.1 0x00B63494 PC1.0 0x00B49814 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
