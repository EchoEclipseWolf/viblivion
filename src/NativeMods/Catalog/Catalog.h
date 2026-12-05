#pragma once
#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace ModCatalog {
using Bytes = std::vector<unsigned char>;
using Fetch = std::function<Bytes(const std::string &, size_t)>;
struct Listing {
    std::string id, source, name, author, category, version, summary, description;
    std::string updated, published, icon, banner, url, digest;
    bool downloadsKnown = false;
    uint64_t downloads = 0, bytes = 0;
};
struct Receipt {
    std::string source, version, digest, folder;
};
struct View {
    bool community = true, busy = false;
    unsigned generation = 0;
    std::vector<std::string> sources;
    std::vector<Listing> mods;
    std::map<std::string, Receipt> installed;
    std::string status;
};
// All public state access runs on the menu thread. Downloads and ZIP handling run on a worker.
void Initialize(const std::filesystem::path &root, Fetch fetch = {});
const View &State();
void Refresh();
bool AddSource(const std::string &repository);
void RemoveSource(const std::string &source);
void Community(bool enabled);
void Install(const Listing &entry);
void Poll();
// Called between game frames, after the settings menu has released its package snapshot.
using ApplyInstalls = std::string (*)(const std::map<std::string, std::filesystem::path>&, unsigned&,
                                     std::set<std::string>& failedReplacements);
unsigned ApplyPending(ApplyInstalls apply);
std::map<std::filesystem::path, std::string> InstalledPaths();
std::filesystem::path Artwork(const Listing &entry, bool banner);
std::string RepositoryUrl(const std::string &source);
std::string NormalizeSource(std::string input);
Bytes Get(const std::string &url, size_t limit);
std::string Hash(const Bytes &bytes);
void Unpack(const Bytes &bytes, const std::filesystem::path &stage, const Listing &entry);
} // namespace ModCatalog
