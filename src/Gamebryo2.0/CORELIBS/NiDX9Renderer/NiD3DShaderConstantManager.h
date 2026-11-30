// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantManager.h).
#ifndef GAMEBRYO_NID3DSHADERCONSTANTMANAGER_H
#define GAMEBRYO_NID3DSHADERCONSTANTMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"

// Target-proven storage shared by the DX9 shader-constant managers.  The
// register update interface is still unrecovered; this owner establishes the
// concrete allocation and COM-lifetime boundary used by the target.
// Type location src: FNV PDB.
// CLASS NiD3DShaderConstantManager. Name src: EXE
class NiD3DShaderConstantManager : public NiRefObject
{
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782A70 XB1.2.1 ? PC1.2 0x008C3B80 PC1.1 0x006E77F0 PC1.0 0x006E7950 XB1.0 ?.
    NiD3DShaderConstantManager(NiD3DRenderer* pkD3DRenderer = 0);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782B20 XB1.2.1 ? PC1.2 0x008C3C30 PC1.1 0x006E78A0 PC1.0 0x006E7A00 XB1.0 ?.
    __declspec(nothrow) virtual ~NiD3DShaderConstantManager();

    virtual void CommitChanges() = 0;

    float* m_pfFloatVSConstantData;             // 08. Name src: Gamebryo 1.2.2.6
    float* m_pfSavedFloatVSConstantData;        // 0C. Name src: Gamebryo 1.2.2.6
    float* m_pfFloatPSConstantData;             // 10. Name src: Gamebryo 1.2.2.6
    float* m_pfSavedFloatPSConstantData;        // 14. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyFloatVSReg;       // 18. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanFloatVSReg;       // 1C. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyFloatPSReg;       // 20. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanFloatPSReg;       // 24. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumFloatVSConstants;        // 28. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumFloatPSConstants;        // 2C. Name src: Gamebryo 1.2.2.6

    int* m_piIntVSConstantData;                 // 30. Name src: Gamebryo 1.2.2.6
    int* m_piSavedIntVSConstantData;            // 34. Name src: Gamebryo 1.2.2.6
    int* m_piIntPSConstantData;                 // 38. Name src: Gamebryo 1.2.2.6
    int* m_piSavedIntPSConstantData;            // 3C. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyIntVSReg;         // 40. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanIntVSReg;         // 44. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyIntPSReg;         // 48. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanIntPSReg;         // 4C. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumIntVSConstants;          // 50. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumIntPSConstants;          // 54. Name src: Gamebryo 1.2.2.6

    BOOL* m_pbBoolVSConstantData;               // 58. Name src: Gamebryo 1.2.2.6
    BOOL* m_pbSavedBoolVSConstantData;          // 5C. Name src: Gamebryo 1.2.2.6
    BOOL* m_pbBoolPSConstantData;               // 60. Name src: Gamebryo 1.2.2.6
    BOOL* m_pbSavedBoolPSConstantData;          // 64. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyBoolVSReg;        // 68. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanBoolVSReg;        // 6C. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstDirtyBoolPSReg;        // 70. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiFirstCleanBoolPSReg;        // 74. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumBoolVSConstants;         // 78. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiNumBoolPSConstants;         // 7C. Name src: Gamebryo 1.2.2.6

    D3DDevicePtr m_pkD3DDevice;                        // 80. Name src: Gamebryo 1.2.2.6
    NiD3DRenderer* m_pkD3DRenderer;                      // 84. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderConstantManager; Gamebryo 2.3.0.1 / 1.2.2.6).
    bool SetVertexShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave = false);
    bool GetVertexShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestoreVertexShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool SetVertexShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetVertexShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool SetVertexShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave = false);
    bool GetVertexShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestoreVertexShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetPixelShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave = false);
    bool GetPixelShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestorePixelShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool SetPixelShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave = false);
    bool GetPixelShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool SetPixelShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave = false);
    bool GetPixelShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestorePixelShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
};

// Type location src: inferred.
// CLASS NiDX9ShaderConstantManager. Name src: EXE
class NiDX9ShaderConstantManager : public NiD3DShaderConstantManager
{
public:
    // Args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00780A40 XB1.2.1 ? PC1.2 0x008C1DB0 PC1.1 0x006E58D0 PC1.0 0x006E5A60 XB1.0 ?.
    NiDX9ShaderConstantManager(NiD3DRenderer* pkD3DRenderer,
        const D3DCAPS9& kD3DCaps9);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiDX9ShaderConstantManager() {}

    bool m_bSoftwareOnlyVP;                      // 88. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiDX9ShaderConstantManager; Gamebryo 2.3.0.1 / 1.2.2.6).
    bool SetVertexShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave);
    bool GetVertexShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestoreVertexShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool SetVertexShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave);
    bool GetVertexShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestoreVertexShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool SetVertexShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave);
    bool GetVertexShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestoreVertexShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    bool SetPixelShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount, bool bSave);
    bool GetPixelShaderConstantB(unsigned int uiStartRegister, BOOL* pbConstantData, unsigned int uiBoolCount);
    bool RestorePixelShaderConstantB(unsigned int uiStartRegister, unsigned int uiBoolCount);
    bool SetPixelShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned int uiFloat4Count, bool bSave);
    bool GetPixelShaderConstantF(unsigned int uiStartRegister, float* pfConstantData, unsigned int uiFloat4Count);
    bool RestorePixelShaderConstantF(unsigned int uiStartRegister, unsigned int uiFloat4Count);
    bool SetPixelShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count, bool bSave);
    bool GetPixelShaderConstantI(unsigned int uiStartRegister, int* piConstantData, unsigned int uiInt4Count);
    bool RestorePixelShaderConstantI(unsigned int uiStartRegister, unsigned int uiInt4Count);
    void FastOverwriteVertexShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount);
    void MarkVertexShaderConstantsDirtyB(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwriteVertexShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned uiFloat4Count);
    void MarkVertexShaderConstantsDirtyF(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwriteVertexShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count);
    void MarkVertexShaderConstantsDirtyI(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantB(unsigned int uiStartRegister, const BOOL* pbConstantData, unsigned int uiBoolCount);
    void MarkPixelShaderConstantsDirtyB(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantF(unsigned int uiStartRegister, const float* pfConstantData, unsigned uiFloat4Count);
    void MarkPixelShaderConstantsDirtyF(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    void FastOverwritePixelShaderConstantI(unsigned int uiStartRegister, const int* piConstantData, unsigned int uiInt4Count);
    void MarkPixelShaderConstantsDirtyI(unsigned int uiFirstDirtyRegister, unsigned int uiFirstCleanRegister);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    void CommitChanges();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00780B30 XB1.2.1 ? PC1.2 0x008C1EA0 PC1.1 0x006E59C0 PC1.0 0x006E5B50 XB1.0 ?.
    static NiDX9ShaderConstantManager* Create(NiD3DRenderer* pkRenderer, const D3DCAPS9& kD3DCaps9);
};

#endif
