// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h).
#ifndef GAMEBRYO_NISEQUENCE_H
#define GAMEBRYO_NISEQUENCE_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTextKeyExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include <stddef.h>

// Type location src: OR PDB.
// CLASS NiSequence. Name src: EXE
class NiSequence : public NiObject
{
    friend class NiKeyframeManager;
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D84A0 XB1.2.1 0x8267FD48 PC1.2 0x00974A70 PC1.1 0x007787D0 PC1.0 0x00778A40 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006D80C0 XB1.2.1 0x8267F8E8 PC1.2 0x00974690 PC1.1 0x007783E0 PC1.0 0x00778650 XB1.0 ?.
    NiSequence(const char* pcName = 0, UInt32 uiInitSize = 12, UInt32 uiGrowBy = 12);
public:
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8200 XB1.2.1 0x8267FA00 PC1.2 0x009747D0 PC1.1 0x00778530 PC1.0 0x007787A0 XB1.0 ?.
    virtual ~NiSequence();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D81F0 XB1.2.1 0x8267F9F0 PC1.2 0x009747C0 PC1.1 0x00778520 PC1.0 0x00778790 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8510 XB1.2.1 0x8267FD98 PC1.2 0x00974AE0 PC1.1 0x00778830 PC1.0 0x00778AA0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D8610 XB1.2.1 0x8267FEE8 PC1.2 0x00974BE0 PC1.1 0x00778930 PC1.0 0x00778BA0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 ? PC1.2 0x009744E0 PC1.1 0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const { return m_pcName; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetCount() const { return m_kObjectName.GetSize(); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetObjectName(UInt32 index) { return m_kObjectName.GetAt(index); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTransformController* GetController(UInt32 index) { return m_kCtrl.GetAt(index); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextKeyExtraData* GetTextKeys() const { return m_spTextKeys; }
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextKeys(NiTextKeyExtraData* keys) { m_spTextKeys = keys; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTextKeyReference(UInt32 reference) { m_uiTextKeyReference = reference; }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D83A0 XB1.2.1 0x8267FC08 PC1.2 0x00974970 PC1.1 0x007786B0 PC1.0 0x00778920 XB1.0 ?.
    UInt32 AddNameControllerPair(const char* name, NiTransformController* controller);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D7E10 XB1.2.1 0x8267F630 PC1.2 0x00974490 PC1.1 0x00777EA0 PC1.0 0x00778120 XB1.0 ?.
    void SetName(const char* pcName);
public:
    // Name src: FNV PDB. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006D89F0 XB1.2.1 0x82680350 PC1.2 0x00974FC0 PC1.1 0x00778CF0 PC1.0 0x00778F60 XB1.0 ?.
    static NiPointer<NiSequence> CreateFromKFFile(const NiStream& stream,
        UInt32 index, const char* sequenceName = 0);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D8B50 XB1.2.1 0x826804A0 PC1.2 0x00975120 PC1.1 0x00778E40 PC1.0 0x007790B0 XB1.0 ?.
    static NiPointer<NiSequence> CreateFromKFFile(const char* fileName,
        UInt32 index, const char* sequenceName = 0);
protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D8730 XB1.2.1 0x82680030 PC1.2 0x00974D00 PC1.1 0x00778A40 PC1.0 0x00778CB0 XB1.0 ?.
    static NiSequence* ConvertSequence(const NiStream& kStream,
        UInt32 uiIndex, const char* pcSequenceName = 0);

    char* m_pcName;                                    // 08. Name src: Gamebryo 1.2.2.6
    NiTArray<char*> m_kObjectName;                     // 0C. Name src: Gamebryo 1.2.2.6
    NiTArray<NiPointer<NiTransformController> > m_kCtrl; // 1C. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTextKeyExtraData> m_spTextKeys;        // 2C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiTextKeyReference;                       // 30. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
};

// Type location src: inferred.
struct NiSequenceLayoutCheck
{
};

// Target uses type-specific array helpers for the smart-pointer array.
template <> void NiTArray<char*>::SetSize(UInt32 size);
template <> void NiTArray<NiPointer<NiTransformController> >::SetSize(UInt32 size);
template <> void NiTArray<NiPointer<NiTransformController> >::SetAt(
    UInt32 index, const NiPointer<NiTransformController>& value);

#endif
