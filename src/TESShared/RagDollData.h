// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/RagDollData.h).
#ifndef TESSHARED_RAGDOLLDATA_H
#define TESSHARED_RAGDOLLDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

class TESObjectREFR;
class NiNode;
class TESFile;

// Saved transform of one ragdoll bone.
// Type location src: FNV PDB.
// CLASS RagDollBone. Name src: OR PDB
struct RagDollBone
{
    char iBoneID;       // 00. Name src: OR PDB
    UInt8 pad01[3];     // 01. Name src: inferred
    NiPoint3 BonePos;   // 04. Name src: OR PDB
    NiPoint3 BoneRot;   // 10. Name src: OR PDB
};

// Saved ragdoll pose of a dead actor, held by ExtraRagDollData.
// Type location src: OR PDB.
// CLASS RagDollData. Name src: OR PDB
class RagDollData
{
public:
    // FUNCTION PC1.2.1 0x00497210 XB1.2.1 ? PC1.2 0x004970D0 PC1.1 0x0048FA10 PC1.0 0x0048FD70 XB1.0 ?.
    RagDollData();
    // Writes the XRGD subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00497240 XB1.2.1 ? PC1.2 0x00497100 PC1.1 0x0048FA40 PC1.0 0x0048FDA0 XB1.0 ?.
    void Save();
    // Reads the data from the save game.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004973D0 XB1.2.1 ? PC1.2 0x00497290 PC1.1 0x0048FB40 PC1.0 0x0048FEA0 XB1.0 ?.
    void LoadGame();
    // FUNCTION PC1.2.1 0x00497220 XB1.2.1 ? PC1.2 0x004970E0 PC1.1 0x0048FA20 PC1.0 0x0048FD80 XB1.0 ?.
    ~RagDollData();
    // Reads the XRGD subrecord.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497470 XB1.2.1 0x821C56A8 PC1.2 0x00497330 PC1.1 0x0048FBD0 PC1.0 0x0048FF30 XB1.0 ?.
    bool Load(TESFile* file);

    // Whether the pose differs from another one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497270 XB1.2.1 ? PC1.2 0x00497130 PC1.1 0x0048FB00 PC1.0 0x0048FE60 XB1.0 ?.
    bool Compare(RagDollData* other);
    // Copies the bones of another pose.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497370 XB1.2.1 ? PC1.2 0x00497230 PC1.1 0x0048FA60 PC1.0 0x0048FDC0 XB1.0 ?.
    void Copy(RagDollData* other);
    // Applies the pose to the reference's skeleton.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00497830 XB1.2.1 ? PC1.2 0x004976F0 PC1.1 0x0048FFE0 PC1.0 0x00490340 XB1.0 ?.
    bool UpdateReferenceFromData(TESObjectREFR* ref);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00497640 XB1.2.1 0x821C5B28 PC1.2 0x00497500 PC1.1 0x0048FE10 PC1.0 0x00490170 XB1.0 ?.
    bool UpdateNodeFromRagDollData(NiNode* apNode, UInt32& aiBoneIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00497500 XB1.2.1 0x821C5940 PC1.2 0x004973C0 PC1.1 0x0048FCC0 PC1.0 0x00490020 XB1.0 ?.
    bool UpdateRagDollDataFromNode(NiNode* apNode, UInt32& aiBoneIndex, bool abInit);
    // Rebuilds the pose from a reference's skeleton.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004978A0 XB1.2.1 0x821C5D18 PC1.2 0x00497760 PC1.1 0x00490050 PC1.0 0x004903B0 XB1.0 ?.
    void CreateRagDollBoneArray(TESObjectREFR* apRef);
public:
    // Refreshes the pose from a reference's skeleton; false if the bone set changed.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00497950 XB1.2.1 0x821C5858 PC1.2 0x00497810 PC1.1 0x00490140 PC1.0 0x004904A0 XB1.0 ?.
    bool UpdateDataFromReference(TESObjectREFR* apRef);
    // Number of nodes with a blend collision object under a node.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004977B0 XB1.2.1 0x821C5E10 PC1.2 0x00497670 PC1.1 0x0048FF70 PC1.0 0x004902D0 XB1.0 ?.
    static UInt8 CountRagDollBones(NiNode* apNode);

protected:
    UInt8 iBoneCount;        // 00. Name src: OR PDB
    RagDollBone* pBoneArray; // 04. Name src: OR PDB
};

#endif
