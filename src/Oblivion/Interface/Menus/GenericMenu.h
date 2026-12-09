// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/GenericMenu.h).
#ifndef OBLIVION_GENERICMENU_H
#define OBLIVION_GENERICMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

template <class T> class BSSimpleList;

// Type location src: OR PDB.
// CLASS GenericMenu. Name src: EXE
class GenericMenu : public Menu
{
    friend class Interface;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetButtonClicked();
    // CLASS GenericMenu::GenericQueueItem. Name src: OR PDB
    class GenericQueueItem;
private:
    // GLOBAL PC1.2.1 0x00B3B334 XB1.2.1 ? PC1.2 0x00B3B334 PC1.1 0x00AFC034 PC1.0 0x00AE2A34 XB1.0 ?. Name src: OR PDB
    static BSSimpleList<GenericQueueItem*> pQueuedMenus;
    // GLOBAL PC1.2.1 0x00B3B2D8 XB1.2.1 ? PC1.2 0x00B3B2D8 PC1.1 0x00AFBFD8 PC1.0 0x00AE29D8 XB1.0 ?. Name src: OR PDB
    static void* pPointerReturn;
    // GLOBAL PC1.2.1 0x00B3B2DC XB1.2.1 ? PC1.2 0x00B3B2DC PC1.1 0x00AFBFDC PC1.0 0x00AE29DC XB1.0 ?. Name src: OR PDB
    static SInt32 iButtonClicked;
    // GLOBAL PC1.2.1 0x00B3B2E0 XB1.2.1 ? PC1.2 0x00B3B2E0 PC1.1 0x00AFBFE0 PC1.0 0x00AE29E0 XB1.0 ?. Name src: OR PDB
    static float pResults[21];
public:
    // FUNCTION PC1.2.1 0x005A3BE0 XB1.2.1 ? PC1.2 0x005A3A90 PC1.1 0x00596260 PC1.0 0x00596460 XB1.0 ?.
    GenericMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3CE0 XB1.2.1 0x8230ED28 PC1.2 0x005A3B90 PC1.1 0x005964E0 PC1.0 0x005966E0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 0x005A3C60 XB1.2.1 ? PC1.2 0x005A3B10 PC1.1 0x00596300 PC1.0 0x00596500 XB1.0 ?.
    virtual ~GenericMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3D80 XB1.2.1 0x8230F730 PC1.2 0x005A3C30 PC1.1 0x005963E0 PC1.0 0x005965E0 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);

    // Fades the menu out, recording the pressed button.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3D00 XB1.2.1 ? PC1.2 0x005A3BB0 PC1.1 0x00596360 PC1.0 0x00596560 XB1.0 ?.
    static void Close(SInt32 aiID);
    // Defined in GenericMenu.cpp.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005A3FF0 XB1.2.1 0x8230EDE8 PC1.2 0x005A3EA0 PC1.1 0x00596650 PC1.0 0x00596850 XB1.0 ?.
    static bool Create(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, VaListPtr axList);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005A44E0 XB1.2.1 0x8230EDA8 PC1.2 0x005A4390 PC1.1 0x00596B40 PC1.0 0x00596D40 XB1.0 ?.
    static bool Create(const char* axXMLFilename, void (*afpResult)(), bool abQueue, void* apPointer, Interface::enumParamType aeType, ...);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A4510 XB1.2.1 0x8230F578 PC1.2 0x005A43C0 PC1.1 0x00596B70 PC1.0 0x00596D70 XB1.0 ?.
    static bool CheckQueue();
    static bool ShowScriptMenu(const char* xml, SInt32 closingID);

private:
    static bool CreateMenu(const char* xml, void (*result)(), bool queue, void* pointer, Interface::enumParamType type,
                           VaListPtr args, SInt32 scriptClosingID);
    void (*fpResult)();               // 28. Name src: OR PDB
    float fTimer;                  // 2C. Name src: OR PDB
    float fTimerInc;               // 30. Name src: OR PDB
    void* pPointer;                    // 34. Name src: OR PDB
    SInt32 iScriptClosingID = 0;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005A3CE0 XB1.2.1 0x8230ED28 PC1.2 0x005A3B90 PC1.1 0x005964E0 PC1.0 0x005966E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x005A3CD0 XB1.2.1 0x8230F900 PC1.2 0x005A3B80 PC1.1 0x005962F0 PC1.0 0x005964F0 XB1.0 ?.
inline SInt32 GenericMenu::GetClass()
{
    return 0x3F3;
}

#endif
