// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderLibrary.h).
#ifndef GAMEBRYO_NISHADERLIBRARY_H
#define GAMEBRYO_NISHADERLIBRARY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Types.h"

class NiRenderer;
class NiShader;
class NiShaderLibraryDesc;

// Type location src: FNV PDB.
// CLASS NiShaderLibrary. Name src: Gamebryo 2.3.0.1
class NiShaderLibrary : public NiRefObject
{
public:
    virtual NiShader* GetShader(NiRenderer* pkRenderer, const char* pcName,
        UInt32 uiImplementation);
    // Name src: Gamebryo 1.2.2.6
    virtual NiShaderLibraryDesc* GetShaderLibraryDesc() = 0;
    // Name src: Gamebryo 1.2.2.6
    virtual void SetShaderLibraryDesc(NiShaderLibraryDesc* pkLibDesc) = 0;
    // Name src: inferred
    virtual void SetRenderer(NiRenderer* renderer);

    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    const char* GetName() const;

    char* m_pcName; // 08. Name src: Gamebryo 2.3.0.1
};

#endif
