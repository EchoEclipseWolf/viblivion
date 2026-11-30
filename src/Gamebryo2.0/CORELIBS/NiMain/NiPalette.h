// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiPalette.h).
#ifndef GAMEBRYO_NIPALETTE_H
#define GAMEBRYO_NIPALETTE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// Type location src: OR PDB.
// CLASS NiPalette. Name src: EXE
class NiPalette : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732510 XB1.2.1 0x8262B640 PC1.2 0x00902170 PC1.1 0x007A0CC0 PC1.0 0x007A0E70 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: FNV PDB.
    // CLASS PaletteEntry. Name src: Gamebryo 1.2.2.6
    class PaletteEntry
    {
    public:
        UInt8 m_ucRed;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucGreen;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucBlue;  // Name src: Gamebryo 1.2.2.6
        UInt8 m_ucAlpha;  // Name src: Gamebryo 1.2.2.6
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.2 change: the empty out-of-line constructor was removed.
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x00499B30 PC1.0 F0x004CD130 XB1.0 ?.
        PaletteEntry();
#endif
    };

    // Renderer-specific palette data (deleted through its virtual destructor).
    // Type location src: inferred.
    class RendererData
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        virtual ~RendererData() {}
    };

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8262B500 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiPalette();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00732690 XB1.2.1 0x8262B718 PC1.2 0x009022F0 PC1.1 0x007A0DB0 PC1.0 0x007A0F60 XB1.0 ?.
    NiPalette(const NiPalette& kPal);
    // Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00732750 XB1.2.1 0x8262B7E0 PC1.2 0x009023B0 PC1.1 0x007A0E70 PC1.0 0x007A1020 XB1.0 ?.
    NiPalette(bool bHasAlpha, UInt32 uiNumEntries, const PaletteEntry* pkEntries);
    NiPalette& operator=(const NiPalette& kPal);
protected:
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007322F0 XB1.2.1 0x8262B370 PC1.2 0x00901F50 PC1.1 0x007A0A50 PC1.0 0x007A0C00 XB1.0 ?.
    void AddPaletteToList();
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732370 XB1.2.1 0x8262B430 PC1.2 0x00901FD0 PC1.1 0x007A0AD0 PC1.0 0x007A0C80 XB1.0 ?.
    void RemovePaletteFromList();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateRendererData();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007323F0 XB1.2.1 ? PC1.2 0x00902050 PC1.1 0x007A0B60 PC1.0 0x007A0D10 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732810 XB1.2.1 0x8262B890 PC1.2 0x00902470 PC1.1 0x007A0F20 PC1.0 0x007A10D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007328F0 XB1.2.1 0x8262B9A0 PC1.2 0x00902550 PC1.1 0x007A1050 PC1.0 0x007A1200 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007325A0 XB1.2.1 0x8262B2B0 PC1.2 0x00902200 PC1.1 0x007A0D40 PC1.0 0x007A0EF0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00732980 XB1.2.1 0x8262BA48 PC1.2 0x009025E0 PC1.1 0x007A10E0 PC1.0 0x007A1290 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00732400 XB1.2.1 ? PC1.2 0x00902060 PC1.1 0x007A0B70 PC1.0 0x007A0D20 XB1.0 ?.
    virtual ~NiPalette();

protected:
    bool m_bAlpha;                 // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiEntries;            // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRevID;              // 10. Name src: Gamebryo 1.2.2.6
    PaletteEntry* m_pkPalette;     // 14. Name src: Gamebryo 1.2.2.6
    RendererData* m_pkRendererData;// 18. Name src: Gamebryo 1.2.2.6
    NiPalette* m_pkPrev;           // 1C. Name src: Gamebryo 1.2.2.6
    NiPalette* m_pkNext;           // 20. Name src: Gamebryo 1.2.2.6

    // GLOBAL PC1.2.1 0x00B40000 XB1.2.1 ? PC1.2 0x00BA4F80 PC1.1 0x00B65880 PC1.0 0x00B4BC00 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiPalette* ms_pkHead;
    // GLOBAL PC1.2.1 0x00B40004 XB1.2.1 ? PC1.2 0x00BA4F84 PC1.1 0x00B65884 PC1.0 0x00B4BC04 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiPalette* ms_pkTail;
    // GLOBAL PC1.2.1 0x00B40080 XB1.2.1 ? PC1.2 0x00BA5000 PC1.1 0x00B65900 PC1.0 0x00B4BC80 XB1.0 ?. Name src: Gamebryo 2.3.0.1
    static NiCriticalSection ms_kPaletteListCriticalSection;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PaletteEntry* GetEntries();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const PaletteEntry* GetEntries() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RendererData* GetRendererData() const;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHasAlpha() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumEntries() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkAsChanged();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetRevisionID() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererData(RendererData* pkRendererData);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPalette* GetListNext();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPalette* GetListPrev();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiPalette* GetListHead();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiPalette* GetListTail();
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiPalette.inl"

#endif
