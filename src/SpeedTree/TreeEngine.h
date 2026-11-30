// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/TreeEngine.h).
///////////////////////////////////////////////////////////////////////  
//         Name: TreeEngine.h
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
#include "LibRandom_Source/IdvRandom.h"
#include "LibSpline_Source/IdvSpline.h"
#include "LibVector_Source/IdvVector.h"

#include "SpeedTree/StructsInfo.h"
#include "StructsSupport.h"

// Type location src: OR PDB.
// CLASS CIdvCamera. Name src: SpeedTreeRT 1.6.0
class CIdvCamera
{
    public:
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0078ECF0 XB1.2.1 0x826A4E00 PC1.2 0x00930A90 PC1.1 0x0093F360 PC1.0 0x0093F200 XB1.0 ?.
        CIdvCamera( );
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CIdvCamera(const CIdvCamera& cTrans);
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078ED10 XB1.2.1 0x826A4E28 PC1.2 0x00930AB0 PC1.1 0x0093F380 PC1.0 0x0093F220 XB1.0 ?.
virtual ~CIdvCamera( );

        //
        // geometry/position related functions
        //
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                    SetCamera(const CVec3& cCameraPos, const CVec3& cCameraDir) { m_cCameraPos = cCameraPos; m_cCameraDir = cCameraDir; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                    GetCamera(CVec3& cCameraPos, CVec3& cCameraDir)             { cCameraPos = m_cCameraPos; cCameraDir = m_cCameraDir; }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CVec3&            GetPosition(void) const                                     { return m_cPosition; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetPosition(const CVec3& cPosition)                         { m_cPosition = cPosition; }

virtual const CIdvCamera&       operator=(const CIdvCamera& cRight);

protected:
static  CVec3                   m_cCameraPos;               // one camera position shared by the entire library
static  CVec3                   m_cCameraDir;               // one camera direction shared by the entire library
        CVec3                   m_cPosition;                // one position for each derived instance. Name src: SpeedTreeRT 1.6.0
};

class CBillboardLeaf;

class SIdvBranchInfo;

class CTreeFileAccess;

class CIndexedGeometry;

class SIdvBranchFlare;

class SIdvBranch;

class SIdvBranchVertex;

class CFrondEngine;

class SIdvLeafInfo;

class CLightingEngine;

// Type location src: OR PDB.
// CLASS CIdvBranch. Name src: SpeedTreeRT 1.6.0
class CIdvBranch
{
    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007915C0 XB1.2.1 ? PC1.2 0x00932EE0 PC1.1 0x009415C0 PC1.0 0x00941370 XB1.0 ?.
        CIdvBranch(CIdvBranch* pParent);
        // Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00790D00 XB1.2.1 0x826A7090 PC1.2 0x00932980 PC1.1 0x00940C10 PC1.0 0x009409C0 XB1.0 ?.
        ~CIdvBranch( );

        // branch construction
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 0x007925B0 XB1.2.1 0x826A86E0 PC1.2 0x00933E30 PC1.1 0x009424E0 PC1.0 0x00942290 XB1.0 ?.
        void                        Compute(unsigned int nSeed, float fSize, int nLevel, const CVec3& cBasePos, float fPercentOfParent, float fCombinedPercentOfParent, const CRotTransform& cBaseTransform, const CVec3& cZAxis, CIndexedGeometry* pBranchGeometry, vector<CBillboardLeaf*>& vLeaves, float fWindWeight, int nWindGroup, float fParentRadius);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x007920A0 XB1.2.1 0x826A8270 PC1.2 0x00933920 PC1.1 0x00942010 PC1.0 0x00941DC0 XB1.0 ?.
        void                        ComputeBud(const CIdvBranch* pParent, float fSize, int nLevel, const CVec3& cBasePos, float fPercentOfParent, const CRotTransform& cBaseTransform, const CVec3& cZAxis, vector<CBillboardLeaf*>& vLeaves, float fWindWeight, int nWindGroup) const;
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        ComputeLod(int nDiscreteLodLevel, CIndexedGeometry* pGeometry) const;

        // wind
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetBranchLevelForWeighting(int nLevel)                  { m_nWeightLevel = nLevel; }

        // LOD
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007917E0 XB1.2.1 0x826A78C0 PC1.2 0x00933060 PC1.1 0x00941780 PC1.0 0x00941530 XB1.0 ?.
        void                        BuildBranchVector(vector<CIdvBranch*>& vAllBranches);
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00791410 XB1.2.1 0x826A7628 PC1.2 0x00932DE0 PC1.1 0x009414B0 PC1.0 0x00941260 XB1.0 ?.
static  void                        SortBranchVector(vector<CIdvBranch*>& vAllBranches);

        // utility
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        AddBranchInfo(const SIdvBranchInfo* pInfo)              { m_vBranchInfo.push_back(pInfo); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        ClearBranchInfo(void)                                   { m_vBranchInfo.clear( ); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  const vector<const SIdvBranchInfo*>& GetBranchInfoVector(void)                      { return m_vBranchInfo; }
private:
// Name src: SpeedTreeRT 1.6.0. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0078FA00 XB1.2.1 0x826A5BF8 PC1.2 0x009317A0 PC1.1 0x0093FE30 PC1.0 0x0093FCD0 XB1.0 ?.
static  float                       LeafVertexColorHelp(const CIdvBranch* apBranch);
    public:
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBranch*           GetParent(void) const                                   { return m_pParent; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetVolume(void) const                                   { return m_fVolume; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetFuzzyVolume(void) const                              { return m_fFuzzyVolume; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetFuzzyVolume(const float fVolume)                     { m_fFuzzyVolume = fVolume; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        Parse(CTreeFileAccess& cFile);
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetComputeLeaves(bool bState)                           { m_bComputeLeaves = bState; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetLeafData(SIdvLeafInfo* pLeafInfo)                    { m_pLeafInfo = pLeafInfo; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetLightingEngine(CLightingEngine* pLightingEngine)     { m_pLightingEngine = pLightingEngine; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetFrondEngine(CFrondEngine* pFrondEngine)              { m_pFrondEngine = pFrondEngine; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetRoundRobinWindLevel(int nLevel)                      { m_nRoundRobinWindLevel = nLevel; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void                        SetPropagateFlexibility(bool bState)                    { m_bPropagateFlexibility = bState; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  bool                        GetPropagateFlexibility( )                              { return m_bPropagateFlexibility; }

    private:
        // leaf-related
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00791870 XB1.2.1 0x826A7978 PC1.2 0x009330F0 PC1.1 0x00941810 PC1.0 0x009415C0 XB1.0 ?.
        void                        BuildBlossomVectors(void);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0078F600 XB1.2.1 0x826A57F0 PC1.2 0x009313A0 PC1.1 0x0093FAC0 PC1.0 0x0093F960 XB1.0 ?.
        bool                        IsBlossom(const CIdvBranch* pParent, float fPercentOfParent) const;
        // Name & args src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007919D0 XB1.2.1 0x826A7AF0 PC1.2 0x00933250 PC1.1 0x00941A20 PC1.0 0x009417D0 XB1.0 ?.
        void                        MakeLeaf(const CVec3& cPos, float fPercent, const CIdvBranch* pParent, const CVec3& cNormal, const CVec3& cParentDir, float fWindWeight, int nWindGroup, vector<CBillboardLeaf*>& vLeaves) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0078FD30 XB1.2.1 0x826A5E70 PC1.2 0x00931A10 PC1.1 0x00940870 PC1.0 0x00940680 XB1.0 ?.
        bool                        RoomForLeaf(const CVec3& cPos, int nTextureIndex, const vector<CBillboardLeaf*>& vLeaves) const;

        // utility
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 0x0078FEB0 XB1.2.1 0x826A6008 PC1.2 0x00931B90 PC1.1 0x00940340 PC1.0 0x00940180 XB1.0 ?.
        void                        BuildCrossSection(const SIdvBranchVertex* pVertex, float fBranchProgress, float fCombinedBranchProgress, int nSegments, CIndexedGeometry* pBranchGeometry, const CVec3& cTile, float fWindWeight, int nWindGroup, float fTileOffset, int nLevel) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x0078F7A0 XB1.2.1 0x826A5A08 PC1.2 0x00931540 PC1.1 0x0093FC40 PC1.0 0x0093FAE0 XB1.0 ?.
        void                        ComputeBranchNormals(CIndexedGeometry* pBranchGeometry, unsigned short usSegments);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       ComputeVertexWeight(int nLevel, float fProgress, float fFlexibility);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       ComputeHighLevelVertexWeight(float fBaseWeight, float fFlexibility);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0078F690 XB1.2.1 ? PC1.2 0x00931430 PC1.1 0x0093FB30 PC1.0 0x0093F9D0 XB1.0 ?.
        void                        ComputeVolume(void);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x0078F720 XB1.2.1 ? PC1.2 0x009314C0 PC1.1 0x0093FBC0 PC1.0 0x0093FA60 XB1.0 ?.
        void                        FillBranch(SIdvBranch& sBranch, float fLength) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetPercentOfParent(void) const                          { return m_fPercentOfParent; }

        // flare related
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00791E80 XB1.2.1 0x826A8098 PC1.2 0x00933700 PC1.1 0x00941E70 PC1.0 0x00941C20 XB1.0 ?.
        void                        ComputeFlareEntries(const SIdvBranchInfo& sInfo);

        CIdvBranch*                 m_pParent;                  // parent branch. Name src: SpeedTreeRT 1.6.0
        float                       m_fPercentOfParent;         // percentage along parent branch's length this branch was created. Name src: SpeedTreeRT 1.6.0
        vector<SIdvBranch>          m_vChildren;                // list of this branch's children. Name src: SpeedTreeRT 1.6.0

        SIdvBranchVertex*           m_pVertices;                // used by leaf bud. Name src: SpeedTreeRT 1.6.0
        int                         m_nVertexCount;             // used by leaf bud (can be replaced by constant). Name src: SpeedTreeRT 1.6.0

        unsigned short              m_usCrossSectionSegments;   // radial resolution. Name src: SpeedTreeRT 1.6.0
        int                         m_nStartingOffset;          // marks the start of this branch's data within the branch geometry class. Name src: SpeedTreeRT 1.6.0
        float                       m_fVolume;                  // volume of this branch's geometry. Name src: SpeedTreeRT 1.6.0
        float                       m_fFuzzyVolume;             // fuzzy volume used to influence sorting order for lod branch removal. Name src: SpeedTreeRT 1.6.0

        // flare related
        vector<SIdvBranchFlare>     m_vFlares;                  // branch flares. Name src: SpeedTreeRT 1.6.0

        // the following variables are static because they need to be shared
        // across all branch levels for a single tree
static  vector<int>                 m_vBlossoms;                // a list of which leaf textures represent blossoms
static  vector<int>                 m_vNonBlossoms;             // a list of which leaf textures do not represent blossoms

static  vector<const SIdvBranchInfo*>   m_vBranchInfo;          // all of the user-specified information for creating each branch level
static  bool                        m_bComputeLeaves;           // set to false is leaves have been read from file, true is they should be generated
static  SIdvLeafInfo*               m_pLeafInfo;                // pointer to struct with leaf information
static  vector<CBillboardLeaf*>     m_vLocalLeaves;             // a list of leaves assigned to a single branch - used in BRANCH collision mode

static  CLightingEngine*            m_pLightingEngine;          // pointer to SpeedTreeRT lighting engine, used to set static branch colors
static  CIdvRandom                  m_cRandom;                  // common single random number generator            
static  int                         m_nWeightLevel;             // level at which wind effect takes place
static  int                         m_nRoundRobinWindLevel;     // used to ensure a good wind matrix distribution

        // frond
static  CFrondEngine*               m_pFrondEngine;             // pointer to SpeedTreeRT frond engine

        // wind
static  bool                        m_bPropagateFlexibility;    // allow levels higher than the wind level to retain flexibility
};
#define IDV_SPLINE_NO_GUI // disable GUI components of spline library

//
//  forward references
//

class CBillboardLeaf;
struct SIdvLeaf;
class CIndexedGeometry;
class CLightingEngine;
class CFrondEngine;

///////////////////////////////////////////////////////////////////////  
//  class CIdvCamera declaration

///////////////////////////////////////////////////////////////////////  
//  class CIdvBranch declaration

///////////////////////////////////////////////////////////////////////  
//  class CTreeEngine declaration

// Type location src: OR PDB.
// CLASS CTreeEngine. Name src: SpeedTreeRT 1.6.0
class CTreeEngine : public CIdvCamera
{
    public:
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A3700 XB1.2.1 0x826BBC78 PC1.2 0x00945660 PC1.1 0x00950E70 PC1.0 0x00950C60 XB1.0 ?.
        CTreeEngine(CIndexedGeometry* pBranchGeometry);

        // tree construction
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x007A45F0 XB1.2.1 0x826BC8B8 PC1.2 0x00946550 PC1.1 0x00951AC0 PC1.0 0x009518B0 XB1.0 ?.
        void                        Compute(float fLeafSizeIncreaseFactor);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        Clone(CTreeEngine* pClone, const CVec3& cPos, unsigned int nSeed = 0) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        OverrideTreeSize(float fNewSize, float fNewVariance);

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A4DF0 XB1.2.1 0x826BD1D8 PC1.2 0x00946D50 PC1.1 0x009521B0 PC1.0 0x00951FA0 XB1.0 ?.
        bool                        Parse(CTreeFileAccess& cFile);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A4950 XB1.2.1 0x826BCC48 PC1.2 0x009468B0 PC1.1 0x00951DC0 PC1.0 0x00951BB0 XB1.0 ?.
        void                        ParseTreeInfo(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        Save(CTreeFileAccess& cFile, bool bSaveLeafLods = false) const;

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2620 XB1.2.1 0x826BAB50 PC1.2 0x009445F0 PC1.1 0x0094FE40 PC1.0 0x0094FC30 XB1.0 ?.
        void                        FreeTransientData(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool                        TransientDataIntact(void) const                 { return m_bTransientDataIntact; }

        // leaves
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        vector<CBillboardLeaf*>*    GetAllLeaves(void) const                        { return m_vLeafLods; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvLeafInfo&         GetLeafInfo()                         { return m_sLeafInfo; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const vector<SIdvLeafTexture>& GetLeafTextures(void) const                  { return m_sLeafInfo.m_vLeafTextures; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        InitTables( )                                   { m_sLeafInfo.InitTables(m_sLeafInfo.m_vLeafTextures.size( )); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetNumLeafRockingGroups(int nCount)             { m_sLeafInfo.m_nNumRockingGroups = nCount; }

        // wind
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const SIdvWindInfo&         GetWindData(void) const                         { return m_sWindInfo; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetBranchLevelForWeighting(int nLevel)          { m_nBranchesWeightLevel = nLevel; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                         GetBranchLevelForWeighting( )                   { return m_nBranchesWeightLevel; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetWind(float fStrength);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetWindData(const SIdvWindInfo& sWindInfo)      { m_sWindInfo = sWindInfo; }

        // utility
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        ClearBranchInfo(void)                           { m_vBranchInfo.clear( ); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const vector<SIdvBranchInfo*>& GetBranchInfoVector(void)                    { return m_vBranchInfo; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvFilename&         GetBranchTextureFilename(void) const            { return m_sTreeInfo.m_strBranchTextureFilename; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                         GetSeed(void) const                             { return m_sTreeInfo.m_nSeed; }
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2400 XB1.2.1 ? PC1.2 0x00944320 PC1.1 0x0094FC50 PC1.0 0x0094F9B0 XB1.0 ?.
        void                        GetSize(float& fSize, float& fVariance);
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2420 XB1.2.1 ? PC1.2 0x00944340 PC1.1 0x0094FC70 PC1.0 0x0094F9D0 XB1.0 ?.
        void                        SetSize(float fSize, float fVariance);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetBranchTextureFilename(const char* pFilename);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetLeafTextureFilename(unsigned int nLeafMapIndex, const char* pFilename);

        // lod
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2440 XB1.2.1 ? PC1.2 0x00944360 PC1.1 0x0094FC90 PC1.0 0x0094F9F0 XB1.0 ?.
        float                       ComputeLod(void);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetLod(float fLod)                              { m_fLod = fLod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float                       GetLod(void) const                              { return m_fLod; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        GetLodLimits(float& fNear, float& fFar) const;
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A24D0 XB1.2.1 ? PC1.2 0x009443F0 PC1.1 0x0094FD20 PC1.0 0x0094FA80 XB1.0 ?.
        void                        SetLodLimits(float fNear, float fFar);

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                         GetNumLeafLodLevels(void) const                 { return m_sLeafInfo.m_nNumLeafLodLevels; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetNumLeafLodLevels(unsigned int nNumLevels)    { m_sLeafInfo.m_nNumLeafLodLevels = nNumLevels; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int                GetNumBranchLodLevels(void) const               { return m_nNumBranchLodLevels; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetNumBranchLodLevels(unsigned int nNumLevels)  { m_nNumBranchLodLevels = nNumLevels; }

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetBranchVolumeLimits(float fMin, float fMax)   { m_fMinBranchVolumePercent = fMin; m_fMaxBranchVolumePercent = fMax; }

        // file I/O
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveLodInfo(CTreeFileAccess& cFile) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x007A28E0 XB1.2.1 0x826BAF30 PC1.2 0x009448E0 PC1.1 0x009500C0 PC1.0 0x0094FEB0 XB1.0 ?.
        void                        ParseLodInfo(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveTextureControls(CTreeFileAccess& cFile) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2A40 XB1.2.1 0x826BB088 PC1.2 0x00944A40 PC1.1 0x00950210 PC1.0 0x00950000 XB1.0 ?.
        void                        ParseTextureControls(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveFlareInfo(CTreeFileAccess& cFile) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2C60 XB1.2.1 0x826BB278 PC1.2 0x00944C60 PC1.1 0x009503C0 PC1.0 0x009501B0 XB1.0 ?.
        void                        ParseFlareInfo(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveFlareSeed(CTreeFileAccess& cFile) const;
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A2540 XB1.2.1 0x826BAAA0 PC1.2 0x00944460 PC1.1 0x0094FD90 PC1.0 0x0094FAF0 XB1.0 ?.
        void                        ParseFlareSeed(CTreeFileAccess& cFile);

        // general
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A24F0 XB1.2.1 0x826BAA20 PC1.2 0x00944410 PC1.1 0x0094FD40 PC1.0 0x0094FAA0 XB1.0 ?.
        void                        SetSeed(unsigned int nSeed);
    private:
        friend class CSpeedTreeRT;

        // branch
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        AddBranchInfo(SIdvBranchInfo* pInfo)            { m_vBranchInfo.push_back(pInfo); }
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A3C80 XB1.2.1 0x826BC0F0 PC1.2 0x00945BE0 PC1.1 0x009513A0 PC1.0 0x00951190 XB1.0 ?.
        void                        BuildBranchLods(void);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A4190 XB1.2.1 0x826BC588 PC1.2 0x009460F0 PC1.1 0x00951720 PC1.0 0x00951510 XB1.0 ?.
        void                        ParseBranchInfo(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveBranchInfo(CTreeFileAccess& cFile) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetBranchTexture(const CIdvFilename& strFilename)   { m_sTreeInfo.m_strBranchTextureFilename = CIdvFilename(strFilename); }

        // leaves
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A3940 XB1.2.1 0x826BBEA0 PC1.2 0x009458A0 PC1.1 0x00951080 PC1.0 0x00950E70 XB1.0 ?.
        void                        BuildLeafLods(float fLeafSizeIncreaseFactor);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A42D0 XB1.2.1 0x826BC678 PC1.2 0x00946230 PC1.1 0x00951830 PC1.0 0x00951620 XB1.0 ?.
        void                        ParseLeafCluster(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SaveLeafCluster(CTreeFileAccess& cFile) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                        SetLeafTextures(const vector<SIdvLeafTexture>& vTextures)   { m_sLeafInfo.m_vLeafTextures = vTextures; }

        // general
        float                       m_fBillboardSize;                   // size, based on m_cExtents, of a single billboard at lowest LOD. Name src: SpeedTreeRT 1.6.0
        float                       m_fLod;                             // current LOD value 0.0 = minimum LOD, 1.0 = maximum LOD. Name src: SpeedTreeRT 1.6.0
        float                       m_fOverrideTreeSize;                // value to use for tree size instead of loaded. Name src: SpeedTreeRT 1.6.0
        float                       m_fOverrideTreeVariance;            // value to use for tree size variance instead of loaded. Name src: SpeedTreeRT 1.6.0
        CIdvRandom                  m_cRandom;                          // general-use random number generator. Name src: SpeedTreeRT 1.6.0
        bool                        m_bTransientDataIntact;             // flag set to true when DeleteTransientData() is invoked. Name src: SpeedTreeRT 1.6.0
        SIdvTreeInfo                m_sTreeInfo;                        // structure containing a few tree-defining variables. Name src: SpeedTreeRT 1.6.0

        // branch
        CIdvBranch*                 m_pBranch;                          // pointer to trunk branch, the top of the branch tree. Name src: SpeedTreeRT 1.6.0
        CIndexedGeometry*           m_pBranchGeometry;                  // branch geometry container class. Name src: SpeedTreeRT 1.6.0
        vector<SIdvBranchInfo*>     m_vBranchInfo;                      // SpeedTreeCAD branch information for each level of the branches. Name src: SpeedTreeRT 1.6.0
        unsigned int                m_nNumBranchLodLevels;              // number of discrete branch levels of detail. Name src: SpeedTreeRT 1.6.0

        // leaves
        vector<CBillboardLeaf*>     m_vBillboardLeaves;                 // vector of all leaves created for tree (highest LOD level). Name src: SpeedTreeRT 1.6.0
        SIdvLeafInfo                m_sLeafInfo;                        // structure containing information that define the leaves. Name src: SpeedTreeRT 1.6.0
        vector<CBillboardLeaf*>*    m_vLeafLods;                        // an array of vectors that contain all of the discrete leaf LODs. Name src: SpeedTreeRT 1.6.0
        bool                        m_bParsedLeafLods;                  // flag indicating if the leaf LODs were read from the SPT file. Name src: SpeedTreeRT 1.6.0

        // lod
        float                       m_fMinBranchVolumePercent;          // the last branch LOD's total volume should not be below this. Name src: SpeedTreeRT 1.6.0
        float                       m_fMaxBranchVolumePercent;          // the first branch LOD's total volume should not be below this. Name src: SpeedTreeRT 1.6.0
        float                       m_fLeafReductionPercentage;         // percentage of leaves removed at each lod level. Name src: SpeedTreeRT 1.6.0
        float                       m_fBranchReductionFuzziness;        // controls how strictly branch volume is used for branch removal (0 = branch volume, 1 = random). Name src: SpeedTreeRT 1.6.0
        float                       m_fLargeBranchPercent;              // all branches within this percent of the biggest branch will remain at highest lod. Name src: SpeedTreeRT 1.6.0

        // wind
        int                         m_nBranchesWeightLevel;             // wind effects begin at this branch level. Name src: SpeedTreeRT 1.6.0
        SIdvWindInfo                m_sWindInfo;                        // structure containing wind information. Name src: SpeedTreeRT 1.6.0
};
