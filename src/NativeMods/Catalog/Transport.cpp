#include "Catalog.h"
#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <winhttp.h>
#include <bcrypt.h>
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "bcrypt.lib")
#else
#include <curl/curl.h>
#if defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#else
#include <dlfcn.h>
#include <openssl/sha.h>
#endif
#endif

namespace ModCatalog {
#ifdef _WIN32
namespace {
struct Close {
    void operator()(void *h) const { WinHttpCloseHandle(h); }
};
using Internet = std::unique_ptr<void, Close>;
} // namespace
Bytes Get(const std::string &url, size_t limit) {
    if (url.compare(0, 8, "https://") != 0)
        throw std::runtime_error("HTTPS is required");
    auto path = url.find('/', 8);
    if (path == std::string::npos)
        throw std::runtime_error("Invalid HTTPS URL");
    std::wstring host(url.begin() + 8, url.begin() + path), resource(url.begin() + path, url.end());
    Internet session(
        WinHttpOpen(L"Viblivion-ModBrowser/1", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, nullptr, nullptr, 0));
    if (!session || !WinHttpSetTimeouts(session.get(), 6000, 6000, 10000, 15000))
        throw std::runtime_error("Network unavailable");
    Internet conn(WinHttpConnect(session.get(), host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0));
    Internet req(conn ? WinHttpOpenRequest(conn.get(), L"GET", resource.c_str(), nullptr, nullptr, nullptr,
                                           WINHTTP_FLAG_SECURE)
                      : nullptr);
    if (!req || !WinHttpSendRequest(req.get(), nullptr, 0, nullptr, 0, 0, 0) ||
        !WinHttpReceiveResponse(req.get(), nullptr))
        throw std::runtime_error("Could not contact " + url.substr(8, path - 8));
    DWORD status = 0, size = sizeof(status);
    if (!WinHttpQueryHeaders(req.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, nullptr, &status,
                             &size, nullptr) ||
        status != 200)
        throw std::runtime_error("HTTP " + std::to_string(status));
    Bytes result;
    std::array<unsigned char, 32768> chunk;
    DWORD count;
    do {
        if (!WinHttpReadData(req.get(), chunk.data(), DWORD(chunk.size()), &count))
            throw std::runtime_error("Download interrupted");
        if (count > limit - result.size())
            throw std::runtime_error("Download exceeds size limit");
        result.insert(result.end(), chunk.begin(), chunk.begin() + count);
    } while (count);
    return result;
}
#else
// Linux release builds must also launch on bare systems. Resolve the optional
// network libraries when the browser uses them, keeping them out of DT_NEEDED.
#ifndef __APPLE__
namespace {
template <class Fn> Fn symbol(void *lib, const char *name) {
    auto address = lib ? dlsym(lib, name) : nullptr;
    if (!address)
        throw std::runtime_error(std::string("System library unavailable: ") + name);
    return reinterpret_cast<Fn>(address);
}
struct CurlApi {
    void *lib = dlopen("libcurl.so.4", RTLD_NOW | RTLD_LOCAL);
    decltype(&curl_global_init) init = symbol<decltype(init)>(lib, "curl_global_init");
    decltype(&curl_easy_init) easy = symbol<decltype(easy)>(lib, "curl_easy_init");
    decltype(&curl_easy_cleanup) cleanup = symbol<decltype(cleanup)>(lib, "curl_easy_cleanup");
    decltype(&curl_easy_setopt) set = symbol<decltype(set)>(lib, "curl_easy_setopt");
    decltype(&curl_easy_getinfo) info = symbol<decltype(info)>(lib, "curl_easy_getinfo");
    decltype(&curl_easy_perform) perform = symbol<decltype(perform)>(lib, "curl_easy_perform");
    decltype(&curl_easy_strerror) error = symbol<decltype(error)>(lib, "curl_easy_strerror");
};
} // namespace
#endif
Bytes Get(const std::string &url, size_t limit) {
#ifdef __APPLE__
    const auto initFn = &curl_global_init;
    const auto easy = &curl_easy_init;
    const auto cleanup = &curl_easy_cleanup;
    const auto set = &curl_easy_setopt;
    const auto info = &curl_easy_getinfo;
    const auto perform = &curl_easy_perform;
    const auto error = &curl_easy_strerror;
#else
    static const CurlApi api;
    const auto initFn = api.init;
    const auto easy = api.easy;
    const auto cleanup = api.cleanup;
    const auto set = api.set;
    const auto info = api.info;
    const auto perform = api.perform;
    const auto error = api.error;
#endif
    static const auto init = initFn(CURL_GLOBAL_DEFAULT);
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(easy(), cleanup);
    if (init || !curl)
        throw std::runtime_error("Network unavailable");
    struct Output {
        Bytes bytes;
        size_t limit;
    } out{{}, limit};
    auto receive = +[](char *data, size_t s, size_t n, void *p) -> size_t {
        auto &dst = *static_cast<Output *>(p);
        if (s && n > (dst.limit - dst.bytes.size()) / s)
            return 0;
        try {
            dst.bytes.insert(dst.bytes.end(), data, data + n * s);
        } catch (...) {
            return 0;
        }
        return n * s;
    };
    set(curl.get(), CURLOPT_URL, url.c_str());
    set(curl.get(), CURLOPT_PROTOCOLS, long(CURLPROTO_HTTPS));
    set(curl.get(), CURLOPT_REDIR_PROTOCOLS, long(CURLPROTO_HTTPS));
    set(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
    set(curl.get(), CURLOPT_MAXREDIRS, 5L);
    set(curl.get(), CURLOPT_CONNECTTIMEOUT, 8L);
    set(curl.get(), CURLOPT_TIMEOUT, 60L);
    set(curl.get(), CURLOPT_NOSIGNAL, 1L);
    set(curl.get(), CURLOPT_USERAGENT, "Viblivion-ModBrowser/1");
    set(curl.get(), CURLOPT_WRITEFUNCTION, receive);
    set(curl.get(), CURLOPT_WRITEDATA, &out);
    auto code = perform(curl.get());
    long status = 0;
    info(curl.get(), CURLINFO_RESPONSE_CODE, &status);
    if (code || status != 200)
        throw std::runtime_error(code ? error(code) : "HTTP " + std::to_string(status));
    return out.bytes;
}
#endif
std::string Hash(const Bytes &bytes) {
    std::array<unsigned char, 32> hash{};
#ifdef _WIN32
    BCRYPT_ALG_HANDLE alg = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0))
        throw std::runtime_error("SHA-256 unavailable");
    auto status = BCryptHash(alg, nullptr, 0, const_cast<unsigned char *>(bytes.data()), ULONG(bytes.size()),
                             hash.data(), ULONG(hash.size()));
    BCryptCloseAlgorithmProvider(alg, 0);
    if (status)
        throw std::runtime_error("Could not verify SHA-256");
#elif defined(__APPLE__)
    CC_SHA256(bytes.data(), CC_LONG(bytes.size()), hash.data());
#else
    static auto sha256 = [] {
        void *lib = dlopen("libcrypto.so.3", RTLD_NOW | RTLD_LOCAL);
        if (!lib)
            lib = dlopen("libcrypto.so.1.1", RTLD_NOW | RTLD_LOCAL);
        return symbol<decltype(&SHA256)>(lib, "SHA256");
    }();
    if (!sha256(bytes.data(), bytes.size(), hash.data()))
        throw std::runtime_error("Could not compute SHA-256");
#endif
    const char digits[] = "0123456789abcdef";
    std::string result;
    for (auto b : hash) {
        result += digits[b >> 4];
        result += digits[b & 15];
    }
    return result;
}
} // namespace ModCatalog
