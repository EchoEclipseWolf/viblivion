// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/IndexedGeometry.h).
///////////////////////////////////////////////////////////////////////  
//         Name: IndexedGeometry.h
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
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
#include "SDK/FaceGen/matrixVT.hpp"
#include "SpeedTreeRT.h"
#include <vector>
#pragma warning (push,3)
#pragma warning (pop)
#pragma warning (disable : 4786)
typedef unsigned char byte;

///////////////////////////////////////////////////////////////////////  
//  class CIndexedGeometry declaration
//
//  This class is used as a geometry abstraction mechanism.  The branches are
//  computed in the CIdvBranch and CTreeEngine classes, but the geometry
//  is stored and accessed with CIndexedGeometry.  It contains the code
//  necessary for formatting the branch data for use within different rendering
//  APIs and/or coordinate systems.

// Type location src: OR PDB.
// CLASS CIndexedGeometry. Name src: SpeedTreeRT 1.6.0
class CIndexedGeometry
{
    public:
        // Oblivion build: frees the color table.
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 0x8269C590 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        void                    FreeVertexColors(void) { m_vColors.clear( ); }
        // Oblivion build: drops the second texture layer coordinates.
        // Name src: inferred.
        // FUNCTION PC1.2.1 - XB1.2.1 0x8269C6A0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        void                    FreeVertexTexCoords1(void) { m_vTexCoords1.clear( ); }
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00795FB0 XB1.2.1 ? PC1.2 0x00937B70 PC1.1 0x00946230 PC1.0 0x00945FC0 XB1.0 ?.
        CIndexedGeometry(CWindEngine* pWindEngine, bool bRetainTexCoords = false);
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00797270 XB1.2.1 0x826AE088 PC1.2 0x00938E80 PC1.1 0x00946790 PC1.0 0x00946520 XB1.0 ?.
        ~CIndexedGeometry( );

        ///////////////////////////////////////////////////////////////////////  
        //  Setting the geometry

