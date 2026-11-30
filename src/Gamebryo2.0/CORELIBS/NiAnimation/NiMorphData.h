// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiMorphData.h).
#ifndef GAMEBRYO_NIMORPHDATA_H
#define GAMEBRYO_NIMORPHDATA_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

class NiStream;

class name;

class NiInterpolator;

class NiPoint3;

// Type location src: OR PDB.
// CLASS NiMorphData. Name src: EXE
class NiMorphData : public NiObject
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumTargets() const { return m_uiNumTargets; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetNumVertsPerTarget() const { return m_uiNumVertsPerTarget; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRelativeTargets() const { return m_bRelativeTargets; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRelativeTargets(bool v) { m_bRelativeTargets = v; }
    // Type location src: OR PDB.
    // CLASS MorphTarget. Name src: Gamebryo 1.2.2.6
    class MorphTarget
    {
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        MorphTarget();
        // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x006DE0D0 XB1.2.1 0x82686280 PC1.2 0x0097A600 PC1.1 0x0077DEC0 PC1.0 0x0077E090 XB1.0 ?.
        ~MorphTarget();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void ReplaceTargetVerts(NiPoint3* aTargetVerts);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiPoint3* GetTargetVerts() const { return m_aTargetVerts; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiPoint3 GetTargetVert(UInt32 index) const { return m_aTargetVerts[index]; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0077DDA0 PC1.0 0x0077DF70 XB1.0 ?.
        void SetName(const char* name);
        // Shared with other getters of a field at 0x04.
        // Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 F0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
        const char* GetName();
        // Shared with other getters of a field at 0x08.
        // Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
        NiInterpolator* GetLegacyInterpolator();
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006DE2F0 XB1.2.1 0x826865F8 PC1.2 0x0097A7A0 PC1.1 0x0077E070 PC1.0 0x0077E230 XB1.0 ?.
        void LoadBinary(
            NiStream& kStream, UInt32 uiNumVerts);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SaveBinary(
            NiStream& kStream, UInt32 uiNumVerts);
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x006DE110 XB1.2.1 0x82686408 PC1.2 0x0097A640 PC1.1 0x0077DF00 PC1.0 0x0077E0D0 XB1.0 ?.
        bool IsEqual(
            MorphTarget* pkOther, UInt32 uiNumVerts);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetLegacyInterpolator(NiInterpolator* pkInterp);
    protected:
        NiPoint3* m_aTargetVerts;                           // 00. Name src: Gamebryo 1.2.2.6
        char* m_pcName;                                     // 04. Name src: Gamebryo 1.2.2.6
        NiPointer<NiInterpolator> m_spLegacyInterpolator;  // 08. Name src: Gamebryo 1.2.2.6
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiMorphData();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DDF80 XB1.2.1 0x82686270 PC1.2 0x0097A560 PC1.1 0x0077DE20 PC1.0 0x0077DFF0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (sprintf -> NiSprintf; +,256).
    // FUNCTION PC1.2.1 0x006DE410 XB1.2.1 0x82686740 PC1.2 0x0097A8C0 PC1.1 0x0077E170 PC1.0 0x0077E330 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DE790 XB1.2.1 0x82686AA8 PC1.2 0x0097AC40 PC1.1 0x0077E470 PC1.0 0x0077E630 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DE1E0 XB1.2.1 0x82686520 PC1.2 0x0097A710 PC1.1 0x0077DFE0 PC1.0 0x0077E1A0 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DE8B0 XB1.2.1 0x82686BC0 PC1.2 0x0097AD60 PC1.1 0x0077E590 PC1.0 0x0077E750 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DE390 XB1.2.1 0x82686308 PC1.2 0x0097A840 PC1.1 0x0077E100 PC1.0 0x0077E2C0 XB1.0 ?.
    virtual ~NiMorphData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DDF90 XB1.2.1 0x826861F8 PC1.2 0x0097A570 PC1.1 0x0077DE30 PC1.0 0x0077E000 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MorphTarget* GetTarget(UInt32 index) const
    {
        return index < m_uiNumTargets ? &m_aMorphTargets[index] : 0;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceTargets(MorphTarget* aMorphTargets, UInt32 uiNumTargets,
        UInt32 uiNumVertsPerTarget);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAndAdjustRelativeTargets(bool bRelativeTargets);

protected:
    UInt32 m_uiNumTargets;              // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiNumVertsPerTarget;       // 0C. Name src: Gamebryo 1.2.2.6
    MorphTarget* m_aMorphTargets;       // 10. Name src: Gamebryo 1.2.2.6
    bool m_bRelativeTargets;            // 14. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MorphTarget* GetTargets () const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiMorphData::MorphTarget* NiMorphData::GetTargets () const
{
    return m_aMorphTargets;
}

#endif
