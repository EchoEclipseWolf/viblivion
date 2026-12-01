# Builds dxso_test.exe (DXSO -> GLSL translator + shaderc wrapper test driver).
#   python -I toolchain\tools\dxso_test\build.py [--out DIR]     (default DIR: E:\vk-work\dxso_build)
# Uses the MSVC environment cached in build\x64\env.json and copies shaderc_shared.dll from the Vulkan SDK next to
# the executable (ShaderCompiler looks next to the exe first).
import json
import os
import shutil
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
VK_DIR = os.path.join(ROOT, 'src', 'RHI', 'Vulkan')
SDK_BIN = r'C:\VulkanSDK\1.3.243.0\Bin'


def main():
    out = r'E:\vk-work\dxso_build'
    if '--out' in sys.argv:
        out = sys.argv[sys.argv.index('--out') + 1]
    os.makedirs(out, exist_ok=True)
    env = json.load(open(os.path.join(ROOT, 'build', 'x64', 'env.json')))
    cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
    srcs = [os.path.join(HERE, 'dxso_test.cpp'), os.path.join(VK_DIR, 'DxsoTranslator.cpp'),
            os.path.join(VK_DIR, 'ShaderCompiler.cpp')]
    args = [cl, '/nologo', '/std:c++17', '/O2', '/EHsc', '/MT', '/W4', '/DNOMINMAX',
            '/I' + VK_DIR, '/I' + os.path.join(ROOT, 'src', 'ThirdParty', 'shaderc', 'include'),
            '/Fo' + out + os.sep, '/Fe' + os.path.join(out, 'dxso_test.exe')] + srcs
    r = subprocess.run(args, env=env, cwd=out)
    if r.returncode != 0:
        sys.exit(r.returncode)
    shutil.copy2(os.path.join(SDK_BIN, 'shaderc_shared.dll'), out)
    print('built', os.path.join(out, 'dxso_test.exe'))


if __name__ == '__main__':
    main()
