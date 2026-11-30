// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/hkShape.h>
#include <hkmath/basetypes/hkGeometry.h>
#include <hkutilities/inertia/hkInertiaTensorComputer.h>
#include "BSHavok/bhkCharacterListener.h"

// FUNCTION PC1.2.1 0x00531D60 XB1.2.1 0x82286F10 PC1.2 0x005319A0 PC1.1 0x005266F0 PC1.0 0x00526C20 XB1.0 ?.

// INIT PC1.2.1 0x00A122E0 XB1.2.1 ? PC1.2 0x00A00460 PC1.1 0x009DD410 PC1.0 0x009CBDC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D78 XB1.2.1 0x82AEC3E8 PC1.2 0x00B9C778 PC1.1 0x00B62F70 PC1.0 0x00B492F0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkShape, bhkSerializable);

// GLOBAL PC1.2.1 0x00BA7D70 XB1.2.1 ? PC1.2 0x00B9C770 PC1.1 0x00B62F68 PC1.0 0x00B492E8 XB1.0 ?. Name src: OR PDB
UInt32 bhkShape::iCount;

// GLOBAL PC1.2.1 0x00BA7D74 XB1.2.1 0x82AEC3E4 PC1.2 0x00B9C774 PC1.1 0x00B62F6C PC1.0 0x00B492EC XB1.0 ?. Name src: OR PDB
bool bhkShape::bMaterialColor;

// FUNCTION PC1.2.1 0x008A2550 XB1.2.1 0x827B6CC0 PC1.2 0x006FA9A0 PC1.1 0x00734540 PC1.0 0x007346F0 XB1.0 ?.
bhkShape::~bhkShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2670 XB1.2.1 0x827B6EA8 PC1.2 0x006FAAC0 PC1.1 0x00734650 PC1.0 0x00734800 XB1.0 ?.
void bhkShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bhkSerializable::CopyMembers(apDest, arCloneData);
    static_cast<bhkShape*>(apDest)->eMaterial = eMaterial;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2690 XB1.2.1 0x827B6EE8 PC1.2 0x006FAAE0 PC1.1 0x00734670 PC1.0 0x00734820 XB1.0 ?.
void bhkShape::GetCinfo(hkShapeCinfo& arInfo)
{
    hkShape* ps = **this;

    arInfo.m_userData = ps ? ps->m_userData : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A26C0 XB1.2.1 0x827B6F18 PC1.2 0x006FAB10 PC1.1 0x007346A0 PC1.0 0x00734850 XB1.0 ?.
void bhkShape::Link(bool abAttach)
{
    hkShape* ps = **this;
    if (ps)
        ps->m_userData = abAttach ? (hkUlong)this : 0;
    bhkRefObject::Link(abAttach);
}

// Display names of the shape materials.

// GLOBAL PC1.2.1 0x00B2E908 XB1.2.1 ? PC1.2 0x00B24720 PC1.1 0x00AE6258 PC1.0 0x00AD0C48 XB1.0 ?. Name src: OR PDB
char* bhkShape::pMaterialNameA[31] = { const_cast<char*>("STONE"), const_cast<char*>("CLOTH"), const_cast<char*>("DIRT"), const_cast<char*>("GLASS"), const_cast<char*>("GRASS"), const_cast<char*>("METAL"), const_cast<char*>("ORGANIC"), const_cast<char*>("SKIN"), const_cast<char*>("WATER"), const_cast<char*>("WOOD"), const_cast<char*>("HEAVY STONE"), const_cast<char*>("HEAVY METAL"), const_cast<char*>("HEAVY WOOD"), const_cast<char*>("CHAIN"), const_cast<char*>("SNOW"), const_cast<char*>("STONE STAIRS"), const_cast<char*>("CLOTH STAIRS"), const_cast<char*>("DIRT STAIRS"), const_cast<char*>("GLASS STAIRS"), const_cast<char*>("GRASS STAIRS"), const_cast<char*>("METAL STAIRS"), const_cast<char*>("ORGANIC STAIRS"), const_cast<char*>("SKIN STAIRS"), const_cast<char*>("WATER STAIRS"), const_cast<char*>("WOOD STAIRS"), const_cast<char*>("HEAVY STONE STAIRS"), const_cast<char*>("HEAVY METAL STAIRS"), const_cast<char*>("HEAVY WOOD STAIRS"), const_cast<char*>("CHAIN STAIRS"), const_cast<char*>("SNOW STAIRS"), const_cast<char*>("ELEVATOR") };

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2A50 XB1.2.1 0x827B72F0 PC1.2 0x006FAEA0 PC1.1 0x00734A30 PC1.0 0x00734BE0 XB1.0 ?.
void bhkShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    const char* materialName = bhkShape::pMaterialNameA[eMaterial];
    apStrings->Add(NiGetViewerString("MATERIAL", materialName));
}

