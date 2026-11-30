// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h).
#ifndef GAMEBRYO_NISCREENTEXTURE_H
#define GAMEBRYO_NISCREENTEXTURE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"

class NiGeometryBufferData;
class NiTexturingProperty;

// The complete behavior remains in the screen-texture recovery family.  This
// target layout promotes the renderer-data boundary used by geometry groups.
// Type location src: OR PDB.
// CLASS NiScreenTexture. Name src: EXE
class NiScreenTexture : public NiObject
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DF50 XB1.2.1 0x82639B78 PC1.2 0x0090B4F0 PC1.1 0x007E4A20 PC1.0 0x007E4880 XB1.0 ?.
    static NiObject* CreateObject();
    // Type location src: inferred.
    // CLASS ScreenRect. Name src: Gamebryo 1.2.2.6
    class ScreenRect
    {
    public:
        SInt16 m_sPixTop;  // Name src: Gamebryo 1.2.2.6
        SInt16 m_sPixLeft;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usPixWidth;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usPixHeight;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usTexTop;  // Name src: Gamebryo 1.2.2.6
        UInt16 m_usTexLeft;  // Name src: Gamebryo 1.2.2.6
        NiColorA m_kColor;  // Name src: Gamebryo 1.2.2.6
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073DE40 XB1.2.1 ? PC1.2 0x0090B3E0 PC1.1 0x007E4930 PC1.0 0x007E4790 XB1.0 ?.
    NiDeclareRTTI;
protected:
    // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0073DE50 XB1.2.1 ? PC1.2 0x0090B3F0 PC1.1 0x007E4940 PC1.0 0x007E47A0 XB1.0 ?.
    NiScreenTexture();
public:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DEB0 XB1.2.1 0x82639AE0 PC1.2 0x0090B450 PC1.1 0x007E4990 PC1.0 0x007E47F0 XB1.0 ?.
    virtual ~NiScreenTexture();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E5B0 XB1.2.1 0x8263A268 PC1.2 0x0090BB50 PC1.1 0x007E5070 PC1.0 0x007E4ED0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E2B0 XB1.2.1 0x82639F38 PC1.2 0x0090B850 PC1.1 0x007E4D70 PC1.0 0x007E4BD0 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DFC0 XB1.2.1 0x82639BF8 PC1.2 0x0090B560 PC1.1 0x007E4A80 PC1.0 0x007E48E0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E020 XB1.2.1 0x82639968 PC1.2 0x0090B5C0 PC1.1 0x007E4AE0 PC1.0 0x007E4940 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E440 XB1.2.1 0x8263A0C0 PC1.2 0x0090B9E0 PC1.1 0x007E4F00 PC1.0 0x007E4D60 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0073E050 XB1.2.1 0x82639C48 PC1.2 0x0090B5F0 PC1.1 0x007E4B10 PC1.0 0x007E4970 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073DD60 XB1.2.1 ? PC1.2 0x0090B300 PC1.1 0x007E4860 PC1.0 0x007E46C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pStrings);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryBufferData* GetRendererData() const { return m_pkBuffData; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRendererData(NiGeometryBufferData* data) { m_pkBuffData = data; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkAsChanged(UInt16 flags) { m_usDirtyFlags = flags; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetDirtyFlags() const { return m_usDirtyFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetNumScreenRects() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const ScreenRect& GetScreenRect(UInt32 index) const
    { return m_kScreenRects.GetAt(index); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ScreenRect& GetScreenRect(UInt32 index)
    { return m_kScreenRects.GetAt(index); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturingProperty* GetTexturingProperty() const { return m_spTexProp; }

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0073E150 XB1.2.1 0x82639E48 PC1.2 0x0090B6F0 PC1.1 0x007E4C10 PC1.0 0x007E4A70 XB1.0 ?.
    void CopyMembers(NiScreenTexture* dest, NiCloningProcess& cloning);

    NiTSet<ScreenRect> m_kScreenRects;   // 08. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTexturingProperty> m_spTexProp; // 14. Name src: Gamebryo 1.2.2.6
    UInt16 m_usDirtyFlags;               // 18. Name src: Gamebryo 1.2.2.6
    NiGeometryBufferData* m_pkBuffData;  // 1C. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTexture(NiTexture* pkTexture);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClampMode(NiTexturingProperty::ClampMode eClampMode);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturingProperty::ApplyMode GetApplyMode() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetApplyMode(NiTexturingProperty::ApplyMode eApplyMode);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetRevisionID() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearRevisionID();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetTexture() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexturingProperty::ClampMode GetClampMode() const;
public:
    enum
    {
        VERTEX_MASK = 1,
        TEXTURE_MASK = 2,
        COLOR_MASK = 4,
        RECTANGLE_COUNT_MASK = 8,
        EVERYTHING_MASK = 15,
    };
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexture* NiScreenTexture::GetTexture() const
{
    return m_spTexProp->GetBaseTexture();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::ClampMode NiScreenTexture::GetClampMode() const
{
    return m_spTexProp->GetBaseClampMode();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiScreenTexture::GetNumScreenRects() const
{
    return m_kScreenRects.GetSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenTexture::SetTexture(NiTexture* pkTexture)
{
    m_spTexProp->SetBaseTexture(pkTexture);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenTexture::SetClampMode(
    NiTexturingProperty::ClampMode eClampMode)
{
    m_spTexProp->SetBaseClampMode(eClampMode);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::ApplyMode NiScreenTexture::GetApplyMode() const
{
    return m_spTexProp->GetApplyMode();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenTexture::SetApplyMode(
    NiTexturingProperty::ApplyMode eApplyMode)
{
    m_spTexProp->SetApplyMode(eApplyMode);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiScreenTexture::GetRevisionID() const
{
    return m_usDirtyFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiScreenTexture::ClearRevisionID()
{
    m_usDirtyFlags = 0;
}

#endif
