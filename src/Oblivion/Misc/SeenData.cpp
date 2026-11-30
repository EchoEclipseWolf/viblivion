// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/SeenData.cpp).
#include "BSShared/BSUtilities.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <intrin.h>
#include "Oblivion/Misc/SeenData.h"
#include <string.h>
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESSaveLoadGame.h"

// GLOBAL PC1.2.1 0x00B03174 XB1.2.1 ? PC1.2 0x00B03174 PC1.1 0x00AC4DB4 PC1.0 0x00AAF7C0 XB1.0 ?. Name src: OR PDB
float SeenData::fPosSize = 256.0f;

// GLOBAL PC1.2.1 0x00B03178 XB1.2.1 ? PC1.2 0x00B03178 PC1.1 0x00AC4DB8 PC1.0 0x00AAF7C4 XB1.0 ?. Name src: OR PDB
UInt32 SeenData::iTotalBitCount = 256;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool SeenData::SetSeenBit(UInt32 aiPos, bool abVal)
{
    UInt32 uiWord = aiPos / 32;
    if (abVal)
        pSeenBits[uiWord] |= 1 << (aiPos - uiWord * 32);
    else
        pSeenBits[uiWord] &= ~(1 << (aiPos - uiWord * 32));
    return true;
}


// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009D9D00 XB1.2.1 ? PC1.2 0x009D9A20 PC1.1 0x0099A630 PC1.0 0x009996F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17420 XB1.2.1 ? PC1.2 0x00A17140 PC1.1 0x009EF680 PC1.0 0x009DE030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0317C XB1.2.1 ? PC1.2 0x00B0317C PC1.1 0x00AEAF78 PC1.0 0x00AD561C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iNumBitsForFullySeen("iNumBitsForFullySeen:General", 248);

