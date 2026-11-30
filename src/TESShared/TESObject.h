// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObject.h).

#ifndef TESSHARED_TESOBJECT_H
#define TESSHARED_TESOBJECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"

template <class Key, class Value> class NiTPointerMap;
struct BASE_DISTANT_DATA;
template <class T> class BSSimpleList;
class TESObject;
class TESBoundObject;
class TESObjectREFR;
class TESModel;
class NiAVObject;
class NiNode;
class NiPoint3;

class NiRTTI;
class NiAlphaProperty;
#include "TESShared/NiBSLODNode.h"

// Per-type linked list of loaded base objects.
// Type location src: OR PDB.
// CLASS TESObjectList. Name src: OR PDB
class TESObjectList
{
public:
    // The argument is unused.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B23A0 XB1.2.1 ? PC1.2 0x004B2110 PC1.1 0x004AA4F0 PC1.0 0x004AA6E0 XB1.0 ?.
    TESObjectList(bool modelload);
    // FUNCTION PC1.2.1 0x004B2B70 XB1.2.1 ? PC1.2 0x004B28D0 PC1.1 0x004AAA40 PC1.0 0x004AAC50 XB1.0 ?.
    ~TESObjectList();
    // Deletes every object in the list.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2410 XB1.2.1 0x821E4260 PC1.2 0x004B2180 PC1.1 0x004AA560 PC1.0 0x004AA750 XB1.0 ?.
    void lnk_Destroy();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B23C0 XB1.2.1 ? PC1.2 0x004B2130 PC1.1 0x004AA510 PC1.0 0x004AA700 XB1.0 ?.
    void lnk_Remove(TESObject* lpNode) throw();
    // Appends an object after the last one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2B80 XB1.2.1 0x821E41E8 PC1.2 0x004B28E0 PC1.1 0x004AAA50 PC1.0 0x004AAC60 XB1.0 ?.
    TESObject* lnk_Append(TESObject* lpNew);
    // Links an object after another (at the head when null). Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObject* lnk_Place(TESObject* lpNode, TESObject* lpNew);
    // First object; shares its code with ItemChange::GetCount.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
    TESObject* GetFirst();

protected:
    UInt32 lnk_dwCount;       // 00. Name src: OR PDB
    TESObject* lnk_lpRoot;   // 04. Name src: OR PDB
    TESObject* lnk_lpTail;    // 08. Name src: OR PDB
    TESObjectCELL* pOwner;      // 0C. Name src: OR PDB
};

// Base of all objects that can be placed in the world. Slot names follow xOBSE
// (obse/GameForms.h) where known.
// Type location src: OR PDB.
// CLASS TESObject. Name src: EXE
class TESObject : public TESForm
{
    friend class TESObjectList;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetParentList(TESObjectList* pParent) { m_pParentList = pParent; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObject* nod_GetPrev();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObject* nod_GetNext();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObject()
    {
        nod_lpPrev = 0;
        nod_lpNext = 0;
        m_pParentList = 0;
    }
    // FUNCTION PC1.2.1 0x004B3010 XB1.2.1 ? PC1.2 0x004B2F10 PC1.1 0x004AAB90 PC1.0 0x004AAA50 XB1.0 ?.
    virtual ~TESObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual NiAVObject* Load3D(void) { return 0; } // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsBoundAnimObject(void) { return false; } // 38
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsAutoCalc() { return false; } // 39
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void SetAutoCalc(bool bAC) // 3A
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester, bool deepCopy);       // 3B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3210 XB1.2.1 0x821E3E08 PC1.2 0x004B2F90 PC1.1 0x004AA860 PC1.0 0x004AAA70 XB1.0 ?.
    virtual void UnClone3D(TESObjectREFR* apRequester);             // 3C preloads the model
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2A00 XB1.2.1 0x821E3C40 PC1.2 0x004B2760 PC1.1 0x004AA370 PC1.0 0x004AA560 XB1.0 ?.
    virtual bool IsMarker();                                // 3D whether this is an editor marker
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void InitDefaultWorn(void) // 3E
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool ReplaceModel(BipedAnim* biped);             // 40
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2370 XB1.2.1 0x821E4120 PC1.2 0x004B20E0 PC1.1 0x004AA4C0 PC1.0 0x004AA6B0 XB1.0 ?.
    virtual bool ReplaceModel();                            // 3F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Set3D(NiAVObject* object);                 // 41
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 IncRef(void) { return 0; } // 42
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 DecRef(void) { return 0; } // 43
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3310 XB1.2.1 0x821E4000 PC1.2 0x004B3090 PC1.1 0x004AA950 PC1.0 0x004AAB60 XB1.0 ?.
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apRef);       // 44 loads the model

    // Builds the model path of a scaled reference.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004B2B00 XB1.2.1 0x821E3F80 PC1.2 0x004B2860 PC1.1 0x004AA460 PC1.0 0x004AA650 XB1.0 ?.
    void GetScaledModelFileName(TESObjectREFR* ref, char* path);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetModelFileName(TESObjectREFR* apRef);

    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x00629260 XB1.2.1 ? PC1.2 F0x004B20D0 PC1.1 F0x006E5BC0 PC1.0 F0x0061BB30 XB1.0 ?.
    void SetObjectList(TESObjectList* owner);

