// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h).
#ifndef NIMESSAGEBOX_H
#define NIMESSAGEBOX_H

// Shows a message box through a replaceable callback. Name src: Gamebryo 2.3.0.1
// Type location src: OR PDB.
class NiMessageBox
{
friend class MessageHandler;
public:
    typedef unsigned int (*NiMessageBoxFunction)(const char* pcText, const char* pcCaption, void* pvExtraData);

protected:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007485D0 XB1.2.1 ? PC1.2 0x008C53C0 PC1.1 0x00731F20 PC1.0 0x00732110 XB1.0 ?.
    static unsigned int DefaultMessageBox(const char* pcText, const char* pcCaption, void* pvExtraData);

    // GLOBAL PC1.2.1 0x00B27E60 XB1.2.1 ? PC1.2 0x00B2C198 PC1.1 0x00AE6254 PC1.0 0x00AD0C44 XB1.0 ?. Name src: OR PDB
    static NiMessageBoxFunction ms_pfnMessageBox;

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int DisplayMessage(const char* pcText, const char* pcCaption, void* pvExtraData)
    {
        if (ms_pfnMessageBox == 0)
            return 0;

        return (*ms_pfnMessageBox)(pcText, pcCaption, pvExtraData);
    }
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiMessageBox(const char* pcText, const char* pcCaption, void* pvExtraData)
{
    return NiMessageBox::DisplayMessage(pcText, pcCaption, pvExtraData);
}

#endif
