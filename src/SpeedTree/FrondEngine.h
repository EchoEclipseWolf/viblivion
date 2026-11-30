// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/FrondEngine.h).
///////////////////////////////////////////////////////////////////////  
//         Name: FrondEngine.h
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
#include "FileAccess.h"
#include "LibFilename_Source/IdvFilename.h"
#include "LibGlobals_Source/IdvGlobals.h"
#include "SpeedTreeRT.h"
#include <vector>

///////////////////////////////////////////////////////////////////////  
//  struct SFrondVertex declaration

// Type location src: FNV PDB.
// CLASS SFrondVertex. Name src: SpeedTreeRT 1.6.0
struct SFrondVertex
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SFrondVertex( ) :
            m_fCrossSectionWeight(0.0f),
            m_nWindGroup(0)
        {
        }

        CVec3           m_cPos;                                     // xyz position of the vertex (computed as a branch). Name src: SpeedTreeRT 1.6.0
        CRotTransform   m_cTrans;                                   // orientation of the vertex (computed as a branch). Name src: SpeedTreeRT 1.6.0
        float           m_fCrossSectionWeight;                      // wind weight of all vertices around this point (computed as a branch). Name src: SpeedTreeRT 1.6.0
        int             m_nWindGroup;                               // wind group that the frond belongs to. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  struct SFrondGuide declaration

// Type location src: FNV PDB.
// CLASS SFrondGuide. Name src: SpeedTreeRT 1.6.0
struct SFrondGuide
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SFrondGuide( ) :
            m_fLength(0.0f),
            m_fRadius(0.0f),
            m_chFrondMapIndex(0),
            m_fOffsetAngle(0.0f),
            m_fSurfaceArea(0.0f),
            m_fFuzzySurfaceArea(0.0f),
            m_nVertexStartIndex(0),
            m_nVerticesPerGuideVertex(0)
        {
        }

        std::vector<SFrondVertex>   m_vVertices;                    // all of the vertices in this guide (guides are frond "center lines"). Name src: SpeedTreeRT 1.6.0
        float                       m_fLength;                      // length of the guide. Name src: SpeedTreeRT 1.6.0
        float                       m_fRadius;                      // radius of the branch that generated this guide. Name src: SpeedTreeRT 1.6.0
        unsigned char               m_chFrondMapIndex;              // specifies which of the "n" frond maps this frond is associated with. Name src: SpeedTreeRT 1.6.0
        float                       m_fOffsetAngle;                 // angle by which frond is rotated around the "center line". Name src: SpeedTreeRT 1.6.0
        float                       m_fSurfaceArea;                 // surface area of frond (factors heavily in lod). Name src: SpeedTreeRT 1.6.0
        float                       m_fFuzzySurfaceArea;            // modified surface area to add randomness to frond disappearance due to lod. Name src: SpeedTreeRT 1.6.0
        unsigned int                m_nVertexStartIndex;            // location of the fronds position in the indexed geometry class. Name src: SpeedTreeRT 1.6.0
        unsigned int                m_nVerticesPerGuideVertex;      // number of vertices associated with each guide vertex. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  SFrondTexture

// Type location src: FNV PDB.
// CLASS SFrondTexture. Name src: SpeedTreeRT 1.6.0
struct SFrondTexture
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SFrondTexture( ) :
            m_fAspectRatio(0.5f),
            m_fSizeScale(1.0f),
            m_fMinAngleOffset(0.0f),
            m_fMaxAngleOffset(0.0f)
        
        {
        }

        CIdvFilename    m_strFilename;                              // texture map filename. Name src: SpeedTreeRT 1.6.0
        float           m_fAspectRatio;                             // aspect ratio (widht/height) of the texture. Name src: SpeedTreeRT 1.6.0
        float           m_fSizeScale;                               // fronds are sized based on length of the guide, this value scales that size. Name src: SpeedTreeRT 1.6.0
        float           m_fMinAngleOffset;                          // minimum angle offset (from SpeedTreeCAD). Name src: SpeedTreeRT 1.6.0
        float           m_fMaxAngleOffset;                          // maximum angle offset (from SpeedTreeCAD). Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  class CFrondEngine declaration

