// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/TileWindow.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileImage.h"
#include "Oblivion/Interface/TileRect.h"
#include "Oblivion/Interface/TileText.h"
#include "Oblivion/Interface/TileWindow.h"
#include "TESShared/BSScissorNode.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00590280 XB1.2.1 0x822F0EC8 PC1.2 0x005901E0 PC1.1 0x00583210 PC1.0 0x005832F0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00592A70 XB1.2.1 0x822F4940 PC1.2 0x005929D0 PC1.1 0x00585990 PC1.0 0x00585B40 XB1.0 ?.
NiNode* TileWindow::MakeNode()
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
    NiTriShape* ptri = new NiTriShape(4, pvertices, 0, 0, 0, 0, NiGeometryData::NBT_METHOD_NONE, 2, pvert_order);
    NiMaterialProperty* pmaterial = new NiMaterialProperty;
    pmaterial->SetAlpha(falpha);
    NiColor color(fred, fgreen, fblue);
    pmaterial->SetAmbientColor(color);
    pmaterial->SetDiffuseColor(color);
    pmaterial->SetSpecularColor(NiColor::WHITE);
    ptri->AttachProperty(pmaterial);
    ptri->SetTranslate(fx, GetFloat(Tile::eDepth) * -0.00800000037997961f, fy);
    pModel = new BSScissorNode;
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

// FUNCTION PC1.2.1 0x005901B0 XB1.2.1 ? PC1.2 0x00590110 PC1.1 0x00583230 PC1.0 0x00583310 XB1.0 ?.
TileWindow::~TileWindow()
{
    if (!bReleased)
        Release();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590000 XB1.2.1 ? PC1.2 0x0058FF60 PC1.1 0x00583010 PC1.0 0x00583210 XB1.0 ?.
Tile* TileImage::BuildTile(Tile* apParent)
{
    return new TileImage;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590070 XB1.2.1 ? PC1.2 0x0058FFD0 PC1.1 0x00583070 PC1.0 0x00582F60 XB1.0 ?.
Tile* TileRect::BuildTile(Tile* apParent)
{
    return new TileRect;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00590220 XB1.2.1 ? PC1.2 0x00590180 PC1.1 0x005831B0 PC1.0 0x00583290 XB1.0 ?.
Tile* TileWindow::BuildTile(Tile* apParent)
{
    return new TileWindow;
}

