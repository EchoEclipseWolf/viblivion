// File src: SpeedTreeRT (source/SourceCode/BranchGeometry.h).
//         Name: BranchGeometry.h
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2003 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#pragma once
#include "Debug.h"
#include "LibVector_Source/IdvVector.h"
#include "WindEngine.h"
typedef unsigned char byte;

///////////////////////////////////////////////////////////////////////  
//  class CBranchGeometry declaration
//
//  This class is used as a geometry abstraction mechanism.  The branches are
//  computed in the CIdvBranch and CTreeEngine classes, but the geometry
//  is stored and accessed with CBranchGeometry.  It contains the code
//  necessary for formatting the branch data for use within different rendering
//  APIs and/or coordinate systems.

// Type location src: inferred.
// CLASS CBranchGeometry. Name src: SpeedTreeRT 1.6.0
class CBranchGeometry
{
public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CBranchGeometry(CWindEngine* pWindEngine, bool bRetainTexCoords = false);
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~CBranchGeometry( );

        ///////////////////////////////////////////////////////////////////////  
        //  Setting the geometry

        // general
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableManualLighting(bool bFlag)                    { m_bManualLighting = bFlag; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableVertexWeighting(bool bFlag)                   { m_bVertexWeighting = bFlag; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    CombineStrips(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    ComputeExtents(CRegion& cExtents) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    IsVertexWeightingEnabled(void) const                { return m_bVertexWeighting; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetNumLodLevels(unsigned short nLevels);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Transform(const CTransform& cTransform);

        // indexing 
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetNumStrips(unsigned short nLodLevel, unsigned short nNumStrips);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddStrip(unsigned short nLodLevel, unsigned short* pStrip, unsigned short nStripLength, unsigned int nTriangleCount);

        // vertex 
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetNumVertices(unsigned short nNumVertexes);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddVertexColor(const float* pColor);                            // 4 floats: (r, g, b, a)
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddVertexCoord(const float* pCoord);                            // 3 floats: (x, y, z)
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddVertexNormal(const float* pNormal);                          // 3 floats: (nx, ny, nz)
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddVertexTexCoord(const float* pTexCoord, short sIndex = -1);   // 2 floats: (s, t)
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AddVertexWind(float fWeight, unsigned char chGroup);

        // setting & retrieving
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AdvanceStripCounter(void)                           { m_nStripCounter++; st_assert(m_pNumStrips); st_assert(m_nStripCounter <= m_pNumStrips[m_nVertexCounterLodLevel]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetStripCounter(void)                               { return m_nStripCounter; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    ResetStripCounter(unsigned short nLodLevel);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetVertexCounter(unsigned short nCounter)           { m_nVertexCounter = nCounter; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetNumLodLevels( )                                  { return m_nNumLodLevels; }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AdvanceVertexCounter(void)                          { m_nVertexCounter++; st_assert(m_nVertexCounter <= m_nNumVertices); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetVertexCounter(void)                              { return m_nVertexCounter; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    ResetVertexCounter(void)                            { m_nVertexCounter = 0; }

        ///////////////////////////////////////////////////////////////////////  
        //  Retrieving the geometry

        // indexing
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetNumStrips(unsigned short nLodLevel) const                            { st_assert(nLodLevel < m_nNumLodLevels); st_assert(m_pNumStrips); return m_pNumStrips[nLodLevel]; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short*         GetStrip(unsigned short nLodLevel, unsigned short& nStripLength) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short*         GetStripLengthsPointer(unsigned short nLodLevel) const                  { st_assert(nLodLevel < m_nNumLodLevels); st_assert(m_pStripLengths); return m_pStripLengths[nLodLevel]; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short**        GetStripsPointer(unsigned short nLodLevel) const                        { st_assert(nLodLevel < m_nNumLodLevels); st_assert(m_pStrips); return m_pStrips[nLodLevel]; }
#if defined SPEEDTREE_DATA_FORMAT_DIRECTX || defined SPEEDTREE_DATA_FORMAT_NETIMMERSE
        unsigned short*         GetContinuousStrip(unsigned short nLodLevel, unsigned int& nTotalTriangleCount);
#endif

        // vertex
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int            GetTriangleCount(unsigned short nLodLevel) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexCoord(unsigned int nVertexIndex) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetVertexCount(void) const                          { return m_nNumVertices; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetVertexSize(void) const                           { return m_nVertexSize; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned char*          GetVertexTexIndices(void) const                     { return m_pTexIndices; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexTexCoord(unsigned int nVertexIndex) const;

        // tables
#ifdef SPEEDTREE_DATA_IS_INTERLEAVED
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        byte*                   GetVertexTable(void) const                          { return m_pInterleavedVertexes; }
#else
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexColorTable(void) const                     { return m_pColors; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexCoordTable(void) const                     { return m_pCoords; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexNormalTable(void) const                    { return m_pNormals; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexTexCoordTable(void) const                  { return m_pTexCoords; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetVertexWindWeights(void) const                    { return m_pWeights; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned char*          GetVertexWindGroups(void) const                     { return m_pWindGroups; }
#endif
        
        ///////////////////////////////////////////////////////////////////////  
        //  Misc

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    ComputeWindEffect(unsigned short nLodLevel);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    DeleteLodStrip(unsigned short nLodLevel);

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Invalidate(void)                                    { m_bValid = false; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    IsValid(void) const                                 { return m_bValid; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Validate(void)                                      { m_bValid = true; }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    ChangeTexCoord(unsigned char chChangedMapIndex, float* pNewTexCoords);

private:
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned long           ColorFloatsToLong(const float* pColor) const        { return (int(pColor[0] * 255.0f) << 0) + (int(pColor[1] * 255.0f) << 8) + (int(pColor[2] * 255.0f) << 16) + 0xff000000; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    DeleteAll(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    DeleteIndexData(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float*                  GetOrigVertexCoord(unsigned int nVertexIndex) const;

        // general
        bool                    m_bRetainTexCoords;     // used for remapping frond texture coordinates. Name src: SpeedTreeRT 1.6.0
        CWindEngine*            m_pWindEngine;          // pointer used to modify branch geometry when WIND_CPU is used. Name src: SpeedTreeRT 1.6.0
        bool                    m_bVertexWeighting;     // flag for vertex weight mode. Name src: SpeedTreeRT 1.6.0
        bool                    m_bManualLighting;      // flag for manual lighting mode. Name src: SpeedTreeRT 1.6.0
        bool*                   m_pVertexWindComputed;  // for WIND_CPU - one entry per branch vertex to avoid redundant computations. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexSize;          // size of vertex in bytes. Name src: SpeedTreeRT 1.6.0
        bool                    m_bValid;               // is geometry valid for current frame. Name src: SpeedTreeRT 1.6.0

        // geometry
        unsigned short          m_nNumLodLevels;        // number of discrete branch LODs. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nNumVertices;         // total number of vertices, shared by all LODs. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexCounter;       // current vertex - where values are stored when AddVertex*() functions are invoked. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexCounterLodLevel; // which LOD level the m_nVertexCount is referencing. Name src: SpeedTreeRT 1.6.0
        unsigned short*         m_pNumStrips;           // number of strips, one entry for each separate LOD. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nStripCounter;        // current strip - where strips are stored when AddStrip() is invoked. Name src: SpeedTreeRT 1.6.0
        unsigned short**        m_pStripLengths;        // each LOD has numerous strips, lengths for all LODs are stored here. Name src: SpeedTreeRT 1.6.0
        unsigned short***       m_pStrips;              // actual strips for all LODs. Name src: SpeedTreeRT 1.6.0
        float*                  m_pOrigCoords;          // used as basis for wind. Name src: SpeedTreeRT 1.6.0
        float*                  m_pOrigTexCoords;       // 2 times num vertices. Name src: SpeedTreeRT 1.6.0
        unsigned char*          m_pTexIndices;          // num vertices. Name src: SpeedTreeRT 1.6.0

        unsigned int*           m_pTriangleCounts;  // Name src: SpeedTreeRT 1.6.0

#ifdef SPEEDTREE_DATA_IS_INTERLEAVED
        byte*                   m_pInterleavedVertexes; // interleaved branch data used for OpenGL and DirectX. Name src: SpeedTreeRT 1.6.0
#else
        float*                  m_pColors;              // colors, three values per vertex (r, g, b). Name src: SpeedTreeRT 1.6.0
        float*                  m_pCoords;              // coordinates, three values per vertex (x, y, z). Name src: SpeedTreeRT 1.6.0
        float*                  m_pNormals;             // normals, three values per vertex (nx, ny, nz). Name src: SpeedTreeRT 1.6.0
        float*                  m_pTexCoords;           // textures, two values per vertex (s, t). Name src: SpeedTreeRT 1.6.0
#endif
        float*                  m_pWeights;             // wind weights, one value per vertex. Name src: SpeedTreeRT 1.6.0
        byte*                   m_pWindGroups;          // wind groups, one value per group. Name src: SpeedTreeRT 1.6.0
};
