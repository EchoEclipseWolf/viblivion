// File src: inferred.
// Ring buffer.
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKQUEUE_H
#define HK_SDK_COMMON_HKBASE_HTL_HKQUEUE_H
#include <hkbase/hkBase.h>
#include <hkbase/string/hkString.h>

// Type location src: FNV PDB.
template <typename T>
class hkQueue
{
public:
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkQueue() : m_head(0), m_tail(0), m_elementsInUse(0), m_data(0), m_capacity(0) {}
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE ~hkQueue()
    {
        if (m_capacity)
        {
            hkMemory::getInstance().deallocateChunk(m_data, m_capacity * sizeof(T), HK_MEMORY_CLASS_ARRAY);
        }
    }
    void setCapacity(int capacity);
    void enqueue(const T& element);

    int m_head;  // Name src: FNV PDB
    int m_tail;  // Name src: FNV PDB
    int m_elementsInUse;  // Name src: FNV PDB
    T* m_data;  // Name src: FNV PDB
    int m_capacity;  // Name src: FNV PDB
};

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
void hkQueue<T>::setCapacity(int capacity)
{
    if (m_capacity < capacity)
    {
        T* newData = static_cast<T*>(hkMemory::getInstance().allocateChunk(capacity * sizeof(T), HK_MEMORY_CLASS_ARRAY));
        if (m_data)
        {
            hkString::memCpy(newData, m_data, m_capacity * sizeof(T));
        }
        if (m_capacity)
        {
            hkMemory::getInstance().deallocateChunk(m_data, m_capacity * sizeof(T), HK_MEMORY_CLASS_ARRAY);
        }
        m_data = newData;
        m_capacity = capacity;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename T>
void hkQueue<T>::enqueue(const T& element)
{
    if (m_elementsInUse == m_capacity)
    {
        const int oldCapacity = m_capacity;
        const int numToMove = (m_tail == m_head) ? m_tail : 0;
        if (oldCapacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            const unsigned int requestedBytes = sizeof(T) * (numToMove + 2 * oldCapacity);
            unsigned int allocationBytes = 1;
            while (requestedBytes > allocationBytes)
            {
                allocationBytes <<= 1;
            }
            setCapacity(allocationBytes / sizeof(T));
        }
        int i = 0;
        if (numToMove)
        {
            for (i = 0; i < numToMove; ++i)
            {
                m_data[oldCapacity + i] = m_data[i];
            }
        }
        m_tail = oldCapacity + i;
    }
    else if (m_tail == m_capacity)
    {
        m_tail = 0;
    }
    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}

#endif
