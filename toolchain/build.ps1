# Build and install the x64 game. Use -Config Debug for source debugging or -Rebuild for a fresh compile.
# -Win32 or a legacy x86 option selects the portable toolchains in .\toolchain.
#   vs2005 - VC++ 2005 Express RTM (cl 14.00.50727.42) -> Oblivion.Win32.sln
#   vc71   - VC++ Toolkit 2003 (cl 13.10.3052)        -> Havok.sln (via build_havok.py)
#   psdk   - Platform SDK for Windows Server 2003 R2 (March 2006)
#   dxsdk_oct2005 - DirectX 9.0 SDK (October 2005)
# usage: powershell -File toolchain\build.ps1 [-Config "Release"|"Release GOG"] [-SkipHavok] [-Rebuild] [-FpsUnlock]
param(
    [ValidateSet('Release', 'Release GOG', 'Debug')][string]$Config = "Release",
    [switch]$SkipHavok,
    [switch]$Rebuild,
    [switch]$FpsUnlock,
    [switch]$Win32
)
$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
$TC = $PSScriptRoot
$legacy = $Win32 -or $SkipHavok -or $FpsUnlock -or ($PSBoundParameters.ContainsKey('Config') -and $Config -ne 'Debug')
if ($legacy -and $Config -eq 'Debug') { throw 'Debug is available with the x64 build only.' }
if (-not $legacy) {
    $buildArgs = @('-I', (Join-Path $TC 'build_x64.py'), '--config', $Config, '--link')
    if ($Rebuild) { $buildArgs += '--clean' }
    & python @buildArgs
    exit $LASTEXITCODE
}
$VS = Join-Path $TC "vs2005"
$PSDK = Join-Path $TC "psdk"

if (-not $SkipHavok) {
    $havokArgs = @("-I", (Join-Path $TC "build_havok.py"))
    if ($Rebuild) { $havokArgs += "--clean" }
    & python @havokArgs
    if ($LASTEXITCODE -ne 0) { throw "Havok build failed" }
}

$env:PATH = "$VS\Common7\IDE;$VS\VC\bin;$PSDK\Bin;$env:PATH"
$env:INCLUDE = "$VS\VC\include;$PSDK\Include"
$env:LIB = "$VS\VC\lib;$PSDK\Lib"

# -FpsUnlock defines TES4_FPS_UNLOCK via the CL env var, which vcbuild can't see: a mode switch forces a rebuild.
$env:CL = $(if ($FpsUnlock) { "/DTES4_FPS_UNLOCK" } else { "" })
$modeFile = Join-Path $Root "build\vs\$Config\.buildmode"
$mode = $(if ($FpsUnlock) { "fpsunlock" } else { "retail" })
$lastMode = $(if (Test-Path $modeFile) { (Get-Content $modeFile -Raw).Trim() } else { "retail" })
if ($lastMode -ne $mode -and -not $Rebuild) {
    Write-Host "Build mode changed ($lastMode -> $mode): rebuilding $Config."
    $Rebuild = $true
}

$vcbuildArgs = @("/useenv", "/nologo")
if ($Rebuild) { $vcbuildArgs += "/rebuild" }
$vcbuildArgs += @((Join-Path $Root "Oblivion.Win32.sln"), "$Config|Win32")
$exe = Join-Path $Root "build\vs\$Config\Oblivion.exe"
$start = Get-Date
& (Join-Path $VS "VC\vcpackages\vcbuild.exe") @vcbuildArgs
$code = $LASTEXITCODE
# The forced link (/FORCE:MULTIPLE /FORCE:UNRESOLVED) exits non-zero even when the exe is written.
if ($code -ne 0) {
    if ((Test-Path $exe) -and (Get-Item $exe).LastWriteTime -ge $start) {
        Write-Warning "vcbuild exited $code (forced link with unresolved externals) but the exe was produced."
    } else {
        throw "Oblivion build failed (vcbuild exit $code)"
    }
}
New-Item -ItemType Directory -Force (Split-Path $modeFile) | Out-Null
Set-Content -Path $modeFile -Value $mode -Encoding ascii
Write-Host "Built ($mode): $exe"
