// Test driver for the DXSO -> GLSL translator and the shaderc wrapper (src/RHI/Vulkan).
//
//   dxso_test [options] [dir-or-.bin ...]        default input: E:\vk-work\shaders (<package>\<name>.bin)
//     --out DIR        output root for <pkg>\<name>.glsl/.spv/.asm (default E:\vk-work\dxso_out)
//     --cache DIR      SPIR-V cache directory (default E:\vk-work\dxso_cache); --nocache disables it
//     --noval          skip spirv-val; --val-every N validates every Nth shader only (default 1 = all)
//     --variants       also translate+compile every shader with legacyFloatMul, shadow samplers, ps_1_x
//                      projection and ps_1_x cube samplers (not written to disk, not validated)
//     --jobs N         worker threads (default: hardware concurrency)
//     --hist PKG       print the opcode histogram of package PKG (default 013)
//     --legacy-mul, --shadow MASK, --proj MASK, --ps1-types TTTT (per stage: 2 = 2D, c = cube, 3 = volume)
//                      DxsoOptions for the main run
// A single .bin argument also prints its disassembly, GLSL and compiler log.
// Hand-written cases for instructions the game never uses (predication, call/label, ps_1_x/ps_1_4 texture ops, SM3
// packing and relative output addressing):
//   python -I toolchain\tools\dxso_test\dxasm.py --all toolchain\tools\dxso_test\tests E:\vk-work\synthetic\asm
//   dxso_test --variants --out E:\vk-work\synthetic\out E:\vk-work\synthetic\asm
#include "DxsoTranslator.h"
#include "ShaderCompiler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;
using namespace rhi::vk;

