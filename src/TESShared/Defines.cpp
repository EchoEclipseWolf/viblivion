// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Defines.cpp).
#include "TESShared/Defines.h"
#include "TESShared/MessageHandler.h"

// Form IDs of the marker objects.
// GLOBAL PC1.2.1 0x00B067C0 XB1.2.1 ? PC1.2 0x00B067C0 PC1.1 0x00AC82F8 PC1.0 0x00AB2CF8 XB1.0 ?. Name src: OR PDB
UInt32 iFlameNodeFormID[21] = { 31, 32, 33, 34, 35, 36, 37, 38, 39, 30, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50 };

// Form IDs of the furniture markers created by GenerateDefaultObjects.
// Editor IDs of the furniture markers created by GenerateDefaultObjects.
// GLOBAL PC1.2.1 0x00B06818 XB1.2.1 ? PC1.2 0x00B06818 PC1.1 0x00AC8350 PC1.0 0x00AB2D50 XB1.0 ?. Name src: OR PDB
const char* pFlameNodeFormEdID[21] = { "FlameNode1", "FlameNode2", "FlameNode3", "FlameNode4", "FlameNode5", "FlameNode6", "FlameNode7", "FlameNode8", "FlameNode9", "FlameNode0", "FlameNode10", "FlameNode11", "FlameNode12", "FlameNode13", "FlameNode14", "FlameNode15", "FlameNode16", "FlameNode17", "FlameNode18", "FlameNode19", "FlameNode20" };

// INIT PC1.2.1 0x009DC330 XB1.2.1 ? PC1.2 0x009DC050 PC1.1 0x009A2730 PC1.0 0x0099C6D0 XB1.0 ?.
// DEST PC1.2.1 0x00A186C0 XB1.2.1 ? PC1.2 0x00A183E0 PC1.1 0x009F01B0 PC1.0 0x009DEB60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33F80 XB1.2.1 ? PC1.2 0x00B33F80 PC1.1 0x00AEEC38 PC1.0 0x00AD7F80 XB1.0 ?. Name src: inferred. Object src: init order (after BSTimer, before GlobalFunc)
MessageHandler g_kMessageHandler(true);
