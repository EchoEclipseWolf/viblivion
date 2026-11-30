// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiTriShapeData_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>
#include "Types.h"

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00738110 XB1.2.1 0x82632328 PC1.2 0x00907B00 PC1.1 0x007BB920 PC1.0 0x007BB880 XB1.0 ?.
void NiTriShapeData::CalculateNormals()
{
    CreateNormals(true);
    
    unsigned short* pTriList = m_pusTriList;
    unsigned short usTris = GetActiveTriangleCount();

    for (unsigned short i = 0; i < usTris; i++)
    {
        // get indices to triangle vertices
        unsigned short i0 = *pTriList++;
        unsigned short i1 = *pTriList++;
        unsigned short i2 = *pTriList++;

        // compute unit length triangle normal
        NiPoint3 e1 = m_pkVertex[i1] - m_pkVertex[i0];
        NiPoint3 e2 = m_pkVertex[i2] - m_pkVertex[i1];
        NiPoint3 normal = e1.Cross(e2);
        NiPoint3::UnitizeVector(normal);

        // update the running sum of normals at the various vertices
        m_pkNormal[i0] += normal;
        m_pkNormal[i1] += normal;
        m_pkNormal[i2] += normal;

        // update the normals for vertices that share normals with these verts
        if (m_pkSharedNormals && m_usSharedNormalsArraySize == m_usVertices)
        {
            unsigned short* aSimilarVertexArray = 
                m_pkSharedNormals[i0].GetArray();
            unsigned short usCount = m_pkSharedNormals[i0].GetCount();
            while (usCount--)
                m_pkNormal[aSimilarVertexArray[usCount]] += normal;
        
            aSimilarVertexArray = m_pkSharedNormals[i1].GetArray();
            usCount = m_pkSharedNormals[i1].GetCount();
            while (usCount--)
                m_pkNormal[aSimilarVertexArray[usCount]] += normal;
        
            aSimilarVertexArray = m_pkSharedNormals[i2].GetArray();
            usCount = m_pkSharedNormals[i2].GetCount();
            while (usCount--)
                m_pkNormal[aSimilarVertexArray[usCount]] += normal;
        }
    }
    
    NiPoint3::UnitizeVectors(m_pkNormal, GetActiveVertexCount(),
        sizeof(m_pkNormal[0]));

    MarkAsChanged(NORMAL_MASK);
}
