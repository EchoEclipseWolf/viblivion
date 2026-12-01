// File src: Gamebryo 2.3.0.1.
#ifndef GAMEBRYO_NITARRAYIMPL_H
#define GAMEBRYO_NITARRAYIMPL_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Types.h"

// Out-of-line NiTArray members. The retail code calls these through shared
// functions, so they are only visible to the translation units that
// instantiate them; every other unit sees plain declarations.
// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiTArray<T>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T empty(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != empty)
            ++m_usESize;
    }
    else if (element != empty)
    {
        if (m_pBase[uiIndex] == empty)
            ++m_usESize;
    }
    else if (m_pBase[uiIndex] != empty)
    {
        --m_usESize;
    }
    m_pBase[uiIndex] = element;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiTArray<T>::SetSize(unsigned int uiMaxSize)
{
    if (uiMaxSize == m_usMaxSize)
        return;
    unsigned short i;
    if (uiMaxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(uiMaxSize); i < m_usSize; i++)
        {
            if (m_pBase[i] != T(0))
            {
                m_pBase[i] = T(0);
                m_usESize--;
            }
        }
        m_usSize = static_cast<unsigned short>(uiMaxSize);
    }
    T* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(uiMaxSize);
    if (uiMaxSize > 0)
    {
        m_pBase = new T[m_usMaxSize];
        for (i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; i++)
            m_pBase[i] = T(0);
    }
    else
    {
        m_pBase = 0;
    }
    delete[] pSaveBase;
}

// Name src: inferred. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
unsigned int NiTArray<T>::AddFirstEmpty(const T& element)
{
    if (element == 0)
        return 0xffffffff;

    for (unsigned short i = 0; i < m_usSize; i++)
    {
        if (m_pBase[i] == 0)
        {
            m_pBase[i] = element;
            m_usESize++;
            return i;
        }
    }
    return Add(element);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline void NiTArray<T>::UpdateSize()
{
    while (m_usSize > 0)
    {
        if (m_pBase[m_usSize - 1] != T(0))
            break;
        --m_usSize;
    }
}


// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void NiTArray<T>::Compact()
{
    if (m_usESize == m_usSize)
        return;

    if (m_usESize)
    {
        UInt16 i;
        UInt32 j;
        for (i = 0, j = 0; i < m_usSize; i++)
        {
            if (m_pBase[i])
            {
                if (m_pBase[(UInt16)j] != m_pBase[i])
                    m_pBase[(UInt16)j] = m_pBase[i];
                j++;
            }
        }
    }

    T* pSaveBase = m_pBase;
    m_usMaxSize = m_usSize = m_usESize;
    if (m_usMaxSize > 0)
    {
        m_pBase = new T[m_usMaxSize];
        for (UInt16 i = 0; i < m_usSize; i++)
            m_pBase[i] = pSaveBase[i];
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

#endif