namespace
{

const char* kSpirvVal = "C:\\VulkanSDK\\1.3.243.0\\Bin\\spirv-val.exe";

struct Job
{
    fs::path path;
    std::string pkg, name;
};

struct Counts
{
    int total = 0, translated = 0, compiled = 0, validated = 0, valSkipped = 0, failed = 0;
};

struct Failure
{
    int count = 0;
    std::string example;
};

std::mutex g_lock;
std::map<std::pair<std::string, std::string>, Counts> g_counts;  // (pkg, version)
std::map<std::string, Failure> g_failures;
std::map<std::string, int> g_hist;
std::string g_histPkg = "013";

std::string VersionOf(const std::vector<uint32_t>& code)
{
    if (code.empty())
        return "?";
    const uint32_t v = code[0];
    const uint32_t major = (v >> 8) & 0xFF, minor = v & 0xFF;
    std::string s = (v >> 16) == 0xFFFF ? "ps_" : "vs_";
    s += std::to_string(major) + "_" + (major == 2 && minor == 1 ? std::string("x") : std::to_string(minor));
    return s;
}

// Groups messages: drops "<name>:<line>: " prefixes and digits so similar failures collapse.
std::string Reason(const std::string& stage, const std::string& msg)
{
    std::string line = msg.substr(0, msg.find('\n'));
    const size_t err = line.find("error:");
    if (err != std::string::npos)
        line = line.substr(err);
    std::string out;
    for (char c : line)
        if (!(c >= '0' && c <= '9'))
            out += c;
    return stage + ": " + out;
}

void AddFailure(const std::string& reason, const std::string& example)
{
    Failure& f = g_failures[reason];
    if (f.count++ == 0)
        f.example = example;
}

bool ReadFile(const fs::path& p, std::vector<uint32_t>& code)
{
    std::ifstream f(p, std::ios::binary | std::ios::ate);
    if (!f)
        return false;
    const std::streamoff size = f.tellg();
    code.assign(size_t(size + 3) / 4, 0);
    f.seekg(0);
    f.read(reinterpret_cast<char*>(code.data()), size);
    return bool(f);
}

void WriteText(const fs::path& p, const std::string& s)
{
    std::ofstream f(p, std::ios::binary);
    f << s;
}

std::string ReadText(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

void CountOpcodes(const std::string& asmText)
{
    std::istringstream in(asmText);
    std::string line;
    std::getline(in, line);  // version
    std::map<std::string, int> local;
    while (std::getline(in, line))
    {
        if (!line.empty() && line[0] == '+')
            line = line.substr(1);
        if (!line.empty() && line[0] == '(')
            line = line.substr(line.find(") ") + 2);
        std::string op = line.substr(0, line.find(' '));
        if (op.compare(0, 4, "dcl_") == 0)
            op = "dcl";
        static const char* const suffixes[] = {"_centroid", "_sat", "_pp", "_x2", "_x4", "_x8", "_d2", "_d4", "_d8"};
        for (bool again = true; again;)
        {
            again = false;
            for (const char* s : suffixes)
            {
                const size_t n = strlen(s);
                if (op.size() > n && op.compare(op.size() - n, n, s) == 0)
                {
                    op.resize(op.size() - n);
                    again = true;
                }
            }
        }
        local[op]++;
    }
    std::lock_guard<std::mutex> lock(g_lock);
    for (auto& kv : local)
        g_hist[kv.first] += kv.second;
}

struct Options
{
    fs::path out = "E:\\vk-work\\dxso_out";
    std::string cache = "E:\\vk-work\\dxso_cache";
    bool validate = true, variants = false, verbose = false;
    int valEvery = 1, jobs = 0;
    DxsoOptions dxso;
};

void RunJob(const Job& job, size_t index, const Options& opt, ShaderCompiler& compiler)
{
    std::vector<uint32_t> code;
    const std::string tag = job.pkg + "/" + job.name;
    if (!ReadFile(job.path, code))
    {
        std::lock_guard<std::mutex> lock(g_lock);
        AddFailure("read: cannot read file", tag);
        return;
    }
    const std::string ver = VersionOf(code);
    auto count = [&](auto fn) {
        std::lock_guard<std::mutex> lock(g_lock);
        fn(g_counts[{job.pkg, ver}]);
    };
    count([](Counts& c) { c.total++; });

    const size_t len = DxsoLength(code.data(), code.size());
    std::string asmText, err;
    DxsoDisassemble(code.data(), code.size(), asmText, err);
    if (job.pkg == g_histPkg)
        CountOpcodes(asmText);

    const DxsoOptions& options = opt.dxso;
    DxsoShaderInfo info;
    std::string glsl;
    const fs::path dir = opt.out / job.pkg;
    std::error_code ec;
    fs::create_directories(dir, ec);
    WriteText(dir / (job.name + ".asm"), asmText);
    if (len == 0 || !TranslateDxso(code.data(), len ? len : code.size(), options, glsl, info, err))
    {
        if (len == 0 && err.empty())
            err = "DxsoLength returned 0";
        count([](Counts& c) { c.failed++; });
        std::lock_guard<std::mutex> lock(g_lock);
        AddFailure(Reason("translate", err), tag);
        if (opt.verbose)
            printf("%s: translate failed: %s\n", tag.c_str(), err.c_str());
        return;
    }
    count([](Counts& c) { c.translated++; });
    const fs::path glslPath = dir / (job.name + ".glsl");
    WriteText(glslPath, glsl);

    std::vector<uint32_t> spirv;
    std::string log;
    if (!compiler.Compile(glsl, info.isPixel, glslPath.string().c_str(), spirv, log))
    {
        count([](Counts& c) { c.failed++; });
        WriteText(dir / (job.name + ".log"), log);
        std::lock_guard<std::mutex> lock(g_lock);
        AddFailure(Reason("compile", log), tag);
        if (opt.verbose)
            printf("%s: compile failed:\n%s\n", tag.c_str(), log.c_str());
        return;
    }
    count([](Counts& c) { c.compiled++; });
    const fs::path spvPath = dir / (job.name + ".spv");
    {
        std::ofstream f(spvPath, std::ios::binary);
        f.write(reinterpret_cast<const char*>(spirv.data()), std::streamsize(spirv.size() * 4));
    }

    if (opt.variants)
    {
        DxsoOptions v;
        v.legacyFloatMul = true;
        v.shadowSamplerMask = 0x5555;
        v.ps1xProjectedMask = 0xF;
        v.ps1xSamplerTypes[1] = DxsoSamplerType::Cube;
        v.ps1xSamplerTypes[2] = DxsoSamplerType::Volume;
        v.ps1xSamplerTypes[3] = DxsoSamplerType::Cube;
        std::string g2, e2, l2;
        DxsoShaderInfo i2;
        std::vector<uint32_t> s2;
        if (!TranslateDxso(code.data(), len, v, g2, i2, e2))
        {
            std::lock_guard<std::mutex> lock(g_lock);
            AddFailure(Reason("variant translate", e2), tag);
        }
        else if (!compiler.Compile(g2, i2.isPixel, (glslPath.string() + ".variant").c_str(), s2, l2))
        {
            WriteText(dir / (job.name + ".variant.glsl"), g2);
            WriteText(dir / (job.name + ".variant.log"), l2);
            std::lock_guard<std::mutex> lock(g_lock);
            AddFailure(Reason("variant compile", l2), tag);
        }
    }

    if (!opt.validate || index % size_t(opt.valEvery) != 0)
    {
        count([](Counts& c) { c.valSkipped++; });
        return;
    }
    const fs::path valLog = dir / (job.name + ".val.txt");
    const std::string cmd =
        std::string(kSpirvVal) + " --target-env vulkan1.1 \"" + spvPath.string() + "\" > \"" + valLog.string() + "\" 2>&1";
    const int rc = system(cmd.c_str());
    if (rc != 0)
    {
        count([](Counts& c) { c.failed++; });
        std::lock_guard<std::mutex> lock(g_lock);
        AddFailure(Reason("spirv-val", ReadText(valLog)), tag);
        return;
    }
    fs::remove(valLog, ec);
    count([](Counts& c) { c.validated++; });
}

}  // namespace

int main(int argc, char** argv)
{
    Options opt;
    std::vector<fs::path> inputs;
    bool nocache = false;
    for (int i = 1; i < argc; i++)
    {
        const std::string a = argv[i];
        auto next = [&]() -> std::string {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "missing value for %s\n", a.c_str());
                exit(2);
            }
            return argv[++i];
        };
        if (a == "--out")
            opt.out = next();
        else if (a == "--cache")
            opt.cache = next();
        else if (a == "--nocache")
            nocache = true;
        else if (a == "--noval")
            opt.validate = false;
        else if (a == "--val-every")
            opt.valEvery = std::max(1, atoi(next().c_str()));
        else if (a == "--variants")
            opt.variants = true;
        else if (a == "--jobs")
            opt.jobs = atoi(next().c_str());
        else if (a == "--hist")
            g_histPkg = next();
        else if (a == "--legacy-mul")
            opt.dxso.legacyFloatMul = true;
        else if (a == "--shadow")
            opt.dxso.shadowSamplerMask = uint32_t(strtoul(next().c_str(), nullptr, 0));
        else if (a == "--proj")
            opt.dxso.ps1xProjectedMask = uint32_t(strtoul(next().c_str(), nullptr, 0));
        else if (a == "--ps1-types")
        {
            const std::string t = next();
            for (size_t k = 0; k < 4 && k < t.size(); k++)
                opt.dxso.ps1xSamplerTypes[k] = t[k] == 'c'   ? DxsoSamplerType::Cube
                                               : t[k] == '3' ? DxsoSamplerType::Volume
                                                             : DxsoSamplerType::Tex2D;
        }
        else if (a == "-v")
            opt.verbose = true;
        else
            inputs.push_back(a);
    }
    if (inputs.empty())
        inputs.push_back("E:\\vk-work\\shaders");

    std::vector<Job> jobs;
    for (const fs::path& in : inputs)
    {
        if (fs::is_regular_file(in))
        {
            jobs.push_back({in, in.parent_path().filename().string(), in.stem().string()});
            continue;
        }
        for (auto& e : fs::recursive_directory_iterator(in))
            if (e.is_regular_file() && e.path().extension() == ".bin")
                jobs.push_back({e.path(), e.path().parent_path().filename().string(), e.path().stem().string()});
    }
    std::sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) { return a.path < b.path; });

    ShaderCompiler compiler;
    std::string err;
    if (!compiler.Init(nocache ? "" : opt.cache.c_str(), err))
    {
        fprintf(stderr, "ShaderCompiler::Init failed: %s\n", err.c_str());
        return 1;
    }

    if (jobs.size() == 1)
        opt.verbose = true;
    std::atomic<size_t> next{0};
    const int nthreads = opt.jobs > 0 ? opt.jobs : std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> threads;
    for (int t = 0; t < nthreads; t++)
        threads.emplace_back([&] {
            for (size_t i; (i = next++) < jobs.size();)
                RunJob(jobs[i], i, opt, compiler);
        });
    for (auto& t : threads)
        t.join();

    if (jobs.size() == 1)
    {
        const Job& j = jobs[0];
        printf("%s\n", ReadText(opt.out / j.pkg / (j.name + ".asm")).c_str());
        printf("%s\n", ReadText(opt.out / j.pkg / (j.name + ".glsl")).c_str());
    }

    printf("\n%-6s %-8s %6s %10s %8s %9s %7s %6s\n", "pkg", "version", "total", "translated", "compiled", "validated",
           "skipped", "failed");
    Counts all;
    std::string lastPkg;
    for (auto& kv : g_counts)
    {
        const Counts& c = kv.second;
        printf("%-6s %-8s %6d %10d %8d %9d %7d %6d\n", kv.first.first == lastPkg ? "" : kv.first.first.c_str(),
               kv.first.second.c_str(), c.total, c.translated, c.compiled, c.validated, c.valSkipped, c.failed);
        lastPkg = kv.first.first;
        all.total += c.total, all.translated += c.translated, all.compiled += c.compiled;
        all.validated += c.validated, all.valSkipped += c.valSkipped, all.failed += c.failed;
    }
    printf("%-6s %-8s %6d %10d %8d %9d %7d %6d\n", "all", "", all.total, all.translated, all.compiled, all.validated,
           all.valSkipped, all.failed);

    if (!g_failures.empty())
    {
        printf("\nFailure reasons:\n");
        for (auto& kv : g_failures)
            printf("  %5d  %s   (e.g. %s)\n", kv.second.count, kv.first.c_str(), kv.second.example.c_str());
    }
    if (!g_hist.empty())
    {
        std::vector<std::pair<int, std::string>> h;
        for (auto& kv : g_hist)
            h.push_back({kv.second, kv.first});
        std::sort(h.rbegin(), h.rend());
        printf("\nOpcode histogram, package %s:\n", g_histPkg.c_str());
        int col = 0;
        for (auto& e : h)
            printf("  %-14s %7d%s", e.second.c_str(), e.first, (++col % 4) ? "" : "\n");
        printf("\n");
    }
    return all.failed ? 1 : 0;
}
