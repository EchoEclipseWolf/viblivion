// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h).
#ifndef GAMEBRYO_NIMESHPSYSDATA_H
#define GAMEBRYO_NIMESHPSYSDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleInfo.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"

class NiAVObject;

class NiCloningProcess;

class NiNode;

class NiObject;

class NiStream;

// Type location src: OR PDB.
// CLASS NiMeshPSysData. Name src: EXE
class NiMeshPSysData : public NiPSysData
{
    friend NiPointer<NiAVObject> PullFromPool(NiMeshPSysData* pkMeshData, unsigned int uiGen);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFillPoolsOnLoad();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFillPoolsOnLoad(bool v);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D7F0 XB1.2.1 0x8265A3B0 PC1.2 0x00922E20 PC1.1 0x007B0C20 PC1.0 0x007B0D90 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMeshPSysData();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0075D5B0 XB1.2.1 ? PC1.2 0x00922BE0 PC1.1 0x007B0A20 PC1.0 0x007B0B90 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075DC20 XB1.2.1 0x8265A810 PC1.2 0x00923250 PC1.1 0x007B1040 PC1.0 0x007B11B0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0075DCA0 XB1.2.1 0x8265A890 PC1.2 0x009232D0 PC1.1 0x007B10C0 PC1.0 0x007B1230 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D850 XB1.2.1 0x8265A3F8 PC1.2 0x00922E80 PC1.1 0x007B0C80 PC1.0 0x007B0DF0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D8B0 XB1.2.1 0x82659FC8 PC1.2 0x00922EE0 PC1.1 0x007B0CE0 PC1.0 0x007B0E50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075DE00 XB1.2.1 0x8265AA18 PC1.2 0x00923430 PC1.1 0x007B1220 PC1.0 0x007B1390 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D8E0 XB1.2.1 0x8265A030 PC1.2 0x00922F10 PC1.1 0x007B0D10 PC1.0 0x007B0E80 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0075DF00 XB1.2.1 0x8265AB58 PC1.2 0x00923530 PC1.1 0x007B1310 PC1.0 0x007B1480 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D7D0 XB1.2.1 0x82659F78 PC1.2 0x00922E00 PC1.1 0x007B0C00 PC1.0 0x007B0D70 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0075D6C0 XB1.2.1 0x82659EA0 PC1.2 0x00922CF0 PC1.1 0x007B0B10 PC1.0 0x007B0C80 XB1.0 ?.
    virtual void SetActiveVertexCount(UInt16 usActive);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0075D9B0 XB1.2.1 0x8265A570 PC1.2 0x00922FE0 PC1.1 0x007B0DE0 PC1.0 0x007B0F50 XB1.0 ?.
    virtual void RemoveParticle(UInt16 usParticle) throw();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D660 XB1.2.1 ? PC1.2 0x00922C90 PC1.1 0x007B0AC0 PC1.0 0x007B0C30 XB1.0 ?.
    virtual void ResolveAddedParticles();
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D5C0 XB1.2.1 0x8265A120 PC1.2 0x00922BF0 PC1.1 0x007B0A30 PC1.0 0x007B0BA0 XB1.0 ?.
    virtual ~NiMeshPSysData() throw();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetMeshAt(UInt16 usIndex) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetContainerNode() const;
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82641AE0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetMeshAt(UInt16 usIndex, NiAVObject* pkMesh);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiAVObject> RemoveFromPool(UInt32 uiGeneration);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0074D830 XB1.2.1 0x826420C8 PC1.2 0x00912D10 PC1.1 0x00762CC0 PC1.0 0x00762DF0 XB1.0 ?.
    void FillPool(UInt32 uiGeneration, NiAVObject* pkOriginal);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0075D910 XB1.2.1 0x8265A448 PC1.2 0x00922F40 PC1.1 0x007B0D40 PC1.0 0x007B0EB0 XB1.0 ?.
    void AddToPool(UInt32 generation, NiPointer<NiAVObject> mesh) throw();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+unsigned int uiLoop;; -unsigned int; NiAVObjectPtr -> NiPointer<NiAVObject>; NiAVObjectPtr -> NiPointer<NiAVObject>).
    // FUNCTION PC1.2.1 0x0075DB40 XB1.2.1 0x8265A298 PC1.2 0x00923170 PC1.1 0x007B0F60 PC1.0 0x007B10D0 XB1.0 ?.
    void SetNumGenerations(UInt32 uiNumGenerations);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0075D740 XB1.2.1 ? PC1.2 0x00922D70 PC1.1 0x007B0B80 PC1.0 0x007B0CF0 XB1.0 ?.
    void CopyMembers(NiMeshPSysData* dest, NiCloningProcess& cloning);

    NiPointer<NiNode> m_spParticleMeshes; // 68. Name src: Gamebryo 1.2.2.6
    bool m_bFillPoolsOnLoad;              // 6C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDefaultPoolSize;           // 70. Name src: Gamebryo 1.2.2.6
    NiTArray<NiTArray<NiPointer<NiAVObject> >*> m_kPools; // 74. Name src: Gamebryo 2.3.0.1

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDefaultPoolsSize();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDefaultPoolsSize(unsigned int uiSize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumGenerations();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int GetPoolSize(unsigned int uiGeneration);
public:
    enum
    {
        DEFAULT_POOL_SIZE = -1,
    };

};

#if DECOMP_LTCG
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
template <> void NiTArray<NiTArray<NiPointer<NiAVObject> >*>::SetSize(unsigned int size);
template <> void NiTArray<NiTArray<NiPointer<NiAVObject> >*>::SetAt(unsigned int index,
    NiTArray<NiPointer<NiAVObject> >* const& element);
#endif

#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.inl"

#endif
