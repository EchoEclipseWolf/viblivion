// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkbase/stream/hkistream.h).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_ISTREAM_HKISTREAM_H
#define HK_SDK_COMMON_HKBASE_STREAM_ISTREAM_HKISTREAM_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
class hkStreamReader;
class hkString;

// Type location src: FNV PDB.
// CLASS hkIstream. Name src: TDU PDB
class hkIstream : public hkReferencedObject
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_STREAM)
    hkIstream(void*, int);
    hkIstream(char*);
    hkIstream(hkStreamReader*);
    virtual ~hkIstream();
    hkBool isOk() const;
    hkIstream& operator>>(hkString&);
    hkIstream& operator>>(unsigned __int64&);
    hkIstream& operator>>(__int64&);
    hkIstream& operator>>(double&);
    hkIstream& operator>>(float&);
    hkIstream& operator>>(unsigned int&);
    hkIstream& operator>>(int&);
    hkIstream& operator>>(unsigned short&);
    hkIstream& operator>>(short&);
    hkIstream& operator>>(unsigned char&);
    hkIstream& operator>>(signed char&);
    hkIstream& operator>>(char&);
    hkIstream& operator>>(hkBool&);
    int getline(char*, int, char);
    hkIstream& get(char&);
    int read(char*, int);
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkStreamReader* getStreamReader();
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setStreamReader(hkStreamReader* v);
    hkStreamReader* m_streamReader;  // +0x8. Name src: TDU PDB
};


#include <hkbase/stream/hkIstream.inl>

#endif
