// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DVertexShader.inl).
// Inline functions of NiD3DVertexShader.h; included at its end, like Gamebryo's NiD3DVertexShader.inl.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00780D80 XB1.2.1 0x8271DEF0 PC1.2 0x00810400 PC1.1 0x006E5C10 PC1.0 0x006E5D80 XB1.0 ?.
inline NiD3DVertexShader::NiD3DVertexShader(NiD3DRenderer* pkRenderer) :
    NiD3DShaderProgram(pkRenderer),
    m_uiUsage(0),
    m_hShader(0),
    m_hDecl(0),
    m_bSoftwareVP(false)
{
}