// Type location src: OR PDB.
// CLASS CFrondEngine. Name src: SpeedTreeRT 1.6.0
class CFrondEngine
{
    public:
        // construction/destruction
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CFrondEngine( );
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CFrondEngine(const CFrondEngine& cRight);
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A14E0 XB1.2.1 0x826B9910 PC1.2 0x00943400 PC1.1 0x0094F350 PC1.0 0x0094F0B0 XB1.0 ?.
        ~CFrondEngine( );
                                                
        // general                              
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 F0x00780F70 XB1.2.1 ? PC1.2 F0x0093BAE0 PC1.1 F0x0061B910 PC1.0 F0x00948F80 XB1.0 ?.
        int                                     GetLevel(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                                    Enabled(void) const;
        // Name src: EXE. Args & locals src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A1CD0 XB1.2.1 0x826BA0F8 PC1.2 0x00943BF0 PC1.1 0x0094F840 PC1.0 0x0094F5A0 XB1.0 ?.
        void                                    Compute(CIndexedGeometry* pGeometry, CLightingEngine* pLightingEngine);
                                                
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int                            GetTextureCount(void) const                                     { return m_vTextures.size( ); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const char*                             GetTextureFilename(unsigned int nIndex) const                   { return m_vTextures[nIndex].m_strFilename.c_str( ); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                                    SetTextureFilename(unsigned int nIndex, const char* pFilename)  { m_vTextures[nIndex].m_strFilename = pFilename; }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079A810 XB1.2.1 0x826B2250 PC1.2 0x0093C520 PC1.1 0x00949740 PC1.0 0x009494D0 XB1.0 ?.
        void                                    SetTextureCoords(CIndexedGeometry* pGeometry, unsigned int nFrondMapIndex, const float* pTexCoords, bool bFlip);
                                                
        // frond guides                         
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                                    ClearGuides(void);
        // Name & args src: SpeedTreeRT 1.6.0. Locals src: OR PDB. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A0EE0 XB1.2.1 0x826B92E8 PC1.2 0x00942E00 PC1.1 0x0094EDB0 PC1.0 0x0094EB10 XB1.0 ?.
        void                                    StartGuide(void);
        // Name & args src: SpeedTreeRT 1.6.0. Locals src: OR PDB. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079C490 XB1.2.1 0x826B4658 PC1.2 0x0093E400 PC1.1 0x0094B690 PC1.0 0x0094B430 XB1.0 ?.
        void                                    AddGuideVertex(CVec3 cPos, CRotTransform cTrans, float fCrossSectionWeight, int nWindGroup);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079A000 XB1.2.1 0x826B1440 PC1.2 0x0093BD10 PC1.1 0x009498B0 PC1.0 0x00949640 XB1.0 ?.
        void                                    EndGuide(float fLodSizeScalar);
                                                
        // spt parsing                          
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079F1E0 XB1.2.1 0x826B79D0 PC1.2 0x00941100 PC1.1 0x0094D710 PC1.0 0x0094D470 XB1.0 ?.
        void                                    Parse(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                                    Save(CTreeFileAccess& cFile) const;
                                                
        // operators                            
const   CFrondEngine&                           operator=(const CFrondEngine& cRight);
                                                
    private:
        // Name & args & locals src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x0079C540 XB1.2.1 0x826B4758 PC1.2 0x0093E4B0 PC1.1 0x0094B710 PC1.0 0x0094B4B0 XB1.0 ?.
        void                                    BuildBladeVertices(SFrondGuide& sGuide);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079A390 XB1.2.1 0x826B1858 PC1.2 0x0093C0A0 PC1.1 0x009492C0 PC1.0 0x00949050 XB1.0 ?.
        void                                    ComputeBlade(unsigned int nLod, unsigned int nStart, SFrondGuide& sGuide);
        // Name & args & locals src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x0079FD10 XB1.2.1 0x826B85D8 PC1.2 0x00941C30 PC1.1 0x0094E1A0 PC1.0 0x0094DF00 XB1.0 ?.
        void                                    BuildExtrusionVertices(SFrondGuide& sGuide);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0079A450 XB1.2.1 0x826B1940 PC1.2 0x0093C160 PC1.1 0x009493D0 PC1.0 0x00949160 XB1.0 ?.
        void                                    ComputeExtrusion(unsigned int nLod, unsigned int nStart, SFrondGuide& sGuide);
        void                                    BuildProfileVectors(SFrondGuide& sGuide, std::vector<CVec3>& vProfile, std::vector<CVec3>& vNormals);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00799EB0 XB1.2.1 ? PC1.2 0x0093BB00 PC1.1 0x009491F0 PC1.0 0x00948FA0 XB1.0 ?.
        void                                    SetProfile(CIdvBezierSpline* pProfile);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A1660 XB1.2.1 0x826B9AA0 PC1.2 0x00943580 PC1.1 0x0094F3F0 PC1.0 0x0094F150 XB1.0 ?.
        void                                    BuildGuideLods(void);

        // general                              
        CIndexedGeometry*                       m_pGeometry;                // this is the class that holds all vertices, texture coordinates, triangles, etc. Name src: SpeedTreeRT 1.6.0
        CLightingEngine*                        m_pLightingEngine;          // class used to compute static lighting. Name src: SpeedTreeRT 1.6.0
                                                
        // frond guides                         
        std::vector<SFrondGuide>                m_vGuides;                  // vector of guides (guides represent the "center line" of a frond). Name src: SpeedTreeRT 1.6.0
        std::vector< std::vector<SFrondGuide> > m_vGuideLods;               // this vector holds gradually lower resolution versions of the guides (. Name src: SpeedTreeRT 1.6.0

        // frond parameters in the .spt data
        // Type location src: OR PDB.
        enum EFrondType
        {
            FROND_BLADES, FROND_EXTRUSION, NUM_FROND_TYPES
        };

        EFrondType                              m_eFrondType;               // type of frond (blade or extrusion). Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nNumBlades;               // number of blades. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*                       m_pProfile;                 // shape of cross-section of extruded fronds. Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nProfileSegments;         // number of segments in the cross-section. Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nLevel;                   // branch level at which fronds become active. Name src: SpeedTreeRT 1.6.0
        bool                                    m_bEnabled;                 // whether or not fronds are enabled. Name src: SpeedTreeRT 1.6.0
        std::vector<SFrondTexture>              m_vTextures;                // the CAD-specified frond maps. Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nNumLodLevels;            // number of discrete frond LODs. Name src: SpeedTreeRT 1.6.0
        float                                   m_fMaxSurfaceAreaPercent;   // the percentage of the total frond area present at the highest detail. Name src: SpeedTreeRT 1.6.0
        float                                   m_fMinSurfaceAreaPercent;   // the percentage of the total frond area present at the lowest 3D detail. Name src: SpeedTreeRT 1.6.0
        float                                   m_fReductionFuzziness;      // controls how strictly size is used as the LOD judge (higher numbers = more random). Name src: SpeedTreeRT 1.6.0
        float                                   m_fLargeRetentionPercent;   // controls the percentage of "large" fronds that must remain. Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nMinLengthSegments;       // for LOD computation, this value represents the minimum number of lengthwise sections. Name src: SpeedTreeRT 1.6.0
        unsigned int                            m_nMinCrossSegments;        // for LOD computation, this value represents the minimum number of cross-sectional sections. Name src: SpeedTreeRT 1.6.0
};
