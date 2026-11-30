// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/NiBSLODNode.h).
#ifndef TESSHARED_NIBSLODNODE_H
#define TESSHARED_NIBSLODNODE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLODNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESModel.h"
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

// LOD multiplier of a model by form type: 1, 2 or 3.
// Type location src: OR PDB.
// CLASS NiBSLODNode. Name src: OR PDB
class NiBSLODNode : public NiLODNode
{
    friend class Main;
    NiDeclareRTTI;
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ENUM_LOD_MULT
    {
        LOD_MULT_NONE = 0,
        LOD_MULT_OBJECTS = 1,
        LOD_MULT_ITEMS = 2,
        LOD_MULT_ACTORS = 3,
        LOD_MULT_TREES = 4,
        LOD_MULT_LANDSCAPE = 5,
        LOD_MULT_DISTANTLOD = 6,
        LOD_MULT_ACTOR_BODY_PART = 7,
    };
protected:
    // GLOBAL PC1.2.1 0x00B075F0 XB1.2.1 ? PC1.2 0x00B075F0 PC1.1 0x00AC8C90 PC1.0 0x00AB3690 XB1.0 ?. Name src: OR PDB
    static float fLODFadeOutActorMult;
    // GLOBAL PC1.2.1 0x00B075EC XB1.2.1 ? PC1.2 0x00B075EC PC1.1 0x00AC8C8C PC1.0 0x00AB368C XB1.0 ?. Name src: OR PDB
    static float fLODFadeOutItemMult;
    // GLOBAL PC1.2.1 0x00B075E8 XB1.2.1 ? PC1.2 0x00B075E8 PC1.1 0x00AC8C88 PC1.0 0x00AB3688 XB1.0 ?. Name src: OR PDB
    static float fLODFadeOutObjectMult;
public:
    // GLOBAL PC1.2.1 0x00B0760C XB1.2.1 ? PC1.2 0x00B0760C PC1.1 0x00AF9868 PC1.0 0x00AE07E8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODMultTrees;
    // GLOBAL PC1.2.1 0x00B075F4 XB1.2.1 ? PC1.2 0x00B075F4 PC1.1 0x00AF102C PC1.0 0x00AD9BE4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODMultObjects;
    // GLOBAL PC1.2.1 0x00B07614 XB1.2.1 ? PC1.2 0x00B07614 PC1.1 0x00AF1020 PC1.0 0x00AD9BDC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODMultLandscape;
    // GLOBAL PC1.2.1 0x00B075FC XB1.2.1 ? PC1.2 0x00B075FC PC1.1 0x00AF0FBC PC1.0 0x00AD9B98 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODMultItems;
    // GLOBAL PC1.2.1 0x00B07604 XB1.2.1 ? PC1.2 0x00B07604 PC1.1 0x00AF0FA4 PC1.0 0x00AD9BEC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODMultActors;
    // GLOBAL PC1.2.1 0x00B0761C XB1.2.1 ? PC1.2 0x00B0761C PC1.1 0x00AF0FF4 PC1.0 0x00AD9BCC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODFadeOutMultObjects;
    // GLOBAL PC1.2.1 0x00B07624 XB1.2.1 ? PC1.2 0x00B07624 PC1.1 0x00AF0FD4 PC1.0 0x00AD9B88 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODFadeOutMultItems;
    // GLOBAL PC1.2.1 0x00B0762C XB1.2.1 ? PC1.2 0x00B0762C PC1.1 0x00AF1004 PC1.0 0x00AD9BBC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fLODFadeOutMultActors;
    // GLOBAL PC1.2.1 0x00B0764C XB1.2.1 ? PC1.2 0x00B0764C PC1.1 0x00AF0FFC PC1.0 0x00AD9BD4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLODPopTrees;
    // GLOBAL PC1.2.1 0x00B07634 XB1.2.1 ? PC1.2 0x00B07634 PC1.1 0x00AF0FB0 PC1.0 0x00AD9BAC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLODPopObjects;
    // GLOBAL PC1.2.1 0x00B0763C XB1.2.1 ? PC1.2 0x00B0763C PC1.1 0x00AF1034 PC1.0 0x00AD9BC4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLODPopItems;
    // GLOBAL PC1.2.1 0x00B07644 XB1.2.1 ? PC1.2 0x00B07644 PC1.1 0x00AF0FEC PC1.0 0x00AD9BB4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bLODPopActors;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2A30 XB1.2.1 0x821D11C0 PC1.2 0x004A2860 PC1.1 0x0049AD80 PC1.0 0x0049AE90 XB1.0 ?.
    static NiBSLODNode::ENUM_LOD_MULT GetLODMult(TESObject* apObj);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetFadeOutMultObjects() { return fLODFadeOutObjectMult * fLODFadeOutMultObjects.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetFadeOutMultItems() { return fLODFadeOutItemMult * fLODFadeOutMultItems.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetFadeOutMultActors() { return fLODFadeOutActorMult * fLODFadeOutMultActors.uValue.f; }
    // Applies a fade alpha to the materials of a subtree.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2A90 XB1.2.1 0x821D0F70 PC1.2 0x004A28C0 PC1.1 0x0049AFB0 PC1.0 0x0049B0C0 XB1.0 ?.
    static void RecursiveSetMaterialAlpha(NiNode* apNode, float afAlpha);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2BA0 XB1.2.1 0x821D10E0 PC1.2 0x004A29D0 PC1.1 0x0049B1A0 PC1.0 0x0049B2B0 XB1.0 ?.
    static UInt32 RecursiveGetVertexCount(NiNode* apNode, bool abCountCulled);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 instances: a LOD switch over the LOD models of a Model; fades between levels with a shared
    // alpha property. 1.2 has no instances.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049ADE0 PC1.0 0x0049AEF0 XB1.0 ?.
    NiBSLODNode(class Model* apModel);
    virtual ~NiBSLODNode();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B290 PC1.0 0x0049B3A0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B7D0 PC1.0 0x0049B8E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B390 PC1.0 0x0049B4A0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049AD60 PC1.0 0x0049AE70 XB1.0 ?.
    void SetLODMultType(ENUM_LOD_MULT aeMultType);
    // Releases the "<model>.<child>.nif" LOD models of children 1..n once the model is
    // unreferenced. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049AEF0 PC1.0 0x0049B000 XB1.0 ?.
    void ReleaseLevelModels();
    // Whether a material below the node fades without an alpha controller or a shader has alpha below
    // one. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049B0D0 PC1.0 0x0049B1E0 XB1.0 ?.
    static bool HasMaterialAlpha(NiNode* apNode);
    // Lists the "Meshes\<model>.??.NIF" LOD level files of a model path. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049ACD0 PC1.0 0x0049ADE0 XB1.0 ?.
    static BSSimpleList<const char*>* BuildLevelFileList(const char* apPath);
    // Alpha property attached to the fading level. Name src: inferred
    static NiPointer<NiAlphaProperty> spAlphaProperty;
protected:
    class Model* pModel;               // 380. Name src: inferred
    UInt8 cMultType;                   // 384. Name src: EXE
    SInt32 iLastOpaqueIndex;           // 388. Name src: EXE
    SInt32 iLastTransparentIndex;      // 38C. Name src: EXE
#endif
};

#endif // TESSHARED_NIBSLODNODE_H
