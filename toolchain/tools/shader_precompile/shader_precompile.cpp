// Build-time SPIR-V for the game's shader packages, so a first launch compiles nothing.
//   shader_precompile <Data\Shaders dir> <out dir>
// Translates every vs/ps in shaderpackage*.sdp with the runtime's DxsoTranslator (default options, as
// VulkanDevice::BuildShader) and compiles it through ShaderCompiler with <out dir> as the cache, so the file names are
// the runtime cache keys. The game reads <exe dir>\VkShaders first, then its own VkShaderCache.
#include "DxsoTranslator.h"
#include "ShaderCompiler.h"

#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <thread>
#include <vector>

using namespace rhi::vk;
#include "VkBlizzardShaders.inl"

struct Job
{
    std::string name;
    std::vector<uint32_t> code;
};

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "usage: shader_precompile <Data\\Shaders dir or --blizzard> <out dir>\n");
        return 2;
    }
    std::vector<Job> jobs;
    std::error_code ec;
    const bool snowOnly = strcmp(argv[1], "--blizzard") == 0;
    if (!snowOnly)
        for (const auto& e : std::filesystem::directory_iterator(argv[1], ec))
        {
            std::string file = e.path().filename().string();
            if (file.rfind("shaderpackage", 0) != 0 || e.path().extension() != ".sdp")
                continue;
            std::ifstream f(e.path(), std::ios::binary);
            uint32_t hdr[3];
            if (!f.read((char*)hdr, sizeof(hdr)) || hdr[0] != 0x64)
                continue;
            std::vector<char> data(hdr[2]);
            if (!f.read(data.data(), data.size()))
                continue;
            size_t off = 0;
            for (uint32_t i = 0; i < hdr[1] && off + 0x104 <= data.size(); i++)
            {
                uint32_t size;
                memcpy(&size, &data[off + 0x100], 4);
                if (off + 0x104 + size > data.size() || size < 8 || size % 4)
                    break;
                Job j;
                j.name = file + ":" + std::string(&data[off], strnlen(&data[off], 0x100));
                j.code.resize(size / 4);
                memcpy(j.code.data(), &data[off + 0x104], size);
                jobs.push_back(std::move(j));
                off += 0x104 + size;
            }
        }
    ShaderCompiler compiler;
    std::string error;
    if (!compiler.Init(argv[2], error))
    {
        fprintf(stderr, "shader_precompile: %s\n", error.c_str());
        return 1;
    }
    for (auto program :
         {SnowProgram::Wind, SnowProgram::Step, SnowProgram::Depth, SnowProgram::Vertex, SnowProgram::Fragment})
    {
        auto source = SnowShader(program);
        std::vector<uint32_t> spirv;
        if (!compiler.Compile(source.glsl, source.stage, source.name, spirv, error))
        {
            fprintf(stderr, "shader_precompile: %s failed: %s\n", source.name, error.c_str());
            return 1;
        }
    }
    if (snowOnly)
    {
        printf("shader_precompile: compiled 5 Blizzard shaders\n");
        return 0;
    }
    std::atomic<size_t> next{0}, ok{0}, failed{0};
    unsigned n = std::max(1u, std::thread::hardware_concurrency());
    std::vector<std::thread> threads;
    for (unsigned t = 0; t < n; t++)
        threads.emplace_back([&] {
            for (size_t i; (i = next++) < jobs.size();)
            {
                const Job& j = jobs[i];
                uint32_t type = j.code[0] >> 16;
                if (type != 0xFFFE && type != 0xFFFF)
                    continue;
                std::string glsl, log, terr;
                DxsoOptions opt;
                DxsoShaderInfo info;
                std::vector<uint32_t> spirv;
                size_t len = DxsoLength(j.code.data(), j.code.size());
                if (len && TranslateDxso(j.code.data(), len, opt, glsl, info, terr) &&
                    compiler.Compile(glsl, type == 0xFFFF, j.name.c_str(), spirv, log))
                    ok++;
                else
                {
                    failed++;
                    fprintf(stderr, "failed: %s\n", j.name.c_str());
                }
            }
        });
    for (std::thread& t : threads)
        t.join();
    printf("shader_precompile: %zu shaders, %zu compiled, %zu failed\n", jobs.size(), ok.load(), failed.load());
    return failed ? 1 : 0;
}
