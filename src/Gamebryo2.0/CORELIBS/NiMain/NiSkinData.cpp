// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include <stdio.h>
#include <string.h>

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072EFA0 XB1.2.1 ? PC1.2 0x008FA9C0 PC1.1 0x0076A7B0 PC1.0 0x0076AAA0 XB1.0 ?.
NiSkinData::BoneVertData::BoneVertData() : m_usVert(0)
{
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072EF90 XB1.2.1 ? PC1.2 0x008FA9B0 PC1.1 0x0076A7A0 PC1.0 0x0076AA90 XB1.0 ?.
NiSkinData::BoneData::BoneData() : m_pkBoneVertData(NULL), m_usVerts(0)
{
}

// INIT PC1.2.1 0x00A0A200 XB1.2.1 ? PC1.2 0x00A06210 PC1.1 0x009DEE90 PC1.0 0x009CD860 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF2C XB1.2.1 0x82A85744 PC1.2 0x00BA4E2C PC1.1 0x00B6396C PC1.0 0x00B49CF4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSkinData, NiObject);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiSkinData::NiSkinData()
    : m_spSkinPartition(0), m_pkBoneData(0)
{
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0072F8A0 XB1.2.1 0x82623978 PC1.2 0x008FB2E0 PC1.1 0x0076B080 PC1.0 0x0076B380 XB1.0 ?.
NiSkinData::NiSkinData(UInt32 uiBones, BoneData* pkBoneData, const NiTransform& kRootParentToSkin, const NiPoint3* pkVerts) : m_kRootParentToSkin(kRootParentToSkin), m_pkBoneData(pkBoneData), 
    m_uiBones(uiBones)
{
    ComputeBoneBounds(pkVerts);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072F180 XB1.2.1 0x82622F00 PC1.2 0x008FABC0 PC1.1 0x0076AA00 PC1.0 0x0076AD00 XB1.0 ?.
NiSkinData::~NiSkinData()
{
    FreeBoneVertData();
    delete[] m_pkBoneData;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x0072EFB0 XB1.2.1 0x82622E68 PC1.2 0x008FA9D0 PC1.1 0x0076A7C0 PC1.0 0x0076AAB0 XB1.0 ?.
void NiSkinData::FreeBoneVertData()
{
    // Free the data that is only used for software deformation.
    // If NULL, return.  This implies that a streaming operation was
    // cancelled since m_pkBoneData is set in LoadBinary
    if (m_pkBoneData == NULL)
        return;

    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        delete[] m_pkBoneData[i].m_pkBoneVertData;
        m_pkBoneData[i].m_pkBoneVertData = NULL;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0072F0F0 XB1.2.1 ? PC1.2 F0x008FAB30 PC1.1 F0x0076A920 PC1.0 F0x0076AC20 XB1.0 ?.
// FUNCTION PC1.2.1 0x0072F0F0 XB1.2.1 0x82623148 PC1.2 0x008FAB30 PC1.1 0x0076A920 PC1.0 0x0076AC20 XB1.0 ?.
template <>
void NiTPrimitiveArray<NiPoint3>::SetSize(unsigned int maxSize)
{
    if (maxSize == m_uiMaxSize)
        return;

    NiPoint3* values;
    if (maxSize > 0)
    {
        values = new NiPoint3[maxSize];
        for (unsigned int i = 0; i < m_uiSize; ++i)
            values[i] = m_pBase[i];
    }
    else
        values = 0;

    delete[] m_pBase;
    m_pBase = values;
    m_uiMaxSize = maxSize;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072F2F0 XB1.2.1 0x826232E0 PC1.2 0x008FAD30 PC1.1 0x0076AB60 PC1.0 0x0076AE60 XB1.0 ?.
void NiSkinData::ComputeBoneBounds(const NiPoint3* pkVerts)
{
    NiTSet<NiPoint3> verts;

    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        for (unsigned int j = 0; j < m_pkBoneData[i].m_usVerts; j++)
        {
            verts.Add(pkVerts[m_pkBoneData[i].m_pkBoneVertData[j].m_usVert]);
        }

        assert(verts.GetSize() == m_pkBoneData[i].m_usVerts);
        m_pkBoneData[i].m_kBound.ComputeFromData(verts.GetSize(), 
            verts.GetBase());
        m_pkBoneData[i].m_kBound.Update(m_pkBoneData[i].m_kBound, 
            m_pkBoneData[i].m_kSkinToBone);
        verts.RemoveAll();
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0072F420 XB1.2.1 0x82623428 PC1.2 0x008FAE60 PC1.1 0x0076AC80 PC1.0 0x0076AF80 XB1.0 ?.
void NiSkinData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    
    m_kRootParentToSkin.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_uiBones);

    m_pkBoneData = new BoneData[m_uiBones];

    if (kStream.GetFileVersion() >= 0x04000001 &&
        kStream.GetFileVersion() < 0x0A010065)
        kStream.ReadLinkID();

    UInt8 bBoneVertData;
    if (kStream.GetFileVersion() >= 0x0401000D)
        NiStreamLoadBinary(kStream, bBoneVertData);
    else
        bBoneVertData = 1;

    if (kStream.GetFileUserDefinedVersion() < 0x0B &&
        kStream.GetLastError() == 0 && m_uiBones &&
        _stricmp(kStream.GetFileName(), "Meshes\\Creatures\\Rat\\mange.NIF") != 0)
    {
        kStream.SetLastError(3);
        char error[512];
        if (kStream.m_BSStreamHeader.pAuthor[0])
            sprintf(error,
                "%s: %s contains old skin info and needs to be re-exported.",
                kStream.m_BSStreamHeader.pAuthor, kStream.GetFileName());
        else
            sprintf(error,
                "%s contains old skin info and needs to be re-exported.",
                kStream.GetFileName());
        NiMessageBox(error, "Old Version", 0);
    }

    for (UInt32 i = 0; i < m_uiBones; ++i)
    {
        BoneData& data = m_pkBoneData[i];
        data.m_kSkinToBone.LoadBinary(kStream);
        data.m_kBound.LoadBinary(kStream);
        NiStreamLoadBinary(kStream, data.m_usVerts);
        if (bBoneVertData)
        {
            data.m_pkBoneVertData = new BoneVertData[data.m_usVerts];
            for (UInt32 v = 0; v < data.m_usVerts; ++v)
            {
                BoneVertData& vertexData = data.m_pkBoneVertData[v];
                NiStreamLoadBinary(kStream, vertexData.m_usVert);
                NiStreamLoadBinary(kStream, vertexData.m_fWeight);
            }
        }
        else
        {
            data.m_pkBoneVertData = 0;
        }
    }
    if (kStream.GetFileVersion() == 0x04010009)
    {
        UInt8 bUpdateModelBound;
        NiStreamLoadBinary(kStream, bUpdateModelBound);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072F290 XB1.2.1 0x82622FA8 PC1.2 0x008FACD0 PC1.1 0x0076AB00 PC1.0 0x0076AE00 XB1.0 ?.
void NiSkinData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
    if (kStream.GetFileVersion() >= NiStream::GetVersion(4, 0, 0, 1) &&
        kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 101))
    {
#if !defined(NGC)
        m_spSkinPartition = (NiSkinPartition*) kStream.GetObjectFromLinkID();
#else
        kStream.GetObjectFromLinkID();
#endif    
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072F750 XB1.2.1 0x826237E8 PC1.2 0x008FB190 PC1.1 0x0076AF30 PC1.0 0x0076B230 XB1.0 ?.
void NiSkinData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    m_kRootParentToSkin.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_uiBones);

    NiBool bBoneVertData = m_pkBoneData[0].m_pkBoneVertData != NULL;
    NiStreamSaveBinary(kStream, bBoneVertData);

    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        BoneData* pkBoneData = &m_pkBoneData[i];
        pkBoneData->m_kSkinToBone.SaveBinary(kStream);
        pkBoneData->m_kBound.SaveBinary(kStream);
        NiStreamSaveBinary(kStream, pkBoneData->m_usVerts);

        if (bBoneVertData)
        {
            for (unsigned int v = 0; v < pkBoneData->m_usVerts; v++)
            {
                BoneVertData* pkBoneVertData = 
                    &pkBoneData->m_pkBoneVertData[v];

                NiStreamSaveBinary(kStream, pkBoneVertData->m_usVert);
                NiStreamSaveBinary(kStream, pkBoneVertData->m_fWeight);
            }
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072EFF0 XB1.2.1 0x82623018 PC1.2 0x008FAA30 PC1.1 0x0076A810 PC1.0 0x0076AB00 XB1.0 ?.
bool NiSkinData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiSkinData* pkSkinData = (NiSkinData*) pkObject;

    if (m_kRootParentToSkin != pkSkinData->m_kRootParentToSkin)
        return false;

    if (m_uiBones != pkSkinData->m_uiBones)
        return false;

    for (unsigned int i = 0; i < m_uiBones; i++)
    {
        BoneData* pkBoneData[2];
        
        pkBoneData[0] = &m_pkBoneData[i];
        pkBoneData[1] = &pkSkinData->m_pkBoneData[i];

        if (pkBoneData[0]->m_kSkinToBone != pkBoneData[1]->m_kSkinToBone)
            return false;

        if (pkBoneData[0]->m_kBound != pkBoneData[1]->m_kBound)
            return false;

        if (pkBoneData[0]->m_usVerts != pkBoneData[1]->m_usVerts)
            return false;

        for (unsigned int v = 0; v < pkBoneData[0]->m_usVerts; v++)
        {
            BoneVertData* pkBoneVertData[2];
            
            pkBoneVertData[0] = &pkBoneData[0]->m_pkBoneVertData[v];
            pkBoneVertData[1] = &pkBoneData[1]->m_pkBoneVertData[v];

            if (pkBoneVertData[0]->m_usVert != pkBoneVertData[1]->m_usVert)
                return false;

            if (pkBoneVertData[0]->m_fWeight != pkBoneVertData[1]->m_fWeight)
                return false;
        }
    }

    return true;
}

// FUNCTION PC1.2.1 0x0072F2D0 XB1.2.1 0x82623208 PC1.2 0x008FAD10 PC1.1 0x0076AB40 PC1.0 0x0076AE40 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072F210 XB1.2.1 0x82623258 PC1.2 0x008FAC50 PC1.1 0x0076AA80 PC1.0 0x0076AD80 XB1.0 ?.
NiObject* NiSkinData::CreateObject()
{
    return new NiSkinData;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00731E60 XB1.2.1 ? PC1.2 0x008FAA10 PC1.1 F0x007728D0 PC1.0 F0x00772B50 XB1.0 ?.
bool NiSkinData::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    return true;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinData::RemoveUnusedVertices(const int* piOldToNew)
{
    unsigned int i, j, k;

    for (i = 0; i < m_uiBones; i++)
    {
        unsigned int uiVerts = 0;

        // Count how many of the vertices influenced by this bone are still
        // active.

        BoneVertData* pkBoneVertData = m_pkBoneData[i].m_pkBoneVertData;

        for (j = 0; j < m_pkBoneData[i].m_usVerts; j++)
        {
            int iNewVert = piOldToNew[pkBoneVertData[j].m_usVert];

            if (iNewVert >= 0)
            {
                uiVerts++;
            }
        }

        // Since this routine is used when coinicident vertices are being
        // merged, no bone should be reduced to influencing 0 vertices.

        assert(uiVerts > 0);

        // Create a new BoneVertData array that only contains the vertices
        // that are still active.

        BoneVertData* pkNewBoneVertData = new BoneVertData[uiVerts];
        assert(pkNewBoneVertData != NULL);
        
        for (j = k = 0; j < m_pkBoneData[i].m_usVerts; j++)
        {
            int iNewVert = piOldToNew[pkBoneVertData[j].m_usVert];
            
            if (iNewVert >= 0)
            {
                pkNewBoneVertData[k].m_usVert = iNewVert;
                pkNewBoneVertData[k].m_fWeight = pkBoneVertData[j].m_fWeight;
                k++;
            }
        }
        
        delete[] pkBoneVertData;
        m_pkBoneData[i].m_pkBoneVertData = pkNewBoneVertData;
        m_pkBoneData[i].m_usVerts = uiVerts;
    }
}
