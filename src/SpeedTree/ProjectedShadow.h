// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/ProjectedShadow.h).
///////////////////////////////////////////////////////////////////////  
//         Name: ProjectedShadow.h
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
#include "Debug.h"
#include "FileAccess.h"
#include "LibVector_Source/IdvFastMath.h"
#include <string>

// forward references
class CIndexedGeometry;

///////////////////////////////////////////////////////////////////////  
//  class CProjectedShadow declaration

// Type location src: OR PDB.
// CLASS CProjectedShadow. Name src: SpeedTreeRT 1.6.0
class CProjectedShadow
{
    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A5470 XB1.2.1 ? PC1.2 0x009473D0 PC1.1 0x009527D0 PC1.0 0x009525C0 XB1.0 ?.
        CProjectedShadow( );

        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void            Save(CTreeFileAccess& cFile) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A5530 XB1.2.1 0x826BD7C8 PC1.2 0x00947490 PC1.1 0x00952880 PC1.0 0x00952670 XB1.0 ?.
        void            Parse(CTreeFileAccess& cFile);

        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A51C0 XB1.2.1 0x826BD518 PC1.2 0x00947120 PC1.1 0x00952550 PC1.0 0x00952340 XB1.0 ?.
        void            ComputeTexCoords(CIndexedGeometry* pGeometry, CVec3 cCenter, float fRadius, float* pShadowCoords = NULL) const;
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const char*     GetSelfShadowFilename(void)             { return m_strSelfShadowMap.c_str( ); }

    private:
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A50B0 XB1.2.1 0x826BD420 PC1.2 0x00947010 PC1.1 0x00952460 PC1.0 0x00952250 XB1.0 ?.
        CVec3           ClosestPoint(const CVec3& cStart, const CVec3& cEnd, const CVec3& cVertex) const;

        CVec3           m_cRight;               // the "right" direction of the camera when the shadow image was taken by SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
        CVec3           m_cUp;                  // the "up" direction of the camera when the shadow image was taken by SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
        CVec3           m_cOut;                 // the "out" direction of the camera when the shadow image was taken by SpeedTreeCAD. Name src: SpeedTreeRT 1.6.0
        std::string     m_strSelfShadowMap;     // the name of the self-shadow texture map. Name src: SpeedTreeRT 1.6.0
};
