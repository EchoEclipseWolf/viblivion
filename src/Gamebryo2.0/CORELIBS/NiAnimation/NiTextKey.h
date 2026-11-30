// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.h).
#ifndef GAMEBRYO_NITEXTKEY_H
#define GAMEBRYO_NITEXTKEY_H

class NiStream;

// Type location src: OR PDB.
// CLASS NiTextKey. Name src: Gamebryo 1.2.2.6
class NiTextKey
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTime(float v);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D73E0 XB1.2.1 ? PC1.2 0x00973A80 PC1.1 0x00777560 PC1.0 0x007777F0 XB1.0 ?.
    NiTextKey();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC6B0 XB1.2.1 ? PC1.2 0x00986EC0 PC1.1 0x007DDC60 PC1.0 0x007DDC30 XB1.0 ?.
    ~NiTextKey();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006EC6C0 XB1.2.1 0x82695358 PC1.2 0x00986ED0 PC1.1 0x007DDC70 PC1.0 0x007DDC40 XB1.0 ?.
    void SetText(char* pText);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC720 XB1.2.1 0x826953D8 PC1.2 0x00986F30 PC1.1 0x007DDCE0 PC1.0 0x007DDCB0 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006EC760 XB1.2.1 0x82695440 PC1.2 0x00986F70 PC1.1 0x007DDD20 PC1.0 0x007DDCF0 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    bool operator!=(const NiTextKey& other);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetText() const;

protected:
    float m_fTime;  // 00. Name src: Gamebryo 1.2.2.6
    char* m_pText; // 04. Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.inl"

#endif
