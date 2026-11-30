// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/MenuManager.h).
#ifndef OBLIVION_INTERFACE_MENUMANAGER_H
#define OBLIVION_INTERFACE_MENUMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/TileImage.h"
#include "TESShared/Renderer.h"
#include "Types.h"
#include "TESShared/BSString.h"
#include "Types.h"

// Creates menus by class id.
// Type location src: OR PDB.
// CLASS MenuManager. Name src: OR PDB
class MenuManager
{
public:
    // GLOBAL PC1.2.1 0x00B3A708 XB1.2.1 ? PC1.2 0x00B3A708 PC1.1 0x00AFAC60 PC1.0 0x00AE1710 XB1.0 ?. Name src: OR PDB
    static MenuManager* pInstance;
    MenuManager();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00587B20 XB1.2.1 0x822E5B20 PC1.2 0x00587AF0 PC1.1 0x0057AF70 PC1.0 0x0057B150 XB1.0 ?.
    static MenuManager* Instance(bool abCreate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00587CF0 XB1.2.1 ? PC1.2 0x00587CC0 PC1.1 0x0057B000 PC1.0 0x0057B1E0 XB1.0 ?.
    static void Free();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00587D20 XB1.2.1 0x822E5B98 PC1.2 0x00587CF0 PC1.1 0x0057B160 PC1.0 0x0057B340 XB1.0 ?.
    Menu* CreateMenuByClass(SInt32 aiMenuClass);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005877D0 XB1.2.1 0x822E7570 PC1.2 0x005877A0 PC1.1 0x0057AC70 PC1.0 0x0057AE40 XB1.0 ?.
    Menu* GetFrontmostMenu();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005878B0 XB1.2.1 0x822E7750 PC1.2 0x00587880 PC1.1 0x0057AD40 PC1.0 0x0057AF10 XB1.0 ?.
    bool IsMenuOpen(SInt32 aiClass);
    // Deletes the menu of a class, returning whether there was one.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00587440 XB1.2.1 ? PC1.2 0x00587410 PC1.1 0x0057ABF0 PC1.0 0x0057ADC0 XB1.0 ?.
    bool DeleteMenu(SInt32 aiClass);
    // Recreates the menu of a class.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00587550 XB1.2.1 0x822E71D8 PC1.2 0x00587520 PC1.1 0x0057A980 PC1.0 0x0057AB50 XB1.0 ?.
    Tile* ReloadMenu(SInt32 aiClass);
};

#endif // OBLIVION_INTERFACE_MENUMANAGER_H
