// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/StructsInfo.h).
#ifndef SPEEDTREE_STRUCTSINFO_H
#define SPEEDTREE_STRUCTSINFO_H

#include "LibFilename_Source/IdvFilename.h"
#include "LibSpline_Source/IdvSpline.h"

class CTreeFileAccess;

class CIdvBezierSpline;

// Type location src: OR PDB.
// CLASS SIdvBranchInfo. Name src: SpeedTreeRT 1.6.0
struct SIdvBranchInfo
{
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7610 XB1.2.1 0x826BF9F0 PC1.2 0x00949570 PC1.1 0x00954830 PC1.0 0x00954620 XB1.0 ?.
        SIdvBranchInfo( );
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvBranchInfo(const SIdvBranchInfo& sRight);
        // Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7800 XB1.2.1 0x826BFBC0 PC1.2 0x00949760 PC1.1 0x00954A00 PC1.0 0x009547F0 XB1.0 ?.
        ~SIdvBranchInfo( );

        SIdvBranchInfo&         operator=(const SIdvBranchInfo& sInfo);
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7900 XB1.2.1 0x826BFD18 PC1.2 0x00949860 PC1.1 0x00954B00 PC1.0 0x009548F0 XB1.0 ?.
static  SIdvBranchInfo*         Parse(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Save(CTreeFileAccess& cFile) const;

        // spline class get/sets
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetDisturbance(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetGravity(void) const                      { return m_pGravity; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetFlexibility(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetFlexibilityScale(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetLength(void) const                       { return m_pLength; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetRadius(void) const                       { return m_pRadius; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetRadiusScale(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetStartAngle(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CIdvBezierSpline* GetAngleProfile(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetDisturbance(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetGravity(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetFlexibility(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetFlexibilityScale(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetLength(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetRadius(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetRadiusScale(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetStartAngle(CIdvBezierSpline* pSpline);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    SetAngleProfile(CIdvBezierSpline* pSpline);

        // resolution-specifiers
        int                     m_nCrossSectionSegments;    // number of circular/radial points used in each branch. Name src: SpeedTreeRT 1.6.0
        int                     m_nSegments;                // number of points used along the length of the branch. Name src: SpeedTreeRT 1.6.0

        // branch generation
        float                   m_fFirstBranch;             // percentage along parent's length where children branch start being created. Name src: SpeedTreeRT 1.6.0
        float                   m_fLastBranch;              // percentage along parent's length where children branch strop being created. Name src: SpeedTreeRT 1.6.0
        float                   m_fFrequency;               // affects quantity of children branches created. Name src: SpeedTreeRT 1.6.0

        // tiling/texture controls
        float                   m_fSTile;                   // number of texture repeats around the branch. Name src: SpeedTreeRT 1.6.0
        float                   m_fTTile;                   // number of texture repeats along the length of the branch. Name src: SpeedTreeRT 1.6.0
        bool                    m_bSTileAbsolute;           // determines if the tiling based on the radius of the branch or absolute. Name src: SpeedTreeRT 1.6.0
        bool                    m_bTTileAbsolute;           // determines if the tiling based on the length of the branch or absolute. Name src: SpeedTreeRT 1.6.0
        bool                    m_bRandomTCoordOffset;      // start map tiling at random T texture coordinate. Name src: SpeedTreeRT 1.6.0
        float                   m_fTwist;                   // number of times the texture is twisted at the end. Name src: SpeedTreeRT 1.6.0

        // base flaring controls
        float                   m_fSegmentPackingExponent;  // controls how length segments are distributed along a branch. Name src: SpeedTreeRT 1.6.0
        int                     m_nNumFlares;               // number of flares. Name src: SpeedTreeRT 1.6.0
        float                   m_fFlareBalance;            // controls spacing between flares. Name src: SpeedTreeRT 1.6.0
        float                   m_fRadialInfluence;         // angular measure of each flare's influence. Name src: SpeedTreeRT 1.6.0
        float                   m_fRadialInfluenceVariance; // variance of radial influence. Name src: SpeedTreeRT 1.6.0
        float                   m_fRadialExponent;          // controls sharpness of flare points. Name src: SpeedTreeRT 1.6.0
        float                   m_fRadialDistance;          // distance flare protrudes (percentage of branch radius). Name src: SpeedTreeRT 1.6.0
        float                   m_fRadialVariance;          // variance of radial distance. Name src: SpeedTreeRT 1.6.0
        float                   m_fLengthDistance;          // distance up the branch the flare is visible (percentage of branch length). Name src: SpeedTreeRT 1.6.0
        float                   m_fLengthVariance;          // variance of length distance. Name src: SpeedTreeRT 1.6.0
        float                   m_fLengthExponent;          // controls lengthwise profile of flare segments. Name src: SpeedTreeRT 1.6.0

    private:
        CIdvBezierSpline*       m_pDisturbance;             // used to apply a random angle variation at each segment along the length of the branch. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pGravity;                 // controls the max gravitational influence possible along the length of the branch. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pFlexibility;             // controls the max flexibility (wind influence) of the branch's children along the length of the branch. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pFlexibilityScale;        // controls how the single flexibility value of a branch is scaled along the branch length. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pLength;                  // the length varies according to its place along its parent. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pRadius;                  // the radius varies according to its place along its parent. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pRadiusScale;             // controls how the single radius value of a branch is scaled along the branch length. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pStartAngle;              // controls the angle at which new branches grow relative to the parent is growing. Name src: SpeedTreeRT 1.6.0
        CIdvBezierSpline*       m_pAngleProfile;            // controls (along w/ m_pGravity) how the branch grows from base to tip. Name src: SpeedTreeRT 1.6.0
};

class SIdvLeafTexture;

class CTreeFileAccess;

// Type location src: OR PDB.
// CLASS SIdvLeafInfo. Name src: SpeedTreeRT 1.6.0
struct SIdvLeafInfo
{
        // Type location src: OR PDB.
        enum ECollisionType
        {
            NONE, BRANCH, TREE
        };

        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A5B10 XB1.2.1 ? PC1.2 0x00947A70 PC1.1 0x00952DE0 PC1.0 0x00952BD0 XB1.0 ?.
        SIdvLeafInfo( );
        // Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A5B70 XB1.2.1 0x826BDD18 PC1.2 0x00947AD0 PC1.1 0x00952E40 PC1.0 0x00952C30 XB1.0 ?.
        ~SIdvLeafInfo( );

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+;int i; -int; -int; -int).
        // FUNCTION PC1.2.1 0x007A5740 XB1.2.1 0x826BD998 PC1.2 0x009476A0 PC1.1 0x00952AC0 PC1.0 0x009528B0 XB1.0 ?.
        void                    InitTables(int nNumTextures);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A6020 XB1.2.1 0x826BE3B0 PC1.2 0x00947F80 PC1.1 0x00953380 PC1.0 0x00953170 XB1.0 ?.
        void                    Parse(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    Save(CTreeFileAccess& cFile) const;

        //  color
        bool                    m_bDimming;                 // determines if the leaves get darker as the approach the tree center. Name src: SpeedTreeRT 1.6.0
        float                   m_fDimmingScalar;           // if the leaves are to be dimmed, this determines how much darker. Name src: SpeedTreeRT 1.6.0

        //  general leaves
        float                   m_fBranchDimmingScalar;     // not in the 1.6.0 SDK: darkens branch vertex colors toward the trunk (name inferred, unset by ctor). Name src: SpeedTreeRT 1.6.0
        ECollisionType          m_eCollisionType;           // when leaves are generated, the collision type determines which algorithm is used. Name src: SpeedTreeRT 1.6.0
        vector<SIdvLeafTexture> m_vLeafTextures;            // a list of the different leaf textures used. Name src: SpeedTreeRT 1.6.0
        float                   m_fSpacingTolerance;        // determines how close together leaves can be. Name src: SpeedTreeRT 1.6.0

        //  blossom
        float                   m_fBlossomDistance;         // how far along a branch's length the blossoms start to occur. Name src: SpeedTreeRT 1.6.0
        float                   m_fBlossomWeighting;        // determines the percentage of leaves that become blossoms that are eligible. Name src: SpeedTreeRT 1.6.0
        int                     m_nBlossomLevel;            // controls the branch level to which the distance parameter applies for blossoms and. Name src: SpeedTreeRT 1.6.0
                                                            // the dimming level applies for dimming calculations
        float                   m_fMinimumBudAngle;         // not in the 1.6.0 SDK: set by the tree form (unset by ctor). Name src: SpeedTreeRT 1.6.0
        float                   m_fMaximumBudAngle;         // not in the 1.6.0 SDK: set by the tree form (unset by ctor). Name src: SpeedTreeRT 1.6.0

        //  table-related
        int                     m_nNumRockingGroups;        // billboard leaves are in groups that "rock" together - this controls how many groups. Name src: SpeedTreeRT 1.6.0
        int                     m_nNumLeafLodLevels;        // controls how many discrete number of leaf LOD levels. Name src: SpeedTreeRT 1.6.0
        int                     m_nNumTextures;             // the number of unique leaf textures used to create the tree. Name src: SpeedTreeRT 1.6.0
        float**                 m_pLeafVertexes;            // [lod][tex_i * (m_nNumRockingGroups * 20) + angle_i * 20 + corner_i]. Name src: SpeedTreeRT 1.6.0
        float*                  m_pLeafTexCoords;           // [texture * 8 points to beginning of 8-entry floats]. Name src: SpeedTreeRT 1.6.0
        float*                  m_pTimeOffsets;             // each rocking group has a different time offset so they don't appear synchronized. Name src: SpeedTreeRT 1.6.0
};

class CTreeFileAccess;

// Type location src: OR PDB.
// CLASS SIdvWindInfo. Name src: SpeedTreeRT 1.6.0
struct SIdvWindInfo
{
        // Type location src: OR PDB.
        enum EOscillation
        {
            MIN, MAX, FREQUENCY
        };

        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A8480 XB1.2.1 ? PC1.2 0x0094A3E0 PC1.1 0x00955550 PC1.0 0x00955340 XB1.0 ?.
        SIdvWindInfo( );

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A84A0 XB1.2.1 0x826C09B8 PC1.2 0x0094A400 PC1.1 0x00955580 PC1.0 0x00955370 XB1.0 ?.
        void    Parse(CTreeFileAccess& cFile);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void    Save(CTreeFileAccess& cFile) const;

        CVec3   m_cLeafFactors;                             // [0] = amount of leaf oscillation, [1] = frequency of leaf oscillation. Name src: SpeedTreeRT 1.6.0
        CVec3   m_cLeafOscillation;                         // [0] = -leaf throw, [1] = leaf throw, [2] = leaf oscillation. Name src: SpeedTreeRT 1.6.0
        float   m_fStrength;                                // strength of wind from 0.0 to 1.0. Name src: SpeedTreeRT 1.6.0
};

// Type location src: OR PDB.
// CLASS SIdvTreeInfo. Name src: SpeedTreeRT 1.6.0
struct SIdvTreeInfo
{
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A8620 XB1.2.1 ? PC1.2 0x0094A580 PC1.1 0x009556D0 PC1.0 0x009554C0 XB1.0 ?.
        SIdvTreeInfo( );

        CIdvFilename            m_strBranchTextureFilename; // filename of the branch texture map. Name src: SpeedTreeRT 1.6.0

        float                   m_fFar;                     // far LOD distance. Name src: SpeedTreeRT 1.6.0
        float                   m_fNear;                    // near LOD distance. Name src: SpeedTreeRT 1.6.0

        int                     m_nSeed;                    // random seed used to compute tree. Name src: SpeedTreeRT 1.6.0
        float                   m_fSize;                    // global size scalar for tree. Name src: SpeedTreeRT 1.6.0
        float                   m_fSizeVariance;            // amount of desired size variance. Name src: SpeedTreeRT 1.6.0
        int                     m_nFlareSeed;               // seed used to compute flares. Name src: SpeedTreeRT 1.6.0
};

#endif
