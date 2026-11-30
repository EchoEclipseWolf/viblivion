// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h).
#ifndef GAMEBRYO_NIQUATTRANSFORM_H
#define GAMEBRYO_NIQUATTRANSFORM_H

#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
class NiStream;

// Type location src: OR PDB.
// CLASS NiQuatTransform. Name src: Gamebryo 1.2.2.6
class NiQuatTransform
{
    friend class NiBlendTransformInterpolator;
    friend class NiTransformInterpolator;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiQuaternion& GetRotate() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetScale() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const NiPoint3& GetTranslate() const;
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00470AB0 XB1.2.1 ? PC1.2 0x004709A0 PC1.1 0x00469BA0 PC1.0 0x00469C80 XB1.0 ?.
    NiQuatTransform();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiQuatTransform(const NiPoint3& translate, const NiQuaternion& rotate, float scale);
protected:
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;
public:
    bool operator==(const NiQuatTransform& kTransform) const;
    bool operator!=(const NiQuatTransform& other) const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006CBAD0 XB1.2.1 0x82671040 PC1.2 0x00966820 PC1.1 0x00723850 PC1.0 0x00723AD0 XB1.0 ?.
    void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CB990 XB1.2.1 0x82670F18 PC1.2 0x009666E0 PC1.1 0x00723710 PC1.0 0x00723990 XB1.0 ?.
    void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBA90 XB1.2.1 0x82670EA8 PC1.2 0x009667E0 PC1.1 0x00723810 PC1.0 0x00723A90 XB1.0 ?.
    void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CB3C0 XB1.2.1 0x826707B8 PC1.2 0x00966110 PC1.1 0x00723160 PC1.0 0x007233E0 XB1.0 ?.
    void Invert(NiQuatTransform& kDest) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CB4D0 XB1.2.1 0x826708F0 PC1.2 0x00966220 PC1.1 0x00723250 PC1.0 0x007234D0 XB1.0 ?.
    void HierInvert(NiQuatTransform& kDest) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CB640 XB1.2.1 0x82670A80 PC1.2 0x00966390 PC1.1 0x007233B0 PC1.0 0x00723630 XB1.0 ?.
    NiQuatTransform HierApply(const NiQuatTransform& kTransform) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006CB820 XB1.2.1 0x82670CC8 PC1.2 0x00966570 PC1.1 0x00723590 PC1.0 0x00723810 XB1.0 ?.
    NiQuatTransform operator*(const NiQuatTransform& kTransform) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00470B00 XB1.2.1 ? PC1.2 0x004709F0 PC1.1 0x00469BF0 PC1.0 0x00469CD0 XB1.0 ?.
    bool IsTranslateValid() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsRotateValid() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsScaleValid() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006C34D0 XB1.2.1 ? PC1.2 0x0095E720 PC1.1 0x006FEED0 PC1.0 0x006FF080 XB1.0 ?.
    void MakeInvalid();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006CBC10 XB1.2.1 0x8266FE98 PC1.2 0x00966960 PC1.1 0x00723980 PC1.0 0x00723C00 XB1.0 ?.
    bool IsTransformInvalid() const;
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00471390 XB1.2.1 0x821A2630 PC1.2 0x004712A0 PC1.1 0x0046A270 PC1.0 0x0046A300 XB1.0 ?.
    void SetTranslate(const NiPoint3& kTranslate);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00471430 XB1.2.1 0x821A2720 PC1.2 0x00471340 PC1.1 0x0046A310 PC1.0 0x0046A3A0 XB1.0 ?.
    void SetRotate(const NiQuaternion& kRotate);
    // Name src: Gamebryo 1.2.2.6
    void SetRotate(const NiMatrix3& kRotate);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00471560 XB1.2.1 0x821A2858 PC1.2 0x00471470 PC1.1 0x0046A3F0 PC1.0 0x0046A480 XB1.0 ?.
    void SetScale(float fScale);

protected:
    NiPoint3 m_kTranslate;       // 00. Name src: Gamebryo 1.2.2.6
    NiQuaternion m_kRotate;     // 0C. Name src: Gamebryo 1.2.2.6
    float m_fScale;             // 1C. Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTranslateValid(bool bValid);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotateValid(bool bValid);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScaleValid(bool bValid);
};

#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.inl"

#endif
