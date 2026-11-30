// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h).
#ifndef GAMEBRYO_NITEXTURINGPROPERTY_H
#define GAMEBRYO_NITEXTURINGPROPERTY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureTransform.h"

class NiPersistentSrcTextureRendererData;

// Type location src: OR PDB.
// CLASS NiTexturingProperty. Name src: EXE
class NiTexturingProperty : public NiProperty
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00704A60 XB1.2.1 0x825FBCA8 PC1.2 0x008D0100 PC1.1 0x006FA500 PC1.0 0x006FA730 XB1.0 ?.
    static NiObject* CreateObject();
    // Out-of-line copy of SetBaseTexture.
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x004057B0 XB1.2.1 0x8211B608 PC1.2 0x00405770 PC1.1 0x004050E0 PC1.0 0x00405130 XB1.0 ?.
    void SetBaseTexture(NiTexture* pkTexture);

    // Type location src: OR PDB.
    enum FilterMode
    {
        FILTER_NEAREST, FILTER_BILERP, FILTER_TRILERP,
        FILTER_NEAREST_MIPNEAREST, FILTER_NEAREST_MIPLERP,
        FILTER_BILERP_MIPNEAREST, FILTER_MAX_MODES
    };
    // Type location src: OR PDB.
    enum ClampMode
    {
        CLAMP_S_CLAMP_T, CLAMP_S_WRAP_T, WRAP_S_CLAMP_T,
        WRAP_S_WRAP_T, CLAMP_MAX_MODES
    };
    // Type location src: OR PDB.
    enum ApplyMode
    {
        APPLY_REPLACE, APPLY_DECAL, APPLY_MODULATE,
        APPLY_REPLACE_AND_ALPHA, APPLY_MODULATE_2X,
        APPLY_MODULATE_4X, APPLY_ADD, APPLY_MAX_MODES
    };

    void SetBaseClampMode(ClampMode eMode);

    // Type location src: OR PDB.
    // CLASS Map. Name src: Gamebryo 1.2.2.6
    class Map
    {
        NiDeclareFlags(unsigned short);
    public:
        // Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
        // FUNCTION PC1.2.1 0x00704100 XB1.2.1 ? PC1.2 0x008CF7A0 PC1.1 0x006F9C30 PC1.0 0x006F9E20 XB1.0 ?.
        Map();
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Map(NiTexture* texture, UInt32 index) : m_uFlags(0), m_spTexture(texture), m_pkTextureTransform(0)
        {
            m_uFlags = (m_uFlags & 0xF100) | (WRAP_S_WRAP_T << 12);
            m_uFlags = (m_uFlags & 0xF0FF) | (FILTER_BILERP << 8);
        }
        // FUNCTION PC1.2.1 0x00704130 XB1.2.1 ? PC1.2 0x008CF7D0 PC1.1 0x006F9C60 PC1.0 0x006F9E50 XB1.0 ?.
        Map(NiTexture* texture, UInt32 index, UInt32 clampMode,
            UInt32 filterMode, NiTextureTransform* transform);
        // Args src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x00704190 XB1.2.1 0x825FC128 PC1.2 0x008CF830 PC1.1 0x006F9CC0 PC1.0 0x006F9EB0 XB1.0 ?.
        Map(const Map& kObj);
        virtual ~Map();
        // Name & args src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 0x007052F0 XB1.2.1 0x825FD648 PC1.2 0x008D0990 PC1.1 0x006FAD90 PC1.0 0x006FAFE0 XB1.0 ?.
        virtual void LoadBinary(NiStream& stream);
        // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
        // FUNCTION PC1.2.1 0x007054D0 XB1.2.1 0x825FD8C0 PC1.2 0x008D0B70 PC1.1 0x006FAF60 PC1.0 0x006FB1B0 XB1.0 ?.
        virtual void SaveBinary(NiStream& stream);
        bool operator==(const Map& kObj) const;
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool operator!=(const Map& kObj) const { return !(*this == kObj); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsEqual(Map* pObject);
        // Name src: OR PDB. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 F0x00405710 XB1.2.1 ? PC1.2 F0x004056D0 PC1.1 F0x00405090 PC1.0 F0x004050E0 XB1.0 ?.
        void SetTexture(NiTexture* pkTexture) { m_spTexture = pkTexture; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiTexture* GetTexture() const { return m_spTexture; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        NiTextureTransform* GetTextureTransform()
        { return m_pkTextureTransform; }
        // Name src: Gamebryo 1.2.2.6.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        const NiTextureTransform* GetTextureTransform() const
        { return m_pkTextureTransform; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetTextureTransform(NiTextureTransform* transform)
        { m_pkTextureTransform = transform; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ClampMode GetClampMode() const
        { return (ClampMode)GetField(CLAMPMODE_MASK, CLAMPMODE_POS); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetClampMode(ClampMode eClampMode)
        { SetField(eClampMode, CLAMPMODE_MASK, CLAMPMODE_POS); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        FilterMode GetFilterMode() const
        { return (FilterMode)(UInt8)GetField(FILTERMODE_MASK, FILTERMODE_POS); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetFilterMode(FilterMode eFilterMode)
        { SetField(eFilterMode, FILTERMODE_MASK, FILTERMODE_POS); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        unsigned int GetTextureIndex() const
        { return GetField(TEXCOORD_MASK, TEXCOORD_POS); }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        void SetTextureIndex(unsigned int uiIndex)
        { SetField(uiIndex, TEXCOORD_MASK, TEXCOORD_POS); }
    protected:
        // flags
        enum
        {
            TEXCOORD_MASK   = 0x00FF,
            TEXCOORD_POS    = 0,
            FILTERMODE_MASK = 0x0F00,
            FILTERMODE_POS  = 8,
            CLAMPMODE_MASK  = 0x3000,
            CLAMPMODE_POS   = 12
        };

        // m_uFlags                         // 04
        NiPointer<NiTexture> m_spTexture;    // 08. Name src: Gamebryo 1.2.2.6
        NiTextureTransform* m_pkTextureTransform; // 0C. Name src: Gamebryo 1.2.2.6
    };

    // Type location src: OR PDB.
    // CLASS BumpMap. Name src: Gamebryo 1.2.2.6
    class BumpMap : public Map
    {
    public:
        // FUNCTION PC1.2.1 F0x00705810 XB1.2.1 ? PC1.2 F0x008D0EB0 PC1.1 F0x006FB280 PC1.0 F0x006FAFC0 XB1.0 ?.
        BumpMap();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~BumpMap() {}
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007055F0 XB1.2.1 0x825FDA00 PC1.2 0x008D0C90 PC1.1 0x006FB080 PC1.0 0x006FB2D0 XB1.0 ?.
        virtual void LoadBinary(NiStream& kStream);
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007056C0 XB1.2.1 0x825FDB00 PC1.2 0x008D0D60 PC1.1 0x006FB140 PC1.0 0x006FB390 XB1.0 ?.
        virtual void SaveBinary(NiStream& kStream);
        bool operator==(const BumpMap& kObj) const;
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsEqual(BumpMap* pkObject);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetLumaScale() const { return m_fLumaScale; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetLumaOffset() const { return m_fLumaOffset; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetBumpMat00() const { return m_fBumpMat00; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetBumpMat01() const { return m_fBumpMat01; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetBumpMat10() const { return m_fBumpMat10; }
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        float GetBumpMat11() const { return m_fBumpMat11; }
    protected:
        float m_fLumaScale;  // Name src: Gamebryo 1.2.2.6
        float m_fLumaOffset;  // Name src: Gamebryo 1.2.2.6
        float m_fBumpMat00;  // Name src: Gamebryo 1.2.2.6
        float m_fBumpMat01;  // Name src: Gamebryo 1.2.2.6
        float m_fBumpMat10;  // Name src: Gamebryo 1.2.2.6
        float m_fBumpMat11;  // Name src: Gamebryo 1.2.2.6
    };

    // Type location src: OR PDB.
    // CLASS ShaderMap. Name src: Gamebryo 1.2.2.6
    class ShaderMap : public Map
    {
    public:
        // FUNCTION PC1.2.1 F0x00705810 XB1.2.1 ? PC1.2 F0x008D0EB0 PC1.1 F0x006FB280 PC1.0 F0x006FAFC0 XB1.0 ?.
        ShaderMap();
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ~ShaderMap() {}
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x00705790 XB1.2.1 0x825FDC00 PC1.2 0x008D0E30 PC1.1 0x006FB200 PC1.0 0x006FB450 XB1.0 ?.
        virtual void LoadBinary(NiStream& kStream);
        // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
        // FUNCTION PC1.2.1 0x007057D0 XB1.2.1 0x825FDC60 PC1.2 0x008D0E70 PC1.1 0x006FB240 PC1.0 0x006FB490 XB1.0 ?.
        virtual void SaveBinary(NiStream& kStream);
        bool operator==(const ShaderMap& kObj) const;
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        bool IsEqual(ShaderMap* pkObject);
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        UInt32 GetID() const { return m_uiID; }
    protected:
        UInt32 m_uiID;  // Name src: Gamebryo 1.2.2.6
    };

    typedef NiTArray<ShaderMap*> ShaderMapArray;

    // FUNCTION PC1.2.1 0x007043B0 XB1.2.1 0x825FB498 PC1.2 0x008CFA50 PC1.1 0x006F9F20 PC1.0 0x006FA150 XB1.0 ?.
    NiTexturingProperty();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00704800 XB1.2.1 0x825FB920 PC1.2 0x008CFEA0 PC1.1 0x006FA2D0 PC1.0 0x006FA500 XB1.0 ?.
    NiTexturingProperty(NiPixelData* pkPixelData);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the file name constructor also takes persistent source texture data.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006FA0A0 PC1.0 0x006FA2D0 XB1.0 ?.
    NiTexturingProperty(const char* filename);
#else
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00704530 XB1.2.1 0x825FB608 PC1.2 0x008CFBD0 PC1.1 - PC1.0 - XB1.0 ?.
    NiTexturingProperty(const char* filename,
        NiPersistentSrcTextureRendererData* rendererData);
#endif
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00705240 XB1.2.1 0x825FC080 PC1.2 0x008D08E0 PC1.1 0x006FACF0 PC1.0 0x006FAF20 XB1.0 ?.
    static void _SDMInit();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007040C0 XB1.2.1 ? PC1.2 0x008CF760 PC1.1 0x006F9BF0 PC1.0 0x006F9DE0 XB1.0 ?.
    static void _SDMShutdown();
protected:
    // GLOBAL PC1.2.1 0x00B3F974 XB1.2.1 ? PC1.2 0x00BA4874 PC1.1 0x00B61F20 PC1.0 0x00B4829C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static NiPointer<NiTexturingProperty> ms_spDefault;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00703D60 XB1.2.1 0x825FAF18 PC1.2 0x008CF400 PC1.1 0x006F9870 PC1.0 0x006F9A60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007062F0 XB1.2.1 0x825FDF20 PC1.2 0x008D1990 PC1.1 0x006FBE10 PC1.0 0x006FC000 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00704AD0 XB1.2.1 0x825FC348 PC1.2 0x008D0170 PC1.1 0x006FA560 PC1.0 0x006FA790 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00703EC0 XB1.2.1 0x825FBCF0 PC1.2 0x008CF560 PC1.1 0x006F99F0 PC1.0 0x006F9BE0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00704030 XB1.2.1 0x825FBE08 PC1.2 0x008CF6D0 PC1.1 0x006F9B60 PC1.0 0x006F9D50 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00704FA0 XB1.2.1 0x825FC928 PC1.2 0x008D0640 PC1.1 0x006FAA10 PC1.0 0x006FAC40 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_eApply -> m_uFlags; m_eApply -> m_uFlags).
    // FUNCTION PC1.2.1 0x00705150 XB1.2.1 0x825FBF08 PC1.2 0x008D07F0 PC1.1 0x006FABD0 PC1.0 0x006FAE00 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00703C80 XB1.2.1 0x825FAE08 PC1.2 0x008CF320 PC1.1 0x006F9790 PC1.0 0x006F9980 XB1.0 ?.
    virtual ~NiTexturingProperty();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual int Type() const;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00705B20 XB1.2.1 0x825FCB48 PC1.2 0x008D11C0 PC1.1 0x006FB5A0 PC1.0 0x006FB790 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);

    static char* GetViewerString(const char* pcPrefix, ApplyMode eMode);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00703A70 XB1.2.1 0x825FAFB0 PC1.2 0x008CF110 PC1.1 0x006F9590 PC1.0 0x006F9780 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, ClampMode eMode);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00703B20 XB1.2.1 0x825FB070 PC1.2 0x008CF1C0 PC1.1 0x006F9630 PC1.0 0x006F9820 XB1.0 ?.
    static char* GetViewerString(const char* pcPrefix, FilterMode eMode);

    enum
    {
        BASE_INDEX,
        DARK_INDEX,
        DETAIL_INDEX,
        GLOSS_INDEX,
        GLOW_INDEX,
        BUMP_INDEX,
        DECAL_BASE
    };

    NiDeclareFlags(unsigned short);  // 18
protected:
    NiTArray<Map*> m_kMaps;          // 1C. Name src: Gamebryo 1.2.2.6
    ShaderMapArray* m_pkShaderMaps;  // 2C. Name src: Gamebryo 1.2.2.6

public:
    // flags
    enum
    {
        MULTITEXTURE_MASK   = 0x0001,
        APPLYMODE_MASK      = 0x000E,
        APPLYMODE_POS       = 1,
        DECALCOUNT_MASK     = 0x0FF0,
        DECALCOUNT_POS      = 4
    };

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ApplyMode GetApplyMode() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetApplyMode(ApplyMode eMode);
    void SetBaseFilterMode(FilterMode eMode);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsMultiTexture() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDecalMapCount() const;
protected:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void IncrementDecalCount();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void InitializeDecalCount();
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DecrementDecalCount();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00703D70 XB1.2.1 0x825FAF28 PC1.2 0x008CF410 PC1.1 0x006F9880 PC1.0 0x006F9A70 XB1.0 ?.
    void SetMultiTexture(Map* pkMap);
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
    // FUNCTION PC1.2.1 0x00703DC0 XB1.2.1 0x825FBB80 PC1.2 0x008CF460 PC1.1 0x006F98D0 PC1.0 0x006F9AC0 XB1.0 ?.
    void SetDecalMap(UInt32 uiIndex, Map* pkMap);
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetMapAt(UInt32 index) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetDecalMap(unsigned int uiIndex) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetDecalMap(unsigned int uiIndex);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetBaseMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetBaseMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821FF5C0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBaseMap(Map* pkMap);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetDarkMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetDarkMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetDetailMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetDetailMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetGlossMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetGlossMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const Map* GetGlowMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Map* GetGlowMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const BumpMap* GetBumpMap() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BumpMap* GetBumpMap();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const ShaderMap* GetShaderMap(UInt32 uiIndex) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1920 XB1.2.1 ? PC1.2 0x008B0390 PC1.1 0x0073DEB0 PC1.0 0x0073E060 XB1.0 ?.
    ShaderMap* GetShaderMap(UInt32 uiIndex);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006D1950 XB1.2.1 ? PC1.2 0x0096C610 PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetShaderArrayCount() const;

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00705860 XB1.2.1 0x825FDCC0 PC1.2 0x008D0F00 PC1.1 0x006FB2E0 PC1.0 0x006FB4D0 XB1.0 ?.
    void CopyMembers(
        NiTexturingProperty* destination, NiCloningProcess& cloning);

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetShaderMapCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEqualFast(const NiTexturingProperty& kProp) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static int GetType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiTexturingProperty* GetDefault();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTexture* GetBaseTexture() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ClampMode GetBaseClampMode() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetBaseTextureIndex() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTextureTransform* GetBaseTextureTransform() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBaseTextureTransform(NiTextureTransform* pkTransform);
    typedef NiTArray<Map*> NiMapArray;
    typedef NiTArray<ShaderMap*> NiShaderMapArray;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiTArray<NiTexturingProperty::Map *>& GetMaps() const { return m_kMaps; }

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetDecalArrayCount() const;

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBaseTextureIndex(unsigned int uiIndex);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBumpMap(BumpMap* pkMap);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDarkMap(Map* pkMap);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDetailMap(Map* pkMap);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGlossMap(Map* pkMap);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGlowMap(Map* pkMap);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMap(unsigned int uiIndex, Map* pkMap);

    // Name src: OR PDB.
    void SetShaderMap(unsigned int uiIndex, ShaderMap* pkMap);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.inl"

#endif
