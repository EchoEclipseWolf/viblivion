// File src: Gamebryo 1.2.2.6 (CoreLibs/NiMain/Win32/NiShaderLibrary.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderLibrary.h"

// Out of line: NiD3DShaderFactory calls the shared `mov eax,[ecx+8]; ret` stub.
// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
const char* NiShaderLibrary::GetName() const
{
    return m_pcName;
}
