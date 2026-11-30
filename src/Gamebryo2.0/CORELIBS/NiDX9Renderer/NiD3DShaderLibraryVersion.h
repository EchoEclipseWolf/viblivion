// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderLibraryVersion.h).
#ifndef GAMEBRYO_NID3DSHADERLIBRARYVERSION_H
#define GAMEBRYO_NID3DSHADERLIBRARYVERSION_H

#include "Types.h"

// CLASS NiD3DShaderLibraryVersion. Name src: Gamebryo 1.2.2.6
// Requested/system/minimum shader versions and the platform id, stored in the
// renderer at 0x914 (initialised by the NiDX9Renderer constructor).
// Type location src: FNV PDB.
class NiD3DShaderLibraryVersion
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShaderLibraryVersion() throw()
        : m_uiSystemPixelShaderVersion(0), m_uiMinPixelShaderVersion(0),
        m_uiRequestedPixelShaderVersion(0), m_uiSystemVertexShaderVersion(0),
        m_uiMinVertexShaderVersion(0), m_uiRequestedVertexShaderVersion(0),
        m_uiSystemUserVersion(0), m_uiMinUserVersion(0),
        m_uiRequestedUserVersion(0), m_uiPlatform(0)
    {
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMinUserVersion() const { return m_uiMinUserVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSystemUserVersion() const { return m_uiSystemUserVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinPixelShaderVersion(UInt32 v) { m_uiMinPixelShaderVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinUserVersion(UInt32 v) { m_uiMinUserVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMinVertexShaderVersion(UInt32 v) { m_uiMinVertexShaderVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPlatform(UInt32 v) { m_uiPlatform = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSystemPixelShaderVersion(UInt32 v) { m_uiSystemPixelShaderVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSystemUserVersion(UInt32 v) { m_uiSystemUserVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSystemVertexShaderVersion(UInt32 v) { m_uiSystemVertexShaderVersion = v; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSystemPixelShaderVersion() const
    { return m_uiSystemPixelShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMinPixelShaderVersion() const
    { return m_uiMinPixelShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPixelShaderVersionRequest() const
    { return m_uiRequestedPixelShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSystemVertexShaderVersion() const
    { return m_uiSystemVertexShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetMinVertexShaderVersion() const
    { return m_uiMinVertexShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetVertexShaderVersionRequest() const
    { return m_uiRequestedVertexShaderVersion; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetPlatform() const { return m_uiPlatform; }

    UInt32 m_uiSystemPixelShaderVersion;     // 00. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMinPixelShaderVersion;        // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRequestedPixelShaderVersion;  // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSystemVertexShaderVersion;    // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMinVertexShaderVersion;       // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRequestedVertexShaderVersion; // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiSystemUserVersion;            // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiMinUserVersion;               // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRequestedUserVersion;         // 20. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiPlatform;                     // 24. Name src: Gamebryo 1.2.2.6

public:
    // Donor API declarations (NiD3DShaderLibraryVersion; Gamebryo 2.3.0.1 / 1.2.2.6).
    void SetPixelShaderVersionRequest(unsigned int uiVersion);
    void SetVertexShaderVersionRequest(unsigned int uiVersion);
    void SetUserVersionRequest(unsigned int uiVersion);
    unsigned int GetUserVersionRequest() const;
};

#endif
