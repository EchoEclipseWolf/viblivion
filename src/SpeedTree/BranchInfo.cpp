// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/BranchInfo.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: BranchInfo.cpp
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

#include "SpeedTree/StructsInfo.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/FileAccess.h"
#include "SpeedTree/TreeEngine.h"

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SIdvBranchInfo definition

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7610 XB1.2.1 0x826BF9F0 PC1.2 0x00949570 PC1.1 0x00954830 PC1.0 0x00954620 XB1.0 ?.
SIdvBranchInfo::SIdvBranchInfo( ) :
    m_nCrossSectionSegments(6),
    m_nSegments(3),
    m_fFirstBranch(0.3f),
    m_fLastBranch(1.0f),
    m_fFrequency(0.3f),
    m_fSTile(1.0f),
    m_fTTile(1.0f),
    m_bSTileAbsolute(true),
    m_bTTileAbsolute(false),
    m_pDisturbance(NULL),
    m_pGravity(NULL),
    m_pFlexibility(NULL),
    m_pFlexibilityScale(NULL),
    m_pLength(NULL),
    m_pRadius(NULL),
    m_pRadiusScale(NULL),
    m_pStartAngle(NULL),
    m_pAngleProfile(NULL),
    m_bRandomTCoordOffset(false),
    m_fTwist(0.0f),
    m_fSegmentPackingExponent(1.0f),
    m_nNumFlares(0),
    m_fFlareBalance(1.0f),
    m_fRadialInfluence(30.0f),
    m_fRadialInfluenceVariance(10.0f),
    m_fRadialExponent(1.0f),
    m_fRadialDistance(0.5f),
    m_fRadialVariance(0.25f),
    m_fLengthDistance(0.3f),
    m_fLengthVariance(0.1f),
    m_fLengthExponent(1.0f)
{
    // use default splines
    m_pFlexibility = new CIdvBezierSpline;
    m_pGravity = new CIdvBezierSpline;
    m_pRadius = new CIdvBezierSpline;
    m_pStartAngle = new CIdvBezierSpline;
    m_pRadiusScale = new CIdvBezierSpline;
    m_pLength = new CIdvBezierSpline;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SIdvBranchInfo definition

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SIdvBranchInfo::SIdvBranchInfo(const SIdvBranchInfo& sRight)
{
    *this = sRight;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::~SIdvBranchInfo definition
// Args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7800 XB1.2.1 0x826BFBC0 PC1.2 0x00949760 PC1.1 0x00954A00 PC1.0 0x009547F0 XB1.0 ?.
SIdvBranchInfo::~SIdvBranchInfo( )
{
    delete m_pFlexibility;
    delete m_pFlexibilityScale;
    delete m_pGravity;
    delete m_pDisturbance;
    delete m_pStartAngle;
    delete m_pRadius;
    delete m_pRadiusScale;
    delete m_pLength;
    delete m_pAngleProfile;

    // set to NULL to force run-time error is class is accessed
    // after deletion
    m_pFlexibility = NULL;
    m_pFlexibilityScale = NULL;
    m_pGravity = NULL;
    m_pDisturbance = NULL;
    m_pStartAngle = NULL;
    m_pRadius = NULL;
    m_pRadiusScale = NULL;
    m_pLength = NULL;
    m_pAngleProfile = NULL;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::operator= definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SIdvBranchInfo& SIdvBranchInfo::operator=(const SIdvBranchInfo& sInfo)
{
    if (&sInfo != this)
    {
        delete m_pDisturbance;
        m_pDisturbance = new CIdvBezierSpline;
        if (sInfo.m_pDisturbance)
            *m_pDisturbance = *sInfo.m_pDisturbance;

        delete m_pGravity;
        m_pGravity = new CIdvBezierSpline;
        if (sInfo.m_pGravity)
            *m_pGravity = *sInfo.m_pGravity;

        delete m_pFlexibility;
        m_pFlexibility = new CIdvBezierSpline;
        if (sInfo.m_pFlexibility)
            *m_pFlexibility = *sInfo.m_pFlexibility;

        delete m_pFlexibilityScale;
        m_pFlexibilityScale = new CIdvBezierSpline;
        if (sInfo.m_pFlexibilityScale)
            *m_pFlexibilityScale = *sInfo.m_pFlexibilityScale;

        delete m_pLength;
        m_pLength = new CIdvBezierSpline;
        if (sInfo.m_pLength)
            *m_pLength = *sInfo.m_pLength;

        delete m_pRadius;
        m_pRadius = new CIdvBezierSpline;
        if (sInfo.m_pRadius)
            *m_pRadius = *sInfo.m_pRadius;

        delete m_pRadiusScale;
        m_pRadiusScale = new CIdvBezierSpline;
        if (sInfo.m_pRadiusScale)
            *m_pRadiusScale = *sInfo.m_pRadiusScale;

        delete m_pStartAngle;
        m_pStartAngle = new CIdvBezierSpline;
        if (sInfo.m_pStartAngle)
            *m_pStartAngle = *sInfo.m_pStartAngle;

        delete m_pAngleProfile;
        m_pAngleProfile = new CIdvBezierSpline;
        if (sInfo.m_pAngleProfile)
            *m_pAngleProfile = *sInfo.m_pAngleProfile;

        // resolution-specifiers
        m_nCrossSectionSegments = sInfo.m_nCrossSectionSegments;
        m_nSegments = sInfo.m_nSegments;

        // branch generation
        m_fFirstBranch = sInfo.m_fFirstBranch;
        m_fLastBranch = sInfo.m_fLastBranch;
        m_fFrequency = sInfo.m_fFrequency;

        // tiling/texture controls
        m_fSTile = sInfo.m_fSTile;
        m_fTTile = sInfo.m_fTTile;
        m_bSTileAbsolute = sInfo.m_bSTileAbsolute;
        m_bTTileAbsolute = sInfo.m_bTTileAbsolute;
        m_bRandomTCoordOffset = sInfo.m_bRandomTCoordOffset;
        m_fTwist = sInfo.m_fTwist;

        // base flaring controls
        m_fSegmentPackingExponent = sInfo.m_fSegmentPackingExponent;
        m_nNumFlares = sInfo.m_nNumFlares;
        m_fFlareBalance = sInfo.m_fFlareBalance;
        m_fRadialInfluence = sInfo.m_fRadialInfluence;
        m_fRadialInfluenceVariance = sInfo.m_fRadialInfluenceVariance;
        m_fRadialExponent = sInfo.m_fRadialExponent;
        m_fRadialDistance = sInfo.m_fRadialDistance;
        m_fRadialVariance = sInfo.m_fRadialVariance;
        m_fLengthDistance = sInfo.m_fLengthDistance;
        m_fLengthVariance = sInfo.m_fLengthVariance;
        m_fLengthExponent = sInfo.m_fLengthExponent;
    }

    return *this;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::Parse definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7900 XB1.2.1 0x826BFD18 PC1.2 0x00949860 PC1.1 0x00954B00 PC1.0 0x009548F0 XB1.0 ?.
SIdvBranchInfo* SIdvBranchInfo::Parse(CTreeFileAccess& cFile)
{
    SIdvBranchInfo* pInfo = new SIdvBranchInfo;

    int nToken = cFile.ParseToken( );
    if (nToken != File_BeginBranchLevel)
        throw(IdvFileError("malformed branch data"));

    nToken = cFile.ParseToken( );
    do
    {
        switch (nToken)
        {
            case File_Branch_Disturbance:
                pInfo->SetDisturbance(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_EndAngle:
                pInfo->SetGravity(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_Flexibility:
                pInfo->SetFlexibility(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_FlexibilityScale:
                pInfo->SetFlexibilityScale(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_AngleProfile:
                pInfo->SetAngleProfile(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_Length:
                pInfo->SetLength(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_Radius:
                pInfo->SetRadius(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_RadiusScale:
                pInfo->SetRadiusScale(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_StartAngle:
                pInfo->SetStartAngle(cFile.ParseBranchParameter( ));
                break;
            case File_Branch_CrossSectionSegments:
                pInfo->m_nCrossSectionSegments = cFile.ParseInt( );
                break;
            case File_Branch_Segments:
                pInfo->m_nSegments = cFile.ParseInt( );
                break;
            case File_Branch_FirstBranch:
                pInfo->m_fFirstBranch = cFile.ParseFloat( );
                break;
            case File_Branch_LastBranch:
                pInfo->m_fLastBranch = cFile.ParseFloat( );
                break;
            case File_Branch_Frequency:
                pInfo->m_fFrequency = cFile.ParseFloat( );
                break;
            case File_Branch_STile:
                pInfo->m_fSTile = cFile.ParseFloat( );
                break;
            case File_Branch_TTile:
                pInfo->m_fTTile = cFile.ParseFloat( );
                break;
            case File_Branch_STileAbsolute:
                pInfo->m_bSTileAbsolute = cFile.ParseBool( );
                break;
            case File_Branch_TTileAbsolute:
                pInfo->m_bTTileAbsolute = cFile.ParseBool( );
                break;
            default:
                throw(IdvFileError("malformed general branch information"));
        }
        nToken = cFile.ParseToken( );
    } while (nToken != File_EndBranchLevel);

    return pInfo;
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::Save definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::Save(CTreeFileAccess& cFile) const
{
    cFile.SaveToken(File_Branch_Disturbance);
    cFile.SaveBranchParameter(m_pDisturbance);

    cFile.SaveToken(File_Branch_EndAngle);
    cFile.SaveBranchParameter(m_pGravity);

    cFile.SaveToken(File_Branch_Flexibility);
    cFile.SaveBranchParameter(m_pFlexibility);

    cFile.SaveToken(File_Branch_FlexibilityScale);
    cFile.SaveBranchParameter(m_pFlexibilityScale);

    cFile.SaveToken(File_Branch_Length);
    cFile.SaveBranchParameter(m_pLength);

    cFile.SaveToken(File_Branch_Radius);
    cFile.SaveBranchParameter(m_pRadius);

    cFile.SaveToken(File_Branch_RadiusScale);
    cFile.SaveBranchParameter(m_pRadiusScale);

    cFile.SaveToken(File_Branch_StartAngle);
    cFile.SaveBranchParameter(m_pStartAngle);

    cFile.SaveToken(File_Branch_CrossSectionSegments);
    cFile.SaveInt(m_nCrossSectionSegments);

    cFile.SaveToken(File_Branch_Segments);
    cFile.SaveInt(m_nSegments);

    cFile.SaveToken(File_Branch_FirstBranch);
    cFile.SaveFloat(m_fFirstBranch);

    cFile.SaveToken(File_Branch_LastBranch);
    cFile.SaveFloat(m_fLastBranch);

    cFile.SaveToken(File_Branch_Frequency);
    cFile.SaveFloat(m_fFrequency);

    cFile.SaveToken(File_Branch_STile);
    cFile.SaveFloat(m_fSTile);

    cFile.SaveToken(File_Branch_TTile);
    cFile.SaveFloat(m_fTTile);

    cFile.SaveToken(File_Branch_STileAbsolute);
    cFile.SaveBool(m_bSTileAbsolute);

    cFile.SaveToken(File_Branch_TTileAbsolute);
    cFile.SaveBool(m_bTTileAbsolute);

    cFile.SaveToken(File_Branch_AngleProfile);
    cFile.SaveBranchParameter(m_pAngleProfile);
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetDisturbance definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetDisturbance(CIdvBezierSpline* pSpline)
{
    if (m_pDisturbance != pSpline)
    {
        delete m_pDisturbance;
        m_pDisturbance = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetGravity definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetGravity(CIdvBezierSpline* pSpline)
{
    if (m_pGravity != pSpline)
    {
        delete m_pGravity;
        m_pGravity = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetFlexibility definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetFlexibility(CIdvBezierSpline* pSpline)
{
    if (m_pFlexibility != pSpline)
    {
        delete m_pFlexibility;
        m_pFlexibility = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetFlexibilityScale definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetFlexibilityScale(CIdvBezierSpline* pSpline)
{
    if (m_pFlexibilityScale != pSpline)
    {
        delete m_pFlexibilityScale;
        m_pFlexibilityScale = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetLength definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetLength(CIdvBezierSpline* pSpline)
{
    if (m_pLength != pSpline)
    {
        delete m_pLength;
        m_pLength = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetRadius definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetRadius(CIdvBezierSpline* pSpline)
{
    if (m_pRadius != pSpline)
    {
        delete m_pRadius;
        m_pRadius = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetRadiusScale definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetRadiusScale(CIdvBezierSpline* pSpline)
{
    if (m_pRadiusScale != pSpline)
    {
        delete m_pRadiusScale;
        m_pRadiusScale = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetStartAngle definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetStartAngle(CIdvBezierSpline* pSpline)
{
    if (m_pStartAngle != pSpline)
    {
        delete m_pStartAngle;
        m_pStartAngle = pSpline;
    }
}

///////////////////////////////////////////////////////////////////////  
//  SIdvBranchInfo::SetAngleProfile definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void SIdvBranchInfo::SetAngleProfile(CIdvBezierSpline* pSpline)
{
    if (m_pAngleProfile != pSpline)
    {
        delete m_pAngleProfile;
        m_pAngleProfile = pSpline;
    }
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784180 XB1.2.1 ? PC1.2 0x009252F0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784880 XB1.2.1 ? PC1.2 0x009259F0 PC1.1 0x00934E60 PC1.0 0x00934CF0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007849F0 XB1.2.1 ? PC1.2 0x00925B60 PC1.1 0x00935610 PC1.0 0x00935480 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784AC0 XB1.2.1 0x826973F0 PC1.2 0x00925DE0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784BF0 XB1.2.1 0x82697610 PC1.2 0x00925EE0 PC1.1 ? PC1.0 ? XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785C50 XB1.2.1 0x82699090 PC1.2 0x00926FB0 PC1.1 0x00936B10 PC1.0 0x009369B0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00785580 XB1.2.1 0x82698680 PC1.2 0x00937030 PC1.1 0x00936590 PC1.0 0x00936430 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785400 XB1.2.1 0x826983C0 PC1.2 0x00926890 PC1.1 0x00936400 PC1.0 0x009362A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784FA0 XB1.2.1 0x82697AB0 PC1.2 0x00926270 PC1.1 0x00935D40 PC1.0 0x00935BE0 XB1.0 ?.
