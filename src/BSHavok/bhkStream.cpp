// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkStream.cpp).
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCharControllerShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/shape/ConvexList/hkConvexListShape.h>
#include <hkcollide/shape/ConvexVertices/hkConvexVerticesShape.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <hkcollide/shape/Mopp/hkMoppFitToleranceRequirements.h>
#include <hkcollide/shape/Mopp/hkMoppUtility.h>
#include "BSHavok/hkScaledMoppBvTreeShape.h"
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/preprocess/convexhull/hkGeometryUtility.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkmath/basetypes/hkStridedVertices.h>
#include <intrin.h>
#include <stdio.h>
#include "Types.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>

// Reads the MOPP code of a tree from the stream.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E84B0 XB1.2.1 0x82810BF8 PC1.2 0x007406A0 PC1.1 0x007B5C40 PC1.0 0x007B5B90 XB1.0 ?.
int bhkStream::LoadBinary(NiStream& arStream, hkMoppCode*& arMoppCode)
{
    arMoppCode = new hkMoppCode;
    SInt32 isize = 0;
    NiStreamLoadBinary(arStream, isize);
    arStream.Istr().BinaryRead(&arMoppCode->m_info.m_offset, sizeof(hkVector4), 0, 0);
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        if (isize)
        {
            isize -= 0x30;
            float afLegacy[8];
            NiStreamLoadBinary(arStream, afLegacy, 8);
        }
    }
    if (isize)
    {
        hkMoppCode* pCode = arMoppCode;
        pCode->m_data.setSize(isize);
        arStream.Istr().BinaryRead(arMoppCode->m_data.m_data, isize, 0, 0);
    }
    return isize;
}

// Writes the MOPP code of a tree to the stream.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008E8270 XB1.2.1 0x82810B20 PC1.2 0x00740460 PC1.1 0x007B5A10 PC1.0 0x007B5960 XB1.0 ?.
int bhkStream::SaveBinary(NiStream& arStream, const hkMoppCode* apMoppCode)
{
    int isize = 0;
    if (apMoppCode)
    {
        isize = apMoppCode->m_data.m_size;
        NiStreamSaveBinary(arStream, isize);
        NiBinaryStreamSave(&arStream.Ostr(), &apMoppCode->m_info.m_offset, 1);
        if (isize)
            NiBinaryStreamSave(&arStream.Ostr(), apMoppCode->m_data.m_data, isize);
    }
    return isize;
}

// Reads a count followed by that many elements; returns the element bytes read.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E85E0 XB1.2.1 0x82810E70 PC1.2 0x007407D0 PC1.1 0x007B5D70 PC1.0 0x007B5CC0 XB1.0 ?.
int bhkStream::LoadBinary(NiStream& arStream, hkArray<unsigned int>& arArray)
{
    int isize = 0;
    NiStreamLoadBinary(arStream, isize);
    arArray.clearAndDeallocate();
    arArray.setSize(isize);
    UInt32 uiBytes = isize * sizeof(unsigned int);
    for (int I = 0; I < isize; ++I)
        NiStreamLoadBinary(arStream, arArray.m_data[I]);
    return uiBytes;
}

// Writes the count followed by the elements; returns the element bytes written.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E8310 XB1.2.1 0x82810DB8 PC1.2 0x00740500 PC1.1 0x007B5AA0 PC1.0 0x007B59F0 XB1.0 ?.
int bhkStream::SaveBinary(NiStream& arStream, hkArray<unsigned int>& arArray)
{
    UInt32 uiCount = arArray.m_size;
    NiStreamSaveBinary(arStream, uiCount);
    UInt32 uiBytes = uiCount * sizeof(unsigned int);
    for (int I = 0; I < (int)uiCount; ++I)
    {
        unsigned int iv = arArray.m_data[I];
        NiStreamSaveBinary(arStream, iv);
    }
    return uiBytes;
}

// Reads a count followed by that many raw vectors, freeing the old storage; returns the bytes read.

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008E81B0 XB1.2.1 0x82810908 PC1.2 0x007403A0 PC1.1 0x007B5970 PC1.0 0x007B58C0 XB1.0 ?.
int bhkStream::SaveBinary(NiStream& arStream, hkArray<hkVector4>& arVectors)
{
    int isize = arVectors.m_size;
    NiStreamSaveBinary(arStream, isize);
    UInt32 iv = isize * sizeof(hkVector4);
    for (int I = 0; I < isize; ++I)
    {
        hkVector4 hke = arVectors.m_data[I];
        NiBinaryStreamSave(&arStream.Ostr(), &hke, 1);
    }
    return iv;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E83B0 XB1.2.1 0x828109C0 PC1.2 0x007405A0 PC1.1 0x007B5B40 PC1.0 0x007B5A90 XB1.0 ?.
int bhkStream::LoadBinary(NiStream& arStream, hkArray<hkVector4>& arArray)
{
    UInt32 uiCount = 0;
    NiStreamLoadBinary(arStream, uiCount);
    arArray.clearAndDeallocate();
    arArray.setSize(uiCount);
    UInt32 uiBytes = uiCount * sizeof(hkVector4);
    for (UInt32 I = 0; I < uiCount; ++I)
        arStream.Istr().BinaryRead(&arArray.m_data[I], sizeof(hkVector4), 0, 0);
    return uiBytes;
}

// Compares two vector lists element by element within a small tolerance.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008E8140 XB1.2.1 0x82810888 PC1.2 0x00740330 PC1.1 0x007B58F0 PC1.0 0x007B5840 XB1.0 ?.
bool bhkStream::IsEqual(hkArray<hkVector4>& arArray1, hkArray<hkVector4>& arArray2)
{
    int ielem1 = arArray1.m_size;
    bool bres = ielem1 == arArray2.m_size;
    if (bres)
    {
        for (int i = 0; i < ielem1; ++i)
        {
            if (!bres)
                break;
            bres = IsEqual(arArray1.m_data[i], arArray2.m_data[i]);
        }
    }
    return bres;
}
