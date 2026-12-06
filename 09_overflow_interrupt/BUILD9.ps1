param([string]$WatcomRoot='C:\Users\GGLiu\Documents\ChatGPT\汇编语言\work\ow')
$ErrorActionPreference='Stop'
$env:WATCOM=$WatcomRoot
$env:INCLUDE=Join-Path $WatcomRoot 'h'
$env:PATH=(Join-Path $WatcomRoot 'binnt64')+';'+$env:PATH
Push-Location $PSScriptRoot
try {
 & (Join-Path $WatcomRoot 'binnt64\wcl.exe') '-q' '-bt=dos' '-ms' '-0' '-od' '-d2' '-fe=INTO9.EXE' 'INTO9.C'
 if($LASTEXITCODE -ne 0){throw 'Compilation failed'}
} finally {Pop-Location}
