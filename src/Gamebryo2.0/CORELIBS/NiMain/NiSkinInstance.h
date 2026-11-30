// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h).
#ifndef GAMEBRYO_NISKININSTANCE_H
#define GAMEBRYO_NISKININSTANCE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include <stddef.h>

class NiSkinPartition;

class NiGeometryData;

class NiPoint3;

class NiCloningProcess;

class NiStream;

class NiBound;

class NiSkinData;

class NiAVObject;

// Type location src: OR PDB.
// CLASS NiSkinInstance. Name src: EXE
class NiSkinInstance : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BD10 XB1.2.1 ? PC1.2 0x008F7710 PC1.1 0x00767BF0 PC1.0 0x00767EE0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0056CDB0 XB1.2.1 0x822CA3B8 PC1.2 0x0056CCD0 PC1.1 0x005603E0 PC1.0 0x005609D0 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinInstance();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x822CA2C8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinInstance(NiSkinData* pkSkinData, NiAVObject* pkRootParent, NiAVObject** ppkBones)
        : m_spSkinData(pkSkinData), m_spSkinPartition(0), m_pkRootParent(pkRootParent),
          m_ppkBones(ppkBones), m_uiFrameID(0xFFFFFFFF), m_uiNumMatrices(0),
          m_pvBoneMatrices(0), m_uiNumRegisters(0),
          m_pvSkinToWorldWorldToSkinMatrix(0)
    {
    }
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AE60 XB1.2.1 0x82621608 PC1.2 0x008F6860 PC1.1 0x00766DA0 PC1.0 0x00767090 XB1.0 ?.
    virtual ~NiSkinInstance();

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BFA0 XB1.2.1 0x82624068 PC1.2 0x008F79A0 PC1.1 0x00767E80 PC1.0 0x00768170 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BAA0 XB1.2.1 0x82623AC0 PC1.2 0x008F74A0 PC1.1 0x00767980 PC1.0 0x00767C70 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BDB0 XB1.2.1 0x82623B20 PC1.2 0x008F77B0 PC1.1 0x00767C80 PC1.0 0x00767F70 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BED0 XB1.2.1 0x82623BE8 PC1.2 0x008F78D0 PC1.1 0x00767DC0 PC1.0 0x007680B0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072C0D0 XB1.2.1 0x82623F88 PC1.2 0x008F7AD0 PC1.1 0x00767FA0 PC1.0 0x00768290 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BF40 XB1.2.1 0x82623CB8 PC1.2 0x008F7940 PC1.1 0x00767E20 PC1.0 0x00768110 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args & locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (restructured).
    // FUNCTION PC1.2.1 0x0072C160 XB1.2.1 0x82624198 PC1.2 0x008F7B60 PC1.1 0x00768030 PC1.0 0x00768320 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BE70 XB1.2.1 0x82623F20 PC1.2 0x008F7870 PC1.1 0x00767D60 PC1.0 0x00768050 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinData* GetSkinData() const { return m_spSkinData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetRootParent() const { return m_pkRootParent; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* const* GetBones() const { return m_ppkBones; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFrameID() const { return m_uiFrameID; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrameID(UInt32 frameID) { m_uiFrameID = frameID; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBoneMatrixBuffer(void* matrices, UInt32 count, UInt32 registers)
    {
        m_uiNumMatrices = count;
        m_uiNumRegisters = registers;
        m_pvBoneMatrices = matrices;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinPartition* GetSkinPartition() const { return m_spSkinPartition; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumBoneMatrices() const { return m_uiNumMatrices; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetBoneMatrixRegisters() const { return m_uiNumRegisters; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetBoneMatrices() const { return m_pvBoneMatrices; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBoneMatrices(void* matrices, UInt32 count)
    {
        m_uiNumMatrices = count;
        m_uiNumRegisters = 4;
        m_pvBoneMatrices = matrices;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetSkinToWorldWorldToSkinMatrix() const
    { return m_pvSkinToWorldWorldToSkinMatrix; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSkinToWorldWorldToSkinMatrix(void* matrix)
    { m_pvSkinToWorldWorldToSkinMatrix = matrix; }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pBone=m_ppkBones[i];).
    // FUNCTION PC1.2.1 0x0072BB30 XB1.2.1 0x82623DE0 PC1.2 0x008F7530 PC1.1 0x00767A20 PC1.0 0x00767D10 XB1.0 ?.
    void UpdateModelBound(NiBound& kBound);
    // Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0056CD20 XB1.2.1 ? PC1.2 0x0056CC40 PC1.1 0x005601A0 PC1.0 0x00560790 XB1.0 ?.
    void Deform(const NiGeometryData* pkModelData, NiPoint3* pkDstVertex,
        NiPoint3* pkDstNormal, NiPoint3* pkDstBinormal, NiPoint3* pkDstTangent,
        UInt32 uiStride) const;
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072AF20 XB1.2.1 0x826216F8 PC1.2 0x008F6920 PC1.1 0x00766E50 PC1.0 0x00767140 XB1.0 ?.
    void Deform(const NiPoint3* pkSrcVertex, const NiPoint3* pkSrcNormal,
        UInt32 uiVertices, NiPoint3* pkDstVertex, NiPoint3* pkDstNormal,
        NiPoint3* pkDstBinormal, NiPoint3* pkDstTangent, UInt32 uiStride) const;
    // Software deform over geometry data stream iterators; empty in this build.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0072AE50 XB1.2.1 ? PC1.2 0x008F6850 PC1.1 0x00766D90 PC1.0 0x00767080 XB1.0 ?.
    void DeformWithIterators(void* apVertices, void* apWeights, void* apBoneIndices, void* apNormals, UInt32 auiVertices,
        NiPoint3* apDstVertex, NiPoint3* apDstNormal, UInt32 auiStride);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BC00 XB1.2.1 0x82623D78 PC1.2 0x008F7600 PC1.1 0x00767AF0 PC1.0 0x00767DE0 XB1.0 ?.
    void CopyMembers(NiSkinInstance* dest, NiCloningProcess& cloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0072BCA0 XB1.2.1 0x82623A30 PC1.2 0x008F76A0 PC1.1 0x00767B80 PC1.0 0x00767E70 XB1.0 ?.
    bool NeedClone(NiCloningProcess& cloning) const;

    NiPointer<NiSkinData> m_spSkinData;             // 08. Name src: Gamebryo 1.2.2.6
    NiPointer<NiSkinPartition> m_spSkinPartition;   // 0C. Name src: Gamebryo 1.2.2.6
    NiAVObject* m_pkRootParent;           // 10. Name src: Gamebryo 1.2.2.6
    NiAVObject** m_ppkBones;              // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFrameID;                   // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumMatrices;               // 1C. Name src: Gamebryo 1.2.2.6
    void* m_pvBoneMatrices;               // 20. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumRegisters;              // 24. Name src: Gamebryo 1.2.2.6
    void* m_pvSkinToWorldWorldToSkinMatrix; // 28. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetWorldToSkinTransform(NiTransform& kWorldToSkin) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ConcatWorldToSkinTransform(const NiTransform& kSourceMat, 
            NiTransform& kDestMat) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetBoneWorldTransform(unsigned int uiBone, 
            NiTransform& kBoneWorld) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ConcatBoneWorldTransform(unsigned int uiBone, 
            const NiTransform& kSourceMat, NiTransform& kDestMat) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetSkinToBoneTransform(unsigned int uiBone, 
            NiTransform& kSkinToBone) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ConcatSkinToBoneTransform(unsigned int uiBone, 
            const NiTransform& kSourceMat, NiTransform& kDestMat) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSkinData(NiSkinData* pkSkinData);
    // Shares its code with NiObjectNET::SetControllers (NiPointer store at +0x0C).
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00478300 XB1.2.1 ? PC1.2 F0x008CB730 PC1.1 F0x0055EE90 PC1.0 F0x00470FB0 XB1.0 ?.
    void SetSkinPartition(NiSkinPartition* pkSkinPartition) { m_spSkinPartition = pkSkinPartition; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRootParent(NiAVObject* pkRootParent);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBone(unsigned int uiIndex, NiAVObject* pkBone);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::GetWorldToSkinTransform(
    NiTransform& kWorldToSkin) const
{
    NiTransform kWorldToRootParent;

    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kWorldToSkin = m_spSkinData->GetRootParentToSkin() * kWorldToRootParent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::ConcatWorldToSkinTransform(
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    NiTransform kWorldToRootParent;
    NiTransform kTemp;

    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kTemp = kSourceMat * m_spSkinData->GetRootParentToSkin();
    kDestMat = kTemp * kWorldToRootParent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::GetBoneWorldTransform(unsigned int uiBone, 
    NiTransform& kBoneWorld) const
{
    kBoneWorld = m_ppkBones[uiBone]->GetWorldTransform();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::ConcatBoneWorldTransform(unsigned int uiBone, 
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    kDestMat = kSourceMat * m_ppkBones[uiBone]->GetWorldTransform();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::GetSkinToBoneTransform(unsigned int uiBone, 
    NiTransform& kSkinToBone) const
{
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    kSkinToBone = pkBoneData[uiBone].m_kSkinToBone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::ConcatSkinToBoneTransform(unsigned int uiBone, 
    const NiTransform& kSourceMat, NiTransform& kDestMat) const
{
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    kDestMat = kSourceMat * pkBoneData[uiBone].m_kSkinToBone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::SetSkinData(NiSkinData* pkSkinData)
{
    m_spSkinData = pkSkinData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::SetRootParent(NiAVObject* pkRootParent)
{
    m_pkRootParent = pkRootParent;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSkinInstance::SetBone(unsigned int i, NiAVObject* pkBone)
{
    m_ppkBones[i] = pkBone;
}

#endif
