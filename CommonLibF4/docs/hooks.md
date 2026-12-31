# Hooks and patches

Check for an [event](events.md) first. If you need to intercept a particular engine call, start in
[`RE::HookSites`](../include/RE/Bethesda/HookSites.h). Each declaration describes the original instruction
or bytes for the runtimes that have it. `VRHookSites.h` and `FlatHookSites.h` preserve older names.

## Check a call site

For example, `UpdateTimerSetDeltaTime` is the call to
[`bhkWorld::SetDeltaTime`](../include/RE/Bethesda/BSHavok.h) from the main timer update.
Run this diagnostic after `F4SE::Init`. It reads the site and leaves the game code unchanged.

```cpp
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"

bool CheckTimerCall()
{
    const auto& site = RE::HookSites::UpdateTimerSetDeltaTime;
    if (!site.address() || !site.callee()) {
        F4SE::log::error("Timer call or target unavailable on this runtime");
        return false;
    }
    if (!site.Verify()) {
        F4SE::log::error("Unexpected timer call at 0x{:X}", site.address());
        return false;
    }
    return true;
}
```

`address()` points to the call instruction. `callee()` is the expected target. The zero checks cover
sites explicitly absent on this runtime. A [missing database ID](runtime-support.md#missing-addresses)
fails during lookup. `Verify()` checks that the
instruction is a five-byte relative call (`E8`) and resolves to that target. A mismatch can mean another mod
redirected the call or the executable differs. Leave the site untouched and report the failure to the caller, unless
you know the call to be one that several plugins share, as in [the example below](#a-complete-hook-run-work-on-the-game-thread).

## Redirecting a call

1. Confirm the target signature on each runtime, including any implicit object pointer. For this timer call the
   target is static and takes `(float, bool, bool)`. A verified instruction alone cannot establish that signature.
2. Reserve trampoline space during initialization using [`F4SE::InitInfo`](../include/F4SE/API.h) with
   `trampoline = true` and a sufficient `trampolineSize` for all your hooks.
3. Install once while no other thread can execute the site. Check `Verify()` immediately before writing.
   [`F4SE::GetTrampoline().write_call<5>`](../include/F4SE/Trampoline.h) takes the **call address** and
   replacement function and returns the previous target address. You have that address only once the replacement is
   live, so a replacement that another thread may reach at that moment must not depend on it yet.
4. Keep the original target with its exact signature. For an observation hook, forward the original arguments
   once and preserve the return value. Calling through the patched site again would re-enter your hook.

## A complete hook: run work on the game thread

The game makes this call once a frame on its main thread, in menus and while paused, once its data is loaded.
[FO4-CommonFramework](https://github.com/ArthurHub/FO4-CommonFramework) hooks the same two sites for its frame. The code
below was compiled for all three builds and has not been run as a whole.

```cpp
#include "F4SE/F4SE.h"
#include "RE/Fallout.h"

#include <functional>
#include <mutex>
#include <utility>
#include <vector>

namespace GameThread
{
    // The call's one argument is the object. It returns nothing.
    using Call = void (*)(void*);

    Call                               g_next = nullptr;
    std::mutex                         g_lock;
    std::vector<std::function<void()>> g_tasks;

    void OnFrame(void* a_object)
    {
        std::vector<std::function<void()>> tasks;
        {
            const std::scoped_lock lock{ g_lock };
            tasks.swap(g_tasks);
        }
        for (const auto& task : tasks) {
            task();
        }
        g_next(a_object);  // the game's function, or the hook that was there before
    }

    // From any thread. Capture copies: the task runs after the caller has returned.
    void Queue(std::function<void()> a_task)
    {
        const std::scoped_lock lock{ g_lock };
        g_tasks.push_back(std::move(a_task));
    }

    // In F4SEPlugin_Load, after F4SE::Init.
    bool Install()
    {
        const auto& site = REL::Module::IsVR() ? RE::HookSites::MainUpdateFrameTick : RE::HookSites::OnIdleDemoteQueuedActors;
        const auto  address = site.address();
        if (!address || *reinterpret_cast<const std::uint8_t*>(address) != 0xE8) {
            F4SE::log::error("No frame: the game has no call there");
            return false;
        }
        if (!site.Verify()) {
            F4SE::log::info("The frame's call is hooked already. Calling on to that hook");
        }
        g_next = reinterpret_cast<Call>(F4SE::GetTrampoline().write_call<5>(address, &OnFrame));
        return true;
    }
}

F4SE_PLUGIN_LOAD(const F4SE::LoadInterface* f4se)
{
    F4SE::Init(f4se, F4SE::InitInfo{ .trampoline = true, .trampolineSize = 14 });  // 14 bytes for each hook
    return GameThread::Install();
}
```

- **It chains.** `write_call` returns where the call went before, the game's function or another plugin's hook, and
  `OnFrame` calls that. A hook that doesn't call on switches the other plugins' frames off.
- **It is installed while plugins load**, on the main thread, before the game makes the call for the first time. `g_next` is
  set only after the call is written, so a site another thread may be in needs `g_next` set to `site.callee()` first.
- **It checks for a call, not for the target,** because several plugins share this one. For a call of your own choice use
  `Verify()` and leave the site alone when it fails.
- **A task must not throw.** Catch exceptions in it, or the game ends.

To use it, call `GameThread::Queue([formID] { /* ... */ });` from an event sink or a thread of your own.

## Checking a patch site

A `PatchSite` describes bytes, which may begin inside an instruction. `Verify()` compares the bytes at
`address()` with the expected sequence for this runtime. `size()` is the length of that sequence.
A patch that also uses the preceding padding must check `HasPadding()` separately before using
`PaddingAddress()`. A successful byte check gives no guarantee about the padding.

For a plugin with several required sites, check all of them before changing any. Include the site name,
runtime and failed check in your diagnostic so someone can investigate a conflict.
