// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTArray.h).
#ifndef GAMEBRYO_NITARRAY_H
#define GAMEBRYO_NITARRAY_H

// Gamebryo growable array of plain values.
// CLASS NiTPrimitiveArray. Name src: Gamebryo 2.3.0.1
// Translation units whose SetAt calls carry no EH frame define this to
// __declspec(nothrow) before inclusion.

// Type location src: FNV PDB.
template <class T>
class NiTPrimitiveArray
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0);
    ~NiTPrimitiveArray();
    void SetSize(unsigned int maxSize);

    void Add(const T& element);

    unsigned int GetSize() const;
    const T& GetAt(unsigned int index) const;
    T& GetAt(unsigned int index);
    void RemoveAll();

    int Find(const T& element) const;

    T* m_pBase;                 // 00. Name src: inferred
    unsigned int m_uiMaxSize;   // 04. Name src: inferred
    unsigned int m_uiSize;      // 08. Name src: inferred
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTSet.h"

// Gamebryo array with 16-bit counts and a virtual destructor.
// Type location src: OR PDB.
// CLASS NiTArray. Name src: EXE
template <class T>
class NiTArray
{
public:
    void SetGrowBy(unsigned int blockSize);
    NiTArray(unsigned int maxSize = 0, unsigned int blockSize = 1);
    virtual ~NiTArray();

    void SetSize(unsigned int size);
    void SetAt(unsigned int index, const T& element);
    unsigned int SetAtGrow(unsigned int index, const T& element);
    unsigned int Add(const T& element);
    unsigned int AddFirstEmpty(const T& element);
    // Clears the first slot holding the element; returns its index or -1.
    // Out of line per instantiation.
    unsigned int Remove(const T& element);
    const T& GetAt(unsigned int index) const;
    unsigned int GetSize() const;
    unsigned int GetEffectiveSize() const;
    unsigned int GetAllocatedSize() const;
    void RemoveAll();
    T RemoveAt(unsigned int index);
    T RemoveAtAndFill(unsigned int index);
    // Drops trailing empty slots from the used size.
    void UpdateSize();
    // Moves the used slots to the front and shrinks the storage to them.
    void Compact();
    T RemoveEnd();

    T* m_pBase;                         // 04. Name src: Gamebryo 1.2.2.6
    unsigned short m_usMaxSize;         // 08. Name src: Gamebryo 2.3.0.1
    unsigned short m_usSize;            // 0A. Name src: Gamebryo 2.3.0.1
    unsigned short m_usESize;           // 0C. Name src: Gamebryo 2.3.0.1
    unsigned short m_usGrowBy;       // 0E. Name src: FNV PDB
};

// The member bodies are visible to every user, as in the SDK: callers then know that
// SetAt/SetSize/AddFirstEmpty leave their by-reference temporaries untouched.
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.inl"

#endif
