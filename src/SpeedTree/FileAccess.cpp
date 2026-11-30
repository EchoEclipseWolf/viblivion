// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/FileAccess.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: FileAccess.cpp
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

#include "SpeedTree/Debug.h"
#include "SpeedTree/Endian.h"
#include "SpeedTree/FileAccess.h"
using namespace std;

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ConvertMemoryToArray definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned char* CTreeFileAccess::ConvertMemoryToArray(unsigned int& nNumBytes)
{
    unsigned char* pArray = new unsigned char[m_vMemory.size( )];

    for (unsigned int i = 0; i < m_vMemory.size( ); ++i)
        pArray[i] = m_vMemory[i];

    nNumBytes = m_vMemory.size( );

    return pArray;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseFloat definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EB10 XB1.2.1 0x826A4B48 PC1.2 0x009308B0 PC1.1 0x0093F200 PC1.0 0x0093F0A0 XB1.0 ?.
float CTreeFileAccess::ParseFloat(void)
{
    st_assert(!EndOfFile( ));

    // floats are written little-endian directly in file
    float* pReturn = reinterpret_cast<float*>(&m_vMemory[m_nIndex]);
    m_nIndex += 4;
#ifdef ST_BIG_ENDIAN
    unsigned long ulRawValue = *reinterpret_cast<long*>(pReturn);
    ulRawValue = EndianSwap32(ulRawValue);
    pReturn = reinterpret_cast<float*>(&ulRawValue);
#endif

    return *pReturn;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseInt definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EB40 XB1.2.1 0x826A4BA0 PC1.2 0x009308E0 PC1.1 0x0093F210 PC1.0 0x0093F0B0 XB1.0 ?.
int CTreeFileAccess::ParseInt(void)
{
    st_assert(!EndOfFile( ));

    // 4-byte ints are written little-endian directly in file
    int* pReturn = reinterpret_cast<int*>(&m_vMemory[m_nIndex]);
    m_nIndex += 4;
#ifdef ST_BIG_ENDIAN
    int nSwapValue = EndianSwap32(*pReturn);
    pReturn = &nSwapValue;
#endif

    return *pReturn;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseLong definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EB70 XB1.2.1 ? PC1.2 0x00930910 PC1.1 0x0093F220 PC1.0 0x0093F0C0 XB1.0 ?.
unsigned long CTreeFileAccess::ParseLong(void)
{
    st_assert(!EndOfFile( ));

    // 4-byte longs are written little-endian directly in file
    unsigned long* pReturn = reinterpret_cast<unsigned long*>(&m_vMemory[m_nIndex]);
    m_nIndex += 4;
#ifdef ST_BIG_ENDIAN
    unsigned long ulSwapValue = EndianSwap32(*pReturn);
    pReturn = &ulSwapValue;
#endif

    // longs are padded with 4 bytes for future expansion
    m_nIndex += 4;

    return *pReturn;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseShort definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
short CTreeFileAccess::ParseShort(void)
{
    st_assert(!EndOfFile( ));

    // 2-byte shorts are written little-endian directly in file
    short* pReturn = reinterpret_cast<short*>(&m_vMemory[m_nIndex]);
    m_nIndex += 2;
#ifdef ST_BIG_ENDIAN
    short sSwapValue = EndianSwap16(*pReturn);
    pReturn = &sSwapValue;
#endif

    return *pReturn;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseString definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EC20 XB1.2.1 0x826A4D28 PC1.2 0x009309C0 PC1.1 0x0093F290 PC1.0 0x0093F130 XB1.0 ?.
string CTreeFileAccess::ParseString(void)
{
    st_assert(!EndOfFile( ));

    // a 4-byte string length is stored first, then each character
    // in the string
    string strReturn;
    int nLength = ParseInt( );
    for (int i = 0; i < nLength; ++i)
        strReturn += char(m_vMemory[m_nIndex++]);

    return strReturn;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseVector definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CVec CTreeFileAccess::ParseVector(int nSize)
{
    st_assert(!EndOfFile( ));

    CVec cVec(nSize);
    for (int i = 0; i < nSize; ++i)
        cVec[i] = ParseFloat( );

    return cVec;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::ParseVector3 definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EBA0 XB1.2.1 0x826A4C50 PC1.2 0x00930940 PC1.1 0x0093F230 PC1.0 0x0093F0D0 XB1.0 ?.
CVec3 CTreeFileAccess::ParseVector3(void)
{
    st_assert(!EndOfFile( ));

    CVec3 cVec;
    for (int i = 0; i < 3; ++i)
        cVec[i] = ParseFloat( );

    return cVec;
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveFloat definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveFloat(float fFloat)
{
    unsigned char* pFloatBytes = reinterpret_cast<unsigned char*>(&fFloat);

    m_vMemory.push_back(*pFloatBytes++);
    m_vMemory.push_back(*pFloatBytes++);
    m_vMemory.push_back(*pFloatBytes++);
    m_vMemory.push_back(*pFloatBytes++);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveInt definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveInt(int nInt)
{
    unsigned char* pIntBytes = reinterpret_cast<unsigned char*>(&nInt);

    m_vMemory.push_back(*pIntBytes++);
    m_vMemory.push_back(*pIntBytes++);
    m_vMemory.push_back(*pIntBytes++);
    m_vMemory.push_back(*pIntBytes++);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveLong definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveLong(unsigned long ulLong)
{
    unsigned char* pLongBytes = reinterpret_cast<unsigned char*>(&ulLong);

    m_vMemory.push_back(*pLongBytes++);
    m_vMemory.push_back(*pLongBytes++);
    m_vMemory.push_back(*pLongBytes++);
    m_vMemory.push_back(*pLongBytes++);

    // longs are padded with 4 bytes for future expansion
    for (int i = 0; i < 4; ++i)
        m_vMemory.push_back(0);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveShort definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveShort(short sShort)
{
    unsigned char* pShortBytes = reinterpret_cast<unsigned char*>(&sShort);

    m_vMemory.push_back(*pShortBytes++);
    m_vMemory.push_back(*pShortBytes++);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveString definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveString(string strString)
{
    SaveInt(strString.length( ));

    for (unsigned int i = 0; i < strString.length( ); ++i)
        m_vMemory.push_back(strString[i]);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveVector definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveVector(const CVec& cVec, int nSize)
{
    for (int i = 0; i < nSize; ++i)
        SaveFloat(cVec[i]);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::SaveVector3 definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void CTreeFileAccess::SaveVector3(const CVec3& cVec)
{
    for (int i = 0; i < 3; ++i)
        SaveFloat(cVec[i]);
}

///////////////////////////////////////////////////////////////////////  
//  CTreeFileAccess::PeekToken definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x0078EBF0 XB1.2.1 ? PC1.2 0x00930990 PC1.1 0x0093F280 PC1.0 0x0093F120 XB1.0 ?.
EFileToken CTreeFileAccess::PeekToken(void)
{
    st_assert(!EndOfFile( ));

    // 4-byte tokens (ints) are written little-endian directly in file
    int* pReturn = reinterpret_cast<int*>(&m_vMemory[m_nIndex]);
#ifdef ST_BIG_ENDIAN
    int nSwapValue = EndianSwap32(*pReturn);
    pReturn = &nSwapValue;
#endif

    return static_cast<EFileToken>(*pReturn);
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006EDA10 XB1.2.1 ? PC1.2 0x009305E0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
