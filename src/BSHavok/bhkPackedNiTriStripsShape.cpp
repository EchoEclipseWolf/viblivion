// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPackedNiTriStripsShape.cpp).
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkCharacterListener.h"

// INIT PC1.2.1 0x00A12960 XB1.2.1 ? PC1.2 0x00A00AE0 PC1.1 0x009E45E0 PC1.0 0x009D2FB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8124 XB1.2.1 0x82AEC610 PC1.2 0x00B9CB24 PC1.1 0x00B65750 PC1.0 0x00B4BAD8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPackedNiTriStripsShape, bhkShapeCollection);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C5160 XB1.2.1 0x827D8898 PC1.2 0x0071D440 PC1.1 0x00796120 PC1.0 0x00796330 XB1.0 ?.
NiObject* bhkPackedNiTriStripsShape::CreateObject()
{
    return new bhkPackedNiTriStripsShape;
}

// FUNCTION PC1.2.1 0x008C5620 XB1.2.1 0x827D87A0 PC1.2 0x0071D900 PC1.1 0x00796580 PC1.0 0x00796780 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8120 XB1.2.1 ? PC1.2 0x00B9CB20 PC1.1 0x00B6574C PC1.0 0x00B4BAD4 XB1.0 ?. Name src: OR PDB
UInt32 bhkPackedNiTriStripsShape::iCount;

