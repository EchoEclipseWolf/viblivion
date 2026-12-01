// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GlobalFunc.h).
// Global helper functions.
#ifndef TESSHARED_GLOBALFUNC_H
#define TESSHARED_GLOBALFUNC_H

#include "Types.h"

// Type location src: FNV PDB.
// CLASS VertexDist. Name src: EXE
struct VertexDist
{
    UInt32 iVertexDest;  // Name src: OR PDB
    UInt32 iVertexDest2;  // Name src: OR PDB
    float fDistance;  // Name src: OR PDB
};

// Linear remap of afValue from [afMin, afMax] onto [afFromMin, afToMin].
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00410EB0 XB1.2.1 ? PC1.2 0x00410E80 PC1.1 - PC1.0 - XB1.0 ?.
inline float FLerp(float afFromMin, float afToMin, float afMin, float afMax, float afValue)
{
    return afFromMin + (afToMin - afFromMin) * ((afValue - afMin) / (afMax - afMin));
}

// Limits a value to [aMin, aMax].
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline T Clamp(T aValue, T aMin, T aMax)
{
    if (aValue > aMax)
        return aMax;
    if (aValue < aMin)
        return aMin;
    return aValue;
}

// Pulls a value back into [aMin, aMax].
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline void Limit(T& arValue, T aMin, T aMax)
{
    if (arValue > aMax)
        arValue = aMax;
    else if (arValue < aMin)
        arValue = aMin;
}

class NiPoint3;
struct tagRECT;
int Random(UInt32 seed);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047E320 XB1.2.1 0x821A9278 PC1.2 0x0047E140 PC1.1 0x00476C70 PC1.0 0x00476D40 XB1.0 ?.
bool LineVsRect(struct tagRECT* aTestRect, float* aStartPt, NiPoint3* aEndPt, NiPoint3* aOutputIntersectPt);

#ifdef XENON
float RandomFloat0To1();
float RandomFloat(float afMax);
#endif

extern char computerName[];

extern bool bCullEditorMarker;

