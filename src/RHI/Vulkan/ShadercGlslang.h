// shaderc's C API subset on static glslang (ShadercGlslang.cpp), with shaderc's signatures.
#pragma once

#include <shaderc/shaderc.h>

namespace rhi
{
namespace vk
{
namespace glslang_shaderc
{

shaderc_compiler_t compiler_initialize();
void compiler_release(shaderc_compiler_t);
shaderc_compile_options_t compile_options_initialize();
void compile_options_release(shaderc_compile_options_t);
void compile_options_set_target_env(shaderc_compile_options_t, shaderc_target_env, uint32_t);
void compile_options_set_target_spirv(shaderc_compile_options_t, shaderc_spirv_version);
void compile_options_set_optimization_level(shaderc_compile_options_t, shaderc_optimization_level);
shaderc_compilation_result_t compile_into_spv(const shaderc_compiler_t, const char*, size_t, shaderc_shader_kind,
                                              const char*, const char*, const shaderc_compile_options_t);
void result_release(shaderc_compilation_result_t);
size_t result_get_length(const shaderc_compilation_result_t);
const char* result_get_bytes(const shaderc_compilation_result_t);
shaderc_compilation_status result_get_compilation_status(const shaderc_compilation_result_t);
const char* result_get_error_message(const shaderc_compilation_result_t);

}  // namespace glslang_shaderc
}  // namespace vk
}  // namespace rhi
