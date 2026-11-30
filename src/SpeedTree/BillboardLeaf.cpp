// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/BillboardLeaf.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: BillboardLeaf.cpp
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

#include <fstream>
#include <locale>
#include <new>
#include "SpeedTree/BillboardLeaf.h"
#include "SpeedTree/TreeEngine.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/FileAccess.h"
#include <stdexcept>
#include <streambuf>
#include <string>

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::CBillboardLeaf definition
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7D10 XB1.2.1 0x826C0138 PC1.2 0x00949C70 PC1.1 0x00954ED0 PC1.0 0x00954CC0 XB1.0 ?.
CBillboardLeaf::CBillboardLeaf(const CVec3& cPos, short nColorScale, int nAngleIndex, float fWindWeight, int nWindGroup) :
    m_ucAngleIndex(static_cast<unsigned char>(nAngleIndex)),
    m_ucColorScale(static_cast<unsigned char>(nColorScale)),
    m_fWindWeight(fWindWeight),
    m_nWindGroup(nWindGroup),
    m_ucTextureIndex(0u),
    m_lColor(0xffffffff) // white and opaque (0xrrggbbaa)
{
    m_cPosition = cPos;
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::CBillboardLeaf definition
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7D80 XB1.2.1 0x826C01E8 PC1.2 0x00949CE0 PC1.1 0x00954F40 PC1.0 0x00954D30 XB1.0 ?.
CBillboardLeaf::CBillboardLeaf( ) :
    m_ucAngleIndex(0u),
    m_ucColorScale(0u),
    m_fWindWeight(0.0f),
    m_nWindGroup(0),
    m_ucTextureIndex(0u),
    m_lColor(0xffffffff) // white and opaque (0xrrggbbaa)
{
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::AdjustStaticLighting definition
//
//  This function darkens the leaf color depending on the angle of incidence
//  between two vectors:
//
//          vector1 = (leaf_pos - tree_center)
//          vector2 = (light_pos - tree_center)
//
//  This acts as a sort of phong illumination model on the tree's leaf cloud.
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A8090 XB1.2.1 0x826C0580 PC1.2 0x00949FF0 PC1.1 0x00955230 PC1.0 0x00955020 XB1.0 ?.
void CBillboardLeaf::AdjustStaticLighting(const CVec3& cTreeCenter, const CVec3& cLightPos, float fLightScalar)
{
    CVec3 cLeafAngle = m_cPosition - cTreeCenter;
    cLeafAngle.Normalize( );

    CVec3 cLightAngle = cLightPos - cTreeCenter;
    cLightAngle.Normalize( );

    float fAngleBetween = cosf(cLeafAngle.AngleBetween(cLightAngle));
    float fLightAdjust = VecInterpolate(fLightScalar, 1.0f, (fAngleBetween + 1.0f) * 0.5f);

    SetColor(GetColor( ) * fLightAdjust);
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::operator= definition
// Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007A7DD0 XB1.2.1 0x826C0270 PC1.2 0x00949D30 PC1.1 0x00954F90 PC1.0 0x00954D80 XB1.0 ?.
const CBillboardLeaf& CBillboardLeaf::operator=(const CBillboardLeaf& cRight)
{
    if (&cRight != this)
    {
        CIdvCamera::operator=(cRight);

        m_ucAngleIndex = cRight.m_ucAngleIndex;
        m_lColor = cRight.m_lColor;
        m_ucColorScale = cRight.m_ucColorScale;
        m_cNormal = cRight.m_cNormal;
        m_ucTextureIndex = cRight.m_ucTextureIndex;
        m_fWindWeight = cRight.m_fWindWeight;
        m_nWindGroup = cRight.m_nWindGroup;

        // bump mapping
        m_cTangent = cRight.m_cTangent;
        m_cBinormal = cRight.m_cBinormal;
    }

    return *this;
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::Clone definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7E50 XB1.2.1 0x826C0348 PC1.2 0x00949DB0 PC1.1 0x00955010 PC1.0 0x00954E00 XB1.0 ?.
CBillboardLeaf* CBillboardLeaf::Clone(void) const
{
    CBillboardLeaf* pClone = new CBillboardLeaf;
    *pClone = *this;

    return pClone;
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::GetColor definition
//
//  Converts from the internal long representation to a 3-float RGB value.
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7EC0 XB1.2.1 0x826C03A8 PC1.2 0x00949E20 PC1.1 0x00955070 PC1.0 0x00954E60 XB1.0 ?.
CVec3 CBillboardLeaf::GetColor(void) const
{
    return CVec3(((m_lColor & 0x000000ff) >> 0) / 255.0f,
                 ((m_lColor & 0x0000ff00) >> 8) / 255.0f,
                 ((m_lColor & 0x00ff0000) >> 16) / 255.0f);
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::SetColor definition
//
//  To simulate shadow effects, leaves that are closer to the center of the
//  tree are darkened.  This darken scalar value is stored in m_chColorScale and
//  ranges from 0 to 255.
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7F10 XB1.2.1 0x826C0408 PC1.2 0x00949E70 PC1.1 0x009550C0 PC1.0 0x00954EB0 XB1.0 ?.
void CBillboardLeaf::SetColor(const CVec3& cColor, bool bApplyDimming)
{
    CVec3 cScaledColor = cColor;
    if (bApplyDimming)
        cScaledColor *= m_ucColorScale / 255.0f;

    for (int i = 0; i < 3; ++i)
    {
        if (cScaledColor[i] > 1.0f)
            cScaledColor[i] = 1.0f;
        if (cScaledColor[i] < 0.0f)
            cScaledColor[i] = 0.0f;
    }

    m_lColor = (int(cScaledColor[0] * 255.0f) << 0) +
               (int(cScaledColor[1] * 255.0f) << 8) +
               (int(cScaledColor[2] * 255.0f) << 16) +
               0xff000000;
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::Save definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CBillboardLeaf::Save(CTreeFileAccess& cFile) const
{
    cFile.SaveToken(File_BeginBillboardLeaf);

    cFile.SaveToken(File_BillboardLeaf_Color);
    cFile.SaveLong(m_lColor);

    cFile.SaveToken(File_BillboardLeaf_AngleIndex);
    cFile.SaveByte(m_ucAngleIndex);

    cFile.SaveToken(File_BillboardLeaf_ColorScale);
    cFile.SaveByte(m_ucColorScale);

    cFile.SaveToken(File_BillboardLeaf_Normal);
    cFile.SaveVector3(m_cNormal);

    cFile.SaveToken(File_BillboardLeaf_TextureIndex);
    cFile.SaveByte(m_ucTextureIndex);

    cFile.SaveToken(File_BillboardLeaf_WindWeight);
    cFile.SaveByte(static_cast<unsigned char>(255.0f * m_fWindWeight));

    cFile.SaveToken(File_BillboardLeaf_WindGroup);
    cFile.SaveInt(m_nWindGroup);

    cFile.SaveToken(File_BillboardLeaf_Pos);
    cFile.SaveVector3(GetPosition( ));

    cFile.SaveToken(File_BillboardLeaf_TimeOffset);
    cFile.SaveFloat(0.0f); // this member var was removed (m_fTimeOffset)

    cFile.SaveToken(File_EndBillboardLeaf);
}

///////////////////////////////////////////////////////////////////////  
//  CBillboardLeaf::Parse definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A8250 XB1.2.1 0x826C0718 PC1.2 0x0094A1B0 PC1.1 0x00955380 PC1.0 0x00955170 XB1.0 ?.
CBillboardLeaf* CBillboardLeaf::Parse(CTreeFileAccess& cFile)
{
    CBillboardLeaf* pLeaf = new CBillboardLeaf;

    int nToken = cFile.ParseToken( );
    do
    {
        switch (nToken)
        {
            case File_BillboardLeaf_Color:
                pLeaf->m_lColor = cFile.ParseLong( );
                break;
            case File_BillboardLeaf_AngleIndex:
                pLeaf->m_ucAngleIndex = cFile.ParseByte( );
                break;
            case File_BillboardLeaf_ColorScale:
                pLeaf->m_ucColorScale = cFile.ParseByte( );
                break;
            case File_BillboardLeaf_Normal:
                pLeaf->m_cNormal = cFile.ParseVector3( );
                break;
            case File_BillboardLeaf_TextureIndex:
                pLeaf->m_ucTextureIndex = cFile.ParseByte( );
                break;
            case File_BillboardLeaf_WindWeight:
                pLeaf->m_fWindWeight = cFile.ParseByte( ) / 255.0f;
                break;
            case File_BillboardLeaf_WindGroup:
                pLeaf->m_nWindGroup = cFile.ParseInt( );
                break;
            case File_BillboardLeaf_Pos:
                pLeaf->SetPosition(cFile.ParseVector3( ));
                break;
            case File_BillboardLeaf_TimeOffset:
                (void) cFile.ParseFloat( ); // m_fTimeOffset was removed
                break;
            default:
                throw(IdvFileError("malformed billboard leaf"));
        }
        nToken = cFile.ParseToken( );
    } while (nToken != File_EndBillboardLeaf);

    return pLeaf;
}

// FUNCTION PC1.2.1 0x007A8070 XB1.2.1 0x826C0530 PC1.2 0x00949FD0 PC1.1 0x00955200 PC1.0 0x00954FF0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00789790 XB1.2.1 0x8269CE70 PC1.2 0x0092ACE0 PC1.1 0x00939EB0 PC1.0 0x00939D50 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F6AF0 XB1.2.1 0x825A0B30 PC1.2 0x00925BE0 PC1.1 0x00935690 PC1.0 0x00935530 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F6CA0 XB1.2.1 0x825A0CD8 PC1.2 0x00925CE0 PC1.1 0x00935780 PC1.0 0x00935620 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F8430 XB1.2.1 0x825A2EA8 PC1.2 0x0092A4A0 PC1.1 0x00939690 PC1.0 0x00939550 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F8D30 XB1.2.1 0x825A3650 PC1.2 0x0092A630 PC1.1 0x00939860 PC1.0 0x00939720 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788A80 XB1.2.1 0x8269C080 PC1.2 0x0094D1B0 PC1.1 0x009381C0 PC1.0 0x00938050 XB1.0 ?.

// std::ctype<char>.
// FUNCTION PC1.2.1 0x006F88D0 XB1.2.1 0x825A31C8 PC1.2 0x00955D50 PC1.1 0x0095E260 PC1.0 0x0095E0C0 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8750 XB1.2.1 ? PC1.2 0x00955BD0 PC1.1 0x0095E0F0 PC1.0 0x0095DF50 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8730 XB1.2.1 ? PC1.2 0x00955BB0 PC1.1 0x0095E0D0 PC1.0 0x0095DF30 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F87A0 XB1.2.1 ? PC1.2 0x00955C20 PC1.1 0x0095E140 PC1.0 0x0095DFA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8780 XB1.2.1 ? PC1.2 0x00955C00 PC1.1 0x0095E120 PC1.0 0x0095DF80 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F87E0 XB1.2.1 0x825A30F8 PC1.2 0x00955C60 PC1.1 0x0095E180 PC1.0 0x0095DFE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F87D0 XB1.2.1 ? PC1.2 0x00955C50 PC1.1 0x0095E170 PC1.0 0x0095DFD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8810 XB1.2.1 0x825A3110 PC1.2 0x00955C90 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8860 XB1.2.1 0x825A3160 PC1.2 0x00955CE0 PC1.1 0x0095E1C0 PC1.0 0x0095E020 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8850 XB1.2.1 ? PC1.2 0x00955CD0 PC1.1 0x0095E1B0 PC1.0 0x0095E010 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8890 XB1.2.1 0x825A3178 PC1.2 0x00955D10 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8EE0 XB1.2.1 0x825A1018 PC1.2 0x00956150 PC1.1 0x0093EA20 PC1.0 0x0093E8C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F84E0 XB1.2.1 0x825A2F38 PC1.2 0x00930390 PC1.1 0x009397F0 PC1.0 0x009396B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F85B0 XB1.2.1 0x8269CDF8 PC1.2 0x0092AC60 PC1.1 0x00939E40 PC1.0 0x00939CE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F8AD0 XB1.2.1 ? PC1.2 0x00930590 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// FUNCTION PC1.2.1 0x006F8630 XB1.2.1 ? PC1.2 0x00955AB0 PC1.1 0x0095DFF0 PC1.0 0x0095DE50 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F8BE0 XB1.2.1 ? PC1.2 0x00955F10 PC1.1 0x0095F5B0 PC1.0 0x0095F420 XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7E40 XB1.2.1 0x825A2768 PC1.2 0x009554C0 PC1.1 0x0095F070 PC1.0 0x0095EEE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7490 XB1.2.1 0x825A1928 PC1.2 0x00954CB0 PC1.1 0x0095E8C0 PC1.0 0x0095E730 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7500 XB1.2.1 0x825A1A38 PC1.2 0x00954D20 PC1.1 0x0095E970 PC1.0 0x0095E7E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7750 XB1.2.1 0x825A1EF0 PC1.2 0x00954E40 PC1.1 0x0095ED60 PC1.0 0x0095EBD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8210 XB1.2.1 0x825A2B88 PC1.2 0x00955890 PC1.1 0x0095F270 PC1.0 0x0095F0E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F82F0 XB1.2.1 0x825A2CA8 PC1.2 0x00955970 PC1.1 0x0095F3B0 PC1.0 0x0095F220 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7550 XB1.2.1 0x825A1AE8 PC1.2 0x00954D70 PC1.1 0x0095E840 PC1.0 0x0095E6B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7460 XB1.2.1 0x825A18B0 PC1.2 0x00954C80 PC1.1 0x0095E890 PC1.0 0x0095E700 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F91C0 XB1.2.1 0x825A1460 PC1.2 0x00956430 PC1.1 0x0095ECC0 PC1.0 0x0095EB30 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F8AF0 XB1.2.1 0x825A3410 PC1.2 0x00955E20 PC1.1 0x0095FC91 PC1.0 0x0095FB01 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8920 XB1.2.1 0x825A3250 PC1.2 0x00955DA0 PC1.1 0x0095E1F0 PC1.0 0x0095E050 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F89A0 XB1.2.1 0x825A3318 PC1.2 0x00930460 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F8920 XB1.2.1 0x825A3250 PC1.2 0x00955DA0 PC1.1 0x0095E1F0 PC1.0 0x0095E050 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F89A0 XB1.2.1 0x825A3318 PC1.2 0x00930460 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// FUNCTION PC1.2.1 0x006F8B70 XB1.2.1 0x825A3498 PC1.2 0x00955EA0 PC1.1 0x0095F520 PC1.0 0x0095F390 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8C00 XB1.2.1 0x825A3558 PC1.2 0x00955F30 PC1.1 0x0095E5F0 PC1.0 0x0095E450 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F6D90 XB1.2.1 ? PC1.2 0x0092FD00 PC1.1 0x0093E990 PC1.0 0x0093E830 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F6DC0 XB1.2.1 ? PC1.2 0x0092FD30 PC1.1 0x0093E9C0 PC1.0 0x0093E860 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6E00 XB1.2.1 ? PC1.2 0x009546F0 PC1.1 - PC1.0 - XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6E10 XB1.2.1 ? PC1.2 0x0092FD70 PC1.1 0x0093EA00 PC1.0 0x0093E8A0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8EA0 XB1.2.1 ? PC1.2 0x00956110 PC1.1 0x0095E790 PC1.0 0x0095E5F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F8EC0 XB1.2.1 ? PC1.2 0x00956130 PC1.1 0x0095E7A0 PC1.0 0x0095E600 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F9030 XB1.2.1 0x825A3890 PC1.2 0x009562A0 PC1.1 0x0095EB50 PC1.0 0x0095E9C0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8FC0 XB1.2.1 0x825A3828 PC1.2 0x00956230 PC1.1 0x0095EA70 PC1.0 0x0095E8E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F9200 XB1.2.1 0x825A3A50 PC1.2 0x00956470 PC1.1 0x0095ECE0 PC1.0 0x0095EB50 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8F00 XB1.2.1 0x825A3790 PC1.2 0x00956170 PC1.1 0x0095E9C0 PC1.0 0x0095E830 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F9090 XB1.2.1 ? PC1.2 0x00956300 PC1.1 0x0095EBB0 PC1.0 0x0095EA20 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F8E80 XB1.2.1 ? PC1.2 0x009560F0 PC1.1 0x0095E770 PC1.0 0x0095E5D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F8DF0 XB1.2.1 0x825A3700 PC1.2 0x00956060 PC1.1 0x0095E700 PC1.0 0x0095E560 XB1.0 ?.


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00955220 PC1.0 0x00955010 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x0095E640 XB1.0 ?.
