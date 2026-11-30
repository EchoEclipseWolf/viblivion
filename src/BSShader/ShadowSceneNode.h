// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/ShadowSceneNode.h).
#ifndef GAMEBRYO_SHADOWSCENENODE_H
#define GAMEBRYO_SHADOWSCENENODE_H

#include "BSShader/BSRenderedTexture.h"
#include "BSShader/ShadowSceneLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"
class NiDirectionalLight;
class NiTriBasedGeom;

class NiLines;
class NiLight;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class ShadowSceneLight;

// Type location src: OR PDB.
// CLASS ShadowSceneNode. Name src: EXE
class ShadowSceneNode : public NiNode
{
public:
    // Returns the light at an index of the light list (or 0).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C62D0 XB1.2.1 ? PC1.2 0x007D4D20 PC1.1 0x00864EA0 PC1.0 0x00864BF0 XB1.0 ?.
    ShadowSceneLight* GetLight(UInt16 auiIndex);
    // Counts the lights that have a shadow slot.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C6740 XB1.2.1 ? PC1.2 0x007D5190 PC1.1 0x00865340 PC1.0 0x00865090 XB1.0 ?.
    UInt16 GetActiveLightCount();
    // GLOBAL PC1.2.1 0x00B43384 XB1.2.1 ? PC1.2 0x00B9EF04 PC1.1 0x00B69280 PC1.0 0x00B4F600 XB1.0 ?. Name src: OR PDB
    static bool bEnableSSNCrit;
    // GLOBAL PC1.2.1 0x00B43400 XB1.2.1 ? PC1.2 0x00B9EF80 PC1.1 0x00B69300 PC1.0 0x00B4F680 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection SSNCrit;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007C7550 XB1.2.1 0x826DB520 PC1.2 0x007D6240 PC1.1 0x008662D0 PC1.0 0x00865E70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7560 XB1.2.1 0x826DB530 PC1.2 0x007D6250 PC1.1 0x008662E0 PC1.0 0x00865E80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007C78D0 XB1.2.1 0x826DC048 PC1.2 0x007D65C0 PC1.1 0x00866630 PC1.0 0x00866700 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& arCuller);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C77C0 XB1.2.1 0x826DBEE0 PC1.2 0x007D64B0 PC1.1 0x00866530 PC1.0 0x00866310 XB1.0 ?.
    void RemoveLight(ShadowSceneLight* apLight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C7880 XB1.2.1 0x826DBFD0 PC1.2 0x007D6570 PC1.1 0x008665E0 PC1.0 0x00866420 XB1.0 ?.
    void RemoveAllShadowLights();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5EF0 XB1.2.1 0x826DA6E0 PC1.2 0x007D4940 PC1.1 0x00864AF0 PC1.0 0x00864840 XB1.0 ?.
    void ReleaseAllShadowMaps();
    // Removes every light entry and clears the sorted list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C7E50 XB1.2.1 0x826DC680 PC1.2 0x007D6B40 PC1.1 0x00866C90 PC1.0 0x008663C0 XB1.0 ?.
    void RemoveAllLights();
    // Re-sorts the light entries by their priority for the given camera.
    // Name src: EXE. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x007C17D0 XB1.2.1 ? PC1.2 F0x007D5590 PC1.1 F0x0086A600 PC1.0 F0x0086A470 XB1.0 ?.
    void ReorderLightPriority(NiCamera* apCamera);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6FF0 XB1.2.1 0x826DB828 PC1.2 0x007D5C00 PC1.1 0x00865CD0 PC1.0 0x00865990 XB1.0 ?.
    void UpdateLight(NiLight* caster);
    // Name src: OR PDB
    void UpdateLight(ShadowSceneLight*);
    // Adds a node to the scene.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007C59E0 XB1.2.1 ? PC1.2 0x006BB3E0 PC1.1 0x006A2700 PC1.0 0x006A2570 XB1.0 ?.
    NiAVObject* GetFrameLineChild();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5AB0 XB1.2.1 ? PC1.2 0x007D4500 PC1.1 0x008646A0 PC1.0 0x008643F0 XB1.0 ?.
    ShadowSceneLight* GetFirstShadowLight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5B50 XB1.2.1 ? PC1.2 0x007D45A0 PC1.1 0x00864740 PC1.0 0x00864490 XB1.0 ?.
    ShadowSceneLight* GetNextShadowLight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5BE0 XB1.2.1 0x826DA330 PC1.2 0x007D4630 PC1.1 0x008647E0 PC1.0 0x00864530 XB1.0 ?.
    void DisableAllShadowLights();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5D00 XB1.2.1 0x826D9920 PC1.2 0x007D4750 PC1.1 0x00864900 PC1.0 0x00864650 XB1.0 ?.
    void AddObject(NiAVObject* apObject);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5E70 XB1.2.1 0x826DA628 PC1.2 0x007D48C0 PC1.1 0x00864A70 PC1.0 0x008647C0 XB1.0 ?.
    void RemoveObject(NiAVObject* node);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6C30 XB1.2.1 0x826D9C88 PC1.2 0x007D5840 PC1.1 0x00865900 PC1.0 0x008655C0 XB1.0 ?.
    ShadowSceneLight* AddShadowLight(NiAVObject* node);
    // Finds the entry of a light.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6230 XB1.2.1 0x826DAAF8 PC1.2 0x007D4C80 PC1.1 0x00864E00 PC1.0 0x00864B50 XB1.0 ?.
    ShadowSceneLight* GetLight(NiLight* auiIndex);
    // Sums the influence of every light entry at a point and fetches the sun colour maxima.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6570 XB1.2.1 0x826DADB0 PC1.2 0x007D4FC0 PC1.1 0x00865160 PC1.0 0x00864EB0 XB1.0 ?.
    float GetLuminanceAtPoint(NiPoint3 apPoint, SInt32& inumberlights, float& afAmbientLum, float& afDirectionalLum, NiLight* apIgnore);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6AE0 XB1.2.1 0x826DB6F8 PC1.2 0x007D56F0 PC1.1 0x008657C0 PC1.0 0x00865480 XB1.0 ?.
    ShadowSceneLight* AddLight(NiLight* apLight, bool abFlag);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7030 XB1.2.1 0x826DB890 PC1.2 0x007D5C40 PC1.1 0x00865D10 PC1.0 0x008659D0 XB1.0 ?.
    void SetLightCastShadows(NiLight* light, bool cast);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C76D0 XB1.2.1 0x826DBDB0 PC1.2 0x007D63C0 PC1.1 0x00866450 PC1.0 0x00866230 XB1.0 ?.
    void RemoveShadowLight(NiAVObject* node);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7DC0 XB1.2.1 0x826DC590 PC1.2 0x007D6AB0 PC1.1 0x00866C00 PC1.0 0x00866CD0 XB1.0 ?.
    void RemoveLight(NiLight* light);
    // Hands every shaded geometry below a node to each light entry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5D90 XB1.2.1 0x826DA508 PC1.2 0x007D47E0 PC1.1 0x008649A0 PC1.0 0x008646F0 XB1.0 ?.
    void RemoveObjectRecurse(NiNode* apNode);
    // Refreshes the passes of a light entry.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5F60 XB1.2.1 0x826DA790 PC1.2 0x007D49B0 PC1.1 0x00864B60 PC1.0 0x008648B0 XB1.0 ?.
    void UpdateQueuedLight(ShadowSceneLight* apSSLight);
    // Tells whether a node can be lit by this scene.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C5750 XB1.2.1 0x826D99F0 PC1.2 0x007D4180 PC1.1 0x00864180 PC1.0 0x00864050 XB1.0 ?.
    bool RemoveLightsFromGeom(NiTriBasedGeom* apGeom);
    // Updates every light entry for a node.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6100 XB1.2.1 0x826DA9A0 PC1.2 0x007D4B50 PC1.1 0x00864CF0 PC1.0 0x00864A40 XB1.0 ?.
    static bool UpdateQueuedObjectLighting(NiAVObject* apNode, ShadowSceneNode* apScene);
    // Re-evaluates a point light entry when its light moved.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6020 XB1.2.1 0x826DA8C0 PC1.2 0x007D4A70 PC1.1 0x00864C20 PC1.0 0x00864970 XB1.0 ?.
    void UpdateDynamicLight(ShadowSceneLight* apEntry);
    // Name src: OR PDB
    void UpdateDynamicLight(NiLight*);
    // Removes (or adds) every light below a node.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7EF0 XB1.2.1 0x826DC778 PC1.2 0x007D6BE0 PC1.1 0x00866D40 PC1.0 0x00866D60 XB1.0 ?.
    void FindAndCullLightRecurse(NiNode* apNode, bool abRemove);
    // Turns the lights under a node on or off.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7F90 XB1.2.1 0x826DC850 PC1.2 0x007D6C80 PC1.1 0x00866DE0 PC1.0 0x00866E00 XB1.0 ?.
    void FindAndCullLight(NiNode* apNode, bool abOn);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7EB0 XB1.2.1 0x826DC708 PC1.2 0x007D6BA0 PC1.1 0x00866CF0 PC1.0 0x00866470 XB1.0 ?.
    void UpdateLighting(bool abForceFull, bool abAddLights);
    // Moves the light entries into priority order around the two marker items.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6DE0 XB1.2.1 0x826D9E60 PC1.2 0x007D59F0 PC1.1 0x00865AB0 PC1.0 0x00865770 XB1.0 ?.
    void SortShadowLights(ShadowSceneLight* apPlayerShadow);
    // Renders one cube map face for a light; returns true once all six are done.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSRenderedTexture* GetWindowReflectionEnvMap();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    bool UpdateWindowReflections(NiAVObject* apScene, NiCamera* apCamera);
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007C6310 XB1.2.1 0x826DAC10 PC1.2 0x007D4D60 PC1.1 - PC1.0 - XB1.0 -.
    bool UpdateWindowReflections(NiAVObject* apScene, NiCamera* apCamera, bool abFullUpdate);
#endif
    // Renders the cube maps of every light into the six camera faces.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C6770 XB1.2.1 0x826DAFF0 PC1.2 0x007D51C0 PC1.1 0x00865370 PC1.0 0x008650C0 XB1.0 ?.
    void UpdateDynamicShadows(NiCullingProcess& arCuller);
    // FUNCTION PC1.2.1 0x007C7340 XB1.2.1 0x826DB3F0 PC1.2 0x007D6030 PC1.1 0x008660D0 PC1.0 0x00865C70 XB1.0 ?.
    ShadowSceneNode();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C5850 XB1.2.1 0x826D9808 PC1.2 0x007D4280 PC1.1 0x00864290 PC1.0 0x00864160 XB1.0 ?.
    void SetSunLight(NiDirectionalLight* apLight);
    // FUNCTION PC1.2.1 0x007C8000 XB1.2.1 0x826DC8F0 PC1.2 0x007D6CF0 PC1.1 0x00866E50 PC1.0 0x008664C0 XB1.0 ?.
    virtual ~ShadowSceneNode();

    NiPointer<NiLines> spDebugVisLines;        // DC. Name src: OR PDB
    union {                                     // E0. The ctor writes the word, GetFrameLineChild reads the dword.
        UInt16 usFrameLines;                    // E0. Name src: OR PDB
        SInt32 iFrameLineIndex;                 // E0. Name src: inferred
    };
    NiTPointerList<NiPointer<ShadowSceneLight> > lLightList;               // E4. Name src: FNV PDB
    NiTPointerList<NiPointer<ShadowSceneLight> > lShadowLightList;         // F4. Name src: FNV PDB
    NiTListItem<NiPointer<ShadowSceneLight> >* kShadowLightListIterator;   // 104. Name src: FNV PDB
    NiTListItem<NiPointer<ShadowSceneLight> >* kShadowLightActiveFence;    // 108. Name src: FNV PDB
    NiTListItem<NiPointer<ShadowSceneLight> >* kShadowLightFadingInFence;  // 10C. Name src: FNV PDB
    NiPointer<ShadowSceneLight> kShadowLightActiveFenceObject;             // 110. Name src: FNV PDB
    NiPointer<ShadowSceneLight> kShadowLightFadingInFenceObject;           // 114. Name src: FNV PDB
    ShadowSceneLight* pSunLight;                                           // 118. Name src: FNV PDB
    UInt8 cSceneGraphIndex;                                                // 11C index passed to BSShaderManager::GetShadowSceneNode. Name src: FNV PDB
    UInt8 pad11D[0x120 - 0x11D];                                           // 11D. Name src: inferred
    NiPointer<BSRenderedTexture> pWindowReflectionEnvMap;                  // 120. Name src: FNV PDB
    NiPointer<BSCubeMapCamera> spCubeMapCamera;                            // 124. Name src: FNV PDB
    SInt32 iCurrentCubeMapFace;                                            // 128. Name src: FNV PDB
    UInt8 bDisableLightUpdate;                                             // 12C OnVisible skips light culling while set. Name src: FNV PDB
    UInt8 pad12D[0x130 - 0x12D];                                           // 12D. Name src: inferred
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007C7050 XB1.2.1 0x826DB8D0 PC1.2 0x007D5C60 PC1.1 0x00865D30 PC1.0 0x008659F0 XB1.0 ?.
    static bool UpdateQueuedObjectLightingList(NiAVObject* apObject, ShadowSceneNode* apScene);
};

extern float g_fShadowSceneFogScale;

#endif
