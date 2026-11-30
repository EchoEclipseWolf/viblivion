// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTCaseInsensitiveStringMap.h).
#ifndef TESSHARED_BSTCASEINSENSITIVESTRINGMAP_H
#define TESSHARED_BSTCASEINSENSITIVESTRINGMAP_H

#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <malloc.h>
#include <string.h>
#include "Types.h"



// Type location src: OR PDB.
// CLASS BSTCaseInsensitiveStringMap. Name src: EXE
template <class Value>
class BSTCaseInsensitiveStringMap
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 RTTI: the Model/KFModel maps sit on NiTStringTemplateMap<NiTMap<const char*, Value>, Value>.
    : public NiTStringMap<Value>
#else
    : public NiTStringPointerMap<Value>
#endif
{
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    typedef NiTStringMap<Value> BaseMap;
#else
    typedef NiTStringPointerMap<Value> BaseMap;
#endif
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTCaseInsensitiveStringMap(UInt32 hashSize = 37, bool copy = true)
        : BaseMap(hashSize, copy) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~BSTCaseInsensitiveStringMap() {}

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004A80A0 XB1.2.1 ? PC1.2 F0x005516A0 PC1.1 F0x00544BC0 PC1.0 F0x00436C30 XB1.0 ?.
    virtual UInt32 KeyToHashIndex(const char* apKey) const
    {
        SInt32 uiLength = strlen(apKey);
        char* pLower = (char*)_alloca(uiLength + 1);
        for (SInt32 i = 0; i < uiLength; i++)
            pLower[i] = (char)tolower(apKey[i]);
        pLower[uiLength] = 0;
        UInt32 uiHash = 0;
        for (const char* p = pLower; *p; p++)
            uiHash = uiHash * 33 + *p;
        return uiHash % this->m_uiHashSize;
    }
};

template <class T> class NiPointer;

// Type location src: OR PDB.
// CLASS BSTCaseInsensitiveStringMap. Name src: EXE
template <class T>
class BSTCaseInsensitiveStringMap<NiPointer<T> > : public NiTStringMap<NiPointer<T> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTCaseInsensitiveStringMap(UInt32 hashSize = 37, bool copy = true)
        : NiTStringMap<NiPointer<T> >(hashSize, copy) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00465DC0 PC1.0 0x00465E10 XB1.0 ?.
    virtual ~BSTCaseInsensitiveStringMap() {}

protected:
    // Name src: EXE.
    // FUNCTION PC1.2.1 F0x004A80A0 XB1.2.1 ? PC1.2 F0x005516A0 PC1.1 F0x00544BC0 PC1.0 F0x00436C30 XB1.0 ?.
    virtual UInt32 KeyToHashIndex(const char* apKey) const
    {
        SInt32 uiLength = strlen(apKey);
        char* pLower = (char*)_alloca(uiLength + 1);
        for (SInt32 i = 0; i < uiLength; i++)
            pLower[i] = (char)tolower(apKey[i]);
        pLower[uiLength] = 0;
        UInt32 uiHash = 0;
        for (const char* p = pLower; *p; p++)
            uiHash = uiHash * 33 + *p;
        return uiHash % this->m_uiHashSize;
    }
};

class TESForm;
struct IDLE_ANIM_ROOT;
template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;
template <class T0> class NiTStringMap;

// Type location src: OR PDB.
// CLASS BSTCaseInsensitiveStringMap. Name src: EXE
template <>
class BSTCaseInsensitiveStringMap<TESForm * > : public NiTStringMap<TESForm * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTCaseInsensitiveStringMap(UInt32 auiSize = 37, bool abCopy = true) : NiTStringMap<TESForm * >(auiSize, abCopy) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00465DC0 PC1.0 0x00465E10 XB1.0 ?.
    virtual ~BSTCaseInsensitiveStringMap() {}
    virtual UInt32 KeyToHashIndex(const char* key) const;
};

// Type location src: OR PDB.
// CLASS BSTCaseInsensitiveStringMap. Name src: EXE
template <>
class BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT * > : public NiTStringMap<IDLE_ANIM_ROOT * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTCaseInsensitiveStringMap(UInt32 auiSize = 37) : NiTStringMap<IDLE_ANIM_ROOT * >(auiSize, true) {}
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00465DC0 PC1.0 0x00465E10 XB1.0 ?.
    virtual ~BSTCaseInsensitiveStringMap() {}
    virtual UInt32 KeyToHashIndex(const char* key) const;
};

#endif
