// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/StructsSupport.h).
///////////////////////////////////////////////////////////////////////  
//         Name: StructsSupport.h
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

//
//  forward references
//

#include "LibFilename_Source/IdvFilename.h"
#include "LibVector_Source/IdvVector.h"
class CIdvBranch;

///////////////////////////////////////////////////////////////////////  
//  struct SIdvBranchVertex declaration
//
//  Used during tree branch computation, SIdvBranchVertex are used as the
//  branch vertexes place holders before skinning.

// Type location src: inferred.
// CLASS SIdvBranchVertex. Name src: SpeedTreeRT 1.6.0
struct SIdvBranchVertex
{
        CVec3               m_cDirection;           // direction the branch is growing in. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cPos;                 // (x,y,z) position of this branch vertex. Name src: SpeedTreeRT 1.6.0
        float               m_fRadius;              // the computed radius at this point along the branch. Name src: SpeedTreeRT 1.6.0
        CRotTransform       m_cTrans;               // rotation matrix that governs the direction vector. Name src: SpeedTreeRT 1.6.0
        float               m_fRunningLength;       // running length of the branch. Name src: SpeedTreeRT 1.6.0
        float               m_fWindWeight;          // wind weight of all vertices in the corresponding cross-section. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  struct SIdvLeafTexture declaration
//
//  Used to store attributes of each individual leaf texture

// Type location src: FNV PDB.
// CLASS SIdvLeafTexture. Name src: SpeedTreeRT 1.6.0
struct SIdvLeafTexture
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvLeafTexture( ) :
            m_bBlossom(false),
            m_cColor(0.8f, 0.8f, 0.8f),
            m_fColorVariance(0.2f),
            m_cOrigin(0.5f, 1.0f),
            m_cSize(0.12f, 0.12f),
            m_cSizeUsed(10.0f, 10.0f)
        {
        }

        bool                m_bBlossom;             // flag that specifies if this texture can be used as a blossom texture. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cColor;               // base color for the leaf texture. Name src: SpeedTreeRT 1.6.0
        float               m_fColorVariance;       // color variance allowed for the leaf texture. Name src: SpeedTreeRT 1.6.0
        CIdvFilename        m_strFilename;          // original texture map filename specified in SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cOrigin;              // two-dimensional (s, t) origin of the leaf texture map. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cSize;                // dimension of the texture, [0] = width, [1] = height. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cSizeUsed;            // adjusted size, based on user-specified leaf size. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  struct SIdvBranch declaration
//
//  This structure encapsulates a child branch

// Type location src: FNV PDB.
// CLASS SIdvBranch. Name src: SpeedTreeRT 1.6.0
struct SIdvBranch
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvBranch( ) :
            m_nPreVertexIndex(0),
            m_fPercent(0.0f),
            m_pBranch(NULL)
        {
        }

        int         m_nPreVertexIndex;              // the branch vertex of the parent immediately before when this child was spawned. Name src: SpeedTreeRT 1.6.0
        float       m_fPercent;                     // percent between the two parent's vertexes where this child was created. Name src: SpeedTreeRT 1.6.0
        CIdvBranch* m_pBranch;                      // branch this SIdvBranch instance encapsulates. Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  struct SIdvBranchFlare declaration
//
//  This structure encapsulates a child branch

// Type location src: FNV PDB.
// CLASS SIdvBranchFlare. Name src: SpeedTreeRT 1.6.0
struct SIdvBranchFlare
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvBranchFlare( ) :
            m_fAngle(0.0f),
            m_fRadialInfluence(0.0f),
            m_fRadialExponent(1.0f),
            m_fLengthInfluence(0.0f),
            m_fLengthExponent(1.0f),
            m_fDistance(0.0f)
        {
        }

        float       m_fAngle;                       // angle of the center of the flare. Name src: SpeedTreeRT 1.6.0
        float       m_fRadialInfluence;             // angle within which branch vertices are affected by this flare. Name src: SpeedTreeRT 1.6.0
        float       m_fRadialExponent;              // controls sharpness of flare points. Name src: SpeedTreeRT 1.6.0
        float       m_fLengthInfluence;             // distance along the branch that vertices are affected by this flare. Name src: SpeedTreeRT 1.6.0
        float       m_fLengthExponent;              // controls lengthwise profile of flares. Name src: SpeedTreeRT 1.6.0
        float       m_fDistance;                    // distance of flare at point of maximum influence. Name src: SpeedTreeRT 1.6.0

        // Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
        // FUNCTION PC1.2.1 0x0078F2C0 XB1.2.1 0x826A5380 PC1.2 0x00931060 PC1.1 0x0093F860 PC1.0 0x0093F700 XB1.0 ?.
        float       Distance(float fInputAngle, float fInputProgress) const
        {
            float fDistance = 0.0f;
            // compute angle difference (accounting for 360/0 crossing)
            float fTestAngle = m_fAngle;
            float fAngleDifference = fabsf(fInputAngle - fTestAngle);
            if (fAngleDifference > c_fPi)
            {
                if (fInputAngle < fTestAngle)
                    fInputAngle += c_fTwoPi;
                else
                    fTestAngle += c_fTwoPi;
            }
            fAngleDifference = fabsf(fInputAngle - fTestAngle);

            if (fAngleDifference < m_fRadialInfluence)
            {
                float fProgressDifference = m_fLengthInfluence - fInputProgress;
                if (fProgressDifference > 0.0f)
                {
                    float fRadialContribution = 1.0f - (fAngleDifference / m_fRadialInfluence);
                    fRadialContribution = powf(fRadialContribution, m_fRadialExponent);

                    float fVerticalContribution = fProgressDifference / m_fLengthInfluence;
                    fVerticalContribution = powf(fVerticalContribution, m_fLengthExponent);
                    fDistance = m_fDistance * fRadialContribution * fVerticalContribution;
                }

            }

            return fDistance;
        }
};
