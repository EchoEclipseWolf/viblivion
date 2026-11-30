// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h).
#ifndef GAMEBRYO_NISOURCECUBEMAP_H
#define GAMEBRYO_NISOURCECUBEMAP_H

#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"

class NiObject;

class NiStream;
class NiSearchPath;

// Type location src: OR PDB.
// CLASS NiSourceCubeMap. Name src: EXE
class NiSourceCubeMap : public NiSourceTexture
{
public:
    // Type location src: OR PDB.
    enum FaceID
    {
        FACE_POS_X, FACE_NEG_X, FACE_POS_Y, FACE_NEG_Y,
        FACE_POS_Z, FACE_NEG_Z, FACE_NUM
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00720500 XB1.2.1 ? PC1.2 0x008EBE00 PC1.1 0x0073E7E0 PC1.0 0x0073E950 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720DB0 XB1.2.1 0x826157C8 PC1.2 0x008EC6B0 PC1.1 0x0073F060 PC1.0 0x0073F1D0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiPixelDataPtr -> NiPointer<NiPixelData>).
    // FUNCTION PC1.2.1 0x00720900 XB1.2.1 0x82615028 PC1.2 0x008EC200 PC1.1 0x0073EBD0 PC1.0 0x0073ED40 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720450 XB1.2.1 0x82614CA8 PC1.2 0x008EBD50 PC1.1 0x0073E6D0 PC1.0 0x0073E880 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720470 XB1.2.1 0x82614CD8 PC1.2 0x008EBD70 PC1.1 0x0073E6F0 PC1.0 0x0073E8A0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720480 XB1.2.1 0x82614CE0 PC1.2 0x008EBD80 PC1.1 0x0073E700 PC1.0 0x0073E8B0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00721120 XB1.2.1 0x82615A08 PC1.2 0x008ECA20 PC1.1 0x0073F3A0 PC1.0 0x0073F510 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x007204C0 XB1.2.1 0x82614D70 PC1.2 0x008EBDC0 PC1.1 0x0073E760 PC1.0 0x0073E910 XB1.0 ?.
    virtual void LoadPixelDataFromFile();
protected:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007203D0 XB1.2.1 0x82614DF8 PC1.2 0x008EBD30 PC1.1 0x0073E6B0 PC1.0 0x0073E860 XB1.0 ?.
    virtual bool CreateRendererData();
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00720510 XB1.2.1 0x82615758 PC1.2 0x008EBE10 PC1.1 0x0073E7F0 PC1.0 0x0073E960 XB1.0 ?.
    virtual ~NiSourceCubeMap();
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007203F0 XB1.2.1 ? PC1.2 F0x008CD350 PC1.1 F0x006F3440 PC1.0 F0x006F3620 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSourceCubeMap() : NiSourceTexture(), m_eFace(FACE_POS_X) {}
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007205A0 XB1.2.1 0x82614E50 PC1.2 0x008EBEA0 PC1.1 0x0073E870 PC1.0 0x0073E9E0 XB1.0 ?.
    void LoadFromPixelData(NiPixelData* pkPosXRaw, NiPixelData* pkNegXRaw,
        NiPixelData* pkPosYRaw, NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw,
        NiPixelData* pkNegZRaw);
    // Name & args src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x00720B40 XB1.2.1 0x82615208 PC1.2 0x008EC440 PC1.1 0x0073EE10 PC1.0 0x0073EF80 XB1.0 ?.
    void LoadFromFiles(const char* pcPosXFilename, const char* pcNegXFilename,
        const char* pcPosYFilename, const char* pcNegYFilename, const char* pcPosZFilename,
        const char* pcNegZFilename, NiSearchPath& kPath);
public:
    typedef NiTexture::FormatPrefs FormatPrefs;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00720A30 XB1.2.1 0x82615648 PC1.2 0x008EC330 PC1.1 0x0073ED00 PC1.0 0x0073EE70 XB1.0 ?.
    static NiSourceCubeMap* Create(NiPixelData* pkPosXRaw, NiPixelData* pkNegXRaw,
        NiPixelData* pkPosYRaw, NiPixelData* pkNegYRaw, NiPixelData* pkPosZRaw,
        NiPixelData* pkNegZRaw, NiRenderer* pkRenderer, FormatPrefs& kPrefs);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00720F80 XB1.2.1 0x82615510 PC1.2 0x008EC880 PC1.1 0x0073F230 PC1.0 0x0073F3A0 XB1.0 ?.
    static NiSourceCubeMap* Create(const char* pcPosXFilename, const char* pcNegXFilename,
        const char* pcPosYFilename, const char* pcNegYFilename, const char* pcPosZFilename,
        const char* pcNegZFilename, NiRenderer* pkRenderer, FormatPrefs& kPrefs);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00720880 XB1.2.1 0x826154A0 PC1.2 0x008EC180 PC1.1 0x0073EB50 PC1.0 0x0073ECC0 XB1.0 ?.
    static NiObject* CreateObject();

protected:
    FaceID m_eFace;                          // 48. Name src: Gamebryo 1.2.2.6
};

#endif
