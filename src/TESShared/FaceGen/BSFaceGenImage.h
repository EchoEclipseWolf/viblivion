// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenImage.h).
#ifndef GAMEBRYO_BSFACEGENIMAGE_H
#define GAMEBRYO_BSFACEGENIMAGE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "SDK/FaceGen/matrixVT.hpp"
#include "TESShared/Settings/Setting.h"
#include "Types.h"
#include <vector>

// One float RGBA pixel of an uncompressed FaceGen image.
// Type location src: inferred.
// CLASS BSFaceGenRGBA. Name src: OR PDB
struct BSFaceGenRGBA
{
    float pColor[4];                // 00. Name src: OR PDB
};

class NiSourceTexture;

// Type location src: FNV PDB.
// CLASS BSFaceGenImage. Name src: EXE
class BSFaceGenImage : public NiRefObject
{
protected:
    // GLOBAL PC1.2.1 0x00B11F8C XB1.2.1 ? PC1.2 0x00B11F8C PC1.1 0x00AF9008 PC1.0 0x00AE0050 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bFaceMipMaps;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWidth(UInt32 a) { iWidth = a; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHeight(UInt32 a) { iHeight = a; }
    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0054E2B0 XB1.2.1 0x822A2530 PC1.2 0x0054E3F0 PC1.1 0x00541A30 PC1.0 0x00542100 XB1.0 ?.
    BSFaceGenImage(NiSourceTexture* apImage = 0);
    // FUNCTION PC1.2.1 0x0054DEB0 XB1.2.1 0x822A2668 PC1.2 0x0054DFF0 PC1.1 0x00541610 PC1.0 0x00541CE0 XB1.0 ?.
    virtual ~BSFaceGenImage();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E390 XB1.2.1 0x822A2B30 PC1.2 0x0054E4D0 PC1.1 0x00541B00 PC1.0 0x005421D0 XB1.0 ?.
    std::vector<BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> >* GetUncompressedImage();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0054DA40 XB1.2.1 0x822A2750 PC1.2 0x0054DB50 PC1.1 0x00541220 PC1.0 0x005418F0 XB1.0 ?.
    NiSourceTexture* GetCompressedImage(float afMin, float afMax, float afScale, const class NiPixelFormat& arFormat);

protected:
    NiPointer<NiSourceTexture> spCompressedImage; // 08. Name src: OR PDB
    std::vector<BSFaceGenRGBA, FaceGenAlloc<BSFaceGenRGBA> > UncompressedImage; // 0C. Name src: OR PDB
    UInt32 iWidth;                  // 1C. Name src: OR PDB
    UInt32 iHeight;                 // 20. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetWidth() const { return iWidth; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetHeight() const { return iHeight; }
};

#endif
