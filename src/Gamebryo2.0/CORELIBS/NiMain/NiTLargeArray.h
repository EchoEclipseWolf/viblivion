// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h).
#ifndef GAMEBRYO_NITLARGEARRAY_H
#define GAMEBRYO_NITLARGEARRAY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Types.h"

// Large-index counterpart to NiTArray. The executable layout agrees with the
// Gamebryo CoreLibs family and the Oblivion xOBSE boundary.
// Type location src: OR PDB.
// CLASS NiTLargeArray. Name src: EXE
template <class T>
class NiTLargeArray
{
public:
    NiTLargeArray();
    NiTLargeArray(UInt32 maxSize, UInt32 growBy);

    virtual ~NiTLargeArray();

    UInt32 Add(const T& element);
    UInt32 SetAtGrow(UInt32 index, const T& element);
    void SetSize(UInt32 size);
    void SetAt(UInt32 index, const T& element);
    void RemoveAll();
    T RemoveAt(UInt32 index);
    UInt32 GetSize() const;
    UInt32 GetEffectiveSize() const;
    void SetGrowBy(UInt32 growBy);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005A56F0 XB1.2.1 0x8216FCB8 PC1.2 0x005A5560 PC1.1 0x0048D6E0 PC1.0 0x0048DA00 XB1.0 ?.
    void Compact();

    T* m_pBase;                         // 04. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiMaxSize;                 // 08. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiSize;                    // 0C. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiESize;                   // 10. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiGrowBy;                  // 14. Name src: FNV PDB
};

// Type location src: OR PDB.
// CLASS NiTLargeArray. Name src: EXE
template <>
class NiTLargeArray<NiPointer<NiObject> >
{
public:
    NiTLargeArray();
    NiTLargeArray(UInt32 maxSize, UInt32 growBy);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline __declspec(nothrow) virtual ~NiTLargeArray()
    {
        delete[] m_pBase;
    }

    // Defined in NiTLargeArray.inl.
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x008BCD40 XB1.2.1 0x825A4CE8 PC1.2 0x00715100 PC1.1 0x00706650 PC1.0 0x0078E590 XB1.0 ?.
    void SetAt(UInt32 index, const NiPointer<NiObject>& object);
    void RemoveAll();
    void SetSize(UInt32 uiMaxSize);
    UInt32 GetSize() const;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetAllocatedSize() const;
    NiObject* GetAt(UInt32 index) const;

    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Add(const NiPointer<NiObject>& object);

    NiPointer<NiObject>* m_pBase; // 04. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiMaxSize;          // 08. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiSize;             // 0C. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiESize;            // 10. Name src: Gamebryo 2.3.0.1
    UInt32 m_uiGrowBy;        // 14. Name src: FNV PDB
};

#if DECOMP_LTCG
class TESForm;
class TESObjectCELL;
template <> void NiTLargeArray<TESForm*>::SetSize(UInt32 maxSize);
template <> UInt32 NiTLargeArray<TESObjectCELL*>::SetAtGrow(UInt32 index, TESObjectCELL* const& element);
#endif

#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.inl"

#endif
