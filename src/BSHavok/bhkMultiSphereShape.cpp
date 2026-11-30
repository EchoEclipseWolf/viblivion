// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMultiSphereShape.cpp).
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkStream.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkcollide/shape/MultiSphere/hkMultiSphereShape.h>
#include <intrin.h>
#include "Types.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4* bhkMultiSphereShape::GethkSpheres()
{
    return (this && phkObject) ? (**this)->getSpheres() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 bhkMultiSphereShape::GetNumSpheres()
{
    return (this && phkObject) ? (**this)->getNumSpheres() : 0;
}

// INIT PC1.2.1 0x00A12600 XB1.2.1 ? PC1.2 0x00A00780 PC1.1 0x009DEDF0 PC1.0 0x009CD7C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FEC XB1.2.1 0x82AEC4C0 PC1.2 0x00B9C9EC PC1.1 0x00B63940 PC1.0 0x00B49CC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkMultiSphereShape, bhkSphereRepShape);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B7470 XB1.2.1 0x827C5BC8 PC1.2 0x0070F850 PC1.1 0x00765FD0 PC1.0 0x007662D0 XB1.0 ?.
NiObject* bhkMultiSphereShape::CreateObject()
{
    return new bhkMultiSphereShape;
}

// FUNCTION PC1.2.1 0x00563AD0 XB1.2.1 0x822BBC80 PC1.2 0x00563A50 PC1.1 0x005574E0 PC1.0 0x00557B30 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 0x8285A2A0 PC1.2 0x00418E80 PC1.1 0x00417FD0 PC1.0 0x00807960 XB1.0 ?.
UInt32 bhkMultiSphereShape::QCinfoSize()
{
    return 0x10;
}

// GLOBAL PC1.2.1 0x00BA7FE8 XB1.2.1 ? PC1.2 0x00B9C9E8 PC1.1 0x00B6393C PC1.0 0x00B49CC4 XB1.0 ?. Name src: OR PDB
UInt32 bhkMultiSphereShape::iCount;

// FUNCTION PC1.2.1 0x008B7400 XB1.2.1 0x827C5B78 PC1.2 0x0070F7E0 PC1.1 0x00765F70 PC1.0 0x00766270 XB1.0 ?.
bhkMultiSphereShape::~bhkMultiSphereShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7520 XB1.2.1 0x827C5C40 PC1.2 0x0070F900 PC1.1 0x00766060 PC1.0 0x00766360 XB1.0 ?.
NiObject* bhkMultiSphereShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkMultiSphereShape* pobj = new bhkMultiSphereShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Writes the count followed by the vectors; defined with bhkMoppBvTreeShape.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B77A0 XB1.2.1 0x827C5ED8 PC1.2 0x0070FB80 PC1.1 0x007662A0 PC1.0 0x007665A0 XB1.0 ?.
void bhkMultiSphereShape::GetCinfo(hkMultiSphereShapeCinfo& arInfo)
{
    bhkShape::GetCinfo(*(hkSphereRepShapeCinfo*)&arInfo);
    int ispheres = GetNumSpheres();
    arInfo.m_spheres.m_size = 0;
    hkArray<hkVector4>& kSpheres = arInfo.m_spheres;
    kSpheres.reserve(ispheres);
    kSpheres.m_size = ispheres;
    const hkVector4* pSpheres = GethkSpheres();
    for (int i = 0; i < ispheres; ++i)
        kSpheres.m_data[i].getQuad() = pSpheres[i].getQuad();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7650 XB1.2.1 0x827C5D00 PC1.2 0x0070FA30 PC1.1 0x00766170 PC1.0 0x00766470 XB1.0 ?.
void bhkMultiSphereShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkMultiSphereShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            int i = pi->m_spheres.m_size;
            while (i--)
            {
                pi->m_spheres.m_data[i].mul4(fscale);
            }
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7C70 XB1.2.1 0x827C61A8 PC1.2 0x00710050 PC1.1 0x007667C0 PC1.0 0x00766AC0 XB1.0 ?.
hkSerializableCinfo* bhkMultiSphereShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkMultiSphereShapeCinfo* pkInfo = new hkMultiSphereShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7CE0 XB1.2.1 0x827C65C8 PC1.2 0x007100C0 PC1.1 0x00766830 PC1.0 0x00766B30 XB1.0 ?.
void bhkMultiSphereShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkMultiSphereShapeCinfo* pi = (hkMultiSphereShapeCinfo*)pInfo;
        if (pi)
        {
            pi->~hkMultiSphereShapeCinfo();
            ::operator delete(pi);
        }
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B76E0 XB1.2.1 0x827C5DA8 PC1.2 0x0070FAC0 PC1.1 0x00766200 PC1.0 0x00766500 XB1.0 ?.
void bhkMultiSphereShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkMultiSphereShapeCinfo* pkInfo = (hkMultiSphereShapeCinfo*)apInfo;
        hkMultiSphereShape* po = new hkMultiSphereShape(pkInfo->m_spheres.begin(), pkInfo->m_spheres.getSize());
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7610 XB1.2.1 0x827C5E70 PC1.2 0x0070F9F0 PC1.1 0x00766140 PC1.0 0x00766440 XB1.0 ?.
void bhkMultiSphereShape::LoadBinary(NiStream& arStream)
{
    bhkShape::LoadBinary(arStream);
    hkMultiSphereShapeCinfo* pi = QCinfoPtr();
    if (pi)
        bhkStream::LoadBinary(arStream, pi->m_spheres);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7830 XB1.2.1 0x827C5FA0 PC1.2 0x0070FC10 PC1.1 0x00766320 PC1.0 0x00766620 XB1.0 ?.
void bhkMultiSphereShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkMultiSphereShapeCinfo* pi = (hkMultiSphereShapeCinfo*)CreateCinfo(bcreated);
    hkArray<hkVector4> spheres;
    if (pi)
        spheres.swap(pi->m_spheres);
    bhkShape::SaveBinary(arStream);
    if (pi)
    {
        bhkStream::SaveBinary(arStream, spheres);
        KillCinfo(bcreated);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7930 XB1.2.1 0x827C6098 PC1.2 0x0070FD10 PC1.1 0x00766410 PC1.0 0x00766710 XB1.0 ?.
bool bhkMultiSphereShape::IsEqual(NiObject* apObject)
{
    bool bres = bhkShape::IsEqual(apObject);
    if (bres)
    {
        hkMultiSphereShapeCinfo srcInfo;
        hkMultiSphereShapeCinfo dstInfo;
        GetCinfo(srcInfo);
        static_cast<bhkMultiSphereShape*>(apObject)->GetCinfo(dstInfo);
        bres = bhkStream::IsEqual(srcInfo.m_spheres, dstInfo.m_spheres);
    }
    return bres;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7A60 XB1.2.1 0x827C62D0 PC1.2 0x0070FE40 PC1.1 0x00766540 PC1.0 0x00766840 XB1.0 ?.
void bhkMultiSphereShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSphereRepShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    int inumSpheres = GetNumSpheres();
    apStrings->Add(NiGetViewerString("Num Spheres", inumSpheres));
    const hkVector4* pspheres = GethkSpheres();
    if (pspheres)
    {
        for (int I = 0; I < inumSpheres; ++I)
        {
            float fRadius = (*pspheres)(3);
            NiPoint3 spherePos;
            spherePos.x = HK2NI(pspheres->getSimdAt(0));
            spherePos.y = HK2NI(pspheres->getSimdAt(1));
            spherePos.z = HK2NI(pspheres->getSimdAt(2));
            char str[0x20];
            sprintf(str, "Pos %d", I);
            apStrings->Add(spherePos.GetViewerString(str));
            sprintf(str, "Radius %d", I);
            apStrings->Add(NiGetViewerString(str, fRadius));
            ++pspheres;
        }
    }
}

// FUNCTION PC1.2.1 0x00564CE0 XB1.2.1 ? PC1.2 0x00564C40 PC1.1 0x00558440 PC1.0 0x00558A90 XB1.0 ?.
