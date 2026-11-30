// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LeafLod.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: LeafLod.cpp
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

#include <cfloat> // for FLT_MAX
#include "LibRandom_Source/IdvRandom.h"
#include "SpeedTree/BillboardLeaf.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/StructsInfo.h"
#include "SpeedTree/LeafLod.h"

///////////////////////////////////////////////////////////////////////  
//  CLeafLodEngine::CLeafLodEngine definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A8F00 XB1.2.1 ? PC1.2 0x0094ADF0 PC1.1 0x00955C70 PC1.0 0x00955A30 XB1.0 ?.
CLeafLodEngine::CLeafLodEngine(const SIdvLeafInfo& sLeafInfo, float fSpacingTolerance, float fLeafReductionPercentage, float fSizeIncreaseFactor) :
    m_sLeafInfo(sLeafInfo),
    m_fLeafSpacingTolerance(fSpacingTolerance),
    m_fLeafReductionPercentage(fLeafReductionPercentage),
    m_fLeafSizeIncreaseFactor(fSizeIncreaseFactor)
{
}

///////////////////////////////////////////////////////////////////////  
//  CLeafLodEngine::ComputeNextLevel definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A9740 XB1.2.1 0x826C1EC8 PC1.2 0x0094B630 PC1.1 0x00956140 PC1.0 0x00955F00 XB1.0 ?.
LeafArray CLeafLodEngine::ComputeNextLevel(LeafArray vOrigLeafSet)
{
    LeafArray vNextLevel;

    FindPairs(vOrigLeafSet);            // pairs of leaves are combined into one
    vNextLevel = BuildNewLeaves( );

    return vNextLevel;
}

///////////////////////////////////////////////////////////////////////  
//  CLeafLodEngine::BuildNewLeaves definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A8FC0 XB1.2.1 0x826C1718 PC1.2 0x0094AEB0 PC1.1 0x00955CA0 PC1.0 0x00955A60 XB1.0 ?.
LeafArray CLeafLodEngine::BuildNewLeaves(void)
{
    // GLOBAL PC1.2.1 0x00B42CA4 XB1.2.1 ? PC1.2 0x00BA6CFC PC1.1 0x00B6DD9C PC1.0 0x00B5410C XB1.0 ? `CLeafLodEngine::BuildNewLeaves'::`2'::$S1. Name src: EXE
    // GLOBAL PC1.2.1 0x00B42CA0 XB1.2.1 ? PC1.2 0x00BA6CF8 PC1.1 0x00B6DD98 PC1.0 0x00B54108 XB1.0 ? `CLeafLodEngine::BuildNewLeaves'::`2'::cDice. Name src: SpeedTreeRT
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27070 XB1.2.1 ? PC1.2 0x00A27810 PC1.1 0x009FB750 PC1.0 0x009EA0E0 XB1.0 ?.
    static CIdvRandom cDice;
    LeafArray vLeaves;

    for (vector<SLodEntry>::iterator i = m_vPairs.begin( ); i != m_vPairs.end( ); ++i)
    {
        // random call is to randomly remove m_fLeafReductionPercentage of the pairings, resulting in an
        // arbitrary reduction of the leaf count of the next LOD level
        if (cDice.GetUniform(0.0, 1.0) > m_fLeafReductionPercentage)
        {
            CBillboardLeaf* pNewLeaf = i->m_pLeaf->Clone( );

            // adjust position based on new size and origin location
            CVec3 cNewPosition = (i->m_pLeaf->GetPosition( ) + i->m_pLeafMatch->GetPosition( )) * 0.5f;
            const SIdvLeafTexture& sTexture = m_sLeafInfo.m_vLeafTextures[i->m_pLeaf->GetTextureIndex( )];
            float fAdjust = (sTexture.m_cOrigin[1] - 0.5f) * (m_fLeafSizeIncreaseFactor * sTexture.m_cSizeUsed[1] * 0.5f);
            cNewPosition[2] += fAdjust;

            pNewLeaf->SetPosition(cNewPosition);
            pNewLeaf->SetColor((i->m_pLeaf->GetColor( ) + i->m_pLeafMatch->GetColor( )) * 0.5f, false);
            vLeaves.push_back(pNewLeaf);
        }
    }

    return vLeaves;
}