// FUNCTION PC1.2.1 0x00411EC0 XB1.2.1 ? PC1.2 0x00411E90 PC1.1 0x00411810 PC1.0 0x00411970 XB1.0 ?.
SeenData::SeenData()
{
    memset(pSeenBits, 0, sizeof(pSeenBits));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00412220 XB1.2.1 ? PC1.2 0x004121F0 PC1.1 0x00411F60 PC1.0 0x004120C0 XB1.0 ?.
bool SeenData::IsSeenBitTrue(UInt32 aiX, UInt32 aiY)
{
    UInt32 iwhichbit = aiY * 16 + aiX;
    UInt32 word = iwhichbit / 32;
    return (pSeenBits[word] & (1 << (iwhichbit - word * 32))) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool SeenData::IsSeenBitTrue(UInt32 aiX)
{
    UInt32 iwhichbit = aiX >> 5;
    return (pSeenBits[iwhichbit] & (1 << (aiX - (iwhichbit << 5)))) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00411F00 XB1.2.1 ? PC1.2 0x00411ED0 PC1.1 0x004119D0 PC1.0 0x00411B30 XB1.0 ?.
float SeenData::GetSeenPosSize()
{
    return SeenData::fPosSize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00411F10 XB1.2.1 ? PC1.2 0x00411EE0 PC1.1 0x00411C50 PC1.0 0x00411DB0 XB1.0 ?.
UInt16 SeenData::GetSaveSize(bool abRecursing)
{
    return sizeof(pSeenBits);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00411F20 XB1.2.1 0x8211ECB8 PC1.2 0x00411EF0 PC1.1 0x00411C60 PC1.0 0x00411DC0 XB1.0 ?.
void SeenData::SaveGame(bool abRecursing)
{
    pSaveLoadGame->SaveGameData(&pSeenBits, sizeof(pSeenBits));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00411F40 XB1.2.1 0x8211ECD0 PC1.2 0x00411F10 PC1.1 0x00411C80 PC1.0 0x00411DE0 XB1.0 ?.
void SeenData::LoadGame(UInt16 acCount)
{
    pSaveLoadGame->LoadGameData(pSeenBits, sizeof(pSeenBits));
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00411F60 XB1.2.1 ? PC1.2 0x00411F30 PC1.1 0x00411CA0 PC1.0 0x00411E00 XB1.0 ?.
IntSeenData::IntSeenData(char acSectionX, char acSectionY)
    : cSectionX(acSectionX), cSectionY(acSectionY), pNextSection(0)
{
}

// FUNCTION PC1.2.1 0x00412200 XB1.2.1 0x8211E780 PC1.2 0x004121D0 PC1.1 0x00411F40 PC1.0 0x004120A0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00411FA0 XB1.2.1 ? PC1.2 0x00411F70 PC1.1 0x00411CE0 PC1.0 0x00411E40 XB1.0 ?.
IntSeenData::~IntSeenData()
{
    if (pNextSection)
        delete this->pNextSection;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412000 XB1.2.1 0x8211EE58 PC1.2 0x00411FD0 PC1.1 0x00411DB0 PC1.0 0x00411F10 XB1.0 ?.
UInt16 IntSeenData::GetSaveSize(bool abRecursing)
{
    UInt16 isize = 0x20;
    if (!abRecursing)
        isize = 0x22;
    isize += 2;
    if (pNextSection)
        isize += this->pNextSection->GetSaveSize(1);
    return isize;
}

// FUNCTION PC1.2.1 0x00412620 XB1.2.1 0x8211ED18 PC1.2 0x004125F0 PC1.1 0x00412080 PC1.0 0x004121E0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00412500 XB1.2.1 0x8211EB70 PC1.2 0x004124D0 PC1.1 0x00411B20 PC1.0 0x00411C80 XB1.0 ?.
void SeenData::DrawSeenData(NiNode* apDrawNode, const NiPoint3& aSeenStart, bool abDrawSeen)
{
    if (!apDrawNode)
        return;
    NiColorA drawcolor(1.0f, 0.0f, 0.0f, 0.0f);
    float fhalfsize = (float)(SeenData::fPosSize * 0.5f);
    for (UInt32 i = 0; i < SeenData::iTotalBitCount; i++)
    {
        UInt32 word = i / 32;
        if (!(pSeenBits[word] & (1 << (i - word * 32))))
            continue;
        NiPoint3 pos;
        SeenData::GetPosOffset(i, pos);
        pos.x = aSeenStart.x + pos.x;
        pos.y = aSeenStart.y + pos.y;
        pos.z = aSeenStart.z + pos.z;
        NiAVObject* prect = MakeRectangle(SeenData::fPosSize, &drawcolor);
        apDrawNode->AttachChild(prect, false);
        NiPoint3 seencoord;
        seencoord.x = pos.x + fhalfsize;
        seencoord.y = pos.y + fhalfsize;
        seencoord.z = pos.z;
        prect->SetTranslate(seencoord);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412640 XB1.2.1 0x8211EDA8 PC1.2 0x00412610 PC1.1 0x00411D30 PC1.0 0x00411E90 XB1.0 ?.
void IntSeenData::DrawSeenData(NiNode* apDrawNode, const NiPoint3& aSeenStart, bool abDrawSeen)
{
    NiPoint3 sectionstart;
    sectionstart.x = (float)(((SInt8)cSectionX << 12) + 0x800);
    sectionstart.y = (float)(((SInt8)cSectionY << 12) + 0x800);
    sectionstart.z = aSeenStart.z;
    SeenData::DrawSeenData(apDrawNode, sectionstart, abDrawSeen);
    if (pNextSection)
        this->pNextSection->DrawSeenData(apDrawNode, aSeenStart, abDrawSeen);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00412040 XB1.2.1 0x8211EEE8 PC1.2 0x00412010 PC1.1 0x00411DE0 PC1.0 0x00411F40 XB1.0 ?.
void IntSeenData::SaveGame(bool abRecursing)
{
    pSaveLoadGame->SaveGameData(&pSeenBits, sizeof(pSeenBits));
    if (!abRecursing)
    {
        UInt16 icount = 1;
        IntSeenData* pseen = this;
        while (pseen->pNextSection)
        {
            pseen = pseen->pNextSection;
            icount++;
        }
        pSaveLoadGame->SaveGameData(&icount, 2);
    }
    pSaveLoadGame->SaveGameData(&cSectionX, 1);
    pSaveLoadGame->SaveGameData(&cSectionY, 1);
    if (this->pNextSection)
        pNextSection->SaveGame(1);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004120D0 XB1.2.1 0x8211EFB0 PC1.2 0x004120A0 PC1.1 0x00411E70 PC1.0 0x00411FD0 XB1.0 ?.
void IntSeenData::LoadGame(UInt16 aiCount)
{
    pSaveLoadGame->LoadGameData(pSeenBits, sizeof(pSeenBits));
    if ((UInt16)aiCount == 0xFFFF)
        pSaveLoadGame->LoadGameData(&aiCount, 2);
    pSaveLoadGame->LoadGameData(&cSectionX, 1);
    pSaveLoadGame->LoadGameData(&cSectionY, 1);
    aiCount += 0xFFFF;
    if ((UInt16)aiCount > 0)
    {
        pNextSection = new IntSeenData(0, 0);
        this->pNextSection->LoadGame(aiCount);
    }
}

// Seen square counts.
// GLOBAL PC1.2.1 0x00B0317C XB1.2.1 ? PC1.2 0x00B0317C PC1.1 0x00AEAF78 PC1.0 0x00AD561C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iNumBitsForFullySeen;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004126C0 XB1.2.1 0x8211E7D8 PC1.2 0x00412690 PC1.1 0x00411F90 PC1.0 0x004120F0 XB1.0 ?.
bool SeenData::UpdateSeenData(const NiPoint3& aCoord, const NiPoint3& aSeenStart)
{
    SInt32 inumSeenBits = 0;
    for (UInt32 i = 0; i < SeenData::iTotalBitCount; i++)
    {
        if (!IsSeenBitTrue(i))
        {
            NiPoint3 seencoord;
            SeenData::GetPosOffset(i, seencoord);
            seencoord.x = aSeenStart.x + seencoord.x;
            seencoord.y = aSeenStart.y + seencoord.y;
            seencoord.z = aSeenStart.z + seencoord.z;
            NiPoint3 diff;
            diff = seencoord - aCoord;
            float fDistance = diff.Length();
            if (fDistance < TESObjectCELL::fSeenDataUpdateRadius.uValue.f)
            {
                SetSeenBit(i, true);
                inumSeenBits++;
            }
        }
        else
            inumSeenBits++;
    }
    return inumSeenBits >= iNumBitsForFullySeen.uValue.i;
}


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00412250 XB1.2.1 0x8211E900 PC1.2 0x00412220 PC1.1 0x00411850 PC1.0 0x004119B0 XB1.0 ?.
void SeenData::GetPosOffset(UInt32 aiPos, NiPoint3& aOutCoord)
{
    NiPoint3 kPos;
    if (aiPos < SeenData::iTotalBitCount)
    {
        float fX = (float)(aiPos & 0xF) * SeenData::fPosSize;
        float fY = (float)(aiPos >> 4);
        kPos.x = fX;
        kPos.y = fY * SeenData::fPosSize;
        kPos.z = 0.0f;
        aOutCoord = kPos;
    }
    else
    {
        kPos.x = 3.402823466e+38F;
        kPos.y = 3.402823466e+38F;
        kPos.z = 3.402823466e+38F;
        aOutCoord = kPos;
    }
}

// Snaps a point to the fog of war square grid of its cell.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004122F0 XB1.2.1 ? PC1.2 0x004122C0 PC1.1 0x00411900 PC1.0 0x00411A60 XB1.0 ?.
void SeenData::ShiftCoordToSeenPos(NiPoint3& aCoord)
{
    SInt32 iCellX = FastFloatToInt(aCoord.x) >> 12;
    SInt32 iCellY = FastFloatToInt(aCoord.y) >> 12;
    SInt32 iseenx = (SInt32)((float)FastFloatToInt(aCoord.x - (float)(iCellX * 4096)) / SeenData::fPosSize);
    SInt32 iseeny = (SInt32)((float)FastFloatToInt(aCoord.y - (float)(iCellY * 4096)) / SeenData::fPosSize);
    aCoord.x = SeenData::fPosSize * iseenx + (float)(iCellX * 4096);
    aCoord.y = iseeny * SeenData::fPosSize + (float)(iCellY * 4096);
    aCoord.z = 0.0f;
}

// Fog of war square of a point inside its cell; exterior cells are centred on the grid.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004123C0 XB1.2.1 ? PC1.2 0x00412390 PC1.1 0x004119E0 PC1.0 0x00411B40 XB1.0 ?.
void SeenData::GetPosForCoord(const NiPoint3& aCoord, bool abInterior, SInt32& aiOutX, SInt32& aiOutY)
{
    if (abInterior)
    {
        SInt32 iCellX = (FastFloatToInt(aCoord.x) - 0x800) & 0xFFFFF000;
        SInt32 iCellY = (FastFloatToInt(aCoord.y) - 0x800) & 0xFFFFF000;
        aiOutX = FastFloatToInt(aCoord.x) - iCellX - 0x800;
        aiOutX /= FloatToInt(SeenData::fPosSize);
        aiOutY = FastFloatToInt(aCoord.y) - iCellY - 0x800;
        aiOutY /= FloatToInt(SeenData::fPosSize);
    }
    else
    {
        SInt32 iCellX = FastFloatToInt(aCoord.x) & 0xFFFFF000;
        SInt32 iCellY = FastFloatToInt(aCoord.y) & 0xFFFFF000;
        aiOutX = FastFloatToInt(aCoord.x) - iCellX;
        aiOutX /= FloatToInt(SeenData::fPosSize);
        aiOutY = FastFloatToInt(aCoord.y) - iCellY;
        aiOutY /= FloatToInt(SeenData::fPosSize);
    }
}
