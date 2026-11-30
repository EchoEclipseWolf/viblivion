// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/BillboardLeaf.h).
///////////////////////////////////////////////////////////////////////  
//         Name: BillboardLeaf.h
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
#include "TreeEngine.h"

///////////////////////////////////////////////////////////////////////  
//  class CBillboardLeaf declaration

// Type location src: OR PDB.
// CLASS CBillboardLeaf. Name src: SpeedTreeRT 1.6.0
class CBillboardLeaf : public CIdvCamera
{
    public:
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7D10 XB1.2.1 0x826C0138 PC1.2 0x00949C70 PC1.1 0x00954ED0 PC1.0 0x00954CC0 XB1.0 ?.
        CBillboardLeaf(const CVec3& cPos, short nColorScale, int nAngleIndex, float fWindWeight, int nWindGroup);

        // inspectors
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7E50 XB1.2.1 0x826C0348 PC1.2 0x00949DB0 PC1.1 0x00955010 PC1.0 0x00954E00 XB1.0 ?.
        CBillboardLeaf*     Clone(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                 GetAngle(void) const                                { return m_ucAngleIndex; }
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7EC0 XB1.2.1 0x826C03A8 PC1.2 0x00949E20 PC1.1 0x00955070 PC1.0 0x00954E60 XB1.0 ?.
        CVec3               GetColor(void) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned long       GetColorLong(void) const                            { return m_lColor; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const CVec3&        GetNormal(void) const                               { return m_cNormal; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                 GetTextureIndex(void) const                         { return m_ucTextureIndex / 2; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int                 GetAltTextureIndex(void) const                      { return m_ucTextureIndex; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float               GetWeight(void) const                               { return m_fWindWeight; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned char       GetWindGroup(void) const                            { return static_cast<unsigned char>(m_nWindGroup); }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const   CVec3&              GetBinormal(void) const                             { return m_cBinormal; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const   CVec3&              GetTangent(void) const                              { return m_cTangent; }

        // mutators
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A8090 XB1.2.1 0x826C0580 PC1.2 0x00949FF0 PC1.1 0x00955230 PC1.0 0x00955020 XB1.0 ?.
        void                AdjustStaticLighting(const CVec3& cTreeCenter, const CVec3& cLightPos, float fLightScalar);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7F10 XB1.2.1 0x826C0408 PC1.2 0x00949E70 PC1.1 0x009550C0 PC1.0 0x00954EB0 XB1.0 ?.
        void                SetColor(const CVec3& cColor, bool bApplyDimming = true);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                SetNormal(const CVec3& cNormal)                     { m_cNormal = cNormal; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                SetTextureIndex(int nTextureIndex)                  { m_ucTextureIndex = static_cast<unsigned char>(nTextureIndex); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                SetBinormal(const CVec3& cBinormal)                 { m_cBinormal = cBinormal; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                SetTangent(const CVec3& cTangent)                   { m_cTangent = cTangent; }

        // operators
const   CBillboardLeaf&     operator=(const CBillboardLeaf& cRight);

        // file operations
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void                Save(CTreeFileAccess& cFile) const;
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A8250 XB1.2.1 0x826C0718 PC1.2 0x0094A1B0 PC1.1 0x00955380 PC1.0 0x00955170 XB1.0 ?.
static  CBillboardLeaf*     Parse(CTreeFileAccess& cFile);

    private:
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7D80 XB1.2.1 0x826C01E8 PC1.2 0x00949CE0 PC1.1 0x00954F40 PC1.0 0x00954D30 XB1.0 ?.
        CBillboardLeaf( );                      // internal - used by Clone() and Parse() only

        unsigned char       m_ucAngleIndex;     // which leaf angle group this leaf belongs to. Name src: SpeedTreeRT 1.6.0
        unsigned long       m_lColor;           // leaf color in 0xrrggbbaa format. Name src: SpeedTreeRT 1.6.0
        unsigned char       m_ucColorScale;     // 0 - 255 (dark to light). Name src: SpeedTreeRT 1.6.0
        CVec3               m_cNormal;          // geometrical surface normal. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cTangent;         // tangent values, used for bump mapping. Name src: SpeedTreeRT 1.6.0
        CVec3               m_cBinormal;        // binormal values, used for bump mapping. Name src: SpeedTreeRT 1.6.0
        unsigned char       m_ucTextureIndex;   // which texture index this leaf belongs to. Name src: SpeedTreeRT 1.6.0
        float               m_fWindWeight;      // wind weighting, 0.0 = rigid, 1.0 = full wind effect. Name src: SpeedTreeRT 1.6.0
        int                 m_nWindGroup;       // which wind matrix affects this leaf. Name src: SpeedTreeRT 1.6.0
};
