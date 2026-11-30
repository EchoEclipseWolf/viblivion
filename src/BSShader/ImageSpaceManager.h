// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/imagespacemanager.h).
#ifndef BSSHADER_IMAGESPACEMANAGER_H
#define BSSHADER_IMAGESPACEMANAGER_H

#include "BSShader/BSShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"

class NiScreenElements;

// List of the image space shaders plus the full screen quad they are drawn with.
// Type location src: inferred.
// CLASS BSImageSpaceRenderer. Name src: OR PDB
class __declspec(novtable) BSImageSpaceRenderer : public NiTPointerList<BSImageSpaceShader*>
{
public:
    BSImageSpaceRenderer();
    ~BSImageSpaceRenderer();
    // Frees the list nodes (the shared NiTListBase::FreeAllNodes code).
    void Clear();
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void* operator new(size_t uiSize) { return FormHeap_Allocate(uiSize); }
    // The owners destroy it without the virtual delete (non-virtual destructor call, then operator delete).
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline void Delete(BSImageSpaceRenderer* apManager)
    {
        apManager->BSImageSpaceRenderer::~BSImageSpaceRenderer();
        operator delete(apManager);
    }
    void AddShader(BSImageSpaceShader* apShader);
    void CreateQuad();
    // Draws the quad with the shader from the source into the target texture.
    void RenderShader(BSImageSpaceShader* apShader, NiD3DRenderer* apRenderer, BSRenderedTexture* apSource, BSRenderedTexture* apTarget);

    // Runs every enabled shader of the list over the source into the target.
    void RenderEffects(NiRenderer* apOwner, BSRenderedTexture* apSource, BSRenderedTexture* apTarget);

    NiPointer<NiScreenElements> spQuad;       // 10. Name src: inferred
    NiPointer<BSRenderedTexture> m_spTexture;   // 14. Name src: inferred
    BSImageSpaceShader* pCopyShader;          // 18. Name src: inferred
};

#endif