// Per-material display colors.
// GLOBAL PC1.2.1 0x00B2E988 XB1.2.1 0x82A51428 PC1.2 0x00B247A0 PC1.1 0x00AE62D8 PC1.0 0x00AD0CC8 XB1.0 ?. Name src: OR PDB
const NiColor pMaterialColorsA[31] = {
    NiColor(0.65f, 0.65f, 0.55f), NiColor(1.0f, 1.0f, 0.5f), NiColor(0.81f, 0.73f, 0.47f), NiColor(0.5f, 0.86f, 0.86f),
    NiColor(0.0f, 1.0f, 0.0f), NiColor(0.43f, 0.55f, 0.56f), NiColor(1.0f, 0.5f, 0.0f), NiColor(1.0f, 0.74f, 0.65f),
    NiColor(0.0f, 0.67f, 0.98f), NiColor(0.81f, 0.6f, 0.4f), NiColor(0.45f, 0.45f, 0.35f), NiColor(0.23f, 0.35f, 0.36f),
    NiColor(0.61f, 0.4f, 0.2f), NiColor(0.82f, 0.82f, 0.82f), NiColor(1.0f, 1.0f, 1.0f), NiColor(0.1f, 0.1f, 0.1f),
    NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f),
    NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f),
    NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f),
    NiColor(0.1f, 0.1f, 0.1f), NiColor(0.1f, 0.1f, 0.1f), NiColor(1.0f, 0.0f, 1.0f)
};

