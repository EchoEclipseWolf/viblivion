// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/Camera.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: Camera.cpp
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

#include <cfloat>
#include "SpeedTree/BillboardLeaf.h"
#include "SpeedTree/Debug.h"
#include "SpeedTree/IndexedGeometry.h"
#include "SpeedTree/LeafLod.h"
#include "SpeedTree/TreeEngine.h"
#include "SpeedTree/WindEngine.h"

// static variables

// GLOBAL PC1.2.1 0x00B429AC XB1.2.1 ? PC1.2 0x00BA6A08 PC1.1 0x00B6DA18 PC1.0 0x00B53D88 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
CVec3 CIdvCamera::m_cCameraPos(0.0f, 0.0f, 0.0f);
// GLOBAL PC1.2.1 0x00B2B6D8 XB1.2.1 ? PC1.2 0x00B2F92C PC1.1 0x00AE83DC PC1.0 0x00AD2DCC XB1.0 ?. Name src: SpeedTreeRT 1.6.0
CVec3 CIdvCamera::m_cCameraDir(0.577f, 0.577f, 0.577f);

///////////////////////////////////////////////////////////////////////  
//  CIdvCamera::CIdvCamera function
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078ECF0 XB1.2.1 0x826A4E00 PC1.2 0x00930A90 PC1.1 0x0093F360 PC1.0 0x0093F200 XB1.0 ?.
CIdvCamera::CIdvCamera( ) : 
    m_cPosition(0.0f, 0.0f, 0.0f)
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvCamera::CIdvCamera function

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CIdvCamera::CIdvCamera(const CIdvCamera& cRightSide)
{
    *this = cRightSide;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvCamera::~CIdvCamera function
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078ED10 XB1.2.1 0x826A4E28 PC1.2 0x00930AB0 PC1.1 0x0093F380 PC1.0 0x0093F220 XB1.0 ?.
CIdvCamera::~CIdvCamera( )
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvCamera::operator= function
// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0078ED20 XB1.2.1 0x826A4E38 PC1.2 0x00930AC0 PC1.1 0x0093F390 PC1.0 0x0093F230 XB1.0 ?.
const CIdvCamera& CIdvCamera::operator=(const CIdvCamera& cRight)
{
    if (&cRight != this)
        m_cPosition = cRight.m_cPosition;

    return *this;
}

// FUNCTION PC1.2.1 0x0078ED50 XB1.2.1 0x826A4E68 PC1.2 0x00930AF0 PC1.1 0x0093F3C0 PC1.0 0x0093F260 XB1.0 ?.
