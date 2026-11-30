// File src: inferred.
/* Havok 3.1 hkArrayStreamWriter (hkbase/stream/impl/hkArrayStreamWriter.h). No hkArrayStreamWriter object in
   the PDBs: the methods are compiled in hkOstream.cpp, next to the hkOstream code. */
#ifndef HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKARRAYSTREAMWRITER_H
#define HK_SDK_COMMON_HKBASE_STREAM_IMPL_HKARRAYSTREAMWRITER_H
#include <hkbase/stream/hkStreamWriter.h>

// Type location src: FNV PDB.
class hkArrayStreamWriter : public hkStreamWriter
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
    virtual hkBool seekTellSupported() const;
    // Type location src: inferred.
    enum ArrayOwnership { ARRAY_TAKE = 0, ARRAY_BORROW = 1 };
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkArrayStreamWriter(hkArray<char>* arr, ArrayOwnership own);
    // FUNCTION PC1.2.1 0x008BC2E0 XB1.2.1 0x827CCD50 PC1.2 0x00714680 PC1.1 0x0078D910 PC1.0 0x0078DB60 XB1.0 ?.
    virtual ~hkArrayStreamWriter();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BC0F0 XB1.2.1 ? PC1.2 0x00714490 PC1.1 0x0078D720 PC1.0 0x0078D970 XB1.0 ?.
    virtual int write(const void*, int);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008BC180 XB1.2.1 ? PC1.2 0x00714520 PC1.1 0x0078D7B0 PC1.0 0x0078DA00 XB1.0 ?.
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0088D370 XB1.2.1 ? PC1.2 0x00714430 PC1.1 0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual int tell() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008BC0A0 XB1.2.1 ? PC1.2 0x00714440 PC1.1 0x0078D6D0 PC1.0 0x0078D920 XB1.0 ?.
    virtual void clear();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void nullTerminate() { m_arr->reserve(m_arr->getSize() + 1); m_arr->begin()[m_arr->getSize()] = 0; }
    hkArray<char>* m_arr;  // +0x08. Name src: FNV PDB
    int m_offset;          // +0x0C. Name src: FNV PDB
    int m_ownership;       // +0x10. Name src: inferred
};

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkArrayStreamWriter::hkArrayStreamWriter(hkArray<char>* arr, ArrayOwnership own)
    : m_arr(arr), m_offset(arr->getSize()), m_ownership(own)
{
    nullTerminate();
}

// FUNCTION PC1.2.1 0x008BC2E0 XB1.2.1 0x827CCD50 PC1.2 0x00714680 PC1.1 0x0078D910 PC1.0 0x0078DB60 XB1.0 ?.
inline hkArrayStreamWriter::~hkArrayStreamWriter()
{
    if (m_ownership == ARRAY_TAKE)
    {
        delete m_arr;
    }
}


// FUNCTION PC1.2.1 0x008BC2B0 XB1.2.1 0x827CCCB0 PC1.2 0x00714650 PC1.1 0x0078D8E0 PC1.0 0x0078DB30 XB1.0 ?.

#endif
