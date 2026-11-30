// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/NiTreeCtrl.h).
#ifndef OBLIVION_MISC_NITREECTRL_H
#define OBLIVION_MISC_NITREECTRL_H

#include "Types.h"

struct HINSTANCE__;
struct HWND__;
struct _TREEITEM;
struct _IMAGELIST;
class NiObject;
class bhkWorldObject;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiMultiTargetTransformController;

// A debug window with a tree view of a scene graph (window class "NiTreeCtrl").
// Type location src: OR PDB.
// CLASS NiTreeCtrl. Name src: Gamebryo 1.2
class NiTreeCtrl
{
public:
    NiTreeCtrl(HINSTANCE__* ahInstance, UInt32 auiParentWindow, NiAVObject* apRoot, const char* apTitle, int aiX, int aiY, int aiWidth, int aiHeight);
    // FUNCTION PC1.2.1 0x00494F30 XB1.2.1 - PC1.2 0x00494E40 PC1.1 0x0048D9B0 PC1.0 0x0048DD60 XB1.0 -.
    ~NiTreeCtrl();

    // Registers the window class and creates the frame and tree windows.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00495D10 XB1.2.1 - PC1.2 0x00495C20 PC1.1 0x0048E370 PC1.0 0x0048E6F0 XB1.0 -.
    void CreateWindows(int aiX, int aiY, int aiWidth, int aiHeight);
    // Inserts the root item and fills the tree below it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00496C00 XB1.2.1 - PC1.2 0x00496B10 PC1.1 0x0048F410 PC1.0 0x0048F790 XB1.0 -.
    void SetRoot(NiAVObject* apRoot, const char* apText);
    // Adds an object and its children below a tree item.
    void AddObject(_TREEITEM* ahParent, NiAVObject* apObject);
    // Adds the object palette and the active and inactive sequences of a controller manager.
    void AddControllerManager(_TREEITEM* ahParent, NiControllerManager* apManager);
    // Adds the blend interpolators of a multi target transform controller.
    void AddMultiTargetController(_TREEITEM* ahParent, NiMultiTargetTransformController* apController);
    void AddParticleSystem(_TREEITEM* ahParent, NiAVObject* apObject);
    // Adds the Havok item of a collision object with its world object.
    void AddCollisionObject(_TREEITEM* ahParent, NiObject* apObject);
    void AddWorldObject(_TREEITEM* ahParent, NiObject* apObject);
    // Adds an object palette or blend interpolator item.
    void AddObjectItem(_TREEITEM* ahParent, NiObject* apObject);
    // Adds a controller sequence item.
    void AddSequenceItem(_TREEITEM* ahParent, NiControllerSequence* apSequence);

    HINSTANCE__* hInstance;        // 00. Name src: inferred
    UInt32 uiParentWindow;      // 04. Name src: inferred
    HWND__* hWindow;               // 08. Name src: inferred
    HWND__* hTree;                 // 0C. Name src: inferred
    _TREEITEM* hRoot;            // 10. Name src: inferred
    _IMAGELIST* hImages;         // 14. Name src: inferred
    NiAVObject* pRoot;          // 18. Name src: inferred
    char* pBuffer;              // 1C window title. Name src: inferred
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x00494F90 XB1.2.1 - PC1.2 0x00494EA0 PC1.1 0x0048D800 PC1.0 0x0048DBB0 XB1.0 -.
int HandleTreeCommand(NiAVObject* apObject, UInt32 auiEvent, UInt32 auiCommand);

extern void* g_pDebugTreeHook;

#endif
