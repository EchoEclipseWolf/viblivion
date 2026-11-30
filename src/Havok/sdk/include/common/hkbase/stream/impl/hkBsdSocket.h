// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkBsdSocket.obj).
#ifndef HK_SDK_COMMON_HKBASE_STREAM_SOCKET_BSD_HKBSDSOCKET_H
#define HK_SDK_COMMON_HKBASE_STREAM_SOCKET_BSD_HKBSDSOCKET_H
#include <hkbase/hkBase.h>
#include <hkbase/stream/hkSocket.h>
#include <hkmath/hkMath.h>
// Type location src: FNV PDB.
class hkBsdSocket : public hkSocket
{
	public:
		HK_DECLARE_CLASS_ALLOCATOR( HK_MEMORY_CLASS_BASE_CLASS );
#		if defined(HK_ARCH_X64)
			typedef unsigned __int64 socket_t;
#		elif defined(HK_PLATFORM_WIN32) || defined(HK_PLATFORM_XBOX) || defined(HK_PLATFORM_XBOX360) || defined(XENON)
			typedef unsigned socket_t;
#		else
			typedef int socket_t;
#		endif
		// Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945F70 XB1.2.1 0x82871720 PC1.2 0x0079E320 PC1.1 0x00838F30 PC1.0 0x00838E30 XB1.0 ?.
		hkBsdSocket(socket_t s=socket_t(-1));
		// FUNCTION PC1.2.1 0x00945FB0 XB1.2.1 0x82871788 PC1.2 0x0079E360 PC1.1 0x00838F70 PC1.0 0x00838E70 XB1.0 ?.
		virtual ~hkBsdSocket();
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00945C00 XB1.2.1 0x82871200 PC1.2 0x0079DFB0 PC1.1 0x00838BC0 PC1.0 0x00838AC0 XB1.0 ?.
		virtual hkBool isOk() const;
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00945C10 XB1.2.1 0x82871220 PC1.2 0x0079DFC0 PC1.1 0x00838BD0 PC1.0 0x00838AD0 XB1.0 ?.
		virtual void close();
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945C30 XB1.2.1 0x828712C0 PC1.2 0x0079DFE0 PC1.1 0x00838BF0 PC1.0 0x00838AF0 XB1.0 ?.
		virtual int read( void* buf, int nbytes);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945C70 XB1.2.1 0x82871328 PC1.2 0x0079E020 PC1.1 0x00838C30 PC1.0 0x00838B30 XB1.0 ?.
		virtual int write( const void* buf, int nbytes);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945CB0 XB1.2.1 0x828715E0 PC1.2 0x0079E060 PC1.1 0x00838C70 PC1.0 0x00838B70 XB1.0 ?.
		virtual hkResult connect(const char* servername, int portNumber);
		// Name src: OR PDB. Args src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945DA0 XB1.2.1 ? PC1.2 0x0079E150 PC1.1 0x00838D60 PC1.0 0x00838C60 XB1.0 ?.
		virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events);
		// Name src: OR PDB. Args & locals src: FNV PDB.
		// FUNCTION PC1.2.1 0x00945DD0 XB1.2.1 0x82871390 PC1.2 0x0079E180 PC1.1 0x00838D90 PC1.0 0x00838C90 XB1.0 ?.
		hkResult listen(int port);
		// Name src: OR PDB.
		// FUNCTION PC1.2.1 0x00946000 XB1.2.1 0x828717F0 PC1.2 0x0079E3B0 PC1.1 0x00838FC0 PC1.0 0x00838EC0 XB1.0 ?.
		hkSocket* pollForNewClient();
	protected:
		// Name src: TDU PDB.
		// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
		hkResult createSocket();
		socket_t m_socket;  // Name src: FNV PDB
};
// Name src: Havok 3.1; the hkBsdSocket ctor calls it.
// FUNCTION PC1.2.1 0x00945EB0 XB1.2.1 0x82871458 PC1.2 0x0079E260 PC1.1 0x00838E70 PC1.0 0x00838D70 XB1.0 ?.
void HK_CALL hkBsdNetworkInit();
void HK_CALL hkBsdNetworkQuit();
#endif
