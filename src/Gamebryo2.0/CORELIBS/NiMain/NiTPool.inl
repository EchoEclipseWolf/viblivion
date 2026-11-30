// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTPool.inl).
// Inline functions of NiTPool.h; included at its end, like Gamebryo's NiTPool.inl.

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
T* NiTNewInterface<T>::Allocate(unsigned int count)
{
    return new T[count];
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
void NiTNewInterface<T>::Deallocate(T* array)
{
    delete[] array;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
NiTPoolContainer<T, TAlloc>::NiTPoolContainer(unsigned int size)
    : m_uiSize(size), m_pkNext(0)
{
    if (size > 0)
        m_pkObjectArray = new T[size];
    else
        m_pkObjectArray = 0;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
NiTPoolContainer<T, TAlloc>::~NiTPoolContainer()
{
    TAlloc::Deallocate(m_pkObjectArray);
    delete m_pkNext;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
T* NiTPoolContainer<T, TAlloc>::GetObject(unsigned int index)
{
    if (index >= m_uiSize)
        return 0;
    return &m_pkObjectArray[index];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
void NiTPoolContainer<T, TAlloc>::SetNext(NiTPoolContainer<T, TAlloc>* next)
{
    m_pkNext = next;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
NiTPool<T, TAlloc>::~NiTPool()
{
    m_kFreeObjects.RemoveAll();
    delete m_pkContainers;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825CA4D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template <class T, class TAlloc> inline
T* NiTPool<T, TAlloc>::GetFreeObject()
{
    if (m_kFreeObjects.GetSize() == 0)
    {
        CreateNewObjects(m_uiCurrentSize);
        m_uiCurrentSize *= 2;
    }
    T* object = m_kFreeObjects.GetAt(0);
    m_kFreeObjects.RemoveAt(0);
    return object;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
void NiTPool<T, TAlloc>::ReleaseObject(T* pkObject)
{
    m_kFreeObjects.AddUnique(pkObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
void NiTPool<T, TAlloc>::PurgeAllObjects()
{
    m_kFreeObjects.RemoveAll();
    delete m_pkContainers;
    m_pkContainers = 0;
    m_uiCurrentSize = m_uiInitialSize;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T, class TAlloc> inline
void NiTPool<T, TAlloc>::CreateNewObjects(unsigned int uiSize)
{
    NiTPoolContainer<T, TAlloc>* pkNewContainer =
        new NiTPoolContainer<T, TAlloc>(uiSize);
    for (unsigned int i = 0; i < uiSize; i++)
        m_kFreeObjects.Add(pkNewContainer->GetObject(i));
    pkNewContainer->SetNext(m_pkContainers);
    m_pkContainers = pkNewContainer;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
NiTObjectPool<T>::NiTObjectPool(unsigned int initialSize)
    : NiTPool<T, NiTNewInterface<T> >(initialSize)
{
}
