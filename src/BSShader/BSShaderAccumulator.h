// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSShaderAccumulator.h).
#ifndef BSSHADER_BSSHADERACCUMULATOR_H
#define BSSHADER_BSSHADERACCUMULATOR_H

#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"

class NiBound;
struct BSBatchRenderer;

// CLASS BSShaderAccumulator. Name src: EXE
class NiScreenPolygon;
// Type location src: OR PDB.
class BSShaderAccumulator : public NiAlphaAccumulator
{
    friend class Lighting30Shader;
    friend class ShadowLightShader;
    friend class TESWaterSystem;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007A98E0 XB1.2.1 0x826C24F0 PC1.2 0x007B82A0 PC1.1 0x00858290 PC1.0 0x008581C0 XB1.0 ?.
    static NiScreenPolygon* CreateShadowOverlay();
    // Builds (or frees) the 17 full-screen stencil overlay quads.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AB1D0 XB1.2.1 ? PC1.2 0x007B9B70 PC1.1 0x0085A630 PC1.0 0x0085A510 XB1.0 ?.
    static void EnableOverdrawVisualization(UInt32 auiArg);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetCurrentWaterHeight(SInt32 a) { iCurrentWaterHeight = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetWaterReflection(bool a) { bWaterReflection = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetUnderWater(bool a) { bUnderWater = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetInterface(bool a) { bInterface = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetCurrentWaterHeight() { return iCurrentWaterHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetWaterReflection() { return bWaterReflection; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetUnderWater() { return bUnderWater; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetInterface() { return bInterface; }
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum etAccumulationMode
    {
        BSSA_ACCUMNORMAL = 0,
        BSSA_ACCUMDEPTHMAP = 1,
        BSSA_ACCUMNONE = 2,
    };
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007A9E10 XB1.2.1 0x826C2278 PC1.2 0x007B8800 PC1.1 0x00859280 PC1.0 0x00859140 XB1.0 ?.
    NiNode* CreateRenderPassTree();
protected:
    // GLOBAL PC1.2.1 0x00B42CE8 XB1.2.1 ? PC1.2 0x00B9E820 PC1.1 0x00B691B5 PC1.0 0x00B4F535 XB1.0 ?. Name src: OR PDB
    static bool bWaterReflection;
    // GLOBAL PC1.2.1 0x00B42CE3 XB1.2.1 ? PC1.2 0x00B9E81B PC1.1 0x00B691B4 PC1.0 0x00B4F534 XB1.0 ?. Name src: OR PDB
    static bool bInterface;
    // GLOBAL PC1.2.1 0x00B42CE2 XB1.2.1 ? PC1.2 0x00B9E81A PC1.1 0x00B691AE PC1.0 0x00B4F52E XB1.0 ?. Name src: OR PDB
    static bool bUnderWater;
    // GLOBAL PC1.2.1 0x00B42CE1 XB1.2.1 ? PC1.2 0x00B9E819 PC1.1 0x00B691AD PC1.0 0x00B4F52D XB1.0 ?. Name src: OR PDB
    static bool bCellHasWater;
    // GLOBAL PC1.2.1 0x00B42CE4 XB1.2.1 ? PC1.2 0x00B9E81C PC1.1 0x00B691B0 PC1.0 0x00B4F530 XB1.0 ?. Name src: OR PDB
    static SInt32 iCurrentWaterHeight;
public:
    // GLOBAL PC1.2.1 0x00B42CDA XB1.2.1 0x82A873C6 PC1.2 0x00B9E812 PC1.1 0x00B691A6 PC1.0 0x00B4F526 XB1.0 ?. Name src: OR PDB
    static bool bFreezeGeometryBatch;
    // GLOBAL PC1.2.1 0x00B42CDD XB1.2.1 0x82A873C9 PC1.2 0x00B9E815 PC1.1 0x00B691A9 PC1.0 0x00B4F529 XB1.0 ?. Name src: OR PDB
    static bool bRenderingAlpha;
    // GLOBAL PC1.2.1 0x00B42CDB XB1.2.1 ? PC1.2 0x00B9E813 PC1.1 0x00B691A7 PC1.0 0x00B4F527 XB1.0 ?. Name src: OR PDB
    static bool bRequestRenderPassesScenegraph;
    struct GeometryGroup;
    struct ImmediateGeometryGroup;
    class ShadowVolumeRPList;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007AC2B0 XB1.2.1 0x826C3340 PC1.2 0x007BAC50 PC1.1 0x0085B560 PC1.0 0x0085B430 XB1.0 ?.
    NiDeclareRTTI;
    // Waits on and releases every occlusion query.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007A9CF0 XB1.2.1 ? PC1.2 0x007B86E0 PC1.1 0x00859180 PC1.0 0x00859040 XB1.0 ?.
    void ClearAllQueries();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0071A9A0 XB1.2.1 0x8260EF58 PC1.2 0x008E6370 PC1.1 F0x00738640 PC1.0 F0x007387F0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 0x82680E08 PC1.2 0x008E6390 PC1.1 0x00786710 PC1.0 0x0075E970 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00753050 XB1.2.1 0x82658990 PC1.2 0x008E6380 PC1.1 F0x007A8AB0 PC1.0 0x0075F5C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Keeps the first camera of a frame.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007A9800 XB1.2.1 ? PC1.2 0x007B81C0 PC1.1 0x008581C0 PC1.0 0x008580F0 XB1.0 ?.
    virtual void StartAccumulating(const NiCamera* camera);
    // FUNCTION PC1.2.1 0x007ABE30 XB1.2.1 0x826C2FA0 PC1.2 0x007BA7D0 PC1.1 0x0085B0E0 PC1.0 0x0085AFB0 XB1.0 ?.
    BSShaderAccumulator();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AAA30 XB1.2.1 0x826C4090 PC1.2 0x007B93D0 PC1.1 0x00858960 PC1.0 0x00858820 XB1.0 ?.
    bool RenderNormals(NiCamera* apCamera, class NiRenderTargetGroup* apGroup);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AE070 XB1.2.1 0x826C6588 PC1.2 0x007BCA10 PC1.1 0x0085BF20 PC1.0 0x0085BDF0 XB1.0 ?.
    virtual void FinishAccumulating();
    // Name src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x006AA320 XB1.2.1 ? PC1.2 F0x004FB570 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
    virtual bool RegisterObject(NiGeometry* apGeometry);
    // FUNCTION PC1.2.1 0x007AC2C0 XB1.2.1 0x826C3350 PC1.2 0x007BAC60 PC1.1 0x0085B570 PC1.0 0x0085B440 XB1.0 ?.
    virtual ~BSShaderAccumulator();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x007AC9A0 XB1.2.1 0x826C3AB0 PC1.2 0x007BB340 PC1.1 0x00859C10 PC1.0 0x00859AF0 XB1.0 ?.
    virtual void RenderPassList(UInt32 ausPassEnum, bool abAlphaPass);

    // Occlusion query lookup by key; waits for the result when asked.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AA3C0 XB1.2.1 0x826C2688 PC1.2 0x007B8DB0 PC1.1 0x00859970 PC1.0 0x00859830 XB1.0 ?.
    bool IsBoundVolumeOccluded(UInt32 auiKey, bool abWait);
    // Polls the sun occlusion queries and updates the sun visibility.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AA280 XB1.2.1 0x826C2C08 PC1.2 0x007B8C70 PC1.1 0x00859830 PC1.0 0x008596F0 XB1.0 ?.
    void ResetSunOcclusion();
    // Reads the result of a sun occlusion query once it is ready.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007A99F0 XB1.2.1 0x826C2590 PC1.2 0x007B83B0 PC1.1 0x008583B0 PC1.0 0x008582E0 XB1.0 ?.
    void EvaluateSunOcclusionResults(UInt32 auiIndex);

    // Sun occlusion query slot.
    // Type location src: inferred.
    // CLASS BSShaderAccumulator::SunQuery. Name src: inferred; no OR counterpart: Remaster rewrite (OR renders through Unreal, no D3D occlusion queries)
    struct SunQuery
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        SunQuery() : pQuery(0), bActive(false), fVisible(0.0f), uiSamples(0), uiFrames(0) {}
        struct IDirect3DQuery9* pQuery; // 00
        bool bActive;       // 04. Name src: inferred
        UInt8 pad05[3];     // 05. Name src: inferred
        float fVisible;     // 08. Name src: inferred
        UInt32 uiSamples;   // 0C. Name src: inferred
        UInt32 uiFrames;    // 10. Name src: inferred
    };
    // Returns the pixel count of the query with the key.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AA4A0 XB1.2.1 ? PC1.2 0x007B8E90 PC1.1 0x00859A50 PC1.0 0x00859910 XB1.0 ?.
    UInt32 GetBoundVolumePixelCount(UInt32 auiReferenceID);
    // Releases and deletes every occlusion query.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AA4D0 XB1.2.1 0x826C27D0 PC1.2 0x007B8EC0 PC1.1 0x00859A80 PC1.0 0x00859940 XB1.0 ?.
    void ClearAllBoundVolumes();
    // Draws the immediate geometry of a group and flushes its queued passes.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007ABBC0 XB1.2.1 0x826C4F98 PC1.2 0x007BA560 PC1.1 0x00859670 PC1.0 0x00859530 XB1.0 ?.
    void RenderImmediateGroup(ImmediateGeometryGroup* apGroup);
    // Opens a fade group for a faded node, sorted into the fade list by the depth of its bound.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AB960 XB1.2.1 0x826C4C50 PC1.2 0x007BA300 PC1.1 0x0085AE40 PC1.0 0x0085AD20 XB1.0 ?.
    void StartGroupingAlphas(const NiBound& aBound);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007ABA90 XB1.2.1 ? PC1.2 0x007BA430 PC1.1 0x0085AF70 PC1.0 0x0085AE50 XB1.0 ?.
    void StopGroupingAlphas();
    // Returns the current render group, creating and queueing one if needed.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007ABC40 XB1.2.1 0x826C5038 PC1.2 0x007BA5E0 PC1.1 0x0085CB30 PC1.0 0x0085CA00 XB1.0 ?.
    ImmediateGeometryGroup* GetCurrentGroup();
    // Sorts and renders the queued passes of a list.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007ABAC0 XB1.2.1 0x826C4DE0 PC1.2 0x007BA460 PC1.1 0x00859580 PC1.0 0x00859440 XB1.0 ?.
    void RenderGroupPassList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apList, bool abAlphaPass);
    // Draws one render pass.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007A9820 XB1.2.1 0x826C2170 PC1.2 0x007B81E0 PC1.1 0x008581E0 PC1.0 0x00858110 XB1.0 ?.
    void DrawPass(void* apPass, UInt16 ausPass);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007ABD00 XB1.2.1 ? PC1.2 0x007BA6A0 PC1.1 0x0085AFE0 PC1.0 0x0085AEC0 XB1.0 ?.
    void AddAndUpdateBoundVolume(UInt32 auiKey, const NiBound& aBound, bool abArg);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007AA860 XB1.2.1 ? PC1.2 F0x008D43B0 PC1.1 F0x004340B0 PC1.0 F0x006D28B0 XB1.0 ?.
    void RenderAlphaGeometry();

    // Whether a fade group is open.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AA380 XB1.2.1 0x826C2668 PC1.2 0x007B8D70 PC1.1 0x00859930 PC1.0 0x008597F0 XB1.0 ?.
    bool IsGroupingAlphas();

    // Empties every pass list, fade group and render group.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007AB6F0 XB1.2.1 0x826C48E0 PC1.2 0x007BA090 PC1.1 0x0085AB50 PC1.0 0x0085AA30 XB1.0 ?.
    void ClearRenderPasses();
    // Appends a non-null pass to a list when both exist (does not use this).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007AD1C0 XB1.2.1 ? PC1.2 0x007BBB60 PC1.1 0x0085AF90 PC1.0 0x0085AE70 XB1.0 ?.
    void AddPassToList(BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* apList, BSShaderProperty::RenderPass* apItem);
    // Deletes the occlusion query of a reference.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AD1E0 XB1.2.1 0x826C5100 PC1.2 0x007BBB80 PC1.1 0x0085CBC0 PC1.0 0x0085CA90 XB1.0 ?.
    void RemoveBoundVolume(UInt32 auiKey);
    // Issues the sun occlusion query of a slot around a draw of the geometry.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AA130 XB1.2.1 0x826C2A70 PC1.2 0x007B8B20 PC1.1 0x008596E0 PC1.0 0x008595A0 XB1.0 ?.
    void DoSunOcclusionQueury(class NiGeometry* apSunGeometry, UInt32 aiTestNumber);
#ifdef XENON
    // Flushes and releases every occlusion query.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x826C2030 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReleaseOcclusionQueries();
#endif

    // xOBSE's Oblivion layout and the target constructor/destructor prove the
    // overall 0x226C extent and the clear-Z byte. Interior render-group/list
    // types are retained as explicit dependency work rather than guessed.
    etAccumulationMode eAccumulationMode; // 038 not read by any 2006 BSShaderAccumulator function. Name src: OR PDB
    NiTPointerList<GeometryGroup*> kMorphGroups;  // 03C. Name src: inferred
    NiTPointerList<GeometryGroup*> kFadeGroups; // 04C sorted back to front. Name src: inferred
    UInt32 uiFadeDepth;                // 05C. Name src: inferred
    GeometryGroup* pkCurrentFadeGroup; // 060. Name src: inferred
    NiTPointerList<ImmediateGeometryGroup*> m_kGroups; // 064. Name src: inferred
    ImmediateGeometryGroup* pkCurrentGroup; // 074. Name src: inferred
    GeometryGroup* pUnsortedGroup;           // 078. Name src: inferred
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > kAlphaTestPasses;           // 07C. Name src: inferred
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > kGrassPasses;           // 090. Name src: inferred
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > kNoZTestPasses;           // 0A4. Name src: inferred
    UInt8 pad0B8[4];                   // 0B8. Name src: inferred
    UInt32 uiSunPixelCount;            // 0BC. Name src: FNV PDB
    bool bWaitingForSunQueury;             // 0C0. Name src: FNV PDB
    UInt8 pad0C1[3];                   // 0C1. Name src: inferred
    float fPercentSunOccludedStored;              // 0C4. Name src: FNV PDB
    SunQuery pSunTests[3];          // 0C8. Name src: FNV PDB
#if defined(XENON)
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > akPassLists[0x1A6]; // Xenon has three more passes (0x7A9E10 loop bound). Name src: inferred
#elif OBLIVION_VERSION < OBLIVION_1_2_0214
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > akPassLists[0x1A2]; // F8: 1.0/1.1 have one pass fewer. Name src: inferred
#else
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > akPassLists[0x1A3]; // 104. Name src: inferred
#endif
    NiTPointerList<BSShaderProperty::RenderPass*> kParticlePasses; // 21C0. Name src: inferred
    NiTPointerList<ShadowVolumeRPList*> kShadowVolumeLists; // 21D0. Name src: inferred
    bool m_bClearZEnabled;               // 21E0. Name src: inferred
    bool bDrawOnFinish;  // 21E1. Name src: inferred
    bool b1stPerson;  // 21E2. Name src: FNV PDB
    bool bRenderEffects;  // 21E3. Name src: inferred
    UInt16 usQueryCount;               // 21E4. Name src: FNV PDB
    UInt16 usQuerySize;                 // 21E6. Name src: FNV PDB
    struct IDirect3DQuery9** ppOcclusionQuery; // 21E8. Name src: FNV PDB
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * > pVolumetricFogGeometry; // 21EC. Name src: FNV PDB
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * > pRenderedGeometryCache; // 2200. Name src: FNV PDB
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * > pRendered1stPersonGeometryCache; // 2214. Name src: FNV PDB
    NiPointer<NiGeometry> spBoundTestGeometry; // 2228. Name src: OR PDB
    NiTPointerList<struct ReferenceVolume*> ReferenceVolumeList;  // 222C. Name src: FNV PDB
    UInt32 uiLastOcclusionRef;             // 223C. Name src: FNV PDB
    bool bLastOcclusionResult;            // 2240. Name src: FNV PDB
    UInt8 pad2241[3];                  // 2241. Name src: inferred
    NiTPointerList<NiGeometry*> kAboveWaterAlphaGeometry; // 2244. Name src: inferred
    NiTPointerList<NiGeometry*> kUnderWaterAlphaGeometry; // 2254. Name src: inferred
    BSBatchRenderer* pBatchRenderer; // 2264. Name src: FNV PDB
    bool bAccumulating;                // 2268. Name src: inferred
    UInt8 pad2269[3];  // Name src: inferred
public:
    // GLOBAL PC1.2.1 0x00B42CDC XB1.2.1 ? PC1.2 0x00B9E814 PC1.1 0x00B691A8 PC1.0 0x00B4F528 XB1.0 ?. Name src: FNV PDB
    static bool bShowRefractionDebugTexture;
public:
    // GLOBAL PC1.2.1 0x00B42CB8 XB1.2.1 ? PC1.2 0x00B9E7F0 PC1.1 0x00B69188 PC1.0 0x00B4F508 XB1.0 ?. Name src: FNV PDB
    static UInt32 lOccludedGeometry;
public:
    // GLOBAL PC1.2.1 0x00B42CCC XB1.2.1 ? PC1.2 0x00B9E804 PC1.1 0x00B6919C PC1.0 0x00B4F51C XB1.0 ?. Name src: FNV PDB
    static UInt32 lOcclusionGeometry;
public:
    // GLOBAL PC1.2.1 0x00B42CC8 XB1.2.1 ? PC1.2 0x00B9E800 PC1.1 0x00B69198 PC1.0 0x00B4F518 XB1.0 ?. Name src: FNV PDB
    static UInt32 lOcclusionTriangles;
public:
    // GLOBAL PC1.2.1 0x00B42CC4 XB1.2.1 ? PC1.2 0x00B9E7FC PC1.1 0x00B69194 PC1.0 0x00B4F514 XB1.0 ?. Name src: FNV PDB
    static UInt32 lTotalTriangles;
public:
    // GLOBAL PC1.2.1 0x00B42CAC XB1.2.1 ? PC1.2 0x00B9E7E4 PC1.1 0x00B6917C PC1.0 0x00B4F4FC XB1.0 ?. Name src: FNV PDB
    static UInt32 lWaitForBoundVolumeQueryLoops;
public:
    // GLOBAL PC1.2.1 0x00B42CA8 XB1.2.1 ? PC1.2 0x00B9E7E0 PC1.1 0x00B69178 PC1.0 0x00B4F4F8 XB1.0 ?. Name src: FNV PDB
    static UInt32 lWaitForQueryLoops;
public:
    // GLOBAL PC1.2.1 0x00B42CC0 XB1.2.1 ? PC1.2 0x00B9E7F8 PC1.1 0x00B69190 PC1.0 0x00B4F510 XB1.0 ?. Name src: FNV PDB
    static UInt32 lWaitForSunQueryFrames;
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AA390 XB1.2.1 ? PC1.2 0x007B8D80 PC1.1 0x00859940 PC1.0 0x00859800 XB1.0 ?.
    static int ModelDataSort(const void* apLeft, const void* apRight);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007A9A90 XB1.2.1 ? PC1.2 0x007B8450 PC1.1 - PC1.0 - XB1.0 ?.
    static int EnumDataSort(const void* apA, const void* apB);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007B4270 XB1.2.1 0x826C8588 PC1.2 0x007C2D70 PC1.1 0x0084ED70 PC1.0 0x0084CB60 XB1.0 ?.
    static void SetShadowSceneNode(UInt32 auiIndex, void* apNode);
};

// Returns the shared shader accumulator, creating it on first use.

// Immediate geometry of the accumulator with its queued passes.
// CLASS BSShaderAccumulator::ImmediateGeometryGroup. Name src: EXE
// CLASS BSShaderAccumulator::ShadowVolumeRPList. Name src: EXE
class BSShaderAccumulator::ShadowVolumeRPList
{
public:
    UInt32 uiPad00;                   // 00. Name src: inferred
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >* pkRPList; // 04. Name src: inferred
};

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x008588E0 PC1.0 0x008587A0 XB1.0 ?.
struct BSShaderAccumulator::ImmediateGeometryGroup
{
    BSTPersistentList<NiTPointerAllocator<unsigned int >, NiGeometry * > kImmediate;             // 00. Name src: inferred
    BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * > kPasses;                // 14. Name src: inferred
    UInt32 uiPad28;                         // 28. Name src: inferred
};

// Pass list of one faded node with its view depth.
// CLASS BSShaderAccumulator::GeometryGroup. Name src: EXE
struct __declspec(novtable) BSShaderAccumulator::GeometryGroup : public BSTPersistentList<NiTPointerAllocator<unsigned int >, BSShaderProperty::RenderPass * >
{
    float fDepth;                           // 14. Name src: FNV PDB
};
typedef BSShaderAccumulator::GeometryGroup BSFadeGroup;

class NiTexture;
// Name src: inferred.
// FUNCTION PC1.2.1 0x007A9CD0 XB1.2.1 ? PC1.2 0x007B86B0 PC1.1 0x008587F0 PC1.0 0x00858680 XB1.0 ?.
void SetDebugTextureToRender(NiTexture* apTexture);
// Name src: inferred.
// FUNCTION PC1.2.1 0x007A99A0 XB1.2.1 ? PC1.2 0x007B8360 PC1.1 0x00858360 PC1.0 0x00858290 XB1.0 ?.
void ResetAccumulatorStats();

extern UInt32 g_uiAccumObjectCount;

extern UInt32 g_uiAccumBatchCount;

extern UInt32 g_uiAccumTriangleCount;

extern UInt32 g_uiAccumPassBytes;

extern bool g_bAccumCapturePending;

extern bool g_bHDRCapture;

extern bool g_bHDRCaptureActive;

extern bool g_bHDRMode;

#endif