        // general
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableManualLighting(bool bFlag)                    { m_bManualLighting = bFlag; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableVertexWeighting(bool bFlag)                   { m_bVertexWeighting = bFlag; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+std::; +,FaceGenAlloc<unsigned short>; +,FaceGenAlloc<int>).
        // FUNCTION PC1.2.1 0x007977D0 XB1.2.1 0x826AE650 PC1.2 0x009393E0 PC1.1 0x00947270 PC1.0 0x00947000 XB1.0 ?.
        void                    CombineStrips(bool bToggleFaceOrdering = false);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007947A0 XB1.2.1 0x826AA530 PC1.2 0x00935FC0 PC1.1 0x009444C0 PC1.0 0x009441F0 XB1.0 ?.
        void                    ComputeExtents(CRegion& cExtents) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    IsVertexWeightingEnabled(void) const                { return m_bVertexWeighting; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798090 XB1.2.1 0x826AEF68 PC1.2 0x00939CA0 PC1.1 0x009477B0 PC1.0 0x00947540 XB1.0 ?.
        void                    SetNumLodLevels(unsigned short nLevels);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetWindMethod(CSpeedTreeRT::EWindMethod eMethod)    { m_eWindMethod = eMethod; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x007948C0 XB1.2.1 0x826AA600 PC1.2 0x009360E0 PC1.1 0x00944590 PC1.0 0x009442C0 XB1.0 ?.
        void                    Transform(const CTransform& cTransform);

        // indexing 
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796100 XB1.2.1 0x826AC900 PC1.2 0x00937CC0 PC1.1 0x00945CF0 PC1.0 0x00945A40 XB1.0 ?.
        void                    AddStrip(unsigned short nLodLevel, unsigned short* pStrip, unsigned short nStripLength);

        // vertex 
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796230 XB1.2.1 ? PC1.2 0x00937DF0 PC1.1 0x00945D70 PC1.0 0x00945AC0 XB1.0 ?.
        void                    AddVertexColor(const float* pColor);                             // 4 floats: (r, g, b, a)
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796260 XB1.2.1 0x826ACB78 PC1.2 0x00937E20 PC1.1 0x00945DD0 PC1.0 0x00945B20 XB1.0 ?.
        void                    AddVertexCoord(const float* pCoord);                             // 3 floats: (x, y, z)
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007962F0 XB1.2.1 0x826ACC30 PC1.2 0x00937EB0 PC1.1 0x00945E60 PC1.0 0x00945BB0 XB1.0 ?.
        void                    AddVertexNormal(const float* pNormal);                           // 3 floats: (nx, ny, nz)
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796320 XB1.2.1 0x826ACC88 PC1.2 0x00937EE0 PC1.1 0x00945E90 PC1.0 0x00945BE0 XB1.0 ?.
        void                    AddVertexTexCoord0(const float* pTexCoord, short sIndex = -1);   // 2 floats: (s, t)
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007964F0 XB1.2.1 0x826ACEB0 PC1.2 0x009380B0 PC1.1 0x00945FB0 PC1.0 0x00945D00 XB1.0 ?.
        void                    AddVertexTexCoord1(const float* pTexCoord);                      // 2 floats: (s, t)
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796540 XB1.2.1 0x826ACF20 PC1.2 0x00938100 PC1.1 0x00946000 PC1.0 0x00945D50 XB1.0 ?.
        void                    AddVertexWind(float fWindWeight, unsigned char chWindMatrixIndex);

        // bump mapping
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796590 XB1.2.1 0x826ACF98 PC1.2 0x00938150 PC1.1 0x00946050 PC1.0 0x00945DA0 XB1.0 ?.
        void                    AddVertexTangent(const float* pTangent);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007965E0 XB1.2.1 0x826AD000 PC1.2 0x009381A0 PC1.1 0x009460A0 PC1.0 0x00945DF0 XB1.0 ?.
        void                    AddVertexBinormal(const float* pBinormal);

        // setting & retrieving
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AdvanceStripCounter(void)                           { m_nStripCounter++; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetTrunkDimensions(float fDiameter, float fFirstBranchHeight) { m_fTrunkWidth = fDiameter; m_fTrunkLength = fFirstBranchHeight; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetStripCounter(void)                               { return m_nStripCounter; }
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00794A90 XB1.2.1 0x826AA800 PC1.2 0x009362B0 PC1.1 0x00944140 PC1.0 0x00943EA0 XB1.0 ?.
        void                    ResetStripCounter(unsigned short nLodLevel);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetVertexCounter(unsigned short nCounter)           { m_nVertexCounter = nCounter; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetNumLodLevels( )                                  { return m_nNumLodLevels; }

        // PUT SANITY CHECKS HERE TO MAKE SURE THE VECTORS ARE ADVANCING IN SYNC
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    AdvanceVertexCounter(void)                          { m_nVertexCounter++; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetVertexCounter(void)                              { return m_nVertexCounter; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    ResetVertexCounter(void)                            { m_nVertexCounter = 0; }

        ///////////////////////////////////////////////////////////////////////  
        //  Retrieving the geometry

        // indexing
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007886C0 XB1.2.1 0x8269BBA0 PC1.2 0x00929A70 PC1.1 - PC1.0 - XB1.0 ?.
        unsigned short          GetNumStrips(short sLodLevel) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short*         GetStrip(unsigned short nLodLevel, unsigned short& nStripLength) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const unsigned short*   GetStripLengthsPointer(short sLodLevel) const;
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short**        GetStripsPointer(unsigned short nLodLevel) const;

        // tables
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const unsigned long*    GetVertexColors(void) const                         { return m_vColors.empty( ) ? NULL : &(m_vColors[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexCoords(void) const                         { return m_vCoords.empty( ) ? NULL : &(m_vCoords[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexNormals(void) const                        { return m_vNormals.empty( ) ? NULL : &(m_vNormals[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexBinormals(void) const                      { return m_vBinormals.empty( ) ? NULL : &(m_vBinormals[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexTangents(void) const                       { return m_vTangents.empty( ) ? NULL : &(m_vTangents[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexTexCoords0(void) const                     { return m_vTexCoords0.empty( ) ? NULL : &(m_vTexCoords0[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexTexCoords1(void) const                     { return m_vTexCoords1.empty( ) ? NULL : &(m_vTexCoords1[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetVertexWindWeights(void) const                    { return m_vWindWeights.empty( ) ? NULL : &(m_vWindWeights[0]); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const unsigned char*    GetVertexWindMatrixIndices(void) const              { return m_vWindMatrixIndices.empty( ) ? NULL : &(m_vWindMatrixIndices[0]); }

        // vertex utility functions
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int            GetTriangleCount(unsigned short nLodLevel) const;
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00794730 XB1.2.1 0x826AA4C0 PC1.2 0x00935F50 PC1.1 0x00944440 PC1.0 0x009441A0 XB1.0 ?.
        const float*            GetVertexCoord(unsigned int nVertexIndex) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007877B0 XB1.2.1 0x8269AC40 PC1.2 0x00928B30 PC1.1 - PC1.0 - XB1.0 ?.
        unsigned short          GetVertexCount(void) const                          { return static_cast<unsigned short>(m_vCoords.size( ) / 3); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned short          GetVertexSize(void) const                           { return m_nVertexSize; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const unsigned char*    GetVertexTexIndices(void) const                     { return m_vTexIndices0.empty( ) ? NULL : &(m_vTexIndices0[0]); }
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00794760 XB1.2.1 0x826AA4F8 PC1.2 0x00935F80 PC1.1 0x00944450 PC1.0 0x009441B0 XB1.0 ?.
        const float*            GetVertexTexCoord0(unsigned int nVertexIndex) const;

        ///////////////////////////////////////////////////////////////////////  
        //  Misc

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00794AE0 XB1.2.1 0x826AA840 PC1.2 0x00936300 PC1.1 0x009441A0 PC1.0 0x00943F00 XB1.0 ?.
        bool                    ComputeWindEffect(unsigned short nLodLevel);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00794630 XB1.2.1 ? PC1.2 0x00935E50 PC1.1 0x009443C0 PC1.0 0x00944120 XB1.0 ?.
        void                    DeleteLodStrip(unsigned short nLodLevel);

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Invalidate(void)                                    { m_bValid = false; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x00788F00 XB1.2.1 0x8269C5F0 PC1.2 0x0092A2B0 PC1.1 0x00939570 PC1.0 0x00939400 XB1.0 ?.
        void                    FreeVertexWindData(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    IsValid(void) const                                 { return m_bValid; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Validate(void)                                      { m_bValid = true; }

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00796630 XB1.2.1 0x826AD068 PC1.2 0x009381F0 PC1.1 0x009460F0 PC1.0 0x00945E40 XB1.0 ?.
        void                    ChangeTexCoord(unsigned char chChangedMapIndex, float* pNewTexCoords);

    private:
        friend class CSpeedTreeRT;
        // utility functions
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007944C0 XB1.2.1 ? PC1.2 0x00935D40 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned long           ColorFloatsToLong(const float* pColor) const        { return (int(pColor[0] * 255.0f) << 0) + (int(pColor[1] * 255.0f) << 8) + (int(pColor[2] * 255.0f) << 16) + 0xff000000; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007969B0 XB1.2.1 0x826AD420 PC1.2 0x009385C0 PC1.1 0x00946370 PC1.0 0x00946100 XB1.0 ?.
        void                    DeleteIndexData(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const float*            GetOrigVertexCoord(unsigned int nVertexIndex) const;

        // general
        bool                    m_bRetainTexCoords;                 // used for remapping frond texture coordinates. Name src: SpeedTreeRT 1.6.0
        CWindEngine*            m_pWindEngine;                      // pointer used to modify branch geometry when WIND_CPU is used. Name src: SpeedTreeRT 1.6.0
        bool                    m_bVertexWeighting;                 // flag for vertex weight mode. Name src: SpeedTreeRT 1.6.0
        bool                    m_bManualLighting;                  // flag for manual lighting mode. Name src: SpeedTreeRT 1.6.0
        bool*                   m_pVertexWindComputed;              // for WIND_CPU - one entry per branch vertex to avoid redundant computations. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexSize;                      // size of vertex in bytes. Name src: SpeedTreeRT 1.6.0
        bool                    m_bValid;                           // is geometry valid for current frame. Name src: SpeedTreeRT 1.6.0
        CSpeedTreeRT::EWindMethod m_eWindMethod;                    // method used for wind effects. Name src: SpeedTreeRT 1.6.0
        float                   m_fTrunkWidth;                   // not in the 1.6.0 SDK: set by the trunk's CIdvBranch::Compute (name inferred). Name src: SpeedTreeRT 1.6.0
        float                   m_fTrunkLength;          // not in the 1.6.0 SDK: height of the trunk's first child branch (name inferred). Name src: SpeedTreeRT 1.6.0
                                                                    
        // geometry                                                 
        unsigned short          m_nNumLodLevels;                    // number of discrete branch LODs. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexCounter;                   // current vertex - where values are stored when AddVertex*() functions are invoked. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nVertexCounterLodLevel;           // which LOD level the m_nVertexCount is referencing. Name src: SpeedTreeRT 1.6.0
        unsigned short          m_nStripCounter;                    // current strip - where strips are stored when AddStrip() is invoked. Name src: SpeedTreeRT 1.6.0
        std::vector<int, FaceGenAlloc<int> > m_vTriangleCounts;                  // used to store the number of triangles per LOD level. Name src: SpeedTreeRT 1.6.0
        std::vector<std::vector<unsigned short, FaceGenAlloc<unsigned short> > > m_vStripLengths;  // each LOD level has multiple strips, the sizes are stored in m_vStripsLengths[nLod#][nStrip#]. Name src: SpeedTreeRT 1.6.0
        std::vector<std::vector<unsigned short*> > m_vStrips;       // each LOD level has multiple strips, pointers to those strips are stored in m_vStrips[nLod#][nStrip#]. Name src: SpeedTreeRT 1.6.0

        // new geometry storage
        std::vector<unsigned long> m_vColors;                       // table of RGBA colors, one color per entry. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vCoords;                          // table of xyz values, three floats per coordinate. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vOrigCoords;                      // table of xyz values used as a basis for CPU wind. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vNormals;                         // table of 3D normal values, three floats per normal. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vBinormals;                       // table of 3D binormal values, used for bump mapping, three floats per normal. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vTangents;                        // table of 3D tangent values, used for bump mapping, three floats per normal. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vTexCoords0;                      // table of S & T texture coordinates, two floats per coordinate (1st layer). Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vOrigTexCoords0;                  // used for composite map manipulation in CAD, not needed by end user. Name src: SpeedTreeRT 1.6.0
        std::vector<unsigned char> m_vTexIndices0;                  // used for composite map manipulation in CAD & MAX/MAYA, not needed by end user. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vTexCoords1;                      // table of S & T texture coordinates, two floats per coordinate (2nd layer). Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vWindWeights;                     // table of weights, values from from 0.0 for rigid to 1.0 for flexible. Name src: SpeedTreeRT 1.6.0
        std::vector<byte>       m_vWindMatrixIndices;               // table of wind matrix indices, ranging from 0 to num_wind_matrices. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  Inline function definitions

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007886C0 XB1.2.1 0x8269BBA0 PC1.2 0x00929A70 PC1.1 - PC1.0 - XB1.0 ?.
inline unsigned short CIndexedGeometry::GetNumStrips(short sLodLevel) const
{
    st_assert(sLodLevel < m_nNumLodLevels);
    return (sLodLevel > -1) ? static_cast<unsigned short>(m_vStrips[sLodLevel].size( )) : static_cast<unsigned short>(0);
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const unsigned short* CIndexedGeometry::GetStripLengthsPointer(short sLodLevel) const
{
    if (sLodLevel >= 0 && sLodLevel < m_nNumLodLevels && !m_vStripLengths[sLodLevel].empty())
        return &(m_vStripLengths[sLodLevel][0]);
    return NULL;
}
// Oblivion build: drops the branch wind tables once the geometry has been copied out.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788F00 XB1.2.1 0x8269C5F0 PC1.2 0x0092A2B0 PC1.1 0x00939570 PC1.0 0x00939400 XB1.0 ?.
inline void CIndexedGeometry::FreeVertexWindData(void)
{
    m_vWindWeights.clear( );
    m_vWindMatrixIndices.clear( );
}

