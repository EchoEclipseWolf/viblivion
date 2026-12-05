#include "Catalog.h"
#include "miniz.h"
#include <algorithm>
#include <fstream>
#include <set>
#include <stdexcept>
#include <string_view>

namespace fs = std::filesystem;
namespace ModCatalog {
namespace {
void require(bool ok, const char *reason) {
    if (!ok)
        throw std::runtime_error(reason);
}
std::string trim(std::string s) {
    auto a = s.find_first_not_of(" \t\r\n");
    return a == s.npos ? "" : s.substr(a, s.find_last_not_of(" \t\r\n") - a + 1);
}
void checkPath(const std::string &name) {
    require(!name.empty() && name.size() < 240, "Invalid ZIP path length");
    for (size_t i = 0; i < name.size();) {
        const auto next = name.find('/', i);
        auto part = name.substr(i, next - i);
        require(!part.empty() && part.back() != '.' && part.back() != ' ' &&
                    part.find_first_of("\\:<>\"|?*") == part.npos,
                "Invalid ZIP path component");
        for (unsigned char c : part)
            require(c >= 32 && c < 127, "Unsupported ZIP filename");
        part.resize(part.find('.') == part.npos ? part.size() : part.find('.'));
        while (!part.empty() && part.back() == ' ')
            part.pop_back();
        for (char &c : part)
            if (c >= 'a' && c <= 'z')
                c -= 32;
        require(part != "AUX" && part != "CON" && part != "PRN" && part != "NUL" &&
                    !(part.size() == 4 && (part.substr(0, 3) == "COM" || part.substr(0, 3) == "LPT") &&
                      part.back() >= '0' && part.back() <= '9'),
                "Reserved ZIP filename");
        if (next == name.npos)
            break;
        i = next + 1;
    }
}
} // namespace
void Unpack(const Bytes &bytes, const fs::path &stage, const Listing &entry) {
    mz_zip_archive zip{};
    require(mz_zip_reader_init_mem(&zip, bytes.data(), bytes.size(), 0), "Unreadable ZIP archive");
    struct End {
        mz_zip_archive &z;
        ~End() { mz_zip_reader_end(&z); }
    } end{zip};
    auto count = mz_zip_reader_get_num_files(&zip);
    require(count && count <= 4096, "ZIP file count exceeds limit");
    std::set<std::string> names;
    uint64_t total = 0;
    for (mz_uint i = 0; i < count; ++i) {
        mz_zip_archive_file_stat stat{};
        require(mz_zip_reader_file_stat(&zip, i, &stat) && stat.m_is_supported && !stat.m_is_encrypted,
                "Unsupported ZIP entry");
        std::string name = stat.m_filename;
        require(mz_zip_reader_get_filename(&zip, i, nullptr, 0) == name.size() + 1, "Invalid ZIP filename");
        checkPath(name);
        auto mode = (stat.m_external_attr >> 16) & 0170000;
        require(!(stat.m_external_attr & 0x400) && (!mode || mode == 0100000 || mode == 0040000),
                "ZIP contains a link or special file");
        auto key = name;
        for (char &c : key)
            if (c >= 'A' && c <= 'Z')
                c += 32;
        require(names.insert(key).second, "Repeated ZIP entry");
        auto file = stage / fs::u8path(name);
        if (stat.m_is_directory) {
            fs::create_directories(file);
            continue;
        }
        require(stat.m_uncomp_size <= 64u * 1024 * 1024 && (total += stat.m_uncomp_size) <= 256u * 1024 * 1024,
                "Expanded ZIP exceeds limit");
        fs::create_directories(file.parent_path());
        std::vector<unsigned char> data(std::max<uint64_t>(1, stat.m_uncomp_size));
        require(mz_zip_reader_extract_to_mem(&zip, i, data.data(), data.size(), 0), "Damaged ZIP entry");
        std::ofstream out(file, std::ios::binary);
        out.write(reinterpret_cast<const char *>(data.data()), std::streamsize(stat.m_uncomp_size));
        out.close();
        require(bool(out), "Could not write package");
    }
    require(fs::is_regular_file(stage / "mod.ini") && fs::file_size(stage / "mod.ini") <= 65536,
            "Missing package manifest");
    std::ifstream manifest(stage / "mod.ini");
    std::string line, id, version;
    while (std::getline(manifest, line)) {
        auto split = line.find('=');
        if (split == line.npos)
            continue;
        auto key = trim(line.substr(0, split)), value = trim(line.substr(split + 1));
        if (key == "id") {
            require(id.empty(), "Repeated package ID");
            id = value;
        }
        if (key == "version") {
            require(version.empty(), "Repeated version");
            version = value;
        }
    }
    require(id == entry.id && version == entry.version, "Package manifest differs from catalog ID or version");
}
} // namespace ModCatalog
