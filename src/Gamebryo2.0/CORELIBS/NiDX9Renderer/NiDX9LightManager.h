// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9LightManager.h).
#ifndef GAMEBRYO_NIDX9LIGHTMANAGER_H
#define GAMEBRYO_NIDX9LIGHTMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "SDK/DirectX9/D3D9Device.h"
#include "Types.h"

class NiDX9RenderState;
class NiDynamicEffectState;
class NiTexturingProperty;
class NiVertexColorProperty;
class NiLight;

// The layout is the Gamebryo 2.3 NiDX9LightManager (an NiMemObject without a
// vtable): the light map at 0x00, the device light list at 0x10, then the
// device, render state and cached states, the vertex colour modes and the
// 128-entry bitmap of free hardware light indices at 0x40. The index at
// LightEntry+0x6C and the active flag at +0x71 are what NextFrame and
// RemoveLight touch.
// Type location src: Gamebryo 2.3.0.1.
// CLASS NiDX9LightManager. Name src: Gamebryo 1.2.2.6
class NiDX9LightManager
{
public:
    // Type location src: inferred.
    // CLASS NiDX9LightManager::LightEntry. Name src: Gamebryo 1.2.2.6
    class LightEntry
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        LightEntry(NiLight& light, int index)
        {
            m_uiRevID = 0;
            m_iIndex = index;
            m_bNeedsRemoval = false;
            m_bActive = false;
            Update(light);
        }

        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        D3DLIGHT9* GetD3DLight() { return &m_kD3DLight; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        int GetIndex() const { return m_iIndex; }
        // Name src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetIndex(int index) { m_iIndex = index; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetRemoval(bool remove) { m_bNeedsRemoval = remove; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetRemoval() const { return m_bNeedsRemoval; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetActive(bool active) { m_bActive = active; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool GetActive() const { return m_bActive; }

        // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
        // FUNCTION PC1.2.1 0x00775FF0 XB1.2.1 ? PC1.2 0x008B71D0 PC1.1 0x006DAE70 PC1.0 0x006DAEC0 XB1.0 ?.
        bool Update(NiLight& light);

        D3DLIGHT9 m_kD3DLight;           // 00. Name src: Gamebryo 1.2.2.6
        UInt32 m_uiRevID;                // 68. Name src: Gamebryo 1.2.2.6
        SInt32 m_iIndex;                 // 6C. Name src: Gamebryo 1.2.2.6
        bool m_bNeedsRemoval;            // 70. Name src: Gamebryo 1.2.2.6
        bool m_bActive;                  // 71. Name src: Gamebryo 1.2.2.6
    
public:
    // Donor API declarations (LightEntry; Gamebryo 2.3.0.1 / 1.2.2.6).
    // GLOBAL PC1.2.1 0x00B42844 XB1.2.1 ? PC1.2 0x00BA3C7C PC1.1 0x00B00E64 PC1.0 0x00AE71E4 XB1.0 ?. Name src: inferred
    static const float ms_fRangeMax;
};

    // FUNCTION PC1.2.1 0x007766E0 XB1.2.1 ? PC1.2 0x008B7870 PC1.1 0x006DB5C0 PC1.0 0x006DB610 XB1.0 ?.
    NiDX9LightManager(NiDX9RenderState* renderState, void* device) throw();
    // FUNCTION PC1.2.1 0x00776780 XB1.2.1 ? PC1.2 0x008B7910 PC1.1 0x006DB1A0 PC1.0 0x006DB1F0 XB1.0 ?.
    ~NiDX9LightManager() throw();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007763A0 XB1.2.1 ? PC1.2 0x008B7580 PC1.1 0x006DB2D0 PC1.0 0x006DB320 XB1.0 ?.
    void SetLights(const NiDynamicEffectState* effects);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (UpdateLights -> SetLights).
    // FUNCTION PC1.2.1 0x00776880 XB1.2.1 ? PC1.2 0x008B7A10 PC1.1 0x006DB650 PC1.0 0x006DB6A0 XB1.0 ?.
    void SetState(const NiDynamicEffectState* pkState,
        const NiTexturingProperty* pkTex,
        const NiVertexColorProperty* pkColor);
    // Name & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007762D0 XB1.2.1 ? PC1.2 0x008B74B0 PC1.1 0x006DB0C0 PC1.0 0x006DB110 XB1.0 ?.
    void NextFrame();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00775FA0 XB1.2.1 ? PC1.2 0x008B7180 PC1.1 0x006DAE10 PC1.0 0x006DAE60 XB1.0 ?.
    UInt32 GetFreeLightIndex();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00776A30 XB1.2.1 ? PC1.2 0x008B7BC0 PC1.1 0x006DB830 PC1.0 0x006DB880 XB1.0 ?.
    void RemoveLight(NiLight& kLight);

    enum { LIGHT_INDEX_ARRAY_SIZE = 128 };

    NiTPointerMap<NiLight*, LightEntry*> m_kLights;   // 00. Name src: Gamebryo 1.2.2.6
    NiTPointerList<NiLight*> m_kDeviceLights;         // 10. Name src: Gamebryo 1.2.2.6
    D3DDevicePtr m_pkD3DDevice9;                             // 20. Name src: Gamebryo 1.2.2.6
    NiDX9RenderState* m_pkRenderState;                // 24. Name src: Gamebryo 1.2.2.6
    const NiDynamicEffectState* m_pkInvalidState;     // 28. Name src: Gamebryo 2.3.0.1
    const NiDynamicEffectState* m_pkLastState;        // 2C. Name src: Gamebryo 1.2.2.6
    bool m_bLastAmbientDiffuse;                       // 30. Name src: Gamebryo 1.2.2.6
    bool m_bAmbientDiffuse;                           // 31. Name src: Gamebryo 1.2.2.6
    UInt32 m_eApply;                                  // 34. Name src: Gamebryo 1.2.2.6
    UInt32 m_eSourceMode;                             // 38. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNextAvailableIndex;                    // 3C. Name src: Gamebryo 2.3.0.1
    UInt32 m_auiValidIndices[LIGHT_INDEX_ARRAY_SIZE]; // 40. Name src: Gamebryo 2.3.0.1

public:
    // Donor API declarations (NiDX9LightManager; Gamebryo 2.3.0.1 / 1.2.2.6).
    enum { LIGHTINDEXARRAYSIZE = 128 };
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00776B10 XB1.2.1 ? PC1.2 0x008B7CA0 PC1.1 0x006DB910 PC1.0 0x006DB960 XB1.0 ?.
    void ReleaseLights();
    bool IsLit() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00776240 XB1.2.1 ? PC1.2 0x008B7420 PC1.1 0x006DB030 PC1.0 0x006DB080 XB1.0 ?.
    void InitRenderModes();
    unsigned int GetNextAvailableIndex();
    void MarkIndexAsAvailable(unsigned int uiIndex);
};

#endif