///////////////////////////////////////////////////////////////////////  
//  CLeafLodEngine::FindPairs definition

// Name src: SpeedTreeRT 1.6.0. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CLeafLodEngine::FindPairs(LeafArray vOrigLeafSet)
{
    // initialize an vector of bools parallel to the leaves array (all entries false).  these
    // are used to flag if a leaf has been paired
    vector<bool> vFound(vOrigLeafSet.size( ));
    fill(vFound.begin( ), vFound.end( ), false);

    for (vector<CBillboardLeaf*>::iterator i = vOrigLeafSet.begin( ); i != vOrigLeafSet.end( ); ++i)
    {
        SLodEntry sLod(*i);

        float fShortestDistance = FLT_MAX;
        int nPairedIndex = -1;
        int nSearchIndex = i - vOrigLeafSet.begin( ) + 1;

        // find the closest leaf to *i that:
        //      1. hasn't already been paired 
        //      2. is closer than m_fLeafSpacingTolerance
        for (vector<CBillboardLeaf*>::iterator j = i + 1; j != vOrigLeafSet.end( ) && !vFound[nSearchIndex]; ++j)
        {
            if (!vFound[nSearchIndex])
            {
                float fDistance = (*i)->GetPosition( ).Distance((*j)->GetPosition( ));
                if (fDistance < m_fLeafSpacingTolerance &&
                    fDistance < fShortestDistance)
                {
                    fShortestDistance = fDistance;
                    sLod.m_pLeafMatch = *j;
                    nPairedIndex = nSearchIndex;
                }
            }
            nSearchIndex++;
        }
        
        if (sLod.m_pLeafMatch)
        {
            vFound[nPairedIndex] = true;
            m_vPairs.push_back(sLod); // save each pair for use in BuildNewLeaves()
        }
    }
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8800 XB1.2.1 0x826C0C48 PC1.2 0x0094A6F0 PC1.1 0x009559B0 PC1.0 0x00955770 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8660 XB1.2.1 0x826C0B90 PC1.2 0x0094A5C0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A86C0 XB1.2.1 ? PC1.2 0x0094A620 PC1.1 0x00955740 PC1.0 0x00955500 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8750 XB1.2.1 ? PC1.2 0x0094F0B0 PC1.1 0x00955770 PC1.0 0x00955560 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8720 XB1.2.1 ? PC1.2 0x0094A650 PC1.1 0x009594E0 PC1.0 0x00955530 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8790 XB1.2.1 ? PC1.2 0x0094A680 PC1.1 0x009557C0 PC1.0 0x009555B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A87D0 XB1.2.1 ? PC1.2 0x0094A6C0 PC1.1 0x00955820 PC1.0 0x009555E0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A88D0 XB1.2.1 ? PC1.2 0x0094A7C0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x009CCEC0 XB1.2.1 ? PC1.2 0x009D5C20 PC1.1 0x00997EA0 PC1.0 F0x00997BC0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8CA0 XB1.2.1 0x826C13F8 PC1.2 0x0094AB90 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8E90 XB1.2.1 ? PC1.2 0x0094AD80 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A86F0 XB1.2.1 ? PC1.2 0x0094EFC0 PC1.1 0x00955710 PC1.0 0x009591E0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8980 XB1.2.1 0x826C0F60 PC1.2 0x0094A870 PC1.1 0x00955930 PC1.0 0x009556F0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8D90 XB1.2.1 0x826C14F0 PC1.2 0x0094AC80 PC1.1 - PC1.0 - XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8F30 XB1.2.1 0x826C1660 PC1.2 0x0094AE20 PC1.1 - PC1.0 - XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A9240 XB1.2.1 0x826C19C0 PC1.2 0x0094B130 PC1.1 0x00955EB0 PC1.0 0x00955C70 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8900 XB1.2.1 0x826C0E28 PC1.2 0x0094A7F0 PC1.1 0x009558C0 PC1.0 0x00955610 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F1780 XB1.2.1 0x8259A788 PC1.2 0x0094F3D0 PC1.1 0x009595B0 PC1.0 0x00959420 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8A40 XB1.2.1 0x826C1088 PC1.2 0x0094A930 PC1.1 0x009587D0 PC1.0 F0x00958590 XB1.0 ?.
