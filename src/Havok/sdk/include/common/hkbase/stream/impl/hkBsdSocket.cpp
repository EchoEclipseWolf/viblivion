// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkBsdSocket.obj).

#include <hkbase/error/hkError.h>
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/stream/impl/hkBsdSocket.h>
#ifdef _WIN32
#ifdef XENON
#include <winsockx.h>
#else
#include <winsock.h>
#endif
#include <hkbase/string/hkString.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945C00 XB1.2.1 0x82871200 PC1.2 0x0079DFB0 PC1.1 0x00838BC0 PC1.0 0x00838AC0 XB1.0 ?.
hkBool hkBsdSocket::isOk() const
{
	return m_socket != socket_t(-1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945C10 XB1.2.1 0x82871220 PC1.2 0x0079DFC0 PC1.1 0x00838BD0 PC1.0 0x00838AD0 XB1.0 ?.
void hkBsdSocket::close()
{
	if (m_socket != socket_t(-1))
	{
		::closesocket(m_socket);
		m_socket = socket_t(-1);
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00945C30 XB1.2.1 0x828712C0 PC1.2 0x0079DFE0 PC1.1 0x00838BF0 PC1.0 0x00838AF0 XB1.0 ?.
int hkBsdSocket::read(void* buf, int nbytes)
{
	if (m_socket != socket_t(-1))
	{
		int n = ::recv(m_socket, static_cast<char*>(buf), nbytes, 0);
		if (n <= 0 || n == -1)
		{
#ifndef XENON
			if (WSAGetLastError() == WSAEWOULDBLOCK)
				return 0;
#endif
			close();
		}
		else
			return n;
	}
	return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00945C70 XB1.2.1 0x82871328 PC1.2 0x0079E020 PC1.1 0x00838C30 PC1.0 0x00838B30 XB1.0 ?.
int hkBsdSocket::write(const void* buf, int nbytes)
{
	if (m_socket != socket_t(-1))
	{
		int n = ::send(m_socket, static_cast<const char*>(buf), nbytes, 0);
		if (n <= 0 || n == -1)
		{
#ifndef XENON
			int werror = WSAGetLastError();
			if (werror == 10035)
				return 0;
#endif
			close();
		}
		else
		{
			return n;
		}
	}
	return 0;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00945DA0 XB1.2.1 ? PC1.2 0x0079E150 PC1.1 0x00838D60 PC1.0 0x00838C60 XB1.0 ?.
hkResult hkBsdSocket::asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events)
{
#ifdef XENON
	// Xbox 360 build: no WSAAsyncSelect.
	return HK_FAILURE;
#else
	unsigned int wsaEvents = (events & 1 ? 1 : 0) |
		(events & 2 ? 2 : 0) |
		(events & 4 ? 16 : 0) |
		(events & 8 ? 32 : 0);
	if (WSAAsyncSelect(m_socket, notificationHandle, message, wsaEvents) != 0)
	{
		return HK_FAILURE;
	}
	return HK_SUCCESS;
#endif
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkResult hkBsdSocket::createSocket()
{
	close();
	m_socket = ::socket(2, 1, 0);
	if (m_socket == socket_t(-1))
	{
		return HK_FAILURE;
	}
	return HK_SUCCESS;
}

// Name & args src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline hkBool hkIsDigit(int c)
{
	return c >= '0' && c <= '9';
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00945CB0 XB1.2.1 0x828715E0 PC1.2 0x0079E060 PC1.1 0x00838C70 PC1.0 0x00838B70 XB1.0 ?.
hkResult hkBsdSocket::connect(const char* servername, int portNumber)
{
	sockaddr_in server;
	hkString::memSet(&server, 0, sizeof(server));
	server.sin_family = AF_INET;
	server.sin_port = htons(static_cast<unsigned short>(portNumber));

	if (hkIsDigit(servername[0]))
	{
		server.sin_addr.s_addr = ::inet_addr(servername);
	}
	else
	{
#ifdef XENON
		/* Xbox 360 build: no gethostbyname; warns and connects to the zeroed address */
		char errorText[512];
		hkOstream stream(errorText, sizeof(errorText), true);
		stream << "Hostname lookup not supported on xbox";
		hkError::getInstance().message(hkError::MESSAGE_ERROR, 0, errorText, ".\stream\impl\hkBsdSocket.cpp", 182);
#else
		hostent* host = ::gethostbyname(servername);
		if (host)
		{
			hkString::memCpy(&server.sin_addr.s_addr, host->h_addr_list[0], host->h_length);
		}
		else
		{
			return HK_FAILURE;
		}
#endif
	}

	if (m_socket == socket_t(-1))
	{
		if (createSocket() != HK_SUCCESS)
		{
			return HK_FAILURE;
		}
	}

	if (::connect(m_socket, reinterpret_cast<const sockaddr*>(&server), sizeof(server)) == -1)
	{
#ifndef XENON
		if (WSAGetLastError() == WSAEWOULDBLOCK)
		{
			return HK_SUCCESS;
		}
#endif
		close();
		return HK_FAILURE;
	}
	return HK_SUCCESS;
}

// Name src: OR PDB. Args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00945DD0 XB1.2.1 0x82871390 PC1.2 0x0079E180 PC1.1 0x00838D90 PC1.0 0x00838C90 XB1.0 ?.
hkResult hkBsdSocket::listen(int port)
{
	if (createSocket() != HK_SUCCESS)
	{
		return HK_FAILURE;
	}
	sockaddr_in local;
	local.sin_family = AF_INET;
	local.sin_addr.s_addr = 0;
	local.sin_port = htons(static_cast<unsigned short>(port));
	union
	{
		int reuseAddress;
		char data[1];
	} option;
	option.reuseAddress = 1;
	::setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, option.data, sizeof(option));
	if (::bind(m_socket, reinterpret_cast<const sockaddr*>(&local), sizeof(local)) == -1)
	{
		close();
		return HK_FAILURE;
	}
	if (::listen(m_socket, 2) == -1)
	{
		close();
		return HK_FAILURE;
	}
	return HK_SUCCESS;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00945F70 XB1.2.1 0x82871720 PC1.2 0x0079E320 PC1.1 0x00838F30 PC1.0 0x00838E30 XB1.0 ?.
hkBsdSocket::hkBsdSocket(socket_t s)
	: m_socket(s)
{
	hkBsdNetworkInit();
	if (m_socket == socket_t(-1))
	{
		createSocket();
	}
}

// FUNCTION PC1.2.1 0x00945FB0 XB1.2.1 0x82871788 PC1.2 0x0079E360 PC1.1 0x00838F70 PC1.0 0x00838E70 XB1.0 ?.
hkBsdSocket::~hkBsdSocket()
{
	close();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00946000 XB1.2.1 0x828717F0 PC1.2 0x0079E3B0 PC1.1 0x00838FC0 PC1.0 0x00838EC0 XB1.0 ?.
hkSocket* hkBsdSocket::pollForNewClient()
{
	if (m_socket != socket_t(-1))
	{
		fd_set readFds;
		readFds.fd_count = 1;
		readFds.fd_array[0] = m_socket;
		fd_set exceptFds;
		exceptFds.fd_count = 1;
		exceptFds.fd_array[0] = m_socket;
		unsigned int maxFd = m_socket;
		++maxFd;
		timeval t = {0, 0};
		int numHits = ::select(maxFd, &readFds, 0, &exceptFds, &t);
		if ((numHits > 0) && FD_ISSET(m_socket, &readFds))
		{
			sockaddr_in from;
			int fromLength = sizeof(from);
			socket_t socketHandle = ::accept(m_socket, reinterpret_cast<sockaddr*>(&from), &fromLength);
			if (socketHandle != socket_t(-1))
			{
				unsigned int noDelay = 1;
				::setsockopt(socketHandle, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&noDelay), sizeof(noDelay));
				return new hkBsdSocket(socketHandle);
			}
		}
	}
	return 0;
}

// Name src: Havok 3.1; the hkBsdSocket ctor calls it.
// FUNCTION PC1.2.1 0x00945EB0 XB1.2.1 0x82871458 PC1.2 0x0079E260 PC1.1 0x00838E70 PC1.0 0x00838D70 XB1.0 ?.
void HK_CALL hkBsdNetworkInit()
{
	static hkBool initialized = false;
	if (!initialized)
	{
#ifdef XENON
		XNetStartupParams params;
		memset(&params, 0, sizeof(params));
		params.cfgSizeOfStruct = sizeof(params);
		params.cfgFlags = XNET_STARTUP_BYPASS_SECURITY;
		XNetStartup(&params);
#endif
		WSADATA data;
		if (WSAStartup(0x202, &data) == -1)
		{
			char errorText[512];
			hkOstream stream(errorText, sizeof(errorText), true);
			stream << "(Windows)WSAStartup failed with error!";
			hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x321825f8, errorText, ".\\stream\\impl\\hkBsdSocket.cpp", 65);
		}
		initialized = true;
	}
}
#else // no Havok visual debugger connection off Windows
#include <hkbase/string/hkString.h>
hkBool hkBsdSocket::isOk() const { return false; }
void hkBsdSocket::close() { m_socket = socket_t(-1); }
int hkBsdSocket::read(void*, int) { return 0; }
int hkBsdSocket::write(const void*, int) { return 0; }
hkResult hkBsdSocket::asyncSelect(void*, hkUint32, SOCKET_EVENTS) { return HK_FAILURE; }
hkResult hkBsdSocket::createSocket() { m_socket = socket_t(-1); return HK_FAILURE; }
hkResult hkBsdSocket::connect(const char*, int) { return HK_FAILURE; }
hkResult hkBsdSocket::listen(int) { return HK_FAILURE; }
hkBsdSocket::hkBsdSocket(socket_t s) : m_socket(socket_t(-1)) {}
hkBsdSocket::~hkBsdSocket() {}
hkSocket* hkBsdSocket::pollForNewClient() { return 0; }
void HK_CALL hkBsdNetworkInit() {}
#endif
