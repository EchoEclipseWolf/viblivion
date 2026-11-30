// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFogProperty.h).
#ifndef GAMEBRYO_NIFOGPROPERTY_H
#define GAMEBRYO_NIFOGPROPERTY_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"

// Type location src: OR PDB.
// CLASS NiFogProperty. Name src: EXE
class NiFogProperty : public NiProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDepth() const { return m_fDepth; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDepth(float fDepth) { m_fDepth = (fDepth >= 0.0f ? fDepth : 0.0f); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740E90 XB1.2.1 ? PC1.2 0x008FF130 PC1.1 0x007E6780 PC1.0 0x007E65B0 XB1.0 ?.
    static NiObject* CreateObject();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740FA0 XB1.2.1 ? PC1.2 0x008FF240 PC1.1 0x007E6850 PC1.0 0x007E6680 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741080 XB1.2.1 ? PC1.2 0x008FF320 PC1.1 0x007E68F0 PC1.0 0x007E6720 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B401FC XB1.2.1 ? PC1.2 0x00BA4EAC PC1.1 0x00B671D4 PC1.0 0x00B4D54C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiFogProperty> ms_spDefault;
public:
    // Type location src: OR PDB.
    enum FogFunction
    {
        FOG_Z_LINEAR,
        FOG_RANGE_SQ,
        FOG_VERTEX_ALPHA
    };
    enum { FOG_MASK = 0x0001, FOG_FUNC_MASK = 0x0006, FOG_FUNC_POS = 1, ENABLE_MASK = FOG_MASK, FUNCTION_MASK = FOG_FUNC_MASK, FUNCTION_POS = FOG_FUNC_POS };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00740DB0 XB1.2.1 0x8263BD98 PC1.2 0x007D6F90 PC1.1 0x007E66D0 PC1.0 0x007E6500 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007E6670 PC1.0 0x007E64A0 XB1.0 ?.
    NiFogProperty()
    {
        m_uFlags = 0;
        m_fDepth = 1.0f;
        m_kColor = NiColor::BLACK;
    }
    // FUNCTION PC1.2.1 F0x006FFD70 XB1.2.1 ? PC1.2 F0x008CB610 PC1.1 F0x006F1C40 PC1.0 F0x006F1E20 XB1.0 ?.
    virtual ~NiFogProperty();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740DC0 XB1.2.1 0x8263BDA8 PC1.2 0x008FF060 PC1.1 0x007E66E0 PC1.0 0x007E6510 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007410C0 XB1.2.1 0x8263BF70 PC1.2 0x008FF360 PC1.1 0x007E6930 PC1.0 0x007E6760 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00741340 XB1.2.1 ? PC1.2 F0x008FE6A0 PC1.1 F0x007E4360 PC1.0 F0x006FFFB0 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00709780 XB1.2.1 ? PC1.2 F0x0090AE10 PC1.1 F0x007E4370 PC1.0 F0x006FFFC0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00741180 XB1.2.1 0x8263C078 PC1.2 0x008FF420 PC1.1 0x007E6A10 PC1.0 0x007E6840 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740F40 XB1.2.1 0x8263BE70 PC1.2 0x008FF1E0 PC1.1 0x007E67E0 PC1.0 0x007E6610 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007411F0 XB1.2.1 0x8263C110 PC1.2 0x008FF490 PC1.1 0x007E6A80 PC1.0 0x007E68B0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0091FEA0 XB1.2.1 ? PC1.2 0x0060E1E0 PC1.1 0x00818790 PC1.0 0x0063A1D0 XB1.0 ?.
    virtual int Type() const { return 1; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFog(bool bFog) { SetBit(bFog, FOG_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetFog() const { return GetBit(FOG_MASK); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFogFunction(FogFunction eFunc) { SetField(eFunc, FOG_FUNC_MASK, FOG_FUNC_POS); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FogFunction GetFogFunction() const { return (FogFunction)GetField(FOG_FUNC_MASK, FOG_FUNC_POS); }

    NiDeclareFlags(unsigned short); // 18
protected:
    float m_fDepth;   // 1C. Name src: Gamebryo 1.2.2.6
    NiColor m_kColor; // 20. Name src: Gamebryo 1.2.2.6

public:
    static char* GetViewerString(const char* pcPrefix, FogFunction eFunc);

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00740CF0 XB1.2.1 0x8263BC10 PC1.2 0x008FEFA0 PC1.1 0x007E65A0 PC1.0 0x007E63D0 XB1.0 ?.
    void CopyMembers(NiFogProperty* dest, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFogColor(const NiColor& kColor);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiColor& GetFogColor() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiFogProperty* GetDefault();
public:
    enum
    {
        MAX_POS = 3,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiFogProperty& kProp) const;
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFogProperty::SetFogColor(const NiColor& kColor)
{
    m_kColor = kColor;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiColor& NiFogProperty::GetFogColor() const
{
    return m_kColor;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiFogProperty::GetType()
{ 
    return NiProperty::FOG;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFogProperty* NiFogProperty::GetDefault()
{
    return ms_spDefault;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiFogProperty::IsEqualFast(const NiFogProperty& kProp) const
{
    return &kProp == this || (!kProp.GetFog() && !GetBit(FOG_MASK));
}

#endif
