# 1.11.x address match

`ae_address_match.py` gives each relocation in CommonLibF4 its Fallout 4 1.11.x (AE) Address Library ID, with no
game running. It needs Python 3 and nothing else.

```
python ae_address_match.py --ng-exe <1.10.984 Fallout4.exe> --ng-lib version-1-10-984-0.bin
    --ae-exe <1.11.x Fallout4.exe> --ae-lib version-1-11-240-0.bin
    --ref <F4SEMenuFramework>/extern/commonlibf4/include/RE/IDs.h --ref <...>/IDs_NiRTTI.h
    [--write] [--out report.md]
```

- `--ng-exe`, `--ng-lib`: `Fallout4.exe` 1.10.984 and its file of [Address Library for F4SE Plugins](https://www.nexusmods.com/fallout4/mods/47327).
- `--ae-exe`, `--ae-lib`: the 1.11.x `Fallout4.exe` and its file.
- `--ref`: an `IDs.h` of another CommonLibF4 whose entries read `{ 1.10.163, 1.10.984, 1.11.x }`, as
  [F4SEMenuFramework](https://github.com/DCCStudios/F4SEMenuFramework)'s and DearModdingUI's do. Repeatable.
- `--write` writes the fourth values; without it the script only reports.

The exes may be the Steam copies: only `.rdata`, `.data` and `.pdata` are read, which SteamStub leaves unencrypted.

## What it does

On 1.11.x, `REL` takes a relocation's fourth value, or its 1.10.984 ID when it has none: the 1.11.x Address Library
keeps most 1.10.984 IDs, and drops the ID of an address it moved rather than pointing it elsewhere. The script finds
the 1.11.x ID of every relocation whose 1.10.984 ID the 1.11.x file lacks, or has for another thing:

| Where | How |
| --- | --- |
| `RTTI_IDs.h` | the type descriptor of the same mangled name in the 1.11.x exe |
| `VTABLE_IDs.h` | the vtable whose complete object locator has the same type, offset and constructor displacement offset |
| the rest: singletons, functions, `NiRTTI_IDs.h` | a reference's 1.11.x ID, of the same kind as on 1.10.984 (a function start, code, `.rdata`, `.data`); data also keeps its distance to a nearest known neighbor |

- A name matches without the hash of an anonymous namespace, which differs per build, and failing that without a
  lambda's hash too. A name that is not unique in either exe is left unpaired.
- Data that moved against both its neighbors is taken from the references only when two of them agree. Data no
  reference pairs is placed where both nearest neighbors put it.
- A table entry `{ 1.10.163, 1.10.984 }` becomes `{ 1.10.163, 1.10.984, 1.10.163, 1.11.x }`: the third value is VR's,
  which the two-value form takes from the first.

The report lists each pairing outside the generated tables, and what stays unpaired: a type 1.11.x dropped (Creation
Club's), or one no name pins down. Using an unpaired relocation on 1.11.x stops the plugin with its ID named.
`HookSites`' call sites that 1.11.x has are checked to still call their callee there.

A new 1.11.x build is a rerun against its exe and file: a relocation with a fourth value is left as it is, so a
moved one gets its new ID by hand, or by removing the fourth values first.
