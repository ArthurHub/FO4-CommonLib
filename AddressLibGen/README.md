# Generate flat Address Library files

[`AddressLibGen`](src/main.cpp) groups matching addresses across executable versions, assigns a new ID to
each group and writes one `.bin` per version. It takes **no arguments**. It reads the `mappings` directory
under the current working directory and writes the binaries in the current working directory.

> [!WARNING]
> Existing output files with matching names are truncated. IDs start at zero and are assigned by the tool.
> They can differ from published Address Library IDs. Use an isolated working directory and keep these
> binaries separate from the files installed with the game.

## Prepare mappings

Use a filename such as `mappings/1.10.163_1.10.984.txt`. Both versions must have three numeric components.
The generator skips the first **18 lines** of each file. Each subsequent row contains two tab-separated
hexadecimal virtual addresses, in the same order as the versions in the filename. The tool subtracts
`0x140000000` from each address.

## Try a small example

From the repository root, use the [library build environment](../CONTRIBUTING.md#prerequisites).
This creates a fresh directory under `build` and writes two synthetic pairs. The backtick-t in the
PowerShell strings inserts a tab.

```powershell
cmake --preset build-debug-msvc-vcpkg-all
cmake --build --preset debug-msvc-vcpkg-all --target AddressLibGen AddressLibDecoder
$tools = (Resolve-Path build/debug-msvc-vcpkg-all).Path
$work = New-Item -ItemType Directory -Path "build/mapping-$([guid]::NewGuid())"
Push-Location $work.FullName
try {
    New-Item -ItemType Directory -Path mappings | Out-Null
    $rows = @('header') * 18
    $rows += "140001000`t140002000", "140003000`t140004000"
    $rows | Set-Content mappings/1.10.163_1.10.984.txt -Encoding ascii
    & "$tools/AddressLibGen/AddressLibGen.exe"
    & "$tools/AddressLibDecoder/AddressLibDecoder.exe" version-1-10-163-0.bin version-1-10-984-0.bin
    Get-Content version-1-10-163-0.txt, version-1-10-984-0.txt
} finally {
    Pop-Location
}
```

Compare the [decoded files](../AddressLibDecoder/README.md) in `$work.FullName`. The ID for offset
`1000` in the first file should correspond to `2000` in the second, and `3000` to `4000`.
ID order can vary. If the command succeeds with no output files, check the working directory and filename pattern.
