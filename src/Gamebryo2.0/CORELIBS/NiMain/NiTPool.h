// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPool.h).
#ifndef GAMEBRYO_NITPOOL_H
#define GAMEBRYO_NITPOOL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTAllocSet.h"
#include <new>

// Allocation policy for object pools: array new/delete.
// Type location src: inferred.
template <class T> class NiTNewInterface
{
public:
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static T* Allocate(unsigned int count);
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Deallocate(T* array);
};

// Type location src: inferred.
template <class T, class TAlloc> class NiTPoolContainer
{
public:
    NiTPoolContainer(unsigned int size);
    ~NiTPoolContainer();
    T* GetObject(unsigned int index);
    void SetNext(NiTPoolContainer<T, TAlloc>* next);

protected:
    T* m_pkObjectArray;                       // 00. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiSize;                    // 04. Name src: Gamebryo 1.2.2.6
    NiTPoolContainer<T, TAlloc>* m_pkNext;    // 08. Name src: Gamebryo 1.2.2.6
};

// Type location src: OR PDB.
template <class T, class TAlloc> class NiTPool
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiTPool(unsigned int initialSize = 8)
        : m_uiCurrentSize(initialSize), m_uiInitialSize(initialSize),
          m_pkContainers(0)
    {
    }
    ~NiTPool();
    T* GetFreeObject();
    void ReleaseObject(T* object);
    void PurgeAllObjects();

protected:
    void CreateNewObjects(unsigned int size);

    NiTPrimitiveSet<T*> m_kFreeObjects;       // 00. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiCurrentSize;             // 0C. Name src: Gamebryo 1.2.2.6
    unsigned int m_uiInitialSize;             // 10. Name src: Gamebryo 1.2.2.6
    NiTPoolContainer<T, TAlloc>* m_pkContainers; // 14. Name src: Gamebryo 1.2.2.6
};

// Type location src: FNV PDB.
template <class T> class NiTObjectPool : public NiTPool<T, NiTNewInterface<T> >
{
public:
    NiTObjectPool(unsigned int initialSize = 8);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPool.inl"

#endif
