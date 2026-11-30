// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/LipSynchAnim.h).
#ifndef OBLIVION_LIPSYNCHANIM_H
#define OBLIVION_LIPSYNCHANIM_H

#include "Types.h"

template <class T> class BSStringT;
class BSFile;
class BSFaceGenAnimationData;

// Type location src: OR PDB.
// CLASS LipSynchAnim. Name src: OR PDB
class LipSynchAnim
{
    friend class Actor;
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004940C0 XB1.2.1 0x821C4E10 PC1.2 0x00493EF0 PC1.1 0x0048C9E0 PC1.0 0x0048CB10 XB1.0 ?.
    static bool ChangeFilenameToLipSynch(BSStringT<char>& aFilename);
    static LipSynchAnim* LoadFromFile(const BSStringT<char>& aFilename);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0048C860 PC1.0 0x0048C990 XB1.0 ?.
    static LipSynchAnim* LoadFromFile(const char*);
    // Reads the lip data from an open file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00493F60 XB1.2.1 0x821C4780 PC1.2 0x00493D90 PC1.1 - PC1.0 - XB1.0 -.
    static LipSynchAnim* LoadFromFile(BSFile* apFile);
    // Allocates the key tables.
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00493AD0 XB1.2.1 0x821C45F0 PC1.2 0x00493900 PC1.1 0x0048C410 PC1.0 0x0048C540 XB1.0 ?.
    LipSynchAnim(UInt32 aiNumFrames, SInt32 aiStartingFrame);
    // FUNCTION PC1.2.1 0x00493B70 XB1.2.1 0x821C4BD0 PC1.2 0x004939A0 PC1.1 0x0048C4A0 PC1.0 0x0048C5D0 XB1.0 ?.
    ~LipSynchAnim();
protected:
    // Builds the animation from raw key data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00493BD0 XB1.2.1 0x821C4A70 PC1.2 0x00493A00 PC1.1 0x0048C620 PC1.0 0x0048C750 XB1.0 ?.
    static LipSynchAnim* Scatter(const char* apData, UInt32 auiSize);
    // Reads run-length coded bytes from a file.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00493ED0 XB1.2.1 ? PC1.2 0x00493D00 PC1.1 0x0048C7C0 PC1.0 0x0048C8F0 XB1.0 ?.
    static bool Decompress(BSFile* apFile, char* apDest, UInt32 auiCount, UInt32 auiSize);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00493BA0 XB1.2.1 ? PC1.2 0x004939D0 PC1.1 0x0048C3F0 PC1.0 0x0048C520 XB1.0 ?.
    float GetStartingDelay() const
    {
        return iStartingFrame < 0 ? -iStartingFrame * (1.0f / 30.0f) : 0.0f;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00493D50 XB1.2.1 0x821C4C58 PC1.2 0x00493B80 PC1.1 0x0048C4D0 PC1.0 0x0048C600 XB1.0 ?.
    bool ApplyToNode(BSFaceGenAnimationData* apData, float afEmptyAtEnd);

protected:
    UInt32 iNumFrames;                 // 00. Name src: OR PDB
    SInt32 iStartingFrame;                 // 04. Name src: OR PDB
    float** ppPhonemes;               // 08 16 floats per key. Name src: OR PDB
    float** ppModifiers;              // 0C 17 floats per key. Name src: OR PDB
};

#endif
