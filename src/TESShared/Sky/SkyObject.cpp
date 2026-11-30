// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/SkyObject.cpp).
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/Sky/SkyObject.h"

// FUNCTION PC1.2.1 0x00543E00 XB1.2.1 0x82298BB8 PC1.2 0x00543E70 PC1.1 0x00538390 PC1.0 0x00538A20 XB1.0 ?.

// FUNCTION PC1.2.1 0x00543C10 XB1.2.1 0x82298B58 PC1.2 0x00543C80 PC1.1 0x005381D0 PC1.0 0x00538860 XB1.0 ?.
SkyObject::SkyObject() : spRoot(0)
{
    spRoot = 0;
}

// FUNCTION PC1.2.1 0x00543C90 XB1.2.1 0x82298C18 PC1.2 0x00543D00 PC1.1 0x00538240 PC1.0 0x005388D0 XB1.0 ?.
SkyObject::~SkyObject()
{
    spRoot = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00543D30 XB1.2.1 0x82298C78 PC1.2 0x00543DA0 PC1.1 0x005382D0 PC1.0 0x00538960 XB1.0 ?.
void SkyObject::Initialize(NiNode* apSkyRoot)
{
    spRoot = new NiNode(0);
    spRoot->SetSelectiveUpdate(true);
    spRoot->SetDisplayObject(true);
    apSkyRoot->AttachChild(spRoot, true);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void SkyObject::Update(Sky* apSky, float afSecondsPassed)
{
}
