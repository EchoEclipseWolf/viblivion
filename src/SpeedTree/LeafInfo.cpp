// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LeafInfo.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: LeafInfo.cpp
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

#include "LibRandom_Source/IdvRandom.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/FileAccess.h"
#include "SpeedTree/StructsInfo.h"
#include "SpeedTree/TreeEngine.h"

const int c_nNumCorners = 4;

///////////////////////////////////////////////////////////////////////  
//  SIdvLeafInfo::SIdvLeafInfo definition
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A5B10 XB1.2.1 ? PC1.2 0x00947A70 PC1.1 0x00952DE0 PC1.0 0x00952BD0 XB1.0 ?.
SIdvLeafInfo::SIdvLeafInfo( ) :
    m_bDimming(true),
    m_fDimmingScalar(1.0f),
    m_eCollisionType(SIdvLeafInfo::TREE),
    m_fSpacingTolerance(0.5f),
    m_fBlossomDistance(0.75f),
    m_fBlossomWeighting(0.8f),
    m_nBlossomLevel(1),
    m_nNumRockingGroups(3),
    m_nNumLeafLodLevels(4),
    m_nNumTextures(0),
    m_pLeafVertexes(NULL),
    m_pLeafTexCoords(NULL),
    m_pTimeOffsets(NULL)
{
}

///////////////////////////////////////////////////////////////////////  
//  SIdvLeafInfo::~SIdvLeafInfo definition

// Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A5B70 XB1.2.1 0x826BDD18 PC1.2 0x00947AD0 PC1.1 0x00952E40 PC1.0 0x00952C30 XB1.0 ?.
SIdvLeafInfo::~SIdvLeafInfo( )
{
    delete[] m_pTimeOffsets;
    m_pTimeOffsets = NULL;

    if (m_pLeafVertexes)
    {
        for (int i = 0; i < m_nNumLeafLodLevels; ++i)
            delete[] m_pLeafVertexes[i];
        delete[] m_pLeafVertexes;
        m_pLeafVertexes = NULL;
    }

    delete[] m_pLeafTexCoords;
    m_pLeafTexCoords = NULL;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvLeafInfo::InitTables definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+;int i; -int; -int; -int).
