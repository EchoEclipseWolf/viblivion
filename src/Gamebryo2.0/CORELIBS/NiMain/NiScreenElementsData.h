// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h).
#ifndef GAMEBRYO_NISCREENELEMENTSDATA_H
#define GAMEBRYO_NISCREENELEMENTSDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"

class NiStream;

class NiObject;

// Type location src: OR PDB.
// CLASS NiScreenElementsData. Name src: EXE
class NiScreenElementsData : public NiTriShapeData
{
public:
    // Type location src: inferred.
    // CLASS Polygon. Name src: Gamebryo 2.3.0.1
    struct Polygon
    {
        UInt16 m_usNumVertices;  // Name src: Gamebryo 2.3.0.1
        UInt16 m_usVOffset;  // Name src: Gamebryo 2.3.0.1
        UInt16 m_usNumTriangles;  // Name src: Gamebryo 2.3.0.1
        UInt16 m_usIOffset;  // Name src: Gamebryo 2.3.0.1
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00702960 XB1.2.1 0x825F9148 PC1.2 0x008CE010 PC1.1 0x006F85E0 PC1.0 0x006F87A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00703500 XB1.2.1 0x825F9CA8 PC1.2 0x008CEBA0 PC1.1 0x006F9060 PC1.0 0x006F9250 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00703070 XB1.2.1 0x82636F38 PC1.2 0x008F6640 PC1.1 0x007E23C0 PC1.0 0x007628E0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x0072AC70 XB1.2.1 0x826213A8 PC1.2 0x008F6650 PC1.1 0x007E23D0 PC1.0 0x007628F0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00703670 XB1.2.1 0x825F9E40 PC1.2 0x008CED10 PC1.1 0x006F91A0 PC1.0 0x006F9390 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00703080 XB1.2.1 0x825F9000 PC1.2 0x008CE720 PC1.1 0x006F8D50 PC1.0 0x006F8F10 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007037B0 XB1.2.1 0x825F9FB8 PC1.2 0x008CEE50 PC1.1 0x006F92D0 PC1.0 0x006F94C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00703230 XB1.2.1 0x825F99C0 PC1.2 0x008CE8D0 PC1.1 0x006F8DF0 PC1.0 0x006F8FB0 XB1.0 ?.
    NiScreenElementsData(bool bWantNormals, bool bWantColors,
        UInt16 usNumTextureSets, int iMaxPQuantity = 1, int iPGrowBy = 1,
        int iMaxVQuantity = 4, int iVGrowBy = 1, int iMaxTQuantity = 6,
        int iTGrowBy = 1);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiScreenElementsData();
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00702EC0 XB1.2.1 0x825F9758 PC1.2 0x008CE570 PC1.1 0x006F8BB0 PC1.0 0x006F8D70 XB1.0 ?.
    bool SetRectangle(int iPolygon, float fLeft, float fTop, float fWidth, float fHeight);
    // Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-MarkAsChanged(TEXTURE_MASK);).
    // FUNCTION PC1.2.1 0x00702FC0 XB1.2.1 0x825F98B0 PC1.2 0x008CE670 PC1.1 0x006F8CA0 PC1.0 0x006F8E60 XB1.0 ?.
    bool SetTextures(int iPolygon, UInt16 usSet, float fLeft, float fTop, float fRight, float fBottom);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00703050 XB1.2.1 0x825F8FD8 PC1.2 0x008CE700 PC1.1 0x006F8D30 PC1.0 0x006F8EF0 XB1.0 ?.
    void UpdateBound();
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00702970 XB1.2.1 0x825F91C8 PC1.2 0x008CE020 PC1.1 0x006F8620 PC1.0 0x006F87E0 XB1.0 ?.
    int Insert(UInt16 usNumVertices, UInt16 usNumTriangles, const UInt16* ausTriList);
private:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Polygon& GetPolygon(int iPolygon) { return m_akPolygon[m_ausPIndexer[iPolygon]]; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Polygon& GetPolygon(int iPolygon) const { return m_akPolygon[m_ausPIndexer[iPolygon]]; }
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsValid(int polygon) const
    {
        return 0 <= polygon && polygon < (int)m_usMaxPQuantity &&
            m_ausPIndexer[polygon] != 0xFFFF;
    }

private:
    Polygon* m_akPolygon;                // 58. Name src: Gamebryo 2.3.0.1
    UInt16* m_ausPIndexer;               // 5C. Name src: Gamebryo 2.3.0.1
    UInt16 m_usMaxPQuantity;             // 60. Name src: Gamebryo 2.3.0.1
    UInt16 m_usPGrowBy;                  // 62. Name src: Gamebryo 2.3.0.1
    UInt16 m_usPQuantity;                // 64. Name src: Gamebryo 2.3.0.1
    UInt16 m_usMaxVQuantity;             // 66. Name src: Gamebryo 2.3.0.1
    UInt16 m_usVGrowBy;                  // 68. Name src: Gamebryo 2.3.0.1
    UInt16 m_usMaxIQuantity;             // 6A. Name src: Gamebryo 2.3.0.1
    UInt16 m_usIGrowBy;                  // 6C. Name src: Gamebryo 2.3.0.1
    bool m_bBoundNeedsUpdate;            // 6E. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetMaxPQuantity() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPGrowBy(int iPGrowBy);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetPGrowBy() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetMaxVQuantity() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetVGrowBy(int iVGrowBy);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetVGrowBy() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetMaxTQuantity() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTGrowBy(int iTGrowBy);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetTGrowBy() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetNumPolygons() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool BoundNeedsUpdate() const;
private:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void CalculateNormals()
    {
    }
};

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetMaxPQuantity() const
{
    return (int)m_usMaxPQuantity;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElementsData::SetPGrowBy(int iPGrowBy)
{
    m_usPGrowBy = (unsigned short)(iPGrowBy > 0 ? iPGrowBy : 1);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetPGrowBy() const
{
    return (int)m_usPGrowBy;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetMaxVQuantity() const
{
    return (int)m_usMaxVQuantity;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElementsData::SetVGrowBy(int iVGrowBy)
{
    m_usVGrowBy = (unsigned short)(iVGrowBy > 0 ? iVGrowBy : 1);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetVGrowBy() const
{
    return (int)m_usVGrowBy;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetMaxTQuantity() const
{
    return (int)m_usMaxIQuantity/3;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenElementsData::SetTGrowBy(int iTGrowBy)
{
    m_usIGrowBy = (unsigned short)(iTGrowBy > 0 ? 3 * iTGrowBy : 3);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetTGrowBy() const
{
    return (int)m_usIGrowBy/3;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiScreenElementsData::GetNumPolygons() const
{
    return (int)m_usPQuantity;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiScreenElementsData::BoundNeedsUpdate() const
{
    return m_bBoundNeedsUpdate;
}

#endif
