// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LeafGeometry.h).
///////////////////////////////////////////////////////////////////////  
//         Name: LeafGeometry.h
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
#include "BillboardLeaf.h"
#include "Debug.h"
#include "StructsInfo.h"
#include "LibVector_Source/IdvVector.h"
#include "SpeedTreeRT.h"

//
// forward references
//

class CWindEngine;

///////////////////////////////////////////////////////////////////////  
//  class CLeafGeometry declaration
//
//  This class is used as a geometry abstraction mechanism.  The leaves are
//  computed in the CIdvBranch and CTreeEngine classes, but the geometry
//  is stored and accessed with CLeafGeometry.  It contains the code
//  necessary for formatting the leaf data for use within different rendering
//  APIs and/or coordinate systems.

// Type location src: OR PDB.
// CLASS CLeafGeometry. Name src: SpeedTreeRT 1.6.0
class CLeafGeometry
{
    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798290 XB1.2.1 ? PC1.2 0x00939EA0 PC1.1 0x00947920 PC1.0 0x009476B0 XB1.0 ?.
        CLeafGeometry(CWindEngine* pWindEngine);
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798940 XB1.2.1 0x826B0558 PC1.2 0x0093A550 PC1.1 0x00947F90 PC1.0 0x00947D20 XB1.0 ?.
        ~CLeafGeometry( );

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007982D0 XB1.2.1 ? PC1.2 0x00939EE0 PC1.1 0x00947960 PC1.0 0x009476F0 XB1.0 ?.
        void                    Invalidate(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x00798690 XB1.2.1 0x826AF6D8 PC1.2 0x0093A2A0 PC1.1 0x00947CE0 PC1.0 0x00947A70 XB1.0 ?.
        void                    FreeLODDataArrays(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableManualLighting(bool bFlag)                    { m_bManualLighting = bFlag; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    EnableVertexWeighting(bool bFlag)                   { m_bVertexWeighting = bFlag; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798300 XB1.2.1 0x826AF250 PC1.2 0x00939F10 PC1.1 0x00947990 PC1.0 0x00947720 XB1.0 ?.
        const float*            GetLeafBillboardTable(unsigned int& nEntryCount) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00786FF0 XB1.2.1 ? PC1.2 0x00928350 PC1.1 0x00937B20 PC1.0 0x009379B0 XB1.0 ?.
        void                    ComputeExtents(CRegion& cExtents) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    GetTextureCoords(unsigned int nLeafMapIndex, float* pTexCoords) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int            GetTriangleCount(unsigned int nLodLevel) const      { st_assert(m_pLods); return m_pLods[nLodLevel].m_usLeafCount * 2; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798360 XB1.2.1 0x826AF2D8 PC1.2 0x00939F70 PC1.1 0x009479F0 PC1.0 0x00947780 XB1.0 ?.
        void                    Transform(const CTransform& cTransform);

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00799320 XB1.2.1 0x826B05F0 PC1.2 0x0093AF30 PC1.1 0x00948790 PC1.0 0x00948520 XB1.0 ?.
        void                    Init(unsigned short usNumLeafLods, const vector<CBillboardLeaf*>* pvLeafLods, const SIdvLeafInfo& sLeafInfo);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                    IsVertexWeightingEnabled(void) const                { return m_bVertexWeighting; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00798550 XB1.2.1 0x826AF4F8 PC1.2 0x0093A160 PC1.1 0x00947BA0 PC1.0 0x00947930 XB1.0 ?.
        void                    SetTextureCoords(unsigned int nLeafMapIndex, const float* pTexCoords);
        // Name & args & locals src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007989B0 XB1.2.1 0x826AFA08 PC1.2 0x0093A5C0 PC1.1 0x00948000 PC1.0 0x00947D90 XB1.0 ?.
        void                    Update(CSpeedTreeRT::SGeometry::SLeaf& sGeometry, unsigned short usLodLevel, float fAzimuth, float fPitch, float fSizeIncreaseFactor);
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 0x00798630 XB1.2.1 0x826AF630 PC1.2 0x0093A240 PC1.1 0x00947C80 PC1.0 0x00947A10 XB1.0 ?.
        void                    SmallUpdate(CSpeedTreeRT::SGeometry::SLeaf& sGeometry, unsigned short usLodLevel, float fAzimuth, float fPitch, float fSizeIncreaseFactor);

        ///////////////////////////////////////////////////////////////////////  
        //  struct SLodGeometry declaration
        //
        //  This structure is used to store a single leaf LOD - an array of them
        //  is stored within the CLeafGeometry class.  The member variables change
        //  depending on the API/engine defined during compilation.

        // Type location src: OR PDB.
        // CLASS SLodGeometry. Name src: SpeedTreeRT 1.6.0
        struct SLodGeometry : public CSpeedTreeRT::SGeometry::SLeaf
        {
            // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
            // FUNCTION PC1.2.1 0x007981C0 XB1.2.1 ? PC1.2 0x00939DD0 PC1.1 0x00947850 PC1.0 0x009475E0 XB1.0 ?.
            SLodGeometry( );
            // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
            // FUNCTION PC1.2.1 0x007981E0 XB1.2.1 0x826AF0F8 PC1.2 0x00939DF0 PC1.1 0x00947870 PC1.0 0x00947600 XB1.0 ?.
            ~SLodGeometry( );

            // Name src: SpeedTreeRT 1.6.0.
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            void                Invalidate(void)                                    { m_bValid = false; }
            // Name src: SpeedTreeRT 1.6.0.
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            bool                IsValid(void) const                                 { return m_bValid; }
            // Name src: SpeedTreeRT 1.6.0.
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            void                Validate(void)                                      { m_bValid = true; }

            bool                m_bValid;               // used in CPU wind and billboard computations to eliminate redundant computations. Name src: SpeedTreeRT 1.6.0
            float*              m_pOrigCenterCoords;    // used in CPU wind computations as reference point. Name src: SpeedTreeRT 1.6.0
        };

    private:
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007987D0 XB1.2.1 0x826AF880 PC1.2 0x0093A3E0 PC1.1 0x00947E20 PC1.0 0x00947BB0 XB1.0 ?.
        void                    ComputeWindEffect(unsigned short nLodLevel);
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    InitLods(unsigned short usNumLeafLods, const vector<CBillboardLeaf*>* pvLeafLods);

        bool                    m_bManualLighting;      // flag for manual lighting mode. Name src: SpeedTreeRT 1.6.0
        bool                    m_bVertexWeighting;     // flag for vertex weight mode. Name src: SpeedTreeRT 1.6.0

        // wind information
        CWindEngine*            m_pWindEngine;          // pointer used to modify leaf geometry when WIND_CPU is used. Name src: SpeedTreeRT 1.6.0

        // compute tables
        unsigned short          m_usNumRockingGroups;   // quantity of separate leaf rocking groups. Name src: SpeedTreeRT 1.6.0
        float*                  m_pTimeOffsets;         // time offsets for trig functions to keep groups from rocking in sync. Name src: SpeedTreeRT 1.6.0
        float**                 m_pLeafVertexes;        // points to the table of leaf rocking groups (all centered at origin). Name src: SpeedTreeRT 1.6.0
        float*                  m_pLeafTexCoords;       // points to the table of texture coordinates for the leaf rocking groups. Name src: SpeedTreeRT 1.6.0
        float*                  m_pVertexProgramTable;  // used for vertex shaders to place leaf maps. Name src: SpeedTreeRT 1.6.0

        // texture information
        unsigned short          m_usNumTextures;         // number of unique textures used to render leaves. Name src: SpeedTreeRT 1.6.0
        CVec3*                  m_pLeafDimensions;      // dimensions for each leaf type (m_nNumTexture long). Name src: SpeedTreeRT 1.6.0
        CVec3*                  m_pLeafOrigins;         // origin for each leaf type (m_nNumTexture long). Name src: SpeedTreeRT 1.6.0
        
        // LODs
        unsigned short          m_usNumLods;            // total number of leaf LOD levels. Name src: SpeedTreeRT 1.6.0
        SLodGeometry*           m_pLods;                // pointer to m_nNumLods LOD levels. Name src: SpeedTreeRT 1.6.0
};
