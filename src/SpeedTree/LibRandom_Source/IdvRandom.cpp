// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LibRandom_Source/IdvRandom.cpp).
//         Name: IdvRandom.cpp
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

#include <ctime>
#include "SpeedTree/LibRandom_Source/IdvRandom.h"
#include "SpeedTree/LibRandom_Source/RobertDavies_Random.h"
using namespace std;

///////////////////////////////////////////////////////////////////////  
//  struct SIdvRandomImpl declaration
//
//  This structure contains the member variables of CIdvRandom in order
//  to hide the implementation details (namely the header file) of the Robert
//  Davies random library.

// Type location src: inferred.
// CLASS SIdvRandomImpl. Name src: SpeedTreeRT 1.6.0
struct SIdvRandomImpl
{
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SIdvRandomImpl( )
        {
        }

static  Uniform     m_cUniform;         // Davies' uniform number generator
static  Normal      m_cNormal;          // Davies' normal distribution number generator

static  bool        m_bInit;            // Flag for initializing Davies' library
};

// static variables

// INIT PC1.2.1 0x00A10C70 XB1.2.1 ? PC1.2 0x00A0CA20 PC1.1 0x009EECF0 PC1.0 0x009DD6A0 XB1.0 ?.
// DEST PC1.2.1 0x00A26F10 XB1.2.1 ? PC1.2 0x00A276B0 PC1.1 0x009FB5F0 PC1.0 0x009E9F80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B2B684 XB1.2.1 0x82A5026C PC1.2 0x00B2F8D8 PC1.1 0x00B6DA14 PC1.0 0x00B53D84 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
Uniform SIdvRandomImpl::m_cUniform;
// INIT PC1.2.1 0x00A10C80 XB1.2.1 ? PC1.2 0x00A0CA30 PC1.1 0x009EED10 PC1.0 0x009DD6C0 XB1.0 ?.
// DEST PC1.2.1 0x00A26F20 XB1.2.1 ? PC1.2 0x00A276C0 PC1.1 0x009FB600 PC1.0 0x009E9F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42998 XB1.2.1 ? PC1.2 0x00BA69F4 PC1.1 0x00B6DA00 PC1.0 0x00B53D70 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
Normal SIdvRandomImpl::m_cNormal;
// GLOBAL PC1.2.1 0x00B42994 XB1.2.1 0x82A87088 PC1.2 0x00BA69F0 PC1.1 0x00B6D9FC PC1.0 0x00B53D6C XB1.0 ?. Name src: SpeedTreeRT 1.6.0
bool SIdvRandomImpl::m_bInit = false;

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::CIdvRandom definition
//
// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EAF0 XB1.2.1 0x826A4B00 PC1.2 0x00930890 PC1.1 0x0093F1E0 PC1.0 0x0093F080 XB1.0 ?.
CIdvRandom::CIdvRandom( )
{
    if (!SIdvRandomImpl::m_bInit)
        Reseed( );
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::~CIdvRandom definition
//

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CIdvRandom::~CIdvRandom( )
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::GetUniform definition
//
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EA00 XB1.2.1 0x826A49B0 PC1.2 0x009307A0 PC1.1 0x0093F0F0 PC1.0 0x0093EF90 XB1.0 ?.
float CIdvRandom::GetUniform(float fMin, float fMax)
{
    return fMin + (fMax - fMin) * static_cast<float>(SIdvRandomImpl::m_cUniform.Next( ));
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::GetNormal definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
double CIdvRandom::GetNormal(void)
{
    return SIdvRandomImpl::m_cNormal.Next( );
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::GetNormal definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
double CIdvRandom::GetNormal(double dMin, double dMax)
{
    double dValue = SIdvRandomImpl::m_cNormal.Next( );
    while (dValue < dMin ||
           dValue > dMax)
        dValue = SIdvRandomImpl::m_cNormal.Next( );

    return dValue;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::GetUniform definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EA30 XB1.2.1 0x826A49F8 PC1.2 0x009307D0 PC1.1 0x0093F110 PC1.0 0x0093EFB0 XB1.0 ?.
void CIdvRandom::Reseed(long lSeed)
{
    if (lSeed == -1L) // automatically calc a seed
    {
        long nNewSeed = 12345L;
        if (SIdvRandomImpl::m_bInit)
            nNewSeed = static_cast<long>(GetUniform(0.0f, float(INT_MAX)));
        long nTimeValue = static_cast<long>(time((time_t* ) 0));
//        srand(nNewSeed);
        if (nNewSeed > nTimeValue)
            Random::Set(double(nTimeValue) / nNewSeed);
        else
            Random::Set(double(nNewSeed) / nTimeValue);
    }
    else
    {
        if (lSeed <= 1L)
            lSeed = 1L;
        Random::SetLong(lSeed);
    }

    SIdvRandomImpl::m_bInit = true;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvRandom::GetUniform definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
long CIdvRandom::GetSeed(void) const
{
    return Random::GetSeed( );
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0093F0E0 PC1.0 0x0093EF80 XB1.0 ?.