protected:
    TESObjectList* m_pParentList;     // 18. Name src: OR PDB
    TESObject* nod_lpPrev;            // 1C. Name src: OR PDB
    TESObject* nod_lpNext;            // 20. Name src: OR PDB

public:
    // Next object of the list; shares its code with other +0x20 getters.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004B2360 XB1.2.1 ? PC1.2 F0x004A6BB0 PC1.1 F0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
    TESObject* GetNext();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsObject() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectList* GetParentList() { return m_pParentList; }
};

class TESTextureList;
class BipedAnim;
class BSTreeNode;

// Type location src: OR PDB.
// CLASS TESBoundObject. Name src: EXE
class TESBoundObject : public TESObject
{
protected:
    // Name src: OR PDB
    static NiTPointerMap<unsigned int, TESTextureList*> DistantModelTextureListsMap;
public:
    // GLOBAL PC1.2.1 0x00B082F0 XB1.2.1 ? PC1.2 0x00B082F0 PC1.1 0x00AF2600 PC1.0 0x00ADA880 XB1.0 ?. Name src: OR PDB
    static NiTArray<NiPointer<NiAVObject> > spNodeA;
protected:
    // GLOBAL PC1.2.1 0x00B08300 XB1.2.1 0x82A71044 PC1.2 0x00B08300 PC1.1 0x00AF2588 PC1.0 0x00ADA808 XB1.0 ?. Name src: OR PDB
    static NiTPointerMap<unsigned int, BSSimpleList<BASE_DISTANT_DATA*>*> DistantDataMap;
public:
    // Stores the distant model texture list of this form in the global map.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3400 XB1.2.1 ? PC1.2 0x004B3180 PC1.1 - PC1.0 - XB1.0 ?.
    void AddDistantModelTextureList(TESTextureList* apList);
    // FUNCTION PC1.2.1 0x004B2FF0 XB1.2.1 ? PC1.2 0x004B2D30 PC1.1 0x004AAB70 PC1.0 0x004AAD80 XB1.0 ?.
    TESBoundObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3750 XB1.2.1 0x821E2E68 PC1.2 0x004B3490 PC1.1 0x004AAE60 PC1.0 0x004AB070 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester, bool deepCopy);       // 3B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester);                    // 45
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B28E0 XB1.2.1 0x821E39A0 PC1.2 0x004B2640 PC1.1 0x004AA210 PC1.0 0x004AA400 XB1.0 ?.
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                          bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount); // 33
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2340 XB1.2.1 0x821E3498 PC1.2 0x004B20A0 PC1.1 0x004AA1F0 PC1.0 0x004AA3E0 XB1.0 ?.
    virtual bool ReplaceModel();                            // 3F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B26E0 XB1.2.1 0x821E34E8 PC1.2 0x004B2440 PC1.1 0x004AA2A0 PC1.0 0x004AA490 XB1.0 ?.
    virtual bool ReplaceModel(const char* path);            // 46
    // Looks up an entry for the object's form ID.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2BD0 XB1.2.1 ? PC1.2 0x004B2930 PC1.1 - PC1.0 - XB1.0 ?.
    TESTextureList* GetDistantModelTextureList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2C00 XB1.2.1 ? PC1.2 0x004B2960 PC1.1 - PC1.0 - XB1.0 ?.
    void SaveDistantModelTextureList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B3030 XB1.2.1 0x821E3570 PC1.2 0x004B2D50 PC1.1 0x004AABB0 PC1.0 0x004AADA0 XB1.0 ?.
    virtual void CreateDistant3D(NiPoint3* apLocArray, NiPoint3* apRotArray, float* apColorArray,
                                 UInt32 aiArraySize, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode, NiNode* apFullNode); // 47
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsBoundObject() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B26D0 XB1.2.1 ? PC1.2 0x004B2430 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void CleanUp();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2C80 XB1.2.1 0x821E43B0 PC1.2 0x004B29E0 PC1.1 - PC1.0 - XB1.0 ?.
    static void DeleteDistantModelTextureLists();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2730 XB1.2.1 0x821E3708 PC1.2 0x004B2490 PC1.1 0x004AA6A0 PC1.0 0x004AA890 XB1.0 ?.
    static void AddBaseDistantData(TESBoundObject* object, UInt32 count, UInt32 aiCellKey);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B27F0 XB1.2.1 0x821E3890 PC1.2 0x004B2550 PC1.1 0x004AA770 PC1.0 0x004AA960 XB1.0 ?.
    static void ReleaseBaseDistantData(UInt32 aiCellKey);
};

