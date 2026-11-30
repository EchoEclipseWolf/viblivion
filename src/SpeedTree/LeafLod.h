// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LeafLod.h).
///////////////////////////////////////////////////////////////////////  
//         Name: LeafLod.h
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
#include "SpeedTree/StructsInfo.h"
#include "TreeEngine.h"
typedef vector<CBillboardLeaf*> LeafArray;
#pragma warning (disable : 4512)

///////////////////////////////////////////////////////////////////////  
//  class CLeafLodEngine declaration
//
//  Given a set of billboard leaves (CBillboardLeaf), this class will
//  construct a set of fewer, larger leaves for an appropriate LOD
//  step down.

// Type location src: OR PDB.
// CLASS CLeafLodEngine. Name src: SpeedTreeRT 1.6.0
class CLeafLodEngine
{

        ///////////////////////////////////////////////////////////////////////  
        //  internal struct SLodEntry definition

        // Type location src: FNV PDB.
        // CLASS SLodEntry. Name src: SpeedTreeRT 1.6.0
        struct SLodEntry
        {
            // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
            SLodEntry(const CBillboardLeaf* pLeaf) :
                m_pLeaf(pLeaf),
                m_pLeafMatch(NULL)
            {
            }

            const CBillboardLeaf*   m_pLeaf;                // main leaf. Name src: SpeedTreeRT 1.6.0
            CBillboardLeaf*         m_pLeafMatch;           // leaf paired with the main leaf. Name src: SpeedTreeRT 1.6.0
        };

    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A8F00 XB1.2.1 ? PC1.2 0x0094ADF0 PC1.1 0x00955C70 PC1.0 0x00955A30 XB1.0 ?.
        CLeafLodEngine(const SIdvLeafInfo& sLeafInfo, float fSpacingTolerance, float fLeafReductionPercentage, float fSizeIncreaseFactor);

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A9740 XB1.2.1 0x826C1EC8 PC1.2 0x0094B630 PC1.1 0x00956140 PC1.0 0x00955F00 XB1.0 ?.
        LeafArray               ComputeNextLevel(LeafArray vOrigLeafSet);

    private:
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A8FC0 XB1.2.1 0x826C1718 PC1.2 0x0094AEB0 PC1.1 0x00955CA0 PC1.0 0x00955A60 XB1.0 ?.
        LeafArray               BuildNewLeaves(void);
        // Name src: SpeedTreeRT 1.6.0. Args & locals src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                    FindPairs(LeafArray vOrigLeafSet);

        vector<SLodEntry>       m_vPairs;                       // list of leaf pairs that will combined into one larger leaf. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafSpacingTolerance;        // don't pick leaves any further apart than this distance. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafReductionPercentage;     // controls what percentage of leaves are removed at each LOD level. Name src: SpeedTreeRT 1.6.0
        const SIdvLeafInfo&     m_sLeafInfo;                    // contains leaf sizes, origins, etc. Name src: SpeedTreeRT 1.6.0
        float                   m_fLeafSizeIncreaseFactor;      // determines how much the size of reduced leaf set is increased. Name src: SpeedTreeRT 1.6.0
};
