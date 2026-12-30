# Decode a flat Address Library file

[`AddressLibDecoder`](src/main.cpp) reads one or more flat Fallout 4 Address Library `.bin` files and
writes a tab-separated `.txt` file beside each input. Only use files in the expected format.
The decoder trusts the entry count in the file. VR uses a CSV that you can read directly.

## Build and run

From the repository root, use the [library build environment](../CONTRIBUTING.md#prerequisites).
The preset installs `mmio` through vcpkg. Replace the sample path with a working copy of your input.

```powershell
cmake --preset build-debug-msvc-vcpkg-all
cmake --build --preset debug-msvc-vcpkg-all --target AddressLibDecoder
& .\build\debug-msvc-vcpkg-all\AddressLibDecoder\AddressLibDecoder.exe 'C:\Fallout builds\1.10.984\version-1-10-984-0.bin'
```

This writes `version-1-10-984-0.txt` in the same directory, **replacing any existing file with that name**.
Pass more input paths to decode several files in one run. With no paths, the command exits without writing anything.

## Read the output

Each row contains a decimal ID and a hexadecimal offset relative to the executable's image base.
For example, `42    0001000` means ID 42 maps to offset `0x1000`. The binary starts with a 64-bit
entry count followed by that many pairs of 64-bit unsigned IDs and offsets.

[Generate and decode a small example](../AddressLibGen/README.md#try-a-small-example) without game files.
