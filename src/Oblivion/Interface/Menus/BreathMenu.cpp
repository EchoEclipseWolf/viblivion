// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/BreathMenu.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "TESShared/Animation.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWaterForm.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00596520 XB1.2.1 0x822FAB50 PC1.2 0x00596480 PC1.1 0x00589300 PC1.0 0x005894B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00596420 XB1.2.1 ? PC1.2 0x00596380 PC1.1 0x00589180 PC1.0 0x00589330 XB1.0 ?.
BreathMenu::BreathMenu()
{
    pMain = 0;
    pProgress = 0;
    iLastPercentage = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00596440 XB1.2.1 0x822FAD20 PC1.2 0x005963A0 PC1.1 0x005891C0 PC1.0 0x00589370 XB1.0 ?.
void BreathMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pMain = apTile;
    else if (aiID == 2)
        pProgress = apTile;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596470 XB1.2.1 ? PC1.2 0x005963D0 PC1.1 0x00589260 PC1.0 0x00589410 XB1.0 ?.
float BreathMenu::GetPercentage()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
    if (tile)
        return (float)(SInt32)dynamic_cast<BreathMenu*>(tile->GetMenu())->iLastPercentage;
    return 1.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005964B0 XB1.2.1 ? PC1.2 0x00596410 PC1.1 0x005892A0 PC1.0 0x00589450 XB1.0 ?.
void BreathMenu::Hide()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeOut();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005964E0 XB1.2.1 ? PC1.2 0x00596440 PC1.1 0x005892D0 PC1.0 0x00589480 XB1.0 ?.
void BreathMenu::Show()
{
    Tile* tile = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
    if (tile)
    {
        Menu* menu = tile->GetMenu();
        if (menu)
            menu->StartFadeIn();
    }
}

// Breath meter.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005965C0 XB1.2.1 0x822FABB8 PC1.2 0x00596520 PC1.1 0x00589320 PC1.0 0x005894D0 XB1.0 ?.
Tile* BreathMenu::Create()
{
    Tile* old = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
    if (old)
        delete old;
    Tile* root = InterfaceManager::Instance(false, true)->GetMenusRoot();
    Tile* tile = root->ReadFile("Data\\Menus\\breath_meter_menu.xml");
    Menu* menu = tile->GetMenu();
    if (menu)
    {
        if (menu->GetClass() == 0x415)
        {
            menu->SetMenuTile(dynamic_cast<TileMenu*>(tile));
            if (!dynamic_cast<BreathMenu*>(menu)->IsWellFormedMenu())
            {
                Warning("Breath Meter Menu Creation Failed... Are your menu and art resources up to date?");
                delete menu;
                return 0;
            }
            BreathMenu::SetPercentage(1.0f);
            tile->UpdateChildren(false);
            return tile;
        }
        if (menu->GetMenuTile())
            delete menu;
    }
    return 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00596550 XB1.2.1 0x822FAD40 PC1.2 0x005964B0 PC1.1 0x005891F0 PC1.0 0x005893A0 XB1.0 ?.
void BreathMenu::SetPercentage(float afValue)
{
    Tile* ptile = (Tile*)Tile::GetMenuByClass(Interface::eBreathMenu);
    if (ptile)
    {
        BreathMenu* pmenu = dynamic_cast<BreathMenu*>(ptile->GetMenu());
        SInt32 ipercent = (SInt32)(afValue * 100.0f);
        if (pmenu->iLastPercentage != ipercent)
        {
            pmenu->iLastPercentage = ipercent;
            pmenu->pProgress->Set(Tile::eUser1, (float)ipercent);
        }
    }
}
