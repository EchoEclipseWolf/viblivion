// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkSocket.obj).
/* Havok 3.1 hkSocket (hkbase/stream/socket/hkSocket.h): abstract socket with embedded reader/writer adapter streams.
   Layout: referenced object (8), m_reader (0xC: stream reader vptr/refcount + m_socket) at +0x8, m_writer at +0x14, size 0x20. */
#ifndef HK_SDK_COMMON_HKBASE_STREAM_SOCKET_HKSOCKET_H
#define HK_SDK_COMMON_HKBASE_STREAM_SOCKET_HKSOCKET_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/stream/hkStreamReader.h>
#include <hkbase/stream/hkStreamWriter.h>

// Type location src: FNV PDB.
class hkSocket : public hkReferencedObject
{
public:
    // Type location src: inferred.
    enum SOCKET_EVENTS
    {
        SOCKET_NOEVENTS = 0,
        SOCKET_CAN_READ = 1,
        SOCKET_CAN_WRITE = 2,
        SOCKET_CONNECT = 4,
        SOCKET_CLOSED = 8,
        SOCKET_ALLEVENTS = 0xff
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual HK_FORCE_INLINE ~hkSocket() {}
    virtual hkBool isOk() const = 0;
    virtual void close() = 0;
    virtual int read(void* buf, int nbytes) = 0;
    virtual int write(const void* buf, int nbytes) = 0;
    virtual hkResult connect(const char* remote, int port) = 0;
    virtual hkResult listen(int port) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918140 XB1.2.1 ? PC1.2 0x00770440 PC1.1 0x00809E80 PC1.0 0x00809D70 XB1.0 ?.
    virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events);
    virtual hkSocket* pollForNewClient() = 0;
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreamReader& getReader() { return m_reader; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkStreamWriter& getWriter() { return m_writer; }
    static hkSocket* (HK_CALL* s_create)();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00918100 XB1.2.1 ? PC1.2 0x00770400 PC1.1 0x00809E40 PC1.0 0x00809D30 XB1.0 ?.
    hkSocket();
private:
    // Type location src: FNV PDB.
    class ReaderAdapter : public hkStreamReader
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE ReaderAdapter() : m_socket(HK_NULL) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
        virtual int read(void* buf, int nbytes);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 0x00918060 XB1.2.1 ? PC1.2 0x007703E0 PC1.1 F0x007FF780 PC1.0 0x00809D10 XB1.0 ?.
        virtual hkBool isOk() const;
        hkSocket* m_socket;  // Name src: FNV PDB
    };
    // Type location src: FNV PDB.
    class WriterAdapter : public hkStreamWriter
    {
    public:
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        HK_FORCE_INLINE WriterAdapter() : m_socket(HK_NULL) {}
        // Name src: OR PDB.
        // FUNCTION PC1.2.1 F0x009180D0 XB1.2.1 ? PC1.2 F0x00713420 PC1.1 F0x008340C0 PC1.0 F0x00809D10 XB1.0 ?.
        virtual int write(const void* buf, int nbytes);
        // Name src: TDU PDB.
        // FUNCTION PC1.2.1 F0x00918060 XB1.2.1 ? PC1.2 F0x007703E0 PC1.1 F0x007FF780 PC1.0 F0x00809D10 XB1.0 ?.
        virtual hkBool isOk() const;
        hkSocket* m_socket;  // Name src: FNV PDB
    };
    ReaderAdapter m_reader;  // Name src: FNV PDB
    WriterAdapter m_writer;  // Name src: FNV PDB
};

#endif
