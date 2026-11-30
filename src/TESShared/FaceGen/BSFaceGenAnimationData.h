// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FaceGen/BSFaceGenAnimationData.h).
#ifndef TESSHARED_BSFACEGENANIMATIONDATA_H
#define TESSHARED_BSFACEGENANIMATIONDATA_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "TESShared/FaceGen/BSFaceGenKeyframe.h"
#include "TESShared/Settings/Setting.h"

typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, BSFaceGenKeyframe*> FaceGenKeyframePtrList;

// Type location src: OR PDB.
// CLASS BSFaceGenAnimationData. Name src: EXE
class BSFaceGenAnimationData : public NiExtraData
{
    friend class Actor;
    friend class PlayerCharacter;
    friend class TESNPC;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ShouldHeadTrack();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A0A0 XB1.2.1 ? PC1.2 0x0054A160 PC1.1 0x0053E550 PC1.0 0x0053EBD0 XB1.0 ?.
    void SetHeadTrackRotateTorso(bool abRotateTorso);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054B5A0 XB1.2.1 0x822A0F50 PC1.2 0x0054B660 PC1.1 0x0053F160 PC1.0 0x0053F7B0 XB1.0 ?.
    NiMatrix3 GetHeadTrackRotation(float afTime, NiNode* apHeadNode);

protected:
    // Blends a keyframe into a list at a time, inserting it unless only its data is wanted.
    // Name src: Gamebryo 2.0.
    // FUNCTION PC1.2.1 F0x005B1E20 XB1.2.1 ? PC1.2 F0x007C1150 PC1.1 F0x00859B00 PC1.0 F0x00856300 XB1.0 ?.
    static void EvaluateKeyframeListAtTime(float afTime, BSFaceGenKeyframe* apCurrent, NiTPointerList<BSFaceGenKeyframe*>* apList, BSFaceGenKeyframe* apDest, bool abDataOnly);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C9C0 XB1.2.1 0x822A20F8 PC1.2 0x0054CA80 PC1.1 0x005402D0 PC1.0 0x00540960 XB1.0 ?.
    static bool MergeKeyframeLists(BSFaceGenKeyframe* apCurrent, NiTPointerList<BSFaceGenKeyframe*>* apSourceList, NiTPointerList<BSFaceGenKeyframe*>* apDestList);
    // GLOBAL PC1.2.1 0x00B39AF8 XB1.2.1 ? PC1.2 0x00B39AF8 PC1.1 0x00AF8F68 PC1.0 0x00ADFFE8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackXY;
    // GLOBAL PC1.2.1 0x00B39AF0 XB1.2.1 0x82A74534 PC1.2 0x00B39AF0 PC1.1 0x00AF8F48 PC1.0 0x00ADFFC8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackSpeed;
    // GLOBAL PC1.2.1 0x00B39B00 XB1.2.1 ? PC1.2 0x00B39B00 PC1.1 0x00AF8F28 PC1.0 0x00ADFFA8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackMinZ;
    // GLOBAL PC1.2.1 0x00B39B08 XB1.2.1 ? PC1.2 0x00B39B08 PC1.1 0x00AF8FB8 PC1.0 0x00AE0038 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackMaxZ;
    // GLOBAL PC1.2.1 0x00B39B40 XB1.2.1 ? PC1.2 0x00B39B40 PC1.1 0x00AF8F60 PC1.0 0x00ADFFE0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackJustAquiredDuration;
    // GLOBAL PC1.2.1 0x00B39B38 XB1.2.1 ? PC1.2 0x00B39B38 PC1.1 0x00AF8FC8 PC1.0 0x00AE0048 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackFudgeZ;
    // GLOBAL PC1.2.1 0x00B39B30 XB1.2.1 ? PC1.2 0x00B39B30 PC1.1 0x00AF8F40 PC1.0 0x00ADFFC0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackFudgeXY;
    // GLOBAL PC1.2.1 0x00B39B18 XB1.2.1 ? PC1.2 0x00B39B18 PC1.1 0x00AF8F8C PC1.0 0x00AE000C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackEyeZ;
    // GLOBAL PC1.2.1 0x00B39B10 XB1.2.1 ? PC1.2 0x00B39B10 PC1.1 0x00AF8F14 PC1.0 0x00ADFF94 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackEyeXY;
public:
    // Eye tracking limits in radians, clamped to [0, pi/2]. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E980 XB1.2.1 ? PC1.2 0x0054EAC0 PC1.1 0x00541DE0 PC1.0 0x005424B0 XB1.0 ?.
    static float GetExpressionTargetChangePerSec();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054E9B0 XB1.2.1 ? PC1.2 0x0054EAF0 PC1.1 0x00541E10 PC1.0 0x005424E0 XB1.0 ?.
    static float GetExpressionStrengthAddPerSec();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A450 XB1.2.1 ? PC1.2 0x0054A510 PC1.1 - PC1.0 - XB1.0 ?.
    static void GetTrackXYMinMax(float& afMinOut, float& afMaxOut);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A4B0 XB1.2.1 ? PC1.2 0x0054A570 PC1.1 0x0053CF00 PC1.0 0x0053D580 XB1.0 ?.
    static void GetTrackZMinMax(float& afMinOut, float& afMaxOut);
    // The "Bip01 NonAccum" ancestor of a node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054B560 XB1.2.1 ? PC1.2 0x0054B620 PC1.1 0x0053E950 PC1.0 0x0053EFD0 XB1.0 ?.
    NiNode* FindBip01Node(NiNode* apHeadNode);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void GetTrackEyeXYMinMax(float& afMinOut, float& afMaxOut);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void GetTrackEyeZMinMax(float& afMinOut, float& afMaxOut);
protected:
    // GLOBAL PC1.2.1 0x00B39B28 XB1.2.1 ? PC1.2 0x00B39B28 PC1.1 0x00AF8FAC PC1.0 0x00AE002C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackDeadZoneZ;
    // GLOBAL PC1.2.1 0x00B39B20 XB1.2.1 ? PC1.2 0x00B39B20 PC1.1 0x00AF8F70 PC1.0 0x00ADFFF0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTrackDeadZoneXY;
    // GLOBAL PC1.2.1 0x00B39AC8 XB1.2.1 ? PC1.2 0x00B39AC8 PC1.1 0x00AF8EF4 PC1.0 0x00ADFF74 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSpeechDelay;
    // GLOBAL PC1.2.1 0x00B39AC0 XB1.2.1 ? PC1.2 0x00B39AC0 PC1.1 0x00AF8EFC PC1.0 0x00ADFF7C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fExpressionStrengthAdd;
    // GLOBAL PC1.2.1 0x00B39AB8 XB1.2.1 ? PC1.2 0x00B39AB8 PC1.1 0x00AF8EE0 PC1.0 0x00ADFF60 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fExpressionChangePerSec;
    // GLOBAL PC1.2.1 0x00B39AD8 XB1.2.1 ? PC1.2 0x00B39AD8 PC1.1 0x00AF8F78 PC1.0 0x00ADFFF8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fBlinkUpTime;
    // GLOBAL PC1.2.1 0x00B39AD0 XB1.2.1 ? PC1.2 0x00B39AD0 PC1.1 0x00AF8F1C PC1.0 0x00ADFF9C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fBlinkDownTime;
    // GLOBAL PC1.2.1 0x00B39AE0 XB1.2.1 ? PC1.2 0x00B39AE0 PC1.1 0x00AF8F34 PC1.0 0x00ADFFB4 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fBlinkDelayMin;
    // GLOBAL PC1.2.1 0x00B39AE8 XB1.2.1 ? PC1.2 0x00B39AE8 PC1.1 0x00AF8F98 PC1.0 0x00AE0018 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fBlinkDelayMax;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ETrackingState
    {
        ETrackingState_None = 0,
        ETrackingState_JustAcquired = 1,
        ETrackingState_Tracking = 2,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BEB0 XB1.2.1 0x822A2408 PC1.2 0x0054BF70 PC1.1 0x0053F9F0 PC1.0 0x00540080 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BEC0 XB1.2.1 0x822A23E0 PC1.2 0x0054BF80 PC1.1 0x0053FA00 PC1.0 0x00540090 XB1.0 ?.
    virtual float GetExpressionValue(BS_FACEGEN_EXPRESSION aeExpression) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BEF0 XB1.2.1 0x822A23C0 PC1.2 0x0054BFB0 PC1.1 0x0053FA20 PC1.0 0x005400B0 XB1.0 ?.
    virtual void SetExpressionValue(BS_FACEGEN_EXPRESSION aeExpression, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BF10 XB1.2.1 0x822A2398 PC1.2 0x0054BFD0 PC1.1 0x0053FA40 PC1.0 0x005400D0 XB1.0 ?.
    virtual float GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const;
    // Builds the head rotation from the modifier weights; true when it differs from identity.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A540 XB1.2.1 0x8229E290 PC1.2 0x0054A600 PC1.1 0x0053CF80 PC1.0 0x0053D600 XB1.0 ?.
    virtual bool GetModifierValuesAsRotation(class NiMatrix3& aMatrix) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BF50 XB1.2.1 0x822A2378 PC1.2 0x0054C010 PC1.1 0x0053FA70 PC1.0 0x00540100 XB1.0 ?.
    virtual void SetModifierValue(BS_FACEGEN_MODIFIER aeModifier, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BF70 XB1.2.1 0x822A2350 PC1.2 0x0054C030 PC1.1 0x0053FA90 PC1.0 0x00540120 XB1.0 ?.
    virtual float GetPhonemeValue(BS_FACEGEN_PHONEME aePhoneme) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BFB0 XB1.2.1 0x822A2330 PC1.2 0x0054C070 PC1.1 0x0053FAC0 PC1.0 0x00540150 XB1.0 ?.
    virtual void SetPhonemeValue(BS_FACEGEN_PHONEME aePhoneme, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BFE0 XB1.2.1 0x822A2308 PC1.2 0x0054C0A0 PC1.1 0x0053FAF0 PC1.0 0x00540180 XB1.0 ?.
    virtual float GetCustomMorphValue(BS_FACEGEN_CUSTOM_MORPH aeCustomMorph) const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C020 XB1.2.1 0x822A22E8 PC1.2 0x0054C0E0 PC1.1 0x0053FB20 PC1.0 0x005401B0 XB1.0 ?.
    virtual void SetCustomMorphValue(BS_FACEGEN_CUSTOM_MORPH aeCustomMorph, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549100 XB1.2.1 0x8229E408 PC1.2 0x005491C0 PC1.1 0x0053D0E0 PC1.0 0x0053D760 XB1.0 ?.
    virtual void ResetCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph, bool abForDeath);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549240 XB1.2.1 0x8229E5E0 PC1.2 0x00549300 PC1.1 0x0053D1F0 PC1.0 0x0053D870 XB1.0 ?.
    virtual void ResetSpeechCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph, bool abForDeath);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549420 XB1.2.1 0x8229E8A0 PC1.2 0x005494E0 PC1.1 0x0053D390 PC1.0 0x0053DA10 XB1.0 ?.
    virtual void ResetAnimCurrentMorphs(float afTime, bool abResetExpression, bool abResetPhoneme, bool abResetModifier, bool abResetCustomMorph);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C5D0 XB1.2.1 0x822A0A30 PC1.2 0x0054C690 PC1.1 0x0053EF20 PC1.0 0x0053F570 XB1.0 ?.
    virtual void SetHeadTrackVector(NiPoint3 aPoint, bool abInstant);
    // Clears the tracking offset and sets the tracking flag.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BE80 XB1.2.1 0x822A0B38 PC1.2 0x0054BF40 PC1.1 0x0053FB90 PC1.0 0x00540220 XB1.0 ?.
    virtual void ClearHeadTracking(bool abInstant);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C050 XB1.2.1 0x822A22E0 PC1.2 0x0054C110 PC1.1 0x0053FB50 PC1.0 0x005401E0 XB1.0 ?.
    virtual bool GetChangedLastUpdate() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C060 XB1.2.1 0x822A22D8 PC1.2 0x0054C120 PC1.1 0x0053FB60 PC1.0 0x005401F0 XB1.0 ?.
    virtual bool GetMustUpdate() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C070 XB1.2.1 0x822A22D0 PC1.2 0x0054C130 PC1.1 0x0053FB70 PC1.0 0x00540200 XB1.0 ?.
    virtual void SetMustUpdate(bool abMustUpdate);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C080 XB1.2.1 0x822A22C8 PC1.2 0x0054C140 PC1.1 0x0053FB80 PC1.0 0x00540210 XB1.0 ?.
    virtual bool GetDead() const;
    // Switches the face animation on or off.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549590 XB1.2.1 0x8229EAC0 PC1.2 0x00549650 PC1.1 0x0053D4D0 PC1.0 0x0053DB50 XB1.0 ?.
    virtual void SetDead(bool abDead, bool abInstant);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A6A0 XB1.2.1 0x8229EBD0 PC1.2 0x0054A760 PC1.1 0x0053D580 PC1.0 0x0053DC00 XB1.0 ?.
    virtual void AddPhonemeKeyframe(float* apQuantities, float afTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A8A0 XB1.2.1 0x8229ED98 PC1.2 0x0054A960 PC1.1 0x0053D850 PC1.0 0x0053DED0 XB1.0 ?.
    virtual void AddModifiersKeyframe(float* apQuantities, float afTime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00549640 XB1.2.1 0x8229F0D8 PC1.2 0x00549700 PC1.1 0x0053DBD0 PC1.0 0x0053E250 XB1.0 ?.
    virtual void AddSpeechEmptyKeyframe(BS_FACEGEN_MORPH_TYPE auiType, float afTime, bool abForceZero);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00549750 XB1.2.1 0x8229F1C8 PC1.2 0x00549810 PC1.1 0x0053DCD0 PC1.0 0x0053E350 XB1.0 ?.
    virtual void AddAnimEmptyKeyframe(BS_FACEGEN_MORPH_TYPE aeType, float afTime, bool abForceZero);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005498C0 XB1.2.1 0x8229F308 PC1.2 0x00549980 PC1.1 0x0053DE20 PC1.0 0x0053E4A0 XB1.0 ?.
    virtual void ClearKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054ACA0 XB1.2.1 0x8229F368 PC1.2 0x0054AD60 PC1.1 0x0053EBF0 PC1.0 0x0053F240 XB1.0 ?.
    virtual void ClearSpeechKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054ADE0 XB1.2.1 0x8229F4D8 PC1.2 0x0054AEA0 PC1.1 0x0053ED10 PC1.0 0x0053F360 XB1.0 ?.
    virtual void ClearAnimKeyframeLists(bool abClearExpression, bool abClearPhonemes, bool abClearModifiers, bool abClearCustomMorphs);
    // Whether the morph set of a keyframe type has no pending data.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054AF70 XB1.2.1 0x8229F690 PC1.2 0x0054B030 PC1.1 0x0053EE80 PC1.0 0x0053F4D0 XB1.0 ?.
    virtual bool IsSpeechKeyframeListEmpty(BS_FACEGEN_MORPH_TYPE aeType);
    // Whether the morph set of a keyframe type has no queued keyframes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054AFB0 XB1.2.1 0x8229F6E0 PC1.2 0x0054B070 PC1.1 0x0053EEC0 PC1.0 0x0053F510 XB1.0 ?.
    virtual bool IsAnimKeyframeListEmpty(BS_FACEGEN_MORPH_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054ABC0 XB1.2.1 0x8229F008 PC1.2 0x0054AC80 PC1.1 0x0053DB10 PC1.0 0x0053E190 XB1.0 ?.
    virtual void AddCustomMorphKeyframe(float* apValues, float afTime);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00549910 XB1.2.1 0x8229F758 PC1.2 0x005499D0 PC1.1 0x0053DE60 PC1.0 0x0053E4E0 XB1.0 ?.
    virtual void SetExpressionTarget(float* apQuantities);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005499E0 XB1.2.1 0x8229F848 PC1.2 0x00549AA0 PC1.1 0x0053DF40 PC1.0 0x0053E5C0 XB1.0 ?.
    virtual void SetExpressionTarget(BS_FACEGEN_EXPRESSION aeExpression, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00549B00 XB1.2.1 0x8229F988 PC1.2 0x00549BC0 PC1.1 0x0053E040 PC1.0 0x0053E6C0 XB1.0 ?.
    virtual void SetExpressionTargetFromDisposition(float afDisposition, bool abTalking);
    // Deletes the object at 0C and clears the pointer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A080 XB1.2.1 0x8229FE20 PC1.2 0x0054A140 PC1.1 0x0053E530 PC1.0 0x0053EBB0 XB1.0 ?.
    virtual void ClearExpressionTarget();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054CDD0 XB1.2.1 0x8229FE70 PC1.2 0x0054CE90 PC1.1 0x005406A0 PC1.0 0x00540D30 XB1.0 ?.
    virtual void AddAnimationDataFromNote(const char* apNote);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C090 XB1.2.1 0x822A0418 PC1.2 0x0054C150 PC1.1 0x0053FBC0 PC1.0 0x00540250 XB1.0 ?.
    virtual bool Update(float afTime);
    // FUNCTION PC1.2.1 0x0054BCE0 XB1.2.1 0x8229DF50 PC1.2 0x0054BDA0 PC1.1 0x0053F7E0 PC1.0 0x0053FE70 XB1.0 ?.
    virtual ~BSFaceGenAnimationData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A0B0 XB1.2.1 ? PC1.2 0x0054A170 PC1.1 0x0053E8E0 PC1.0 0x0053EF60 XB1.0 ?.
    BS_FACEGEN_EXPRESSION GetCurrentExpression();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054B8C0 XB1.2.1 0x822A1618 PC1.2 0x0054B980 PC1.1 0x0053F460 PC1.0 0x0053FAB0 XB1.0 ?.
    void SetEyePosition(float afHeading, float afPitch);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054C6B0 XB1.2.1 0x822A1220 PC1.2 0x0054C770 PC1.1 0x00540060 PC1.0 0x005406F0 XB1.0 ?.
    bool UpdateEyeTracking(float afTime, NiNode* apHeadNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054B3E0 XB1.2.1 ? PC1.2 0x0054B4A0 PC1.1 0x0053F000 PC1.0 0x0053F650 XB1.0 ?.
    bool GetCurrentTorsoRotation(float afTime, NiNode* apParent, float& afReturnHeading, float& afReturnPitch);

    // FUNCTION PC1.2.1 0x0054CAF0 XB1.2.1 0x8229DC68 PC1.2 0x0054CBB0 PC1.1 0x005403E0 PC1.0 0x00540A70 XB1.0 ?.
    BSFaceGenAnimationData();
    // Returns a new copy of the animation data.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054D2C0 XB1.2.1 0x822A1770 PC1.2 0x0054D380 PC1.1 0x00540B70 PC1.0 0x00541200 XB1.0 ?.
    BSFaceGenAnimationData* CreateCopyBS();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054A120 XB1.2.1 0x822A1368 PC1.2 0x0054A1E0 PC1.1 0x0053E990 PC1.0 0x0053F010 XB1.0 ?.
    void ModifyEyeHeadingAndPitchBasedOnExpression(BS_FACEGEN_EXPRESSION aiExpression, float& apHeading, float& apPitch, float afTime);

protected:
    BSFaceGenKeyframeMultiple* pTargetExpressionData; // C. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentTargetExpressionData; // 10. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> AnimExpressionKeyframeList; // 24. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentAnimExpressionData; // 34. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentExpressionData; // 48. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> SpeechModifierKeyframeList; // 5C. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentSpeechModifierData; // 6C. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> AnimModifierKeyframeList; // 80. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentAnimModifierData; // 90. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentModifierData; // A4. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> SpeechPhonemeKeyframeList; // B8. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentSpeechPhonemeData; // C8. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> AnimPhonemeKeyframeList; // DC. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentAnimPhonemeData; // EC. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentPhonemeData; // 100. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> SpeechCustomMorphKeyframeList; // 114. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentSpeechCustomMorphData; // 124. Name src: OR PDB
    NiTPointerList<BSFaceGenKeyframe*> AnimCustomMorphKeyframeList; // 138. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentAnimCustomMorphData; // 148. Name src: OR PDB
    BSFaceGenKeyframeMultiple CurrentCustomMorphData; // 15C. Name src: OR PDB
    NiPoint3 HeadTrackVector; // 170. Name src: OR PDB
    float fCurrentTorsoHeading; // 17C. Name src: OR PDB
    float fCurrentTorsoPitch; // 180. Name src: OR PDB
    float fCurrentHeadHeading; // 184. Name src: OR PDB
    float fCurrentHeadPitch; // 188. Name src: OR PDB
    float fCurrentEyeHeading; // 18C. Name src: OR PDB
    float fCurrentEyePitch; // 190. Name src: OR PDB
    NiAVObject* pBip01Node; // 194. Name src: OR PDB
    bool bAllowRotateTorso; // 198. Name src: OR PDB
    float fDesiredEyeHeading; // 19C. Name src: OR PDB
    float fDesiredEyePitch; // 1A0. Name src: OR PDB
    float fCurrentHeadTrackingSpeedH; // 1A4. Name src: OR PDB
    float fCurrentHeadTrackingSpeedP; // 1A8. Name src: OR PDB
    float fCurrentTorsoTrackingSpeed; // 1AC. Name src: OR PDB
    float fDesiredTorsoHeading; // 1B0. Name src: OR PDB
    float fDesiredTorsoPitch; // 1B4. Name src: OR PDB
    float fDesiredHeadHeading; // 1B8. Name src: OR PDB
    float fDesiredHeadPitch; // 1BC. Name src: OR PDB
    BSFaceGenAnimationData::ETrackingState TrackingState; // 1C0. Name src: OR PDB
    float fJustAcquiredTimer; // 1C4. Name src: OR PDB
    float fExpressionEyeOffsetTimer; // 1C8. Name src: OR PDB
    float fExpressionEyeOffsetHeading; // 1CC. Name src: OR PDB
    float fExpressionEyeOffsetPitch; // 1D0. Name src: OR PDB
    bool bFullTrackUpdate; // 1D4. Name src: OR PDB
    bool bShouldHeadTrack; // 1D5. Name src: OR PDB
    bool bHeadTrackingLocked; // 1D6. Name src: OR PDB
    bool bChangedLastUpdate; // 1D7. Name src: OR PDB
    bool bMustUpdate; // 1D8. Name src: OR PDB
    bool bDoNotUpdateNextTime; // 1D9. Name src: OR PDB
    bool bDead; // 1DA. Name src: inferred
    bool bDisregardDisposition; // 1DB. Name src: OR PDB
    float fVampirismEffectAmount; // 1DC. Name src: OR PDB

public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0054B010 XB1.2.1 0x822A0B68 PC1.2 0x0054B0D0 PC1.1 0x0053E560 PC1.0 0x0053EBE0 XB1.0 ?.
    bool UpdateTracking(float afTime, NiNode* apHeadNode, NiNode* apBip01NonAccumNode);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDisregardDisposition(bool aDisregardDisposition);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShouldHeadTrack(bool aShouldHeadTrack);
public:
    // Name src: FNV PDB. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0054BA90 XB1.2.1 0x822A1C30 PC1.2 0x0054BB50 PC1.1 0x0053F600 PC1.0 0x0053FC50 XB1.0 ?.
    static bool UpdateKeyframeList(float afTime, FaceGenKeyframePtrList* apList, BSFaceGenKeyframe* apDest, bool abClearDestValueIfNoUpdate);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054C050 XB1.2.1 0x822A22E0 PC1.2 0x0054C110 PC1.1 0x0053FB50 PC1.0 0x005401E0 XB1.0 ?.
inline bool BSFaceGenAnimationData::GetChangedLastUpdate() const { return bChangedLastUpdate; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0054C080 XB1.2.1 0x822A22C8 PC1.2 0x0054C140 PC1.1 0x0053FB80 PC1.0 0x00540210 XB1.0 ?.
inline bool BSFaceGenAnimationData::GetDead() const { return bDead; }

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BEC0 XB1.2.1 0x822A23E0 PC1.2 0x0054BF80 PC1.1 0x0053FA00 PC1.0 0x00540090 XB1.0 ?.
inline float BSFaceGenAnimationData::GetExpressionValue(BS_FACEGEN_EXPRESSION aeExpression) const
{
    float fValue;
    if (aeExpression < BS_FG_EXPRESSION_COUNT)
        fValue = (&CurrentExpressionData)->GetQuantity(aeExpression);
    else
        fValue = 0.0f;
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BEF0 XB1.2.1 0x822A23C0 PC1.2 0x0054BFB0 PC1.1 0x0053FA20 PC1.0 0x005400B0 XB1.0 ?.
inline void BSFaceGenAnimationData::SetExpressionValue(BS_FACEGEN_EXPRESSION aeExpression, float afValue)
{
    if (aeExpression < BS_FG_EXPRESSION_COUNT)
        (&CurrentTargetExpressionData)->SetQuantity(aeExpression, afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BF10 XB1.2.1 0x822A2398 PC1.2 0x0054BFD0 PC1.1 0x0053FA40 PC1.0 0x005400D0 XB1.0 ?.
inline float BSFaceGenAnimationData::GetModifierValue(BS_FACEGEN_MODIFIER aeModifier) const
{
    float fValue;
    if (aeModifier < BS_FG_MODIFIER_COUNT)
        fValue = (&CurrentModifierData)->GetQuantity(aeModifier);
    else
        fValue = 0.0f;
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BF50 XB1.2.1 0x822A2378 PC1.2 0x0054C010 PC1.1 0x0053FA70 PC1.0 0x00540100 XB1.0 ?.
inline void BSFaceGenAnimationData::SetModifierValue(BS_FACEGEN_MODIFIER aeModifier, float afValue)
{
    if (aeModifier < BS_FG_MODIFIER_COUNT)
        (&CurrentSpeechModifierData)->SetQuantity(aeModifier, afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BF70 XB1.2.1 0x822A2350 PC1.2 0x0054C030 PC1.1 0x0053FA90 PC1.0 0x00540120 XB1.0 ?.
inline float BSFaceGenAnimationData::GetPhonemeValue(BS_FACEGEN_PHONEME aePhoneme) const
{
    float fValue;
    if (aePhoneme < BS_FG_PHONEME_COUNT)
        fValue = (&CurrentPhonemeData)->GetQuantity(aePhoneme);
    else
        fValue = 0.0f;
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BFB0 XB1.2.1 0x822A2330 PC1.2 0x0054C070 PC1.1 0x0053FAC0 PC1.0 0x00540150 XB1.0 ?.
inline void BSFaceGenAnimationData::SetPhonemeValue(BS_FACEGEN_PHONEME aePhoneme, float afValue)
{
    if (aePhoneme < BS_FG_PHONEME_COUNT)
        (&CurrentSpeechPhonemeData)->SetQuantity(aePhoneme, afValue);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054BFE0 XB1.2.1 0x822A2308 PC1.2 0x0054C0A0 PC1.1 0x0053FAF0 PC1.0 0x00540180 XB1.0 ?.
inline float BSFaceGenAnimationData::GetCustomMorphValue(BS_FACEGEN_CUSTOM_MORPH aeCustomMorph) const
{
    float fValue;
    if (aeCustomMorph < BS_FG_CUSTOM_MORPH_COUNT)
        fValue = (&CurrentCustomMorphData)->GetQuantity(aeCustomMorph);
    else
        fValue = 0.0f;
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0054C020 XB1.2.1 0x822A22E8 PC1.2 0x0054C0E0 PC1.1 0x0053FB20 PC1.0 0x005401B0 XB1.0 ?.
inline void BSFaceGenAnimationData::SetCustomMorphValue(BS_FACEGEN_CUSTOM_MORPH aeCustomMorph, float afValue)
{
    if (aeCustomMorph < BS_FG_CUSTOM_MORPH_COUNT)
        (&CurrentSpeechCustomMorphData)->SetQuantity(aeCustomMorph, afValue);
}

#endif
