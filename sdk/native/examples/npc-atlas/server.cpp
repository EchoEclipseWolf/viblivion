#include "server.h"
#include <algorithm>
#include <chrono>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <timeapi.h>
using Socket = SOCKET;
using Poll = WSAPOLLFD;
using Length = int;
static constexpr Socket invalid = INVALID_SOCKET;
static void closeSocket(Socket fd) { closesocket(fd); }
static bool nonblocking(Socket fd) { u_long mode = 1; return ioctlsocket(fd, FIONBIO, &mode) == 0; }
static bool again() { return WSAGetLastError() == WSAEWOULDBLOCK; }
#else
#include <arpa/inet.h>
#include <cerrno>
#include <fcntl.h>
#include <ifaddrs.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <unistd.h>
using Socket = int;
using Poll = pollfd;
using Length = socklen_t;
static constexpr Socket invalid = -1;
static void closeSocket(Socket fd) { close(fd); }
static bool nonblocking(Socket fd) { return fcntl(fd, F_SETFL, O_NONBLOCK) == 0; }
static bool again() { return errno == EWOULDBLOCK || errno == EAGAIN || errno == EINTR; }
#endif

namespace atlas {
namespace {
using Clock = std::chrono::steady_clock;
constexpr auto playerInterval = std::chrono::milliseconds(10);
bool local(uint32_t addr) {
    const uint32_t ip = ntohl(addr);
    return (ip >> 24) == 127 || (ip >> 24) == 10 || (ip >> 20) == 0xac1 ||
           (ip >> 16) == 0xc0a8 || (ip >> 16) == 0xa9fe;
}

struct Client {
    Socket fd;
    Clock::time_point deadline = Clock::now() + std::chrono::seconds(3);
    std::string buffer;
    Bytes body;
    size_t sent = 0;
    bool writing = false;
    Stream stream = nullptr;
    Clock::time_point next{};

    bool readRequest(const Server::Handler& serve) {
        char data[2048];
        const int n = static_cast<int>(recv(fd, data, sizeof(data), 0));
        if (n <= 0) return n < 0 && again();
        buffer.append(data, n);
        if (buffer.size() > 8192) return false;
        if (buffer.find("\r\n\r\n") == std::string::npos) return true;
        const auto end = buffer.find(" HTTP/1.");
        if (buffer.compare(0, 5, "GET /") || end == std::string::npos || end > 100) return false;
        const auto path = buffer.substr(4, end - 4);
        // Only accept the numeric address of the actual local endpoint.
        sockaddr_in dest{};
        Length len = sizeof(dest);
        if (getsockname(fd, reinterpret_cast<sockaddr*>(&dest), &len) || !local(dest.sin_addr.s_addr)) return false;
        char ip[INET_ADDRSTRLEN];
        if (!inet_ntop(AF_INET, &dest.sin_addr, ip, sizeof(ip))) return false;
        const std::string port = ":" + std::to_string(ntohs(dest.sin_port));
        std::transform(buffer.begin(), buffer.end(), buffer.begin(), [](unsigned char c) {
            return c >= 'A' && c <= 'Z' ? char(c + 32) : char(c);
        });
        const auto headers = buffer.substr(0, buffer.find("\r\n\r\n") + 2);
        if (headers.find("\r\nhost: " + std::string(ip) + port + "\r\n") == std::string::npos &&
            !(ntohl(dest.sin_addr.s_addr) == INADDR_LOOPBACK &&
              headers.find("\r\nhost: localhost" + port + "\r\n") != std::string::npos)) return false;
        auto response = serve(path);
        body = std::move(response.body);
        stream = response.stream;
        const char* status = response.status == 202 ? "202 Accepted" : (body || stream) ? "200 OK" : "404 Not Found";
        buffer = std::string("HTTP/1.1 ") + status + "\r\nContent-Type: " + response.type +
            "\r\nConnection: close\r\nX-Content-Type-Options: nosniff\r\nCache-Control: no-store\r\n"
            "Content-Security-Policy: default-src 'self'; style-src 'self' 'unsafe-inline'; "
            "frame-ancestors 'none'; base-uri 'none'; object-src 'none'\r\n"
            "Cross-Origin-Resource-Policy: same-origin\r\n";
        if (stream) {
            const int one = 1;
            setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&one), sizeof(one));
            next = Clock::now();
        } else {
            buffer += "Content-Length: " + std::to_string(body ? body->size() : 0) + "\r\n";
        }
        buffer += "\r\n";
        writing = true;
        deadline = Clock::now() + std::chrono::seconds(15);
        return true;
    }

    // Keep at most one pending event per reader. Skip missed ticks on a slow connection.
    void prepareEvent(Clock::time_point now, int& timeout) {
        if (writing) return;
        if (now < next) {
            timeout = std::min(timeout, int(std::chrono::ceil<std::chrono::milliseconds>(next - now).count()));
            return;
        }
        buffer = stream();
        writing = true;
        deadline = now + std::chrono::seconds(3);
        next += playerInterval;
        if (next <= now) next = now + playerInterval;
    }

