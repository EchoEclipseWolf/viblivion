// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Sun.h).
#ifndef TESSHARED_SUN_H
#define TESSHARED_SUN_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/SkyObject.h"
#include "Types.h"

class NiBillboardNode;
class NiTriShape;
// Type location src: OR PDB.
// CLASS Sun. Name src: EXE
class Sun : public SkyObject
{
    friend class Main;
protected:
    // GLOBAL PC1.2.1 0x00B366D8 XB1.2.1 ? PC1.2 0x00B366D8 PC1.1 0x00AF5918 PC1.0 0x00ADCAF8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunZExtreme;
    // GLOBAL PC1.2.1 0x00B366D0 XB1.2.1 ? PC1.2 0x00B366D0 PC1.1 0x00AF595C PC1.0 0x00ADCB3C XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunYExtreme;
    // GLOBAL PC1.2.1 0x00B366C8 XB1.2.1 ? PC1.2 0x00B366C8 PC1.1 0x00AF58D8 PC1.0 0x00ADCAB8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunXExtreme;
    // GLOBAL PC1.2.1 0x00B366B8 XB1.2.1 ? PC1.2 0x00B366B8 PC1.1 0x00AF5940 PC1.0 0x00ADCB20 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunReduceGlareSpeed;
    // GLOBAL PC1.2.1 0x00B366B0 XB1.2.1 ? PC1.2 0x00B366B0 PC1.1 0x00AF5938 PC1.0 0x00ADCB18 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunMinimumGlareScale;
    // GLOBAL PC1.2.1 0x00B366C0 XB1.2.1 ? PC1.2 0x00B366C0 PC1.1 0x00AF5910 PC1.0 0x00ADCAF0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fSunAlphaTransTime;
    // GLOBAL PC1.2.1 0x00B11E34 XB1.2.1 ? PC1.2 0x00B11E34 PC1.1 0x00AF5928 PC1.0 0x00ADCB08 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSunGlareSize;
    // GLOBAL PC1.2.1 0x00B11E2C XB1.2.1 ? PC1.2 0x00B11E2C PC1.1 0x00AF5900 PC1.0 0x00ADCAE0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fSunBaseSize;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiDirectionalLight* GetSunLight() const;
    // FUNCTION PC1.2.1 0x00544B50 XB1.2.1 0x822998F0 PC1.2 0x00544C10 PC1.1 0x005390D0 PC1.0 0x00539750 XB1.0 ?.
    Sun();
    // FUNCTION PC1.2.1 0x00544CA0 XB1.2.1 0x82299A38 PC1.2 0x00544D60 PC1.1 0x00539200 PC1.0 0x00539880 XB1.0 ?.
    virtual ~Sun();
    // Creates the sun root and its glare and disc geometry (approximate: root only).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00544EA0 XB1.2.1 0x82299B70 PC1.2 0x00544F60 PC1.1 0x005393E0 PC1.0 0x00539A60 XB1.0 ?.
    virtual void Initialize(NiNode* apSkyRoot);
    // Orients the sun light and tints glare.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00545830 XB1.2.1 0x8229A4F0 PC1.2 0x005458F0 PC1.1 0x00539DA0 PC1.0 0x0053A420 XB1.0 ?.
    virtual void Update(Sky* apSky, float afSecondsPassed);
    // Sets the flag at 24 and refreshes the shader accumulator.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00544AD0 XB1.2.1 ? PC1.2 0x00544B90 PC1.1 0x005390A0 PC1.0 0x00539720 XB1.0 ?.
    void StartSunOcclusion();
    // Clears the flag at 24.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00544AF0 XB1.2.1 ? PC1.2 0x00544BB0 PC1.1 0x005390C0 PC1.0 0x00539740 XB1.0 ?.
    void StopSunOcclusion();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00539080 PC1.0 0x00539700 XB1.0 ?.
    float GetSunOcclusionPercent();
#endif
    // Value of the sun shader of the glare geometry; 0 without one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00544B00 XB1.2.1 0x8229AF38 PC1.2 0x00544BC0 PC1.1 0x0053A550 PC1.0 0x0053ABD0 XB1.0 ?.
    float GetIntensity();
    // Renders the sun disc through the shader accumulator.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00546120 XB1.2.1 0x8229AEA8 PC1.2 0x005461E0 PC1.1 0x0053A4F0 PC1.0 0x0053AB70 XB1.0 ?.
    void CalculateSunGlare(UInt32 aiTestNumber);

protected:
    NiPointer<NiBillboardNode> spSunBaseNode;  // 08. Name src: OR PDB
    NiPointer<NiBillboardNode> spSunGlareNode;   // 0C. Name src: OR PDB
    NiPointer<NiTriShape> spSunBase;  // 10. Name src: OR PDB
    NiPointer<NiTriShape> spSunGlare; // 14 Name src: inferred. Name src: OR PDB
    class NiPick* pSunGlarePick;            // 18 Name src: inferred. Name src: OR PDB
    NiPointer<NiDirectionalLight> spLight; // 1C. Name src: OR PDB
    float fGlareScale;                    // 20. Name src: OR PDB
    bool bDoOcclusionTests;                    // 24. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBillboardNode* GetSunGlareNode() const { return spSunGlareNode; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBillboardNode* GetSunBaseNode() const { return spSunBaseNode; }
    NiTriShape* GetSunGlareGeo() const;
};

#endif