class NiAVObject;
class NiCamera;
class NiColorA;
class NiDX9Renderer;
class NiPixelFormat;
class NiRefObject;
class NiSourceTexture;
class NiGeometry;
class NiLines;
class NiNode;
class NiObjectNET;
class NiPick;
class NiProperty;
class NiSourceTexture;
class NiTexture;
class NiTriShape;
class bhkCollisionObject;
class bhkWorldObject;
class hkCollidable;
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047FD30 XB1.2.1 0x821A99E0 PC1.2 0x0047FB50 PC1.1 0x00478870 PC1.0 0x00478970 XB1.0 ?.
NiTriShape* MakeTriPoint(float afDrawSize, const NiColorA& aColor);
// Builds a box of the given extents in a colour.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047EA60 XB1.2.1 0x821A9D78 PC1.2 0x0047E880 PC1.1 0x00477310 PC1.0 0x00477400 XB1.0 ?.
NiTriShape* MakeTriBox(float afDrawSizeX, float afDrawSizeY, float afDrawSizeZ, const NiColorA& aColor);
class NiTexture;
namespace rhi { class Texture; }
// Copies a rendered texture into a texture and saves it to a file.
// Name src: inferred.
// FUNCTION PC1.2.1 0x004816E0 XB1.2.1 ? PC1.2 0x00481500 PC1.1 0x0047A200 PC1.0 0x0047A350 XB1.0 ?.
bool SaveTextureToDDS(NiTexture* apTexture, SInt32 aiSize, rhi::Texture* apTarget, const char* apPath);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F070 XB1.2.1 0x821AA4C0 PC1.2 0x0047EE90 PC1.1 0x00477990 PC1.0 0x00477A80 XB1.0 ?.
NiLines* MakeLine(const NiPoint3& aStart, const NiColorA& aStartColor, const NiPoint3& aEnd, const NiColorA& aEndColor);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F7B0 XB1.2.1 0x821ABD78 PC1.2 0x0047F5D0 PC1.1 0x00478150 PC1.0 0x00478250 XB1.0 ?.
bool NodeInFrustum(NiNode* node, NiCamera* apCamera);
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x0047FBD0 XB1.2.1 0x821A9848 PC1.2 0x0047F9F0 PC1.1 0x00478720 PC1.0 0x00478820 XB1.0 ?.
bool PickDistanceRecursive(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00480340 XB1.2.1 0x821AB210 PC1.2 0x00480160 PC1.1 0x00478F60 PC1.0 0x00479090 XB1.0 ?.
bhkCollisionObject* FindFirstCollisionObject(NiAVObject* object);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004806E0 XB1.2.1 0x821AB738 PC1.2 0x00480500 PC1.1 0x004792F0 PC1.0 0x00479420 XB1.0 ?.
NiAVObject* GetAVObjectForCollidable(hkCollidable* apCollidable);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D810 XB1.2.1 0x821AB470 PC1.2 0x0047D640 PC1.1 0x00478010 PC1.0 0x00478110 XB1.0 ?.
bool CloseEnough(const NiPoint3* apA, const NiPoint3* apB, float afDistance);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047E140 XB1.2.1 ? PC1.2 0x0047DF60 PC1.1 0x004768D0 PC1.0 0x004769A0 XB1.0 ?.
float RandomFloatNeg1To1();
// Name src: inferred.
// FUNCTION PC1.2.1 0x00481890 XB1.2.1 INLINEE PC1.2 0x004816B0 PC1.1 0x0047A410 PC1.0 0x0047A560 XB1.0 ?.
bool PickDistance(NiPick* apPick, NiPoint3* apOrigin, NiPoint3* apDirection, float afRadius, NiAVObject* apObject, bool abClear);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D550 XB1.2.1 0x821A90F8 PC1.2 0x0047D380 PC1.1 0x00476630 PC1.0 0x00476700 XB1.0 ?.
int IsAnInteger(const char* apString);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D5B0 XB1.2.1 0x821A9198 PC1.2 0x0047D3E0 PC1.1 0x00476690 PC1.0 0x00476760 XB1.0 ?.
BOOL IsAFloat(const char* apString);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480560 XB1.2.1 0x821AB528 PC1.2 0x00480380 PC1.1 0x00479190 PC1.0 0x004792C0 XB1.0 ?.
NiProperty* FindPerPixelLighting_Recurse(NiNode* node);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480B00 XB1.2.1 0x821ABED0 PC1.2 0x00480920 PC1.1 0x00479710 PC1.0 0x00479840 XB1.0 ?.
float FindTimeForNoteKey(NiNode* node, const char* sequence, const char* key);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047EEF0 XB1.2.1 0x821AA2D8 PC1.2 0x0047ED10 PC1.1 0x00477810 PC1.0 0x00477900 XB1.0 ?.
NiAVObject* MakeTriangle(NiPoint3 akVertex0, NiPoint3 akVertex1, NiPoint3 akVertex2, NiColorA* apColor);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00481920 XB1.2.1 0x821AAC68 PC1.2 0x00481740 PC1.1 0x0047A5B0 PC1.0 0x0047A700 XB1.0 ?.
bool FixNormals(NiGeometry* apSource, NiGeometry* apDest, float afTolerance, bool abDisplayMatches, bool abExtrudeMatches);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480F00 XB1.2.1 0x821AC3C0 PC1.2 0x00480D20 PC1.1 0x00479B10 PC1.0 0x00479C30 XB1.0 ?.
UInt32 GetGeometryCountInSceneGraph(NiAVObject* apObject, bool abSkipDecals, bool abBlocksOnly);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00481320 XB1.2.1 ? PC1.2 0x00481140 PC1.1 0x00479F20 PC1.0 0x0047A070 XB1.0 ?.
NiAVObject* GetGeometryByIndexInSceneGraph(NiAVObject* apRoot, SInt32 aiIndex, bool abIgnoreDecals, bool abRestrictToBlocks);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480630 XB1.2.1 0x821AB640 PC1.2 0x00480450 PC1.1 0x00479250 PC1.0 0x00479380 XB1.0 ?.
NiProperty* FindPerPixelLighting(NiNode* node);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F750 XB1.2.1 ? PC1.2 0x0047F570 PC1.1 0x00478100 PC1.0 0x00478200 XB1.0 ?.
SInt32 GetHighestPriority(NiObjectNET* apRoot, NiAVObject* apTarget);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004803C0 XB1.2.1 0x821AB2C0 PC1.2 0x004801E0 PC1.1 0x00478FF0 PC1.0 0x00479120 XB1.0 ?.
bhkWorldObject* FindHeaviestRigidBody(NiAVObject* apObject);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047F340 XB1.2.1 - PC1.2 0x0047F160 PC1.1 0x00477C60 PC1.0 0x00477D50 XB1.0 -.
NiSourceTexture* CopyRenderedTexture(NiTexture* apTexture, NiDX9Renderer* apRenderer, bool abAlpha);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004814C0 XB1.2.1 0x821ACB38 PC1.2 0x004812E0 PC1.1 0x0047A0C0 PC1.0 0x0047A210 XB1.0 ?.
void LoadBoundingSpehereTestGeometry();
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F670 XB1.2.1 - PC1.2 0x0047F490 PC1.1 0x00477F90 PC1.0 0x00478090 XB1.0 -.
void DontRunFromTheNetwork(const char* apMessage);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047FB70 XB1.2.1 ? PC1.2 0x0047F990 PC1.1 0x004786D0 PC1.0 0x004787D0 XB1.0 ?.
bool RandomBool(float afPercentTrue);
// Name src: inferred.
// FUNCTION PC1.2.1 0x004802E0 XB1.2.1 0x821AB168 PC1.2 0x00480100 PC1.1 0x00478EA0 PC1.0 0x00478FD0 XB1.0 ?.
NiPoint3* GetGeometryWorldVertices(NiGeometry* apGeometry);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004809A0 XB1.2.1 0x821ABB70 PC1.2 0x004807C0 PC1.1 0x00479590 PC1.0 0x004796C0 XB1.0 ?.
bool RemoveEditorMarkers(NiAVObject* apObject);
// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DFD0 XB1.2.1 ? PC1.2 0x0047DDF0 PC1.1 0x00476770 PC1.0 0x00476840 XB1.0 ?.
int RandomRange(int aiMin, int aiMax);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004810A0 XB1.2.1 ? PC1.2 0x00480EC0 PC1.1 0x00479CB0 PC1.0 0x00479DD0 XB1.0 ?.
SInt32 GetGeometryIndexInSceneGraph(NiAVObject* apObject, NiAVObject* apTarget, bool abSkipDecals, bool abBlocksOnly);
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047E190 XB1.2.1 ? PC1.2 0x0047DFB0 PC1.1 0x00476AE0 PC1.0 0x00476BB0 XB1.0 ?.
const char* FormIDToString(UInt8 type);

// Reads a renderer texture back into system memory in a pixel format (8888 or DXT) and wraps the pixels in a new
// source texture.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00480000 XB1.2.1 0x821AA828 PC1.2 0x0047FE20 PC1.1 0x00478B90 PC1.0 0x00478C90 XB1.0 ?.
NiSourceTexture* ConvertTexture(NiRefObject* apTex, const NiPixelFormat& arFormat);

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047F6F0 XB1.2.1 ? PC1.2 0x0047F510 PC1.1 0x004780A0 PC1.0 0x004781A0 XB1.0 ?.
SInt32 LengthCheck(const NiPoint3* aVector, float afCompLength);
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00480520 XB1.2.1 0x821AB4D0 PC1.2 0x00480340 PC1.1 0x00479150 PC1.0 0x00479280 XB1.0 ?.
SInt32 LengthCheck(const NiPoint3* aPt1, const NiPoint3& aPt2, float afCompLength);
class NiPixelData;
// Name src: EXE.
// FUNCTION PC1.2.1 0x0047F590 XB1.2.1 0x821AAB38 PC1.2 0x0047F3B0 PC1.1 0x00477EA0 PC1.0 0x00477F90 XB1.0 ?.
void TintUncompressedPixelDataByMipMap(NiPixelData* apData);

// Seeds the generator.
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A42C8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void SeedRandom(UInt32 auiSeed);

#endif
