# Build your first F4SE plugin

**HelloCommonLib** writes a line to its log when Fallout 4 reaches the main menu. It uses FO4-CommonLib directly.
If you prefer a template with configuration, packaging and a frame callback, start with
[FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework) instead.

## Create the project

Use an x64 Developer PowerShell for Visual Studio 2022 or 2026 with the C++ desktop workload, CMake 3.21 or newer,
Ninja and [vcpkg](https://github.com/microsoft/vcpkg). Set `VCPKG_INSTALLATION_ROOT` to your vcpkg checkout.
You can build the DLL before installing the game.

```powershell
git init HelloCommonLib
Set-Location HelloCommonLib
git submodule add https://github.com/ArthurHub/FO4-CommonLib.git external/FO4-CommonLib
git -C external/FO4-CommonLib checkout v3.0.0
```

Stay on a released version. Read the [changelog](../../CHANGELOG.md) before you move to a newer one.

Create these three files in `HelloCommonLib/`. When adding the library to an existing project, merge the
dependencies into your project's vcpkg manifest.

**`vcpkg.json`**

```json
{
  "dependencies": ["rapidcsv", "rsm-mmio", "spdlog"]
}
```

**`CMakeLists.txt`**

```cmake
cmake_minimum_required(VERSION 3.21)
project(HelloCommonLib LANGUAGES CXX)

add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
add_compile_options(/bigobj /permissive- /Zc:preprocessor)
add_subdirectory(external/FO4-CommonLib/CommonLibF4)

add_library(HelloCommonLib SHARED main.cpp)
target_link_libraries(HelloCommonLib PRIVATE CommonLibF4::CommonLibF4)
```

The nested `CommonLibF4` directory builds just the library. The target supplies the include paths, C++23
requirement and runtime definitions.

> [!IMPORTANT]
> **Choose VR or flat before you read any field of a game object.** This example builds one DLL for both, which is safe
> only because it reads none. In such a cross build many members compile and then read the wrong place on one of the games.
> Add the [options for VR only or flat only](runtime-support.md#choose-a-build) to the configure command below, unless
> you need one DLL for both.

**`main.cpp`**

```cpp
#include "F4SE/F4SE.h"

F4SE_EXPORT constinit auto F4SEPlugin_Version = [] {
    F4SE::PluginVersionData data{};
    data.PluginName("HelloCommonLib");
    data.PluginVersion({ 1, 0, 0 });
    data.UsesAddressLibrary(true);
    data.UsesAddressLibraryAE(true);
    data.IsLayoutDependent(true);
    data.IsLayoutDependentAE(true);
    data.CompatibleVersions({ F4SE::RUNTIME_1_10_984, F4SE::RUNTIME_1_11_240 });
    return data;
}();

F4SE_EXPORT bool F4SEAPI F4SEPlugin_Query(const F4SE::QueryInterface* f4se, F4SE::PluginInfo* info)
{
    info->infoVersion = F4SE::PluginInfo::kVersion;
    info->name = "HelloCommonLib";
    info->version = F4SEPlugin_Version.pluginVersion;
    const auto version = f4se->RuntimeVersion();
    return !f4se->IsEditor() &&
           (version == F4SE::RUNTIME_VR_1_2_72 || version == F4SE::RUNTIME_1_10_163);
}

void OnMessage(F4SE::MessagingInterface::Message* message)
{
    if (message->type == F4SE::MessagingInterface::kGameLoaded) {
        F4SE::log::info("Reached the main menu");
    }
}

F4SE_PLUGIN_LOAD(const F4SE::LoadInterface* f4se)
{
    F4SE::Init(f4se);
    const auto* messages = F4SE::GetMessagingInterface();
    return messages && messages->RegisterListener(OnMessage);
}
```

VR and 1.10.163 call `F4SEPlugin_Query`. Newer flat loaders read `F4SEPlugin_Version` before the DLL runs,
which is why the export uses `constinit`. All four call `F4SEPlugin_Load`. Call `F4SE::Init` there before
using the interfaces. It loads the address database and starts the log under the exported plugin name.

## Build and run

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DVCPKG_TARGET_TRIPLET=x64-windows-static-md "-DCMAKE_TOOLCHAIN_FILE=$env:VCPKG_INSTALLATION_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build build --target HelloCommonLib
```

1. Install the [runtime dependencies](../../README.md#f4se-plugin-requirements) for your game version.
2. Put `build/HelloCommonLib.dll` in `Data/F4SE/Plugins/` through your mod manager or directly.
3. Launch through F4SE and wait for the main menu. Look for **Reached the main menu** in
   `Documents/My Games/Fallout4VR/F4SE/HelloCommonLib.log` or `Documents/My Games/Fallout4/F4SE/HelloCommonLib.log`.

Next, [log menu opens and closes](events.md) or [find an engine function](api-overview.md).
Before distributing a plugin, check the [license and source requirements](../../README.md#license).

## Troubleshooting

[`F4SE::Init`](../src/F4SE/API.cpp) loads the database before opening the plugin log. If initialization
reports a file error, check the files visible to the game in `Data/F4SE/Plugins/`, including any mod manager overrides.

| Executable version | Expected Address Library file |
| --- | --- |
| VR 1.2.72 | `version-1-2-72-0.csv` from VR Address Library 1.14.0 or newer |
| 1.10.163 | `version-1-10-163-0.bin` |
| 1.10.984 | `version-1-10-984-0.bin` |
| 1.11.240 | `version-1-11-240-0.bin` |

- **No plugin log.** Check the F4SE log for the DLL name and any version rejection. Verify the DLL is in
  `Data/F4SE/Plugins/` and that you launched through the matching script extender.
- **Only the plugin version appears.** Check whether `RegisterListener` succeeded and the game reached the menu.
- **An error names an ID or a binding.** Review the [missing address cases](runtime-support.md#missing-addresses)
  before changing the code.
