// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h).
#ifndef GAMEBRYO_NITRISHAPEDATA_H
#define GAMEBRYO_NITRISHAPEDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiTriShapeData. Name src: EXE
class NiTriShapeData : public NiTriBasedGeomData
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16* GetTriList() { return m_pusTriList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const UInt16* GetTriList() const { return m_pusTriList; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTriListLength() const { return m_uiTriListLength; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FD30 XB1.2.1 0x82615C10 PC1.2 0x008EB6B0 PC1.1 0x0073D7D0 PC1.0 0x0073D980 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: FNV PDB.
    // CLASS SharedNormalArray. Name src: OR PDB
    class SharedNormalArray
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0071FAB0 XB1.2.1 ? PC1.2 0x008EB430 PC1.1 0x0073D590 PC1.0 0x0073D740 XB1.0 ?.
        SharedNormalArray();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetArray(UInt16 usNumSharedNormals, UInt16* pusSharedNormalIndexArray)
        {
            if (usNumSharedNormals && pusSharedNormalIndexArray)
            {
                m_usNumSharedNormals = usNumSharedNormals;
                m_pusSharedNormalIndexArray = pusSharedNormalIndexArray;
            }
            else
            {
                m_usNumSharedNormals = 0;
                m_pusSharedNormalIndexArray = 0;
            }
        }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt16 GetCount() { return m_usNumSharedNormals; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt16* GetArray() { return m_pusSharedNormalIndexArray; }
    private:
        UInt16 m_usNumSharedNormals;  // Name src: Gamebryo 1.2.2.6
        UInt16* m_pusSharedNormalIndexArray;  // Name src: Gamebryo 1.2.2.6
    };

    // Memory arena for SharedNormalArray index runs.
    // Type location src: FNV PDB.
    // CLASS SNAMemBlock. Name src: OR PDB
    class SNAMemBlock
    {
    public:
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x0071FAC0 XB1.2.1 0x82615D40 PC1.2 0x008EB440 PC1.1 - PC1.0 - XB1.0 ?.
        SNAMemBlock(UInt32 uiSize);
        // Inlined into the scalar deleting destructor (0x71FB00), which `delete m_pkNext` calls directly.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~SNAMemBlock()
        {
            delete[] m_pusBlock;
            delete m_pkNext;
        }

        UInt16* m_pusBlock;                 // 00. Name src: Gamebryo 1.2.2.6
        UInt16* m_pusFreeBlock;               // 04. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiBlockSize;                // 08. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiFreeBlockSize;               // 0C. Name src: Gamebryo 1.2.2.6
        SNAMemBlock* m_pkNext;    // 10. Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071FBA0 XB1.2.1 0x82615D30 PC1.2 0x008EB520 PC1.1 0x0073D640 PC1.0 0x0073D7F0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FEC0 XB1.2.1 0x82615EC8 PC1.2 0x008EB820 PC1.1 0x0073D8B0 PC1.0 0x0073DA60 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0071FDC0 XB1.2.1 ? PC1.2 F0x008EB740 PC1.1 F0x00731780 PC1.0 F0x007AD480 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0071FDD0 XB1.2.1 ? PC1.2 F0x008EB750 PC1.1 F0x00731790 PC1.0 F0x007AD490 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007201B0 XB1.2.1 0x826161C0 PC1.2 0x008EBB10 PC1.1 0x0073DB90 PC1.0 0x0073DD40 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720300 XB1.2.1 0x82616338 PC1.2 0x008EBC60 PC1.1 0x0073DCD0 PC1.0 0x0073DE80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FBB0 XB1.2.1 0x82615AF0 PC1.2 0x008EB530 PC1.1 0x0073D650 PC1.0 0x0073D800 XB1.0 ?.
    NiTriShapeData();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0071FB40 XB1.2.1 0x82615A80 PC1.2 0x008EB4C0 PC1.1 0x0073D5E0 PC1.0 0x0073D790 XB1.0 ?.
    NiTriShapeData(UInt16 vertices, NiPoint3* vertex, NiPoint3* normal,
        NiColorA* color, NiPoint2* texture, UInt16 textureSets,
        DataFlags nbtMethod, UInt16 triangles, UInt16* triList);
    // Locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071FBE0 XB1.2.1 0x82615DB0 PC1.2 0x008EB560 PC1.1 0x0073D680 PC1.0 0x0073D830 XB1.0 ?.
    virtual ~NiTriShapeData();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00738110 XB1.2.1 0x82632328 PC1.2 0x00907B00 PC1.1 0x007BB920 PC1.0 0x007BB880 XB1.0 ?.
    virtual void CalculateNormals();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FCC0 XB1.2.1 0x82615B98 PC1.2 0x008EB640 PC1.1 0x0073D760 PC1.0 0x0073D910 XB1.0 ?.
    virtual void GetTriangleIndices(UInt16 i, UInt16& i0,
        UInt16& i1, UInt16& i2) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FD00 XB1.2.1 0x82615BE0 PC1.2 0x008EB680 PC1.1 0x0073D7A0 PC1.0 0x0073D950 XB1.0 ?.
    virtual void GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
        const UInt16*& pusTriList, UInt32& uiStripLengthSum) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0071FDE0 XB1.2.1 0x82615C90 PC1.2 0x008EB760 PC1.1 0x0073D850 PC1.0 0x0073DA00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0071FC80 XB1.2.1 0x82615B48 PC1.2 0x008EB600 PC1.1 0x0073D720 PC1.0 0x0073D8D0 XB1.0 ?.
    void Replace(UInt16 usTriangles, UInt16* pusTriList);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const UInt16* GetTriangleList() const { return m_pusTriList; }

protected:
    UInt32 m_uiTriListLength;            // 44. Name src: Gamebryo 1.2.2.6
    UInt16* m_pusTriList;                // 48. Name src: Gamebryo 1.2.2.6
    SharedNormalArray* m_pkSharedNormals; // 4C. Name src: Gamebryo 1.2.2.6
    UInt16 m_usSharedNormalsArraySize;        // 50. Name src: Gamebryo 1.2.2.6
    SNAMemBlock* m_pkSNAMemoryBlocks; // 54. Name src: Gamebryo 1.2.2.6
};

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FAB0 XB1.2.1 ? PC1.2 0x008EB430 PC1.1 0x0073D590 PC1.0 0x0073D740 XB1.0 ?.
inline NiTriShapeData::SharedNormalArray::SharedNormalArray()
{
    m_usNumSharedNormals = 0;
    m_pusSharedNormalIndexArray = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FAC0 XB1.2.1 0x82615D40 PC1.2 0x008EB440 PC1.1 - PC1.0 - XB1.0 ?.
inline NiTriShapeData::SNAMemBlock::SNAMemBlock(UInt32 uiSize)
{
    m_pusBlock = new unsigned short[uiSize];
    m_pusFreeBlock = m_pusBlock;
    m_uiBlockSize = uiSize;
    m_uiFreeBlockSize = uiSize;
    m_pkNext = 0;
}

#endif