// FUNCTION PC1.2.1 0x007A5740 XB1.2.1 0x826BD998 PC1.2 0x009476A0 PC1.1 0x00952AC0 PC1.0 0x009528B0 XB1.0 ?.
void SIdvLeafInfo::InitTables(int nNumTextures)
{
    m_nNumTextures = nNumTextures;
    int i;

    // initialize time offsets
    m_pTimeOffsets = new float[m_nNumRockingGroups];
    CIdvRandom cDice;
    for (i = 0; i < m_nNumRockingGroups; ++i)
        m_pTimeOffsets[i] = cDice.GetUniform(0.0, 10000.0);

    // allocate the 2-dimensional m_pLeafTexCoords table - the quantity is
    // determined by
    //     (the four corners of the leaf) *
    //     (2, both the S & T coordinates) *
    //     (2, for leaf textures that are vertically flipped) *
    //      (number of leaf textures)

    m_pLeafTexCoords = new float[4 * 2 * 2 * nNumTextures];
    float* pTexCoord = m_pLeafTexCoords;

    // initialize values to something reasonable
    for (i = 0; i < 2 * nNumTextures; ++i)
    {
        *pTexCoord++ = 0.0f;
        *pTexCoord++ = 1.0f;
        *pTexCoord++ = 1.0f;
        *pTexCoord++ = 1.0f;
        *pTexCoord++ = 1.0f;
        *pTexCoord++ = 0.0f;
        *pTexCoord++ = 0.0f;
        *pTexCoord++ = 0.0f;
    }

    // allocate billboarded array, one for each LOD
    m_pLeafVertexes = new float*[m_nNumLeafLodLevels];

    // quantity of each LOD is determined by
    //     (number of textures) *
    //     (2, for the leaf textures that are vertically flipped) *
    //     (number of unique rocking groups) *
    //     (4, number of corners in one leaf) *
    //     (4, the x, y, z coordinate + one pad for efficient vertex shader use)
    int nTotalSize = (nNumTextures * 2) * m_nNumRockingGroups * (4 * 4);
    for (i = 0; i < m_nNumLeafLodLevels; ++i)
    {
        m_pLeafVertexes[i] = new float[nTotalSize];
        for (int j = 0; j < nTotalSize; ++j)
            m_pLeafVertexes[i][j] = 0.0f;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvLeafInfo::Parse definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6020 XB1.2.1 0x826BE3B0 PC1.2 0x00947F80 PC1.1 0x00953380 PC1.0 0x00953170 XB1.0 ?.
void SIdvLeafInfo::Parse(CTreeFileAccess& cFile)
{
    int nToken = cFile.ParseToken( );
    do
    {
        switch (nToken)
        {
            case File_Leaf_Blossom_Distance:
                m_fBlossomDistance = cFile.ParseFloat( );
                break;
            case File_Leaf_Blossom_Level:
                m_nBlossomLevel = cFile.ParseInt( );
                break;
            case File_Leaf_Blossom_Weighting:
                m_fBlossomWeighting = cFile.ParseFloat( );
                break;
            case File_Leaf_ColorShift:
                (void) cFile.ParseBool( ); // color shift is no longer used
                break;
            case File_Leaf_ColorShiftScalar:
                (void) cFile.ParseFloat( ); // color shift scalar is no longer used
                break;
            case File_Leaf_Dimming:
                m_bDimming = cFile.ParseBool( );
                break;
            case File_Leaf_DimmingScalar:
                m_fDimmingScalar = cFile.ParseFloat( );
                break;
            case File_Leaf_LightScalar:
                (void) cFile.ParseFloat( ); // light scalar is no longer used
                break;
            case File_Leaf_Lit:
                (void) cFile.ParseBool( ); // leaf lit is no longer used
                break;
            case File_Leaf_SpacingTolerance:
                m_fSpacingTolerance = cFile.ParseFloat( );
                break;
            case File_Leaf_CollisionDetection:
                m_eCollisionType = static_cast<SIdvLeafInfo::ECollisionType>(cFile.ParseInt( ));
                break;
            case File_BeginSingleLeafInfo:
            {
                nToken = cFile.ParseToken( ); // File_LeafLevelCount
                int nCount = cFile.ParseInt( );
                m_vLeafTextures.clear( );
                m_vLeafTextures.resize(nCount);
                for (int i = 0; i < nCount; ++i)
                {
                    SIdvLeafTexture sLeaf;
                    nToken = cFile.ParseToken( ); // skip File_BeginLeafLevel
                    nToken = cFile.ParseToken( );
                    do
                    {
                        switch (nToken)
                        {
                            case File_Leaf_Blossom:
                                sLeaf.m_bBlossom = cFile.ParseBool( );
                                break;
                            case File_Leaf_Color:
                                sLeaf.m_cColor = cFile.ParseVector3( );
                                break;
                            case File_Leaf_ColorVariance:
                                sLeaf.m_fColorVariance = cFile.ParseFloat( );
                                break;
                            case File_Leaf_Filename:
                                sLeaf.m_strFilename = cFile.ParseString( );
                                sLeaf.m_strFilename = sLeaf.m_strFilename.NoPath( );
                                break;
                            case File_Leaf_Origin:
                                sLeaf.m_cOrigin = cFile.ParseVector3( );
                                break;
                            case File_Leaf_Size:
                                sLeaf.m_cSize = cFile.ParseVector3( );
                                break;
                            case File_Leaf_SizeUsed:
                                sLeaf.m_cSizeUsed = cFile.ParseVector3( );
                                break;
                            case File_Leaf_Ratio:
                                static_cast<void>(cFile.ParseFloat( ));
                                break;
                            default:
                                throw(IdvFileError("malformed single leaf information"));
                                break;
                        }
                        nToken = cFile.ParseToken( );
                    } while (nToken != File_EndLeafLevel);

                    m_vLeafTextures[i] = sLeaf;
                }
                nToken = cFile.ParseToken( ); // File_EndLeafInfo
            }
                break;
            default:
                throw(IdvFileError("malformed general leaf information"));
        }
        nToken = cFile.ParseToken( );
    } while (nToken != File_EndGeneralLeafInfo);
}

///////////////////////////////////////////////////////////////////////  
//  SIdvLeafInfo::Save definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvLeafInfo::Save(CTreeFileAccess& cFile) const
{
    cFile.SaveToken(File_BeginGeneralLeafInfo);

    cFile.SaveToken(File_Leaf_Blossom_Distance);
    cFile.SaveFloat(m_fBlossomDistance);

    cFile.SaveToken(File_Leaf_Blossom_Level);
    cFile.SaveInt(m_nBlossomLevel);

    cFile.SaveToken(File_Leaf_Blossom_Weighting);
    cFile.SaveFloat(m_fBlossomWeighting);

    cFile.SaveToken(File_Leaf_ColorShift);
    cFile.SaveBool(false); // color shift is no longer used

    cFile.SaveToken(File_Leaf_ColorShiftScalar);
    cFile.SaveFloat(-1.0f); // color shift scalar is no longer used

    cFile.SaveToken(File_Leaf_Dimming);
    cFile.SaveBool(m_bDimming);

    cFile.SaveToken(File_Leaf_DimmingScalar);
    cFile.SaveFloat(m_fDimmingScalar);

    cFile.SaveToken(File_Leaf_LightScalar);
    cFile.SaveFloat(-1.0f); // leaf light scalar is no longer used

    cFile.SaveToken(File_Leaf_Lit);
    cFile.SaveBool(false); // leaf lit is no longer used

    cFile.SaveToken(File_Leaf_SpacingTolerance);
    cFile.SaveFloat(m_fSpacingTolerance);

    cFile.SaveToken(File_Leaf_CollisionDetection);
    cFile.SaveInt(m_eCollisionType);

    // Save the individual textures
    cFile.SaveToken(File_BeginSingleLeafInfo);

    cFile.SaveToken(File_LeafLevelCount);
    cFile.SaveInt(m_vLeafTextures.size( ));
    for (unsigned int i = 0; i < m_vLeafTextures.size( ); ++i)
    {
        const SIdvLeafTexture& sLeaf = m_vLeafTextures[i];

        cFile.SaveToken(File_BeginLeafLevel);

        cFile.SaveToken(File_Leaf_Blossom);
        cFile.SaveBool(sLeaf.m_bBlossom);

        cFile.SaveToken(File_Leaf_Color);
        cFile.SaveVector3(sLeaf.m_cColor);

        cFile.SaveToken(File_Leaf_ColorVariance);
        cFile.SaveFloat(sLeaf.m_fColorVariance);

        cFile.SaveToken(File_Leaf_Filename);
        cFile.SaveString(sLeaf.m_strFilename);

        cFile.SaveToken(File_Leaf_Origin);
        cFile.SaveVector3(sLeaf.m_cOrigin);

        cFile.SaveToken(File_Leaf_Size);
        cFile.SaveVector3(sLeaf.m_cSize);

        cFile.SaveToken(File_Leaf_SizeUsed);
        cFile.SaveVector3(sLeaf.m_cSizeUsed);

        float fRatio = 1.0f;
        if (sLeaf.m_cSize[0] > 0.0f)
            fRatio = sLeaf.m_cSize[1] / sLeaf.m_cSize[0];
        cFile.SaveToken(File_Leaf_Ratio);
        cFile.SaveFloat(fRatio);

        cFile.SaveToken(File_EndLeafLevel);
    }
    cFile.SaveToken(File_EndSingleLeafInfo);

    cFile.SaveToken(File_EndGeneralLeafInfo);
}

// FUNCTION PC1.2.1 0x007A25F0 XB1.2.1 ? PC1.2 0x009445C0 PC1.1 0x0094FE10 PC1.0 0x0094FC00 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A5910 XB1.2.1 0x826BE308 PC1.2 0x00947870 PC1.1 0x00953310 PC1.0 0x00953100 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A2560 XB1.2.1 0x826BAAD8 PC1.2 0x009444B0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3440 XB1.2.1 ? PC1.2 0x00945440 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A45A0 XB1.2.1 ? PC1.2 0x00946500 PC1.1 0x00951270 PC1.0 0x00951060 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A2850 XB1.2.1 0x826BAE40 PC1.2 0x00944850 PC1.1 0x00950030 PC1.0 0x0094FE20 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3470 XB1.2.1 0x826BB8D8 PC1.2 0x00945470 PC1.1 0x00950B00 PC1.0 0x009508F0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3230 XB1.2.1 0x826BB848 PC1.2 0x00945230 PC1.1 0x009508D0 PC1.0 0x009506C0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3B80 XB1.2.1 0x826BC088 PC1.2 0x00945AE0 PC1.1 0x00950E30 PC1.0 0x00950C20 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A45C0 XB1.2.1 ? PC1.2 0x00946520 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A4B80 XB1.2.1 0x826BCE30 PC1.2 0x00946AE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A4BF0 XB1.2.1 ? PC1.2 0x00946B50 PC1.1 0x009512F0 PC1.0 0x009510E0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A4C20 XB1.2.1 0x826BCED8 PC1.2 0x00946B80 PC1.1 0x009512A0 PC1.0 0x00951090 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5970 XB1.2.1 ? PC1.2 0x009478D0 PC1.1 0x00952C60 PC1.0 0x00952A50 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5A50 XB1.2.1 0x826BDBD8 PC1.2 0x009479B0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5AA0 XB1.2.1 ? PC1.2 0x00947A00 PC1.1 0x00952F00 PC1.0 0x00952CF0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5AE0 XB1.2.1 ? PC1.2 0x00947A40 PC1.1 0x00952C90 PC1.0 0x00952A80 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5F00 XB1.2.1 0x826BE180 PC1.2 0x00947E60 PC1.1 0x00953230 PC1.0 0x00953020 XB1.0 ?.


// Template code the callers above emit, named by their call sites.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A59A0 XB1.2.1 ? PC1.2 0x00947900 PC1.1 0x00952CD0 PC1.0 0x00952AC0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A36B0 XB1.2.1 0x826BBC18 PC1.2 0x00945610 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A5C00 XB1.2.1 0x826BDDD0 PC1.2 0x00947B60 PC1.1 0x00952F30 PC1.0 0x00952D20 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3BD0 XB1.2.1 0x826BDC40 PC1.2 0x00945B30 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
