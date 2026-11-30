// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileRect.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileRect.h"
#include "TESShared/BSScissorTriShape.h"
#include "Types.h"

// Name & args src: EXE.
// FUNCTION PC1.2.1 0x00581A30 XB1.2.1 0x822E12E8 PC1.2 0x00581980 PC1.1 0x00573E00 PC1.0 0x00573FA0 XB1.0 ?.



// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00591D40 XB1.2.1 0x822F32D0 PC1.2 0x00591CB0 PC1.1 0x00584C90 PC1.0 0x00584E50 XB1.0 ?.
void TileRect::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    Tile::Init(apParent, apName, apReplacedTile);
    Set(Tile::eRed, 255.0f);
    Set(Tile::eGreen, 255.0f);
    Set(Tile::eBlue, 255.0f);
    Set(Tile::eAlpha, 0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00591DC0 XB1.2.1 0x822F3380 PC1.2 0x00591D30 PC1.1 0x00584D00 PC1.0 0x00584EB0 XB1.0 ?.
NiNode* TileRect::MakeNode()
{
    NiNode* apParent = GetParentModel();
    float fx = GetFloat(Tile::eX);
    float fy = -GetFloat(Tile::eY);
    float fwidth = GetFloat(Tile::eWidth);
    float fheight = GetFloat(Tile::eHeight);
    float fred = GetFloat(Tile::eRed) * 0.0078125f;
    float fgreen = GetFloat(Tile::eGreen) * 0.0078125f;
    float fblue = GetFloat(Tile::eBlue) * 0.0078125f;
    float falpha = GetFloat(Tile::eAlpha) * 0.0078125f;
    NiPoint3* pvertices = (NiPoint3*)operator new(sizeof(NiPoint3) * 4);
    UInt16* pvert_order = (UInt16*)operator new(sizeof(UInt16) * 6);
    NiPoint3 corner0( 0.0f, 0.0f, 0.0f );
    pvertices[0] = corner0;
    NiPoint3 corner1( 0.0f, 0.0f, -fheight );
    pvertices[1] = corner1;
    NiPoint3 corner2( fwidth, 0.0f, 0.0f );
    pvertices[2] = corner2;
    NiPoint3 corner3( fwidth, 0.0f, -fheight );
    pvertices[3] = corner3;
    pvert_order[0] = 0;
    pvert_order[1] = 1;
    pvert_order[2] = 2;
    pvert_order[3] = 2;
    pvert_order[4] = 1;
    pvert_order[5] = 3;
    NiTriShape* ptri;
    if (GetFloat(Tile::eClips) == 2.0f)
    {
        ptri = new BSScissorTriShape(4, pvertices, 0, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order, 0, 0, (SInt32)InterfaceManager::GetScreenWidth(), (SInt32)InterfaceManager::GetScreenHeight());
        bIsScissor = true;
    }
    else
    {
        ptri = new NiTriShape(4, pvertices, 0, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order);
        bIsScissor = false;
    }
    NiMaterialProperty* pmaterial = new NiMaterialProperty;
    pmaterial->SetAlpha(falpha);
    NiColor color;
    color.r = fred;
    color.g = fgreen;
    color.b = fblue;
    pmaterial->SetAmbientColor(color);
    pmaterial->SetDiffuseColor(color);
    pmaterial->SetSpecularColor(NiColor::WHITE);
    ptri->AttachProperty(pmaterial);
    ptri->SetTranslate(fx, GetFloat(Tile::eDepth) * -0.00800000037997961f, fy);
    pModel = new NiNode(0);
    pModel->AttachChild(ptri, true);
    if (!apParent)
        apParent = InterfaceManager::Instance(false, true)->GetInterfaceRoot();
    apParent->AttachChild(pModel, true);
    pModel->SetName(xName.m_data);
    pModel->SetAppCulled(GetFloat(Tile::eVisible) == 1.0f);
    pModel->UpdateEffects();
    pModel->UpdateProperties();
    InterfaceManager::Instance(false, true)->bNeedToUpdate = 1;
    pModel->AddExtraData(new Tile::Extra(this, pModel));
    FinalPostParse(0xFAD, GetFloat(Tile::eX), 0);
    FinalPostParse(0xFAC, GetFloat(Tile::eY), 0);
    return pModel;
}

