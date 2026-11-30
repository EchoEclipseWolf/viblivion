// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTSet.h).
#ifndef GAMEBRYO_NITSET_CLASS_H
#define GAMEBRYO_NITSET_CLASS_H

// Gamebryo unordered set: base, allocated count, used count.
// Type location src: OR PDB.
// CLASS NiTSet. Name src: Gamebryo 1.2.2.6
template <class T>
class NiTSet
{
public:
    NiTSet(unsigned int uiInitialSize = 0);
    ~NiTSet();
    unsigned int GetSize() const;
    T* GetBase() const;
    const T& GetAt(unsigned int uiIndex) const;
    T& GetAt(unsigned int uiIndex);
    void Add(const T& element);
    void AddUnique(const T& element);
    void RemoveAt(unsigned int uiIndex);
    void OrderedRemoveAt(unsigned int uiIndex);
    void ReplaceAt(unsigned int uiIndex, const T& element);
    void RemoveAll();
    void Realloc();
    int Find(const T& element) const;

protected:
    void Realloc(unsigned int uiNewSize);

public:
    T* m_pBase;                 // 00. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiAlloced;   // 04. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiUsed;      // 08. Name src: Gamebryo 1.2.2.6
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTSet.inl"

#endif
