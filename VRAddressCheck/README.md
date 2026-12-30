# Check Fallout 4 VR addresses

[`vr_address_check.py`](vr_address_check.py) compares relocation declarations in the library headers with
the VR Address Library and a local executable. It also checks recognized call sites and setting names.
Run it after an address change. The game can stay closed.

## Generate a report

Use Python 3 with the standard library. From the repository root, replace the two example paths with
a readable Fallout4VR.exe 1.2.72 with decrypted code and the matching
[VR Address Library](https://www.nexusmods.com/fallout4/mods/64879) CSV. For release checks use the
[minimum supported version](../CommonLibF4/include/REL/IDDB.h) so that a newer CSV cannot hide a missing ID.

```powershell
$inputs = @(
    '--exe', 'C:\Fallout builds\VR\Fallout4VR-decrypted.exe',
    '--csv', 'C:\Fallout builds\VR\version-1-2-72-0.csv'
)
python VRAddressCheck/vr_address_check.py @inputs --out vr-report.md
```

The console shows counts. `--out` saves the detailed Markdown report. Two optional arguments help with investigation.

- `--db` accepts `fo4_database.csv` from the [VR address database](https://github.com/alandtse/fallout_vr_address_library)
  to add known function names to the report.
- `--include` selects the header tree. The default is this checkout's `CommonLibF4/include`.

## Interpret the result

**Exit code 1** means a tagged problem, a stale `broken` tag, or a failed call-site or setting check.
**Exit code 0** can still include untagged problems. Review the **Problems** section and the separate
count of missing RTTI and vtable IDs. Expected failures tagged `broken` appear under **Known broken**.

| Result | Meaning |
| --- | --- |
| `no VR address` | The selected ID is explicitly zero. Check that VR support was intentionally omitted |
| `ID missing in VR CSV` | A nonzero ID has no row. [Runtime lookup](../CommonLibF4/docs/runtime-support.md#missing-addresses) terminates the game. Check the CSV release and the ID |
| `outside the image` | The offset falls outside the executable's sections. A zero VR offset in a `VariantID` can also produce this result |
| `not a function start` | The address is inside another function or in a gap without recognized padding |
| `function in .data` | A callable resolved to data. Inspect the binding and its VR target |
| `ok`, `ok (leaf)` | The address matches a function start in `.pdata` or a possible leaf function after `int3` or `ret` |
| `ok (data)`, `ok (code)` | The address falls in a section of the image. The scanner did not classify the declaration as a callable |

The scanner recognizes specific declaration patterns in headers. It uses the CSV for IDs and reads VR
offsets directly. In [HookSites.h](../CommonLibF4/include/RE/Bethesda/HookSites.h), the offsets are
relative to functions. The separate call check verifies a five-byte relative call to the expected target.
It does not validate every patch site. For [VRSettings.h](../CommonLibF4/include/RE/Bethesda/VRSettings.h)
it compares setting names with those in the executable.

## VR markers

Use the [shared definitions](../README.md#what-works-on-vr). Place the marker on the relocation line
in the same change that adds or tests the binding.

- An offline match alone cannot establish the arguments, return value or observed effect.
- For `tested`, record an observable effect, or a mod that is known to work and relies on the binding. That some
  mod uses it is not enough. For a hook, confirm the live
  bytes and establish that the call is the intended one.
- For `verified`, an independent reader must also confirm the name, arguments, result and description without
  seeing the declaration first. Changing any of those four returns the tag to `tested` pending review.
- Give a reason with `broken`. If the address starts resolving, investigate before changing the tag.

See [Contributing](../CONTRIBUTING.md#add-or-change-a-binding) for the remaining checks.