// FUNCTION PC1.2.1 0x008C50A0 XB1.2.1 0x827D87A0 PC1.2 0x0071D380 PC1.1 0x00796060 PC1.0 0x00796270 XB1.0 ?.
bhkPackedNiTriStripsShape::~bhkPackedNiTriStripsShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5110 XB1.2.1 0x827D8818 PC1.2 0x0071D3F0 PC1.1 0x007960C0 PC1.0 0x007962D0 XB1.0 ?.
void bhkPackedNiTriStripsShape::GetCinfo(hkPackedNiTriStripsShapeCinfo& arInfo)
{
    bhkShapeCollection::GetCinfo(arInfo);
    hkPackedNiTriStripsShape* ps = **this;

    if (ps)
    {
        ps->CopyCinfo(&arInfo);
    }
    else
    {
        arInfo.vScale.getQuad() = _mm_set1_ps(1.0f);
        arInfo.fRadius = 0.0f;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5210 XB1.2.1 0x827D8910 PC1.2 0x0071D4F0 PC1.1 0x007961B0 PC1.0 0x007963C0 XB1.0 ?.
NiObject* bhkPackedNiTriStripsShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkPackedNiTriStripsShape* pobj = new bhkPackedNiTriStripsShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// FUNCTION PC1.2.1 0x008C5580 XB1.2.1 0x827D8BE0 PC1.2 0x0071D860 PC1.1 0x007964F0 PC1.0 0x007966F0 XB1.0 ?.
hkPackedNiTriStripsShapeCinfo::hkPackedNiTriStripsShapeCinfo()
    : spData(0), fRadius(0.0f)
{
    spData = 0;
    vScale.getQuad() = _mm_set1_ps(1.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5300 XB1.2.1 0x827D89D0 PC1.2 0x0071D5E0 PC1.1 0x00796290 PC1.0 0x007964A0 XB1.0 ?.
void bhkPackedNiTriStripsShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkPackedNiTriStripsShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        const NiPoint3& bcreated = static_cast<BSCloningProcess&>(arCloneData).Scale;
        pi->vScale(0) = bcreated.x;
        pi->vScale(1) = bcreated.y;
        pi->vScale(2) = bcreated.z;
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5340 XB1.2.1 0x827D8A38 PC1.2 0x0071D620 PC1.1 0x007962D0 PC1.0 0x007964E0 XB1.0 ?.
void bhkPackedNiTriStripsShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkPackedNiTriStripsShape* po = new hkPackedNiTriStripsShape(*(hkPackedNiTriStripsShapeCinfo*)apInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C5640 XB1.2.1 0x827D8C50 PC1.2 0x0071D920 PC1.1 0x007965A0 PC1.0 0x007967A0 XB1.0 ?.
hkSerializableCinfo* bhkPackedNiTriStripsShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkPackedNiTriStripsShapeCinfo* pkInfo = new hkPackedNiTriStripsShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
    }
    else
    {
        arCreated = false;
    }
    return (hkSerializableCinfo*)pInfo;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C57E0 XB1.2.1 0x827D8CF0 PC1.2 0x0071DAC0 PC1.1 0x007967B0 PC1.0 0x00796980 XB1.0 ?.
void bhkPackedNiTriStripsShape::LoadBinary(NiStream& arStream)
{
    hkPackedNiTriStripsShapeCinfo* pi = QCinfoPtr();
    bhkShape::LoadBinary(arStream);
    if (pi)
    {
        NiStreamLoadBinary(arStream, pi->fRadius);
        unsigned int aiswapSize = 4;
        arStream.Istr().BinaryRead(&pi->vScale, 0x10, &aiswapSize, 1);
        arStream.ReadLinkID();
    }
}

// Skips an old-format cinfo block in the stream.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C53F0 XB1.2.1 0x827D8B00 PC1.2 0x0071D6D0 PC1.1 0x00796370 PC1.0 0x00796580 XB1.0 ?.
SInt32 bhkPackedNiTriStripsShape::LoadCInfo(NiStream& arStream)
{
    UInt32 uiSize = QCinfoSize();
    void* pBuffer = ::operator new(uiSize);
    arStream.Istr().BinaryRead(pBuffer, uiSize, 0, 0);
    ::operator delete(pBuffer);
    return uiSize;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C56E0 XB1.2.1 0x827D8B80 PC1.2 0x0071D9C0 PC1.1 0x00796650 PC1.0 0x00796850 XB1.0 ?.
void bhkPackedNiTriStripsShape::LinkObject(NiStream& arStream)
{
    hkPackedNiTriStripsShapeCinfo* pi = QCinfoPtr();
    if (pi)
        pi->spData = (hkPackedNiTriStripsData*)arStream.GetObjectFromLinkID();
    bhkShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5720 XB1.2.1 0x827D8D90 PC1.2 0x0071DA00 PC1.1 0x007966C0 PC1.0 0x007968C0 XB1.0 ?.
bool bhkPackedNiTriStripsShape::RegisterStreamables(NiStream& arStream)
{
    hkPackedNiTriStripsShape* pData = this ? static_cast<hkPackedNiTriStripsShape*>(phkObject) : 0;
    pData->spTriStripsData->RegisterStreamables(arStream);
    return bhkShapeCollection::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C5860 XB1.2.1 0x827D8F90 PC1.2 0x0071DB40 PC1.1 0x00796830 PC1.0 0x00796A00 XB1.0 ?.
void bhkPackedNiTriStripsShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    CreateCinfo(bcreated);
    hkPackedNiTriStripsShape* pData = static_cast<hkPackedNiTriStripsShape*>(phkObject);
    bhkShape::SaveBinary(arStream);
    float fRadius = pData->fRadius;
    NiStreamSaveBinary(arStream, fRadius);
    NiBinaryStreamSave(&arStream.Ostr(), &pData->vScale, 1);
    arStream.SaveLinkID(pData->spTriStripsData);
    KillCinfo(bcreated);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5750 XB1.2.1 0x827D8E00 PC1.2 0x0071DA30 PC1.1 0x007966F0 PC1.0 0x007968F0 XB1.0 ?.
bool bhkPackedNiTriStripsShape::IsEqual(NiObject* apObject)
{
    bool bres = bhkShape::IsEqual(apObject);
    if (bres)
    {
        hkPackedNiTriStripsShape* phk = apObject ? (hkPackedNiTriStripsShape*)((bhkPackedNiTriStripsShape*)apObject)->phkObject : 0;
        hkPackedNiTriStripsShape* pme = this ? (hkPackedNiTriStripsShape*)phkObject : 0;
        bres = pme->spTriStripsData == phk->spTriStripsData;
    }
    return bres;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C5900 XB1.2.1 0x827D9058 PC1.2 0x0071DBE0 PC1.1 0x007968C0 PC1.0 0x00796A90 XB1.0 ?.
void bhkPackedNiTriStripsShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShapeCollection::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkPackedNiTriStripsShape* pdata = this ? (hkPackedNiTriStripsShape*)phkObject : 0;
    UInt32 iparts = pdata->spTriStripsData->usPartCount;
    apStrings->Add(NiGetViewerString("Subparts", iparts));
    if (iparts > 5)
        iparts = 5;
    for (UInt32 i = 0; i < iparts; ++i)
    {
        apStrings->Add(NiGetViewerString("Part", i));
        CFilter(pdata->spTriStripsData->paSubPartData[i].uiFilter).GetViewerStrings(apStrings);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C5A70 XB1.2.1 0x827D9210 PC1.2 0x0071DD50 PC1.1 0x00796A30 PC1.0 0x00796C00 XB1.0 ?.
void bhkPackedNiTriStripsShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkPackedNiTriStripsData* pdata = (this ? static_cast<hkPackedNiTriStripsShape*>(phkObject) : 0)->spTriStripsData;
    NiTArray<UInt16> stripLengths(0, 1);
    NiTArray<UInt16> stripArray(0, 1);
    UInt32 uiVertexBase = 0;
    UInt32 uiFirstTriangle = 0;
    UInt32 uiTriangle = 0;
    for (SInt32 iPart = 0; iPart < pdata->usPartCount; iPart++)
    {
        // Chain the triangles of the sub part into strips: a triangle continues the strip when it starts with the
        // last two vertices of the previous one.
        UInt32 uiCount = 0;
        UInt32 uiFirst = 0;
        UInt32 uiSecond = 0;
        UInt32 uiThird = 0;
        do
        {
            const TriangleData* pTri = &pdata->paTriData[uiTriangle];
            if (!uiCount)
            {
                uiFirst = pTri->us1;
                uiSecond = pTri->us2;
                uiThird = pTri->us3;
                if ((UInt16)uiFirst >= pdata->paSubPartData[iPart].uiNumVerts + uiVertexBase)
                    break;
                stripArray.Add((UInt16)(uiFirst - uiVertexBase));
                stripArray.Add((UInt16)(uiSecond - uiVertexBase));
                stripArray.Add((UInt16)(uiThird - uiVertexBase));
                uiTriangle++;
                uiCount = 1;
            }
            else if ((UInt16)uiSecond == pTri->us1 && (UInt16)uiThird == pTri->us2)
            {
                stripArray.Add((UInt16)(pTri->us3 - uiVertexBase));
                uiTriangle++;
                uiFirst = (UInt16)uiSecond;
                uiSecond = (UInt16)uiThird;
                uiThird = pTri->us3;
                uiCount++;
            }
            else
            {
                stripLengths.Add((UInt16)(uiCount + 2));
                uiCount = 0;
            }
        } while ((UInt16)uiFirst < pdata->paSubPartData[iPart].uiNumVerts + uiVertexBase);

        NiTriStripsData* ptsd = new NiTriStripsData;
        UInt32 uiVertexCount = pdata->paSubPartData[iPart].uiNumVerts;
        NiPoint3* verts = new NiPoint3[uiVertexCount];
        UInt32 uiVertexEnd = uiVertexBase + uiVertexCount;
        for (SInt32 i = uiVertexBase; i < uiVertexEnd; i++)
        {
            const float* pSource = &pdata->paVertData[i].x;
            hkVector4 vect;
            vect(0) = pSource[0];
            vect(1) = pSource[1];
            vect(2) = pSource[2];
            NiPoint3& kOut = verts[i - uiVertexBase];
            kOut.x = HK2NI(vect.getSimdAt(0));
            kOut.y = HK2NI(vect.getSimdAt(1));
            kOut.z = HK2NI(vect.getSimdAt(2));
        }
        ptsd->SetData((UInt16)uiVertexCount, verts, 0, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE);
        UInt32 uiStrips = stripLengths.GetSize();
        UInt16* pusalengths = new UInt16[uiStrips];
        UInt32 uiIndices = stripArray.GetSize();
        UInt16* pusastrips = new UInt16[uiIndices];
        memcpy(pusalengths, stripLengths.m_pBase, uiStrips * 2);
        memcpy(pusastrips, stripArray.m_pBase, uiIndices * 2);
        ptsd->SetStripArrays((UInt16)stripLengths.GetSize(), pusalengths, pusastrips);
        ptsd->m_usTriangles = (UInt16)(uiTriangle - uiFirstTriangle);
        NiTriStrips* pniStrips = new NiTriStrips(ptsd);
        pniStrips->SetName("bhkPackedNiTriStripsShape");
        pniStrips->SetScale(GetScale());
        SetupColor(pniStrips);
        NiMaterialProperty* pmat = (NiMaterialProperty*)pniStrips->GetProperty(NiProperty::MATERIAL);
        if (pmat)
        {
            NiColor color(0.0f, 0.0f, 0.0f);
            GetMaterialColor(pdata->paSubPartData[iPart].material, color);
            pmat->SetEmissiveColor(color);
        }
        stripArray.RemoveAll();
        stripLengths.RemoveAll();
        apNode->AttachChild(pniStrips, false);
        uiVertexBase = uiVertexEnd;
        uiFirstTriangle = uiTriangle;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C57A0 XB1.2.1 ? PC1.2 0x0071DA80 PC1.1 0x00796740 PC1.0 0x00796940 XB1.0 ?.
MATERIAL_TYPE bhkPackedNiTriStripsShape::QSubMaterial(UInt32 aiKey)
{
    hkPackedNiTriStripsShape* phk = this ? static_cast<hkPackedNiTriStripsShape*>(phkObject) : 0;
    SInt32 subPart = aiKey >> 24;
    if (aiKey != 0xFFFFFFFF)
    {
        hkPackedNiTriStripsData* pData = phk->spTriStripsData;
        if ((int)subPart < (int)pData->usPartCount)
            return pData->paSubPartData[subPart].material;
    }
    return (MATERIAL_TYPE)eMaterial;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C61A0 XB1.2.1 0x827D9A70 PC1.2 0x0071E480 PC1.1 0x00797110 PC1.0 0x007972E0 XB1.0 ?.
void bhkPackedNiTriStripsShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkPackedNiTriStripsShapeCinfo* pi = (hkPackedNiTriStripsShapeCinfo*)pInfo;
        if (pi)
        {
            pi->~hkPackedNiTriStripsShapeCinfo();
            g_formHeap.FreeIfNotNull((UInt8*)pi - ((UInt8*)pi)[-1]);
        }
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C5430 XB1.2.1 ? PC1.2 F0x0071D710 PC1.1 F0x007963B0 PC1.0 F0x00797640 XB1.0 ?.
bool bhkPackedNiTriStripsShape::CanShare(NiCloningProcess& arCloneData)
{
    return bhkShape::CanShare(arCloneData);
}


// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkPackedNiTriStripsData::LinkObject(NiStream& kStream)
{
}

