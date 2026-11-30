// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticleMeshesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <memory.h>

// INIT PC1.2.1 0x00A0A6C0 XB1.2.1 ? PC1.2 0x00A06650 PC1.1 0x009E9BA0 PC1.0 0x009D8550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B401C8 XB1.2.1 0x82A859D0 PC1.2 0x00BA50A8 PC1.1 0x00B66E6C PC1.0 0x00B4D1E4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiParticlesData, NiGeometryData);

// FUNCTION PC1.2.1 0x0073EE80 XB1.2.1 0x82633138 PC1.2 0x00907EC0 PC1.1 0x007DC6D0 PC1.0 0x007DC660 XB1.0 ?.
NiParticlesData::NiParticlesData() : m_pfRadii(NULL), m_pfSizes(NULL), 
    m_pkRotations(NULL), m_pfRotationAngles(NULL), m_pkRotationAxes(NULL)
{
    m_pfRadii = 0;
    m_usActive = 0;
    m_pfSizes = 0;
    m_pkRotations = 0;
    m_pfRotationAngles = 0;
    m_pkRotationAxes = 0;
    m_bIsOldRotatingParticlesObject = false;
    SetConsistency(VOLATILE);
}

// FUNCTION PC1.2.1 0x0073EEC0 XB1.2.1 0x82632D28 PC1.2 0x00907F00 PC1.1 0x007DC710 PC1.0 0x007DC6A0 XB1.0 ?.
NiParticlesData::~NiParticlesData()
{
    NiFree(m_pfRadii);
    NiFree(m_pfSizes);
    delete [] m_pkRotations;
    NiFree(m_pfRotationAngles);
    delete [] m_pkRotationAxes;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073EF10 XB1.2.1 0x82632D90 PC1.2 0x00907F50 PC1.1 0x007DC760 PC1.0 0x007DC6F0 XB1.0 ?.
void NiParticlesData::ReplaceRadii(float* pfRadii)
{
    NiFree(m_pfRadii);
    m_pfRadii = pfRadii;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073EF30 XB1.2.1 0x82632DD0 PC1.2 0x00907F70 PC1.1 0x007DC780 PC1.0 0x007DC710 XB1.0 ?.
void NiParticlesData::ReplaceSizes(float* pfSizes)
{
    NiFree(m_pfSizes);
    m_pfSizes = pfSizes;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EF50 XB1.2.1 0x82632E10 PC1.2 0x00907F90 PC1.1 0x007DC7A0 PC1.0 0x007DC730 XB1.0 ?.
void NiParticlesData::ReplaceRotations(NiQuaternion* pkRotations)
{
    delete[] m_pkRotations;
    m_pkRotations = pkRotations;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0073EF70 XB1.2.1 0x82632E50 PC1.2 0x00907FB0 PC1.1 0x007DC7C0 PC1.0 0x007DC750 XB1.0 ?.
void NiParticlesData::ReplaceRotationAngles(float* pfRotationAngles)
{
    NiFree(m_pfRotationAngles);
    m_pfRotationAngles = pfRotationAngles;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x0073EF90 XB1.2.1 0x82632E90 PC1.2 0x00907FD0 PC1.1 0x007DC7E0 PC1.0 0x007DC770 XB1.0 ?.
void NiParticlesData::ReplaceRotationAxes(NiPoint3* pkRotationAxes)
{
    delete [] m_pkRotationAxes;
    m_pkRotationAxes = pkRotationAxes;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073EFB0 XB1.2.1 0x82632ED0 PC1.2 0x00907FF0 PC1.1 0x007DC800 PC1.0 0x007DC790 XB1.0 ?.
void NiParticlesData::RemoveParticle(UInt16 usParticle)
{
    UInt16 usLastParticle = m_usActive - 1;
    if (usParticle != usLastParticle)
    {
        m_pkVertex[usParticle] = m_pkVertex[usLastParticle];
        if (m_pkColor) m_pkColor[usParticle] = m_pkColor[usLastParticle];
        if (m_pkNormal) m_pkNormal[usParticle] = m_pkNormal[usLastParticle];
        if (m_pfRadii) m_pfRadii[usParticle] = m_pfRadii[usLastParticle];
        if (m_pfSizes) m_pfSizes[usParticle] = m_pfSizes[usLastParticle];
        if (m_pkRotations) m_pkRotations[usParticle] = m_pkRotations[usLastParticle];
        if (m_pfRotationAngles)
            m_pfRotationAngles[usParticle] = m_pfRotationAngles[usLastParticle];
        if (m_pkRotationAxes) m_pkRotationAxes[usParticle] = m_pkRotationAxes[usLastParticle];
    }
    --m_usActive;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073F460 XB1.2.1 0x826334F0 PC1.2 0x009084A0 PC1.1 0x007DCC60 PC1.0 0x007DCBF0 XB1.0 ?.
void NiParticlesData::LoadBinary(NiStream& kStream)
{
    NiGeometryData::LoadBinary(kStream);
    if (kStream.GetFileVersion() < 0x04010007)
    {
        UInt16 usTriangles;
        NiStreamLoadBinary(kStream, usTriangles);
    }

    m_pfRadii = new float[m_usVertices];
    if (kStream.GetFileVersion() < 0x0A00010D)
    {
        float fRadius;
        NiStreamLoadBinary(kStream, fRadius);
        for (UInt16 i = 0; i < m_usVertices; ++i)
            m_pfRadii[i] = fRadius;
    }
    else
    {
        UInt8 bRadii;
        NiStreamLoadBinary(kStream, bRadii);
        if (bRadii)
            NiStreamLoadBinary(kStream, m_pfRadii, m_usVertices);
        else
            for (UInt16 i = 0; i < m_usVertices; ++i)
                m_pfRadii[i] = 1.0f;
    }

    NiStreamLoadBinary(kStream, m_usActive);
    UInt8 bSize;
    if (kStream.GetFileVersion() < 0x04010007)
    {
        NiStreamLoadBinary(kStream, reinterpret_cast<UInt32&>(m_pfSizes));
        bSize = m_pfSizes != 0;
    }
    else
        NiStreamLoadBinary(kStream, bSize);
    m_pfSizes = new float[m_usVertices];
    if (bSize)
        NiStreamLoadBinary(kStream, m_pfSizes, m_usVertices);
    else
        for (UInt16 i = 0; i < m_usVertices; ++i)
            m_pfSizes[i] = 1.0f;

    if (m_bIsOldRotatingParticlesObject)
    {
        UInt8 bHasRotation;
        if (kStream.GetFileVersion() < 0x04010000)
        {
            NiStreamLoadBinary(kStream,
                reinterpret_cast<UInt32&>(m_pkRotations));
            bHasRotation = m_pkRotations != 0;
        }
        else
            NiStreamLoadBinary(kStream, bHasRotation);
        m_pkRotations = new NiQuaternion[m_usVertices];
        if (bHasRotation)
        {
            for (unsigned int i = 0; i < m_usVertices; ++i)
                m_pkRotations[i].LoadBinary(kStream);
        }
        else
        {
            for (unsigned int i = 0; i < m_usVertices; ++i)
                m_pkRotations[i] = NiQuaternion::IDENTITY;
        }
    }
    else if (kStream.GetFileVersion() >= 0x05000008)
    {
        UInt8 bHasRotation;
        NiStreamLoadBinary(kStream, bHasRotation);
        if (bHasRotation)
        {
            m_pkRotations = new NiQuaternion[m_usVertices];
            for (UInt16 i = 0; i < m_usVertices; ++i)
                m_pkRotations[i].LoadBinary(kStream);
            if (kStream.GetFileVersion() <= 0x0A000100 &&
                !IsKindOf(&NiParticleMeshesData::ms_RTTI))
            {
                operator delete(m_pkRotations);
                m_pkRotations = 0;
            }
        }
    }

    if (kStream.GetFileVersion() < 0x0A000110)
        SetConsistency(VOLATILE);

    if (kStream.GetFileVersion() >= 0x0A030005)
    {
        UInt8 bHasRotationAngles;
        NiStreamLoadBinary(kStream, bHasRotationAngles);
        if (bHasRotationAngles)
        {
            m_pfRotationAngles = new float[m_usVertices];
            for (UInt16 i = 0; i < m_usVertices; ++i)
                NiStreamLoadBinary(kStream, m_pfRotationAngles[i]);
        }
        UInt8 bHasRotationAxes;
        NiStreamLoadBinary(kStream, bHasRotationAxes);
        if (bHasRotationAxes)
        {
            m_pkRotationAxes = new NiPoint3[m_usVertices];
            for (UInt16 i = 0; i < m_usVertices; ++i)
                m_pkRotationAxes[i].LoadBinary(kStream);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0073F950 XB1.2.1 0x82633B10 PC1.2 0x00908990 PC1.1 0x007DD0F0 PC1.0 0x007DD080 XB1.0 ?.
void NiParticlesData::SaveBinary(NiStream& kStream)
{
    NiGeometryData::SaveBinary(kStream);

    NiBool bRadii = (m_pfRadii != NULL);
    NiStreamSaveBinary(kStream, bRadii);
    if (bRadii)
    {
        NiStreamSaveBinary(kStream, m_pfRadii, m_usVertices);
    }

    NiStreamSaveBinary(kStream,m_usActive);

    NiBool bSize = (m_pfSizes != NULL);
    NiStreamSaveBinary(kStream, bSize);
    if (bSize)
    {
        NiStreamSaveBinary(kStream, m_pfSizes, m_usVertices);
    }

    NiBool bHasRotation = (m_pkRotations != NULL);
    NiStreamSaveBinary(kStream, bHasRotation);
    if (bHasRotation)
    {
        for (unsigned int i = 0; i < m_usVertices; i++)
            m_pkRotations[i].SaveBinary(kStream);
    }

    NiBool bHasRotationAngles = (m_pfRotationAngles != NULL);
    NiStreamSaveBinary(kStream, bHasRotationAngles);
    if (bHasRotationAngles)
    {
        for (unsigned int ui = 0; ui < m_usVertices; ui++)
        {
            NiStreamSaveBinary(kStream, m_pfRotationAngles[ui]);
        }
    }

    NiBool bHasRotationAxes = (m_pkRotationAxes != NULL);
    NiStreamSaveBinary(kStream, bHasRotationAxes);
    if (bHasRotationAxes)
    {
        for (unsigned int i = 0; i < m_usVertices; i++)
            m_pkRotationAxes[i].SaveBinary(kStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073F270 XB1.2.1 0x82633230 PC1.2 0x009082B0 PC1.1 0x007DCA70 PC1.0 0x007DCA00 XB1.0 ?.
bool NiParticlesData::IsEqual(NiObject* pkObject)
{
    if (!NiGeometryData::IsEqual(pkObject)) return false;
    NiParticlesData* dest = static_cast<NiParticlesData*>(pkObject);
    if ((m_pfRadii && !dest->m_pfRadii) || (!m_pfRadii && dest->m_pfRadii))
        return false;
    if (m_pfRadii)
    {
        for (UInt16 i = 0; i < m_usVertices; ++i)
            if (m_pfRadii[i] != dest->m_pfRadii[i]) return false;
    }
    if (m_usActive != dest->m_usActive) return false;
    if ((m_pfSizes && !dest->m_pfSizes) || (!m_pfSizes && dest->m_pfSizes))
        return false;

    if (m_pfSizes)
    {
        for (UInt16 i = 0; i < m_usVertices; ++i)
            if (m_pfSizes[i] != dest->m_pfSizes[i]) return false;
    }
    if ((m_pkRotations && !dest->m_pkRotations) ||
        (!m_pkRotations && dest->m_pkRotations))
        return false;
    if (m_pkRotations)
    {
        for (UInt32 i = 0; i < m_usVertices; ++i)
            if (m_pkRotations[i] != dest->m_pkRotations[i])
                return false;
    }
    if (m_pfRotationAngles)
    {
        for (UInt32 i = 0; i < m_usVertices; ++i)
            if (m_pfRotationAngles[i] != dest->m_pfRotationAngles[i])
                return false;
    }
    if (m_pkRotationAxes)
    {
        for (UInt32 i = 0; i < m_usVertices; ++i)
            if (m_pkRotationAxes[i] != dest->m_pkRotationAxes[i])
                return false;
    }
    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0073FB80 XB1.2.1 0x82633DC8 PC1.2 0x00908BC0 PC1.1 0x007DD300 PC1.0 0x007DD290 XB1.0 ?.
void NiParticlesData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiParticlesData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pfRadii", m_pfRadii));
    pkStrings->Add(NiGetViewerString("m_usActive", m_usActive));
    pkStrings->Add(NiGetViewerString("m_pfSizes", m_pfSizes));
    pkStrings->Add(NiGetViewerString("m_pkRotations", m_pkRotations));
    pkStrings->Add(NiGetViewerString("m_pfRotationAngles",
        m_pfRotationAngles));
    pkStrings->Add(NiGetViewerString("m_pkRotationAxes", m_pkRotationAxes));
}

// FUNCTION PC1.2.1 0x0073F210 XB1.2.1 0x826330B0 PC1.2 0x00908250 PC1.1 0x007DCA50 PC1.0 0x007DC9E0 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073F170 XB1.2.1 0x826331F0 PC1.2 0x009081B0 PC1.1 0x007DC9B0 PC1.0 0x007DC940 XB1.0 ?.
NiObject* NiParticlesData::CreateOldRotatingParticlesObject()
{
    NiParticlesData* pkData = new NiParticlesData;
    pkData->m_bIsOldRotatingParticlesObject = true;

    return pkData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073F0D0 XB1.2.1 0x826331A8 PC1.2 0x00908110 PC1.1 0x007DC920 PC1.0 0x007DC8B0 XB1.0 ?.
NiObject* NiParticlesData::CreateObject()
{
    return new NiParticlesData;
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
void NiParticlesData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
bool NiParticlesData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}