// Type location src: OR PDB.
// CLASS TESBoundTreeObject. Name src: EXE
class TESBoundTreeObject : public TESBoundObject
{
public:
    // FUNCTION PC1.2.1 0x004B31F0 XB1.2.1 ? PC1.2 0x004B2F30 PC1.1 0x004AAD40 PC1.0 0x004AAF30 XB1.0 ?.
    TESBoundTreeObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void UnClone3D(TESObjectREFR* apRequester);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool ReplaceModel();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
    virtual NiAVObject* LoadGraphics(TESObjectREFR* apRef);
    // Creates the tree node of a placed tree.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
    virtual NiAVObject* Clone3D(TESObjectREFR* pRequester, bool deepCopy);       // 3B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void RefreshBound(BSTreeNode* apTree);                        // 48
};

extern TESObject* pJailMarker;

// Defined in TESObject.cpp.
extern TESObject* pDoorMarker;
extern TESObject* pTravelMarker;

#endif

#ifndef TESSHARED_TESOBJECTEXTRADATA_H
#define TESSHARED_TESOBJECTEXTRADATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESScriptableForm.h"

class TESObjectREFR;

// Extra data attached to a reference's scene graph node that links back to the
// game object.
// Type location src: OR PDB.
// CLASS TESObjectExtraData. Name src: EXE
class TESObjectExtraData : public NiExtraData
{
    friend class MagicProjectile;
    friend class TESObjectREFR;
    friend class TESWaterCullingProcess;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004B24E0 XB1.2.1 0x821E5278 PC1.2 0x004B2240 PC1.1 0x004AA1C0 PC1.0 0x004AA3B0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x004B2470 XB1.2.1 ? PC1.2 0x004B21D0 PC1.1 0x004AA160 PC1.0 0x004AA350 XB1.0 ?.
    TESObjectExtraData();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004D67C0 XB1.2.1 0x82224BE8 PC1.2 0x004D67D0 PC1.1 0x004CCF80 PC1.0 0x004CD140 XB1.0 ?.
    TESObjectExtraData(TESObjectREFR* apRef);
    // FUNCTION PC1.2.1 0x004B2E00 XB1.2.1 0x821E5208 PC1.2 0x004B2B60 PC1.1 0x004AA5B0 PC1.0 0x004AA7A0 XB1.0 ?.
    virtual ~TESObjectExtraData();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2650 XB1.2.1 0x821E2DC8 PC1.2 0x004B23B0 PC1.1 0x004AA5F0 PC1.0 0x004AA7E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(TESObjectExtraData* pkDest, NiCloningProcess& kCloning);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B35B0 XB1.2.1 0x821E2D28 PC1.2 0x004B3330 PC1.1 0x004AADD0 PC1.0 0x004AAFE0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

protected:
    TESObjectREFR* pReference;             // 0C. Name src: OR PDB
};

// Base object with animations (actors, creatures, furniture...).
// Type location src: OR PDB.
// CLASS TESBoundAnimObject. Name src: EXE
class TESBoundAnimObject : public TESBoundObject
{
public:
    // FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
    TESBoundAnimObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004B2970 XB1.2.1 0x821E3A88 PC1.2 0x004B26D0 PC1.1 F0x004AA2A0 PC1.0 F0x004AA490 XB1.0 ?.
    virtual bool ReplaceModel(const char* pfilename);            // 46
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsBoundAnimObject() { return true; }
};

#endif
