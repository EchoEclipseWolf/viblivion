// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiLookAtInterpolator.h).
#ifndef GAMEBRYO_NILOOKATINTERPOLATOR_H
#define GAMEBRYO_NILOOKATINTERPOLATOR_H

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiAVObject;
class NiAVObjectPalette;

// Type location src: OR PDB.
// CLASS NiLookAtInterpolator. Name src: EXE
class NiLookAtInterpolator : public NiInterpolator
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFD70 XB1.2.1 0x82688368 PC1.2 0x0097C250 PC1.1 0x0077F9D0 PC1.0 0x0077FB90 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: OR PDB.
    enum Axis { X, Y, Z };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFB70 XB1.2.1 0x82687AD8 PC1.2 0x0097C050 PC1.1 0x0077F7E0 PC1.0 0x0077F9A0 XB1.0 ?.
    NiLookAtInterpolator(
        NiAVObject* pkLookAt = 0, Axis eAxis = X, bool bFlip = false);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DF150 XB1.2.1 0x82687BE8 PC1.2 0x0097B630 PC1.1 0x0077EDF0 PC1.0 0x0077EFB0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFCF0 XB1.2.1 0x82688408 PC1.2 0x0097C1D0 PC1.1 0x0077F960 PC1.0 0x0077FB20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFDE0 XB1.2.1 0x82688468 PC1.2 0x0097C2C0 PC1.1 0x0077FA30 PC1.0 0x0077FBF0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFA70 XB1.2.1 0x82687930 PC1.2 0x0097BF50 PC1.1 0x0077F6E0 PC1.0 0x0077F8A0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFEA0 XB1.2.1 0x82688508 PC1.2 0x0097C380 PC1.1 0x0077FAF0 PC1.0 0x0077FCB0 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFAC0 XB1.2.1 0x826879B0 PC1.2 0x0097BFA0 PC1.1 0x0077F730 PC1.0 0x0077F8F0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DFA20 XB1.2.1 0x826878B8 PC1.2 0x0097BF00 PC1.1 0x0077F690 PC1.0 0x0077F850 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006DF350 XB1.2.1 0x82687CA0 PC1.2 0x0097B830 PC1.1 0x0077EFD0 PC1.0 0x0077F190 XB1.0 ?.
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget,
        NiQuatTransform& kValue);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF160 XB1.2.1 0x82687558 PC1.2 0x0097B640 PC1.1 0x0077EE00 PC1.0 0x0077EFC0 XB1.0 ?.
    virtual void Collapse();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF190 XB1.2.1 0x826875C8 PC1.2 0x0097B670 PC1.1 0x0077EE30 PC1.0 0x0077EFF0 XB1.0 ?.
    virtual void GetActiveTimeRange(
        float& fBeginKeyTime, float& fEndKeyTime) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF260 XB1.2.1 0x826876A8 PC1.2 0x0097B740 PC1.1 0x0077EEF0 PC1.0 0x0077F0B0 XB1.0 ?.
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF2A0 XB1.2.1 0x82687738 PC1.2 0x0097B780 PC1.1 0x0077EF30 PC1.0 0x0077F0F0 XB1.0 ?.
    virtual NiInterpolator* GetSequenceInterpolator(
        float fStartTime, float fEndTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF060 XB1.2.1 0x826874C8 PC1.2 0x0097B540 PC1.1 0x0077ED00 PC1.0 0x0077EEC0 XB1.0 ?.
    virtual bool ResolveDependencies(NiAVObjectPalette* pkPalette);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF090 XB1.2.1 0x82687848 PC1.2 0x0097B570 PC1.1 0x0077ED30 PC1.0 0x0077EEF0 XB1.0 ?.
    virtual bool SetUpDependencies();
    // Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x006DFF20 XB1.2.1 0x826885B0 PC1.2 0x0097C400 PC1.1 0x0077FB60 PC1.0 0x0077FD20 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF0D0 XB1.2.1 0x82687BF8 PC1.2 0x0097B5B0 PC1.1 0x0077ED70 PC1.0 0x0077EF30 XB1.0 ?.
    virtual ~NiLookAtInterpolator();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006DF010 XB1.2.1 0x826877D0 PC1.2 0x0097B4F0 PC1.1 0x0077EC90 PC1.0 0x0077EE50 XB1.0 ?.
    void SetLookAtName(const char* name);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006DF950 XB1.2.1 0x82688288 PC1.2 0x0097BE30 PC1.1 0x0077F5C0 PC1.0 0x0077F780 XB1.0 ?.
    void CopyMembers(
        NiLookAtInterpolator* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFlip() const { return GetBit(0x0001); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlip(bool flip)
    {
        SetBit(flip, 0x0001);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Axis GetAxis() const { return static_cast<Axis>(GetField(0x0006, 1)); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAxis(Axis axis)
    {
        SetField(static_cast<UInt16>(axis), 0x0006, 1);
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAVObject* GetLookAt() const { return m_pkLookAt; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLookAt(NiAVObject* lookAt)
    {
        m_pkLookAt = lookAt;
        SetLookAtName(0);
    }

    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D38F0 XB1.2.1 ? PC1.2 0x00970010 PC1.1 0x00773B10 PC1.0 0x00773DB0 XB1.0 ?.
    void SetTranslateInterpolator(NiInterpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[0] = pkInterp;
        else
            m_aspInterpolators[0] = 0;
    }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3940 XB1.2.1 ? PC1.2 0x00970060 PC1.1 0x00773B80 PC1.0 0x00773E20 XB1.0 ?.
    void SetRollInterpolator(NiInterpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[1] = pkInterp;
        else
            m_aspInterpolators[1] = 0;
    }
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006D3990 XB1.2.1 ? PC1.2 0x009700B0 PC1.1 0x00773BF0 PC1.0 0x00773E90 XB1.0 ?.
    void SetScaleInterpolator(NiInterpolator* pkInterp)
    {
        if (pkInterp)
            m_aspInterpolators[2] = pkInterp;
        else
            m_aspInterpolators[2] = 0;
    }

    NiDeclareFlags(UInt16);                         // 0C
protected:
    NiAVObject* m_pkLookAt;                  // 10. Name src: Gamebryo 1.2.2.6
    char* m_pcLookAtName;                    // 14. Name src: Gamebryo 1.2.2.6
    NiQuatTransform m_kTransformValue;       // 18. Name src: Gamebryo 1.2.2.6
    NiPointer<NiInterpolator> m_aspInterpolators[3]; // 38. Name src: Gamebryo 1.2.2.6
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformValueSupported() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool AlwaysUpdate() const;
public:
    enum
    {
        FLIP_MASK = 1,
        AXIS_MASK = 6,
        AXIS_POS = 1,
    };
};

#endif
