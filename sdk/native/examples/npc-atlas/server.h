#pragma once
#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace atlas {
using Bytes = std::shared_ptr<const std::string>;
using Stream = std::string (*)();
struct Response {
    Bytes body;
    const char* type = "application/json";
    int status = 200;
    Stream stream = nullptr;
};

// Handler runs only on the I/O thread. stop() joins it before the mod unloads.
class Server {
public:
    using Handler = std::function<Response(const std::string&)>;
    bool start(int port, bool loopback, Handler serve);
    bool hasSubscribers() const { return streaming.load(); }
    static std::vector<std::string> addresses();
    void stop();
private:
    std::atomic<bool> running{false};
    std::atomic<bool> streaming{false};
    std::thread worker;
};
} // namespace atlas
