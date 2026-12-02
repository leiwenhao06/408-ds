$ErrorActionPreference = 'Stop'
$projectRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildPath = [IO.Path]::GetFullPath((Join-Path $projectRoot 'build'))
if ([IO.Path]::GetDirectoryName($buildPath) -ne $projectRoot) {
    throw 'Refusing to clean outside the project root.'
}
if (Test-Path -LiteralPath $buildPath) {
    $item = Get-Item -LiteralPath $buildPath -Force
    if ($item.Attributes -band [IO.FileAttributes]::ReparsePoint) {
        throw 'Refusing to clean a linked build directory.'
    }
    Remove-Item -LiteralPath $buildPath -Recurse -Force
}
