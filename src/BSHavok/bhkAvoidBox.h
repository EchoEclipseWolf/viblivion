// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAvoidBox.h).
#ifndef BSHAVOK_BHKAVOIDBOX_H
#define BSHAVOK_BHKAVOIDBOX_H

#include "BSHavok/bhkAabbPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkbase/htl/hkArray.h>
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include "Types.h"
class bhkRigidBody;

// Enum src: OR PDB
// Type location src: inferred.
enum HKAVOID_CALLBACK
{
    HKAVOID_ADD = 0,
    HKAVOID_REMOVE = 1,
};

// CLASS bhkAvoidBox. Name src: EXE
class hkAvoidBox;
class hkCollidable;

// ENUM STANDAREAS. Name src: OR PDB
// Type location src: inferred.
enum STANDAREAS
{
    SA_CBN = 0,
    SA_CBC = 1,
    SA_CBF = 2,
    SA_LBN = 3,
    SA_LBC = 4,
    SA_LBF = 5,
    SA_RBN = 6,
    SA_RBC = 7,
    SA_RBF = 8,
    SA_COUNT = 9
};

// STRUCT STANDDATA. Name src: OR PDB
// Type location src: inferred.
struct STANDDATA
{
    const hkCollidable* pStandObject;  // Name src: OR PDB
    float fStandHeight;  // Name src: OR PDB
};

// Type location src: OR PDB.
class bhkAvoidBox : public bhkAabbPhantom
{
	friend class bhkCharacterController;
	friend class PathHigh;
protected:
    // GLOBAL PC1.2.1 0x00B2E4DC XB1.2.1 ? PC1.2 0x00B242F4 PC1.1 0x00AE4E58 PC1.0 0x00ACF848 XB1.0 ?. Name src: OR PDB
    static float fDirAngles[9];
public:
    // GLOBAL PC1.2.1 0x00BA7A04 XB1.2.1 0x82AEBF00 PC1.2 0x00B9C404 PC1.1 0x00B62118 PC1.0 0x00B48498 XB1.0 ?. Name src: OR PDB
    static bool bNoAvoidance;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAvoidBox* operator*() { return this ? (hkAvoidBox*)phkObject : 0; }
    // Size of the construction info read by LoadCInfo.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00532D70 XB1.2.1 ? PC1.2 F0x005329D0 PC1.1 F0x006821A0 PC1.0 F0x00799030 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x40; }
    // Created 16-byte aligned: the pad length sits in the byte before the object.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088D550 XB1.2.1 ? PC1.2 0x006E5980 PC1.1 0x00704BB0 PC1.0 0x00704E00 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E2C0 XB1.2.1 0x827967E8 PC1.2 0x006E66C0 PC1.1 0x00705820 PC1.0 0x00705AB0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Adds the phantom to a world unless it is disabled (flag at +0x68).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D5A0 XB1.2.1 0x82795A28 PC1.2 0x006E59D0 PC1.1 0x00704C00 PC1.0 0x00704E50 XB1.0 ?.
    virtual bool Add(class bhkWorld* apWorld);
    // Creates the Havok avoid box from the cinfo and applies it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E6F0 XB1.2.1 0x82796BE8 PC1.2 0x006E6AF0 PC1.1 0x00705BF0 PC1.0 0x00705E80 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    virtual ~bhkAvoidBox();
    // FUNCTION PC1.2.1 0x00890A70 XB1.2.1 0x827993C8 PC1.2 0x006E8E60 PC1.1 0x00719710 PC1.0 0x0071AA50 XB1.0 ?.
    bhkAvoidBox(hkSerializableCinfo* apInfo);
protected:
    // Sets the disabled flag and adds or removes the Havok phantom activity.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D560 XB1.2.1 0x827959A0 PC1.2 0x006E5990 PC1.1 0x00704BC0 PC1.0 0x00704E10 XB1.0 ?.
    void SetDisabled(bool abTF);
public:
    // Rotates the box to the movement direction and moves its phantom; recomputes the areas when needed.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D900 XB1.2.1 0x82795E78 PC1.2 0x006E5D00 PC1.1 0x00704EE0 PC1.0 0x00705130 XB1.0 ?.
    void SetTransform(const hkVector4& arPosRot, UInt32 aiDirection);
    // Heading offset of a movement direction flag set. Name src: OR PDB
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float CalcDir(UInt32 aiDirection);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCheckDistance(float afDistance) { fCheckDistance = afDistance; }
    // Name src: OR PDB
    // Running doubles the box offset; walking halves it again.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRunning(bool abTF);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetMinimal(bool abVal);

protected:
    hkVector4 Min;                  // 20. Name src: OR PDB
    hkVector4 Max;                  // 30. Name src: OR PDB
    hkVector4 Offset;                  // 40. Name src: OR PDB
    hkVector4 LastCheckedTrans;                  // 50. Name src: OR PDB
    float fCheckDistance;                     // 60. Name src: OR PDB
    float fLastAngle;                     // 64. Name src: OR PDB
    bool bDisabled;                   // 68. Name src: OR PDB
    bool bRunning;                      // 69. Name src: OR PDB

public:
    // Allocated with the alignment pad byte stored in front of the object.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
#else
        g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
#endif
    }
};

