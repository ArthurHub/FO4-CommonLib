# Match Address Library IDs for Fallout 4 1.11.x

[`ae_address_match.py`](ae_address_match.py) compares two flat Fallout 4 builds offline. Use it to find
1.11.x (AE) IDs for bindings that currently rely on their 1.10.984 (NG) ID. Start with a report.
**Only `--write` edits the library.**

## Generate a report

Use Python 3 with the standard library. Run this PowerShell example from the repository root, replacing
the four paths with your executables and their matching [Address Library](https://www.nexusmods.com/fallout4/mods/47327)
files. Keep the NG and AE files in separate directories if both executables are named `Fallout4.exe`.

```powershell
$inputs = @(
    '--ng-exe', 'C:\Fallout builds\1.10.984\Fallout4.exe',
    '--ng-lib', 'C:\Fallout builds\1.10.984\version-1-10-984-0.bin',
    '--ae-exe', 'C:\Fallout builds\1.11.240\Fallout4.exe',
    '--ae-lib', 'C:\Fallout builds\1.11.240\version-1-11-240-0.bin'
)
python AEAddressMatch/ae_address_match.py @inputs --out ae-report.md
```

The report goes to stdout. `--out` also saves a Markdown copy. The script scans `.h` files under
`CommonLibF4/include` and `.cpp` files under `CommonLibF4/src`. Use `--root` to point at another
`CommonLibF4` directory containing both trees.

For additional matches, pass `--ref` once per reference header. Each must use decimal triples in
**1.10.163, 1.10.984, 1.11.x** order, as in the headers used by
[F4SEMenuFramework](https://github.com/DCCStudios/F4SEMenuFramework). FO4-CommonLib uses its third
argument for VR, so its own three-argument declarations are unsuitable as reference triples.

```powershell
$inputs += @('--ref', 'C:\Reference\IDs.h', '--ref', 'C:\Reference\IDs_NiRTTI.h')
python AEAddressMatch/ae_address_match.py @inputs --out ae-report.md
```

## Read the report

**Check the report even when the command succeeds.** Unpaired entries and failed call-site checks do
not set a failing exit code. An existing fourth argument, including zero, or a zero NG ID excludes a
declaration from matching. A rerun against a newer 1.11.x release therefore leaves existing overrides intact.

| Report section | What to check |
| --- | --- |
| Counts by group | How many declarations kept an ID, gained a match or remain unresolved |
| Call sites on 1.11.x | Whether each recognized [call site](../CommonLibF4/docs/hooks.md) still calls its expected target. This check reads instruction bytes from the supplied executable |
| Paired outside the generated tables | File, line, NG ID, proposed AE ID and matching method for individual bindings |
| Unpaired | Entries for which the script found no usable AE ID. Check whether the engine feature still exists before adding an override |

The report checks call sites against the source tree as it stands. In a report-only run, proposed edits
have not been applied. A [nonzero ID absent from the database](../CommonLibF4/docs/runtime-support.md#missing-addresses)
terminates the game at lookup.

## How matching works

| Binding | Evidence |
| --- | --- |
| `RTTI_IDs.h` | Unique mangled type name in both executables, ignoring anonymous namespace hashes and, if needed, lambda hashes |
| `VTABLE_IDs.h` | Type, offset and constructor displacement offset from the complete object locator |
| Functions, globals and `NiRTTI_IDs.h` | An existing NG ID is kept if present in the AE database. Otherwise, a reference must point to the same kind of address, such as a function start or data |

For `.data`, the matcher compares distances to neighboring known addresses. If neither distance agrees,
a moved candidate needs agreement from at least two reference files. With no reference match, the two
neighbors can identify a location when both predict the same address and it has an ID.

## Apply reviewed matches

Run `python AEAddressMatch/ae_address_match.py @inputs --write --out ae-applied.md` with the same inputs.
Review `git diff -- CommonLibF4` and the new call-site results. A two-ID declaration such as
`RelocationID(100, 200)` becomes `RelocationID(100, 200, 100, 300)` if the AE ID is 300. The explicit
third value preserves the original VR fallback. Existing third values, including VR offsets, are preserved.

[Build and test the affected configurations](../CONTRIBUTING.md#build-and-test) before using a match in game.
