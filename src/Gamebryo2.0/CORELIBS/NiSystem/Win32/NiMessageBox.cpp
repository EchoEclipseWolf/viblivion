// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiMessageBox.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include <windows.h>

// GLOBAL PC1.2.1 0x00B27E60 XB1.2.1 ? PC1.2 0x00B2C198 PC1.1 0x00AE6254 PC1.0 0x00AD0C44 XB1.0 ?. Name src: OR PDB
NiMessageBox::NiMessageBoxFunction NiMessageBox::ms_pfnMessageBox = NiMessageBox::DefaultMessageBox;


// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007485D0 XB1.2.1 ? PC1.2 0x008C53C0 PC1.1 0x00731F20 PC1.0 0x00732110 XB1.0 ?.
unsigned int NiMessageBox::DefaultMessageBox(const char* pcText, const char* pcCaption, void* pvExtraData)
{
    MessageBox(NULL, pcText, pcCaption, MB_OK | MB_TOPMOST);
    return 0;
}
