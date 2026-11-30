// File src: Gamebryo 2.3.0.1.
#ifndef GAMEBRYO_NITSET_H
#define GAMEBRYO_NITSET_H

#include "SDK/BSMemory/MemoryHeap.h"

// Unordered set (does not clear removed elements, so not for smart pointers).
// Type location src: inferred.
template <class T> class NiTMallocInterface
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static T* Allocate(unsigned int count)
    {
        return new T[count];
    }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Deallocate(T* array) { operator delete(array); }
};

// Type location src: Gamebryo 2.3.0.1.
template <class T, class TAlloc> class NiTAllocSet
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTAllocSet(unsigned int initialSize = 0)
    {
        if (initialSize > 0)
            m_pBase = TAlloc::Allocate(initialSize);
        else
            m_pBase = 0;
        m_uiAlloced = initialSize;
        m_uiUsed = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiTAllocSet() { TAlloc::Deallocate(m_pBase); }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetSize() const { return m_uiUsed; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetBase() const { return m_pBase; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T& GetAt(unsigned int index) { return m_pBase[index]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Add(const T& element)
    {
        if (m_uiUsed == m_uiAlloced)
            Realloc(m_uiAlloced > 0 ? (2 * m_uiAlloced) : 1);
        m_pBase[m_uiUsed++] = element;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    int Find(const T& element) const
    {
        unsigned int i;
        for (i = 0; i < m_uiUsed; i++)
        {
            if (m_pBase[i] == element)
                return i;
        }
        return -1;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddUnique(const T& element)
    {
        if (Find(element) == -1)
            Add(element);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAt(unsigned int index) { m_pBase[index] = m_pBase[--m_uiUsed]; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void OrderedRemoveAt(unsigned int index)
    {
        for (unsigned int ui = index; ui < m_uiUsed - 1; ui++)
            m_pBase[ui] = m_pBase[ui + 1];
        m_uiUsed--;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ReplaceAt(unsigned int index, const T& element)
    {
        if (index >= m_uiUsed)
            return;
        m_pBase[index] = element;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveAll() { m_uiUsed = 0; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Realloc() { Realloc(m_uiUsed); }

protected:
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Realloc(unsigned int newSize)
    {
        if (newSize != m_uiAlloced)
        {
            T* newBase;
            unsigned int i;
            if (newSize > 0)
            {
                newBase = TAlloc::Allocate(newSize);
                for (i = 0; i < m_uiUsed; i++)
                    newBase[i] = m_pBase[i];
            }
            else
                newBase = 0;
            TAlloc::Deallocate(m_pBase);
            m_pBase = newBase;
            m_uiAlloced = newSize;
        }
    }

    T* m_pBase;  // Name src: inferred
    unsigned int m_uiAlloced;  // Name src: inferred
    unsigned int m_uiUsed;  // Name src: inferred

private:
    NiTAllocSet(const NiTAllocSet&);
    NiTAllocSet& operator=(const NiTAllocSet&);
};

// Type location src: inferred.
template <class T> class NiTPrimitiveSet : public NiTAllocSet<T, NiTMallocInterface<T> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTPrimitiveSet(unsigned int initialSize = 0)
        : NiTAllocSet<T, NiTMallocInterface<T> >(initialSize) {}
};

typedef NiTPrimitiveSet<unsigned int> NiUnsignedIntSet;
typedef NiTPrimitiveSet<unsigned short> NiUnsignedShortSet;
typedef NiTPrimitiveSet<float> NiFloatSet;

#endif
