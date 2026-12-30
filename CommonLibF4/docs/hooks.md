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
redirected the call or the executable differs. Leave the site untouched and report the failure to the caller.

## Redirecting a call

1. Confirm the target signature on each runtime, including any implicit object pointer. For this timer call the
   target is static and takes `(float, bool, bool)`. A verified instruction alone cannot establish that signature.
2. Reserve trampoline space during initialization using [`F4SE::InitInfo`](../include/F4SE/API.h) with
   `trampoline = true` and a sufficient `trampolineSize` for all your hooks.
3. Install once while no other thread can execute the site. Check `Verify()` immediately before writing.
   [`F4SE::GetTrampoline().write_call<5>`](../include/F4SE/Trampoline.h) takes the **call address** and
   replacement function and returns the previous target address.
4. Keep the original target with its exact signature. For an observation hook, forward the original arguments
   once and preserve the return value. Calling through the patched site again would re-enter your hook.

## Checking a patch site

A `PatchSite` describes bytes, which may begin inside an instruction. `Verify()` compares the bytes at
`address()` with the expected sequence for this runtime. `size()` is the length of that sequence.
A patch that also uses the preceding padding must check `HasPadding()` separately before using
`PaddingAddress()`. A successful byte check gives no guarantee about the padding.

For a plugin with several required sites, check all of them before changing any. Include the site name,
runtime and failed check in your diagnostic so someone can investigate a conflict.
