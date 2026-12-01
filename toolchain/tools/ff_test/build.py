# Builds ff_test.exe (fixed-function GLSL generator test: src/RHI/Vulkan/VkFixedFunction.cpp + ShaderCompiler).
#   python -I toolchain\tools\ff_test\build.py [--out DIR] [--run]   (default DIR: E:\vk-work\ff_build)
# --run runs the test afterwards (GLSL / SPIR-V go to E:\vk-work\ff_out).
# Uses the MSVC environment cached in build\x64\env.json and copies shaderc_shared.dll from the Vulkan SDK next to
# the executable (ShaderCompiler looks next to the exe first).
import json
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
SRC = os.path.join(ROOT, 'src')
VK_DIR = os.path.join(SRC, 'RHI', 'Vulkan')
SDK_BIN = r'C:\VulkanSDK\1.3.243.0\Bin'


def main():
    out = r'E:\vk-work\ff_build'
    if '--out' in sys.argv:
        out = sys.argv[sys.argv.index('--out') + 1]
    os.makedirs(out, exist_ok=True)
    env = json.load(open(os.path.join(ROOT, 'build', 'x64', 'env.json')))
    cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
    srcs = [os.path.join(HERE, 'ff_test.cpp'), os.path.join(VK_DIR, 'VkFixedFunction.cpp'),
            os.path.join(VK_DIR, 'ShaderCompiler.cpp')]
    args = [cl, '/nologo', '/std:c++17', '/O2', '/EHsc', '/MT', '/W4', '/DNOMINMAX',
            '/I' + SRC, '/I' + VK_DIR, '/I' + os.path.join(SRC, 'ThirdParty', 'vulkan-headers', 'include'),
            '/I' + os.path.join(SRC, 'ThirdParty', 'shaderc', 'include'),
            '/Fo' + out + os.sep, '/Fe' + os.path.join(out, 'ff_test.exe')] + srcs
    r = subprocess.run(args, env=env, cwd=out)
    if r.returncode != 0:
        sys.exit(r.returncode)
    shutil.copy2(os.path.join(SDK_BIN, 'shaderc_shared.dll'), out)
    exe = os.path.join(out, 'ff_test.exe')
    print('built', exe)
    if '--run' in sys.argv:
        sys.exit(subprocess.run([exe]).returncode)


if __name__ == '__main__':
    main()