// Reads the shape cinfo and moves its material id (clamped below 0x1F) into the shape.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A25C0 XB1.2.1 0x827B6D58 PC1.2 0x006FAA10 PC1.1 0x007345A0 PC1.0 0x00734750 XB1.0 ?.
void bhkShape::LoadBinary(NiStream& arStream)
{
    bhkSerializable::LoadBinary(arStream);
    bool bCreated;
    hkShapeCinfo* pi = (hkShapeCinfo*)CreateCinfo(bCreated);
    if (pi)
    {
        if (pi->m_userData >= 0x1F)
            pi->m_userData = 0;
        eMaterial = pi->m_userData;
        pi->m_userData = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2610 XB1.2.1 0x827B6DD0 PC1.2 0x006FAA60 PC1.1 0x007345F0 PC1.0 0x007347A0 XB1.0 ?.
void bhkShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkShapeCinfo* pi = (hkShapeCinfo*)CreateCinfo(bcreated);
    pi->m_userData = eMaterial;
    bhkSerializable::SaveBinary(arStream);
    KillCinfo(bcreated);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2650 XB1.2.1 0x827B6E48 PC1.2 0x006FAAA0 PC1.1 0x00734630 PC1.0 0x007347E0 XB1.0 ?.
bool bhkShape::IsEqual(NiObject* apObject)
{
    bool bres = bhkSerializable::IsEqual(apObject);
    if (bres)
        bres = static_cast<bhkShape*>(apObject)->eMaterial == eMaterial;
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A26F0 XB1.2.1 0x827B6F48 PC1.2 0x006FAB40 PC1.1 0x007346D0 PC1.0 0x00734880 XB1.0 ?.
hkResult bhkShape::CalcMass(hkMassProperties& arProp)
{
    UInt32 uiResult = 0;
    hkShape* ps = **this;
    if (ps)
    {
        hkInertiaTensorComputer::computeShapeVolumeMassProperties(ps, arProp.m_mass, arProp);
    }
    else
        uiResult = 1;
    return (hkResult)uiResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2730 XB1.2.1 0x827B6D20 PC1.2 0x006FAB80 PC1.1 0x00734700 PC1.0 0x007348B0 XB1.0 ?.
void bhkShape::GetMaterialColor(MATERIAL_TYPE aeType, NiColor& arColor)
{
    arColor = pMaterialColorsA[aeType];
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2760 XB1.2.1 0x827B6FB0 PC1.2 0x006FABB0 PC1.1 0x00734730 PC1.0 0x007348E0 XB1.0 ?.
bool bhkShape::CanShare(NiCloningProcess& arCloneData)
{
    return static_cast<BSCloningProcess&>(arCloneData).QFull();
}

// Converts a Havok vector to a Gamebryo point.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A27B0 XB1.2.1 0x827B6FF8 PC1.2 0x006FAC00 PC1.1 0x00734780 PC1.0 0x00734930 XB1.0 ?.
void bhkShape::BuildDisplayFromhkGeometry(NiNode* apNode, hkGeometry* apGeom, const char* apName)
{
    hkGeometry* pGeometry = apGeom;
    if (!pGeometry)
        return;
    UInt32 iverts = pGeometry->m_vertices.getSize();
    UInt32 itris = pGeometry->m_triangles.getSize();
    if (!iverts || !itris)
        return;
    NiPoint3* pverts = new NiPoint3[iverts];
    UInt16* ptris = new UInt16[itris * 3];
    for (UInt32 I = 0; I < iverts; I++)
        HK2NI(&pverts[I], &pGeometry->m_vertices[I]);
    for (UInt32 I = 0; I < itris; I++)
    {
        hkGeometry::Triangle tri = pGeometry->m_triangles[I];
        ptris[I * 3] = (UInt16)tri.m_a;
        ptris[I * 3 + 1] = (UInt16)tri.m_b;
        ptris[I * 3 + 2] = (UInt16)tri.m_c;
    }
    NiTriShape* pts = new NiTriShape((UInt16)iverts, pverts, 0, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE, (UInt16)itris, ptris);
    if (apName)
        pts->SetName(apName);
    pts->GetModelData()->CreateNormals(true);
    SetupColor(pts);
    apNode->AttachChild(pts, false);
}

// Debug colour per material.

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2600 XB1.2.1 ? PC1.2 0x006FAA50 PC1.1 0x007345E0 PC1.0 0x00734790 XB1.0 ?.
void bhkShape::LinkObject(NiStream& arStream)
{
    bhkSerializable::LinkObject(arStream);
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006EC2C0 XB1.2.1 ? PC1.2 F0x0091C400 PC1.1 F0x00770820 PC1.0 F0x007AF4B0 XB1.0 ?.
bool bhkShape::RegisterStreamables(NiStream& arStream)
{
    return bhkSerializable::RegisterStreamables(arStream);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2950 XB1.2.1 0x827B7200 PC1.2 0x006FADA0 PC1.1 0x00734930 PC1.0 0x00734AE0 XB1.0 ?.
void bhkShape::SetupColor(NiAVObject* apObject)
{
    if (apObject && bhkShape::bMaterialColor)
    {
        NiColor clr = pMaterialColorsA[eMaterial];
        NiMaterialProperty* pmat = new NiMaterialProperty();
        pmat->SetAmbientColor(NiColor::WHITE);
        pmat->SetDiffuseColor(NiColor::WHITE);
        pmat->SetEmissiveColor(clr);
        apObject->AttachProperty(pmat);
    }
}