// Type location src: OR PDB.
// CLASS hkAvoidBox. Name src: EXE
class hkAvoidBox : public hkAabbPhantom
{
	friend class bhkAvoidBox;

protected:
    // GLOBAL PC1.2.1 0x00B2E500 XB1.2.1 ? PC1.2 0x00B24318 PC1.1 0x00AE4E80 PC1.0 0x00ACF870 XB1.0 ?. Name src: OR PDB
    static UInt8 cSubBoxAreas[8][3][3];
    // GLOBAL PC1.2.1 0x00B2E548 XB1.2.1 ? PC1.2 0x00B24360 PC1.1 0x00AE4EC8 PC1.0 0x00ACF8B8 XB1.0 ?. Name src: OR PDB
    static float fAabbAreaCLR[3];
    // GLOBAL PC1.2.1 0x00B2E554 XB1.2.1 ? PC1.2 0x00B2436C PC1.1 0x00AE4ED4 PC1.0 0x00ACF8C4 XB1.0 ?. Name src: OR PDB
    static UInt8 cStandAreaToBoxPos[9][2];
public:
    typedef bool (__cdecl* CollidableCallback)(hkAvoidBox* apBox, class hkCollidable* apCollidable, HKAVOID_CALLBACK aeType);
protected:
    // GLOBAL PC1.2.1 0x00BA7A08 XB1.2.1 0x82AEBF04 PC1.2 0x00B9C408 PC1.1 0x00B6211C PC1.0 0x00B4849C XB1.0 ?. Name src: OR PDB
    static CollidableCallback pfnCollidableCallback;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E560 XB1.2.1 0x82796A40 PC1.2 0x006E6960 PC1.1 0x00705A80 PC1.0 0x00705D10 XB1.0 ?.
    hkAvoidBox(const hkAabbPhantomCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0092A380 XB1.2.1 ? PC1.2 F0x00725C70 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkPhantomType getType() const;
    // Skips layer 20 bodies when bIgnoreChars is set, adds an empty cell mask; the callback can veto it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E0F0 XB1.2.1 0x82796150 PC1.2 0x006E64F0 PC1.1 0x00705660 PC1.0 0x007058F0 XB1.0 ?.
    virtual void addOverlappingCollidable(hkCollidable* apCollidable);
    // Also drops the collidable's cell mask; the removal callback can veto it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088DB30 XB1.2.1 0x827962B0 PC1.2 0x006E5F30 PC1.1 0x00705100 PC1.0 0x00705350 XB1.0 ?.
    virtual void removeOverlappingCollidable(hkCollidable* apCollidable);

    // Builds the keyframed box body that covers the phantom bounds.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E310 XB1.2.1 0x82796860 PC1.2 0x006E6710 PC1.1 0x00705870 PC1.0 0x00705B00 XB1.0 ?.
    void RecreateBox();
    // Picks the point of a 3x3x3 cell grid inside the box for the current direction index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D5E0 XB1.2.1 0x82795AF0 PC1.2 0x006E5A10 PC1.1 0x00704C50 PC1.0 0x00704EA0 XB1.0 ?.
    hkVector4 GetSubBoxPos(UInt32 aiX, UInt32 aiY, UInt32 aiZ);
    // Bottom-layer cell point used for the ground picks.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkVector4 GetSubBoxPickPos(UInt32 aiCLR, UInt32 aiNCF);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCollidable* GetCollidable(int aiIndex) { return m_overlappingCollidables[aiIndex]; }
    // Converts a heading angle in radians into one of eight direction indices.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D6C0 XB1.2.1 0x82795870 PC1.2 0x006E5AF0 PC1.1 0x00704D10 PC1.0 0x00704F60 XB1.0 ?.
    void SetOctant(float afAngle);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088DBE0 XB1.2.1 0x827963C8 PC1.2 0x006E5FE0 PC1.1 0x007051A0 PC1.0 0x007053F0 XB1.0 ?.
    virtual void RecalcAreas();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088E1D0 XB1.2.1 0x82796418 PC1.2 0x006E65D0 PC1.1 0x00705740 PC1.0 0x007059D0 XB1.0 ?.
    virtual UInt32 CalcAreas(int aiIndex);
    // Casts a 3x3 grid of rays down through the box and stores the ground hit per cell.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088DC10 XB1.2.1 0x827964F8 PC1.2 0x006E6010 PC1.1 0x007051D0 PC1.0 0x00705420 XB1.0 ?.
    virtual void CheckGround();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088DF30 XB1.2.1 ? PC1.2 0x006E6330 PC1.1 0x007054C0 PC1.0 0x00705710 XB1.0 ?.
    virtual void ClearAvoidData();
protected:
    // Tests one grid cell of the box against an overlapping collidable.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088DFD0 XB1.2.1 0x82795BF0 PC1.2 0x006E63D0 PC1.1 0x00705560 PC1.0 0x007057B0 XB1.0 ?.
    bool CheckBox(hkCollidable* apCol, hkAabb& arSource, UInt32 aiCLR, UInt32 aiTCB, UInt32 aiNCF);

protected:
    hkArray<UInt32> AreasA;           // A0 per overlapping collidable: 27-bit cell mask. Name src: OR PDB
    UInt32 iOctant;                   // AC. Name src: OR PDB
    NiPointer<bhkRigidBody> spBoxCol;   // B0 keyframed box body. Name src: OR PDB
    STANDDATA GroundInfo[9];            // B4. Name src: OR PDB
    bool bIgnoreChars;                  // FC. Name src: OR PDB
    bool bMinimal;                      // FD. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QMinimal() { return bMinimal; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QIgnoreChars() { return bIgnoreChars; }
public:
	unsigned int QOctant();
public:
public:
public:
    // Number of overlapping collidables with an area mask.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int QNumCollidables() { return AreasA.getSize(); }
public:
	void SetIgnoreChars(bool);
public:
	void SetMinimal(bool);
};

#endif
