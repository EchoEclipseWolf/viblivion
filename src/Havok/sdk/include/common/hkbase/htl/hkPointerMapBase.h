// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkPointerMapBase.h).
#ifndef HK_SDK_COMMON_HKBASE_HTL_HKPOINTERMAPBASE_H
#define HK_SDK_COMMON_HKBASE_HTL_HKPOINTERMAPBASE_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class Dummy;

// Havok 3.1: class template, explicitly instantiated for hkUlong in hkPointerMapBase.cpp. Iterators are slot indices
// disguised as Dummy*.
// Type location src: TDU PDB.
template <typename T>
class hkPointerMapBase
{
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_BASE_CLASS, hkPointerMapBase<T>)  /* memory class from directory: verify */
    hkPointerMapBase();
    ~hkPointerMapBase();
    Dummy* getIterator() const;
    T getKey(Dummy* it) const;
    T getValue(Dummy* it) const;
    void setValue(Dummy* it, T val);
    Dummy* getNext(Dummy* it) const;
    hkBool isValid(Dummy* it) const;
    void insert(T key, T val);
    Dummy* findKey(T key) const;
    hkBool hasKey(T key) const;
    T getWithDefault(T key, T def) const;
    hkResult get(T key, T* out) const;
    hkResult remove(T key);
    void remove(Dummy*);
    int getSize() const;
    hkBool isOk() const;
    void clear();
    void reserve(int);
    void resizeTable(int);
    T* m_elem;  // +0x0. Name src: OR PDB
    int m_numElems;  // +0x4. Name src: OR PDB
    int m_hashMod;  // +0x8. Name src: OR PDB
};



#endif