    bool writeResponse() {
        const bool header = sent < buffer.size();
        const auto offset = header ? sent : sent - buffer.size();
        const auto& part = header ? buffer : *body;
        int flags = 0;
#ifdef MSG_NOSIGNAL
        flags = MSG_NOSIGNAL;
#endif
        const int n = static_cast<int>(send(fd, part.data() + offset,
            int(std::min<size_t>(65536, part.size() - offset)), flags));
        if (n <= 0) return n < 0 && again();
        sent += n;
        if (stream && sent == buffer.size()) {
            writing = false;
            sent = 0;
            return true;
        }
        return sent < buffer.size() + (body ? body->size() : 0);
    }
};
} // namespace

std::vector<std::string> Server::addresses() {
    std::vector<std::string> result;
    auto add = [&](uint32_t addr) {
        char ip[INET_ADDRSTRLEN];
        if (local(addr) && ntohl(addr) >> 24 != 127 &&
            inet_ntop(AF_INET, &addr, ip, sizeof(ip))) result.emplace_back(ip);
    };
#ifdef _WIN32
    ULONG size = 0;
    if (GetIpAddrTable(nullptr, &size, false) == ERROR_INSUFFICIENT_BUFFER) {
        std::vector<unsigned char> buffer(size);
        auto* table = reinterpret_cast<MIB_IPADDRTABLE*>(buffer.data());
        if (GetIpAddrTable(table, &size, false) == NO_ERROR)
            for (DWORD i = 0; i < table->dwNumEntries; ++i) add(table->table[i].dwAddr);
    }
#else
    ifaddrs* list = nullptr;
    if (getifaddrs(&list) == 0) {
        for (auto* it = list; it; it = it->ifa_next)
            if (it->ifa_addr && it->ifa_addr->sa_family == AF_INET)
                add(reinterpret_cast<sockaddr_in*>(it->ifa_addr)->sin_addr.s_addr);
        freeifaddrs(list);
    }
#endif
    return result;
}

bool Server::start(int port, bool loopback, Handler serve) {
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data)) return false;
#endif
    Socket listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_port = htons(uint16_t(port));
    endpoint.sin_addr.s_addr = htonl(loopback ? INADDR_LOOPBACK : INADDR_ANY);
    const int enabled = 1;
#ifdef _WIN32
    setsockopt(listener, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&enabled), sizeof(enabled));
#else
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));
#endif
    if (listener == invalid || !nonblocking(listener) ||
        bind(listener, reinterpret_cast<sockaddr*>(&endpoint), sizeof(endpoint)) || listen(listener, 16)) {
        if (listener != invalid) closeSocket(listener);
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }

    running = true;
    worker = std::thread([this, listener, serve] {
        // Fixed client limit and nonblocking sends keep slow readers independent
        // and bound the time spent waiting when F11 suspends this package.
        std::vector<Client> clients;
        while (running) {
            Poll fds[17]{{listener, POLLIN, 0}};
            int timeout = 20;
            bool subscribed = false;
            const auto now = Clock::now();
            for (size_t i = 0; i < clients.size(); ++i) {
                auto& c = clients[i];
                if (c.stream) {
                    subscribed = true;
                    c.prepareEvent(now, timeout);
                }
                fds[i + 1] = {c.fd, short(c.writing ? POLLOUT : POLLIN), 0};
            }
            if (streaming != subscribed) {
#ifdef _WIN32
                // A default Windows poll timeout can round 10 ms up to 15.6 ms.
                // Request finer timing only while a browser is listening.
                if (subscribed) timeBeginPeriod(1);
                else timeEndPeriod(1);
#endif
                streaming = subscribed;
            }
#ifdef _WIN32
            int ready = WSAPoll(fds, ULONG(clients.size() + 1), timeout);
#else
            int ready = poll(fds, clients.size() + 1, timeout);
#endif
            if (ready < 0 && !again()) break;
            for (size_t i = clients.size(); i-- > 0;) {
                auto& c = clients[i];
                auto events = fds[i + 1].revents;
                if (Clock::now() >= c.deadline || (events & (POLLERR | POLLHUP | POLLNVAL)) ||
                    (events && !(c.writing ? c.writeResponse() : !c.stream && c.readRequest(serve)))) {
                    closeSocket(c.fd);
                    clients.erase(clients.begin() + i);
                }
            }
            if (fds[0].revents & POLLIN) {
                sockaddr_in from{};
                Length len = sizeof(from);
                Socket fd = accept(listener, reinterpret_cast<sockaddr*>(&from), &len);
                if (fd == invalid) continue;
#ifdef SO_NOSIGPIPE
                const int one = 1;
                setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one));
#endif
                if (clients.size() < 16 && local(from.sin_addr.s_addr) && nonblocking(fd))
                    clients.push_back(Client{fd});
                else closeSocket(fd);
            }
        }
#ifdef _WIN32
        if (streaming) timeEndPeriod(1);
#endif
        streaming = false;
        for (auto& client : clients) closeSocket(client.fd);
        closeSocket(listener);
    });
    return true;
}

void Server::stop() {
    if (!worker.joinable()) return;
    running = false;
    worker.join();
#ifdef _WIN32
    WSACleanup();
#endif
}
} // namespace atlas
