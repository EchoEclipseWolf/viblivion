// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiTriStripsData_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>
#include "Types.h"

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00732F80 XB1.2.1 0x8262C578 PC1.2 0x00903050 PC1.1 0x007B4BB0 PC1.0 0x007B4CD0 XB1.0 ?.
void NiTriStripsData::CalculateNormals()
{
    CreateNormals(true);
    
    unsigned short ui0, ui1, ui2;
    const unsigned short *pStripLists = m_pusStripLists;
    
    //  Cycle through all the strips
    for ( unsigned short ii = 0; ii < m_usStrips; ii++ )
    {
        for ( unsigned short jj = 2; jj < m_pusStripLengths[ii]; jj++ )
        {
            // get indices to triangle vertices (depends on curr tri)
            if ( ( jj % 2 ) == 0 )
            {
                ui0 = pStripLists[jj - 2];
                ui1 = pStripLists[jj - 1];
                ui2 = pStripLists[jj - 0];
            }
            else
            {
                ui0 = pStripLists[jj - 2];
                ui1 = pStripLists[jj - 0];
                ui2 = pStripLists[jj - 1];
            }

            // Skip degenerate triangles
            if (ui0 == ui1 ||
                ui1 == ui2 ||
                ui2 == ui0)
            {
                continue;
            }

            // compute normal vector
            NiPoint3& kVertex0 = m_pkVertex[ui0];
            NiPoint3& kVertex1 = m_pkVertex[ui1];
            NiPoint3& kVertex2 = m_pkVertex[ui2];
            NiPoint3 e1(kVertex1 - kVertex0);
            NiPoint3 e2(kVertex2 - kVertex1);
            NiPoint3 normal(e1.Cross(e2));

            NiPoint3::UnitizeVector(normal);
    
            // update the running sum of normals at the various vertices
            m_pkNormal[ui0] += normal;
            m_pkNormal[ui1] += normal;
            m_pkNormal[ui2] += normal;
        }
        
        pStripLists += m_pusStripLengths[ii];
    }
    
    NiPoint3::UnitizeVectors(m_pkNormal, m_usVertices, 
        sizeof(m_pkNormal[0]));
    MarkAsChanged(NORMAL_MASK);
}
