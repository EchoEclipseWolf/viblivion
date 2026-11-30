// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorldM.h).
#ifndef BSHAVOK_BHKWORLDM_H
#define BSHAVOK_BHKWORLDM_H

#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS bhkWorldM. Name src: EXE
class bhkWorldM : public bhkWorld
{
	friend class TESObjectCELL;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008A7B90 XB1.2.1 0x827B3730 PC1.2 0x006FFF20 PC1.1 0x00749EB0 PC1.0 0x00749F50 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7B20 XB1.2.1 0x827B3740 PC1.2 0x006FFEB0 PC1.1 0x00749E40 PC1.0 0x00749EE0 XB1.0 ?.
    explicit bhkWorldM(bhkWorldCinfo* apInfo);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00749EC0 PC1.0 0x00749F60 XB1.0 ?.
    virtual ~bhkWorldM();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7E30 XB1.2.1 0x827B3AA0 PC1.2 0x007001C0 PC1.1 0x0074A0C0 PC1.0 0x0074A160 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

protected:
    hkVector4 WorldTotalSize;        // 80. Name src: OR PDB
    hkVector4 BorderSize;            // 90. Name src: OR PDB
    hkVector4 BroadPhaseSize;        // A0 Name src: OR PDB

public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008A7BA0 XB1.2.1 ? PC1.2 0x006FFF30 PC1.1 0x00749ED0 PC1.0 0x00749F70 XB1.0 ?.
    void ClampToWorld(hkVector4& arPos) const;

protected:
    // Clamps a position to the world and re-centres on it when it left the border.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A7D50 XB1.2.1 0x827B3928 PC1.2 0x007000E0 PC1.1 0x0074A010 PC1.0 0x0074A0B0 XB1.0 ?.
    bool CalcNewCenter(const hkVector4& arCenter);
public:
    // Clamps a game-unit position (scaled into Havok units) to the world.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004CA2F0 XB1.2.1 ? PC1.2 0x004CA320 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 inline it into TESObjectCELL::MoveExteriorWorld; 1.2 keeps it out of line.
    bool CheckForMove(NiPoint3& arPos)
    {
        hkVector4 newPos;
        newPos(0) = NI2HK(arPos.x);
        newPos(1) = NI2HK(arPos.y);
        newPos(2) = NI2HK(arPos.z);
        return CalcNewCenter(newPos);
    }
#else
    bool CheckForMove(NiPoint3& apPos);
#endif

    // Allocated with the alignment pad byte stored in front of the object.
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }
};


#endif
