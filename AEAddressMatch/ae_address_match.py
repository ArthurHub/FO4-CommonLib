"""
Give each relocation in CommonLibF4 its 1.11.x (AE) Address Library ID, with no game running.

REL resolves a relocation on 1.11.x by its fourth value, or by its 1.10.984 (NG) ID when it has none. This finds the
1.11.x ID of every relocation whose NG ID the 1.11.x Address Library lacks or has for another thing, and writes it as
the fourth value:

- RTTI_IDs.h: the type descriptor of the same mangled name in the 1.11.x exe, the hash of an anonymous namespace
  left out, as it differs per build;
- VTABLE_IDs.h: the vtable of the same complete object locator (type, offset, constructor displacement offset);
- the rest (singletons, functions, NiRTTI_IDs.h): the 1.11.x ID that other CommonLibF4s pair with the same NG ID
  (--ref, an IDs.h whose entries read { 1.10.163, 1.10.984, 1.11.x }), checked in the 1.11.x Address Library and exe:
  the same kind of thing as in 1.10.984 (a function start, code, .rdata, .data) and, for data, the same distance to
  the nearest type descriptors on each side. Data that no reference pairs is placed by those distances alone, when
  both sides agree.

Only .rdata, .data and .pdata are read, which SteamStub leaves unencrypted on disk. Usage:

    python ae_address_match.py --ng-exe <1.10.984 Fallout4.exe> --ng-lib version-1-10-984-0.bin
        --ae-exe <1.11.x Fallout4.exe> --ae-lib version-1-11-240-0.bin [--ref IDs.h ...] [--root ../CommonLibF4]
        [--write] [--out report.md]

Without --write it only reports. HookSites' call sites are checked on 1.11.x as well.
"""
import argparse
import bisect
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

NUM = r"(0x[0-9A-Fa-f]+|\d+)"
# RelocationID{ f4, ng }, RelocationID Name{ f4, ng }, RelocationID(f4, ng, vr), VariantID(f4, ng, vrOffset); a fourth
# value is the 1.11.x one
RE_RELOC = re.compile(
    r"\b(RelocationID|VariantID)(\s*(?:\w+\s*)?)([({])\s*" + NUM + r"\s*,\s*" + NUM + r"\s*(?:,\s*" + NUM + r"\s*)?(?:,\s*" + NUM + r"\s*)?([)}])"
)
RE_ANON = re.compile(r"\?A0x[0-9a-fA-F]+@")
RE_LAMBDA = re.compile(r"<lambda_[0-9a-f]+>")
RE_CALLSITE = re.compile(
    r"CallSite\s+(\w+)\s*\{\s*REL::VariantID\(([^)]*)\),(?:\s*//[^\n]*)?\s*REL::VariantOffset\(([^)]*)\),(?:\s*//[^\n]*)?\s*REL::VariantID\(([^)]*)\)"
)


def norm(mangled, lambdas=False):
    """
    A mangled name without the hashes that change between builds: an anonymous namespace's always, and with lambdas
    a lambda's, which changes with the code around it. Matching tries the name with its lambdas first, and without
    them only when that finds nothing; a name that is not unique in either exe is left unpaired.
    """
    name = RE_ANON.sub("?A0x@", mangled)
    return RE_LAMBDA.sub("<lambda>", name) if lambdas else name


def unique(ng_index, ae_index, key, loose_key, ng_loose, ae_loose):
    """The 1.11.x address of the one thing with this key in both exes, by its exact key, else its loose one."""
    for index_ng, index_ae, k in ((ng_index, ae_index, key), (ng_loose, ae_loose, loose_key)):
        a, b = index_ng.get(k, []), index_ae.get(k, [])
        if len(a) == 1 and len(b) == 1:
            return b[0], None
    return None, f"{len(ng_index.get(key, []))} on 1.10.984, {len(ae_index.get(key, []))} on 1.11.x"


def load_lib(path):
    """An Address Library file of flat Fallout 4: a count, then (id, offset) pairs."""
    data = Path(path).read_bytes()
    (count,) = struct.unpack_from("<Q", data, 0)
    return dict(struct.iter_unpack("<QQ", data[8 : 8 + count * 16]))


class Exe:
    """A Fallout4.exe with its Address Library: sections, function starts, RTTI type descriptors and vtables."""

    def __init__(self, exe, lib):
        d = self.d = Path(exe).read_bytes()
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        nsec = struct.unpack_from("<H", d, pe + 6)[0]
        optsize = struct.unpack_from("<H", d, pe + 20)[0]
        opt = pe + 24
        self.base = struct.unpack_from("<Q", d, opt + 24)[0]
        self.secs = {}
        for i in range(nsec):
            s = opt + optsize + i * 40
            name = d[s : s + 8].rstrip(b"\0").decode()
            vs, va, rs, rp = struct.unpack_from("<IIII", d, s + 8)
            self.secs[name] = (va, max(vs, rs), rp, rs)
        exc_rva, exc_size = struct.unpack_from("<II", d, opt + 112 + 3 * 8)
        o = self.off(exc_rva)
        self.starts = {struct.unpack_from("<I", d, o + k * 12)[0] for k in range(exc_size // 12)}
        self.id2off = load_lib(lib)
        self.off2id = {}
        for i, off in self.id2off.items():
            self.off2id.setdefault(off, i)
        self._scan_rtti()

    def off(self, rva):
        for va, size, rp, rs in self.secs.values():
            if va <= rva < va + size:
                return rp + rva - va if rva - va < rs else None
        return None

    def kind(self, rva):
        for name, (va, size, _, _) in self.secs.items():
            if va <= rva < va + size:
                if name == ".text":
                    return "func" if rva in self.starts else "code"
                return name
        return "?"

    def cstr(self, rva):
        o = self.off(rva)
        if o is None:
            return None
        return self.d[o : self.d.find(b"\0", o, o + 4096)].decode("latin-1")

    def _scan_rtti(self):
        d = self.d
        i = d.find(b".?AVtype_info@@\0")
        needle = d[i - 0x10 : i - 0x8]  # type_info's vtable, the first field of every type descriptor
        va, _, rp, rs = self.secs[".data"]
        self.td_name = {}
        pos = d.find(needle, rp, rp + rs)
        while pos != -1:
            if (pos - rp) % 8 == 0:
                name = self.cstr(va + pos - rp + 0x10)
                if name and len(name) > 2 and name[0] == ".":
                    self.td_name[va + pos - rp] = name
            pos = d.find(needle, pos + 1, rp + rs)
        self.td_by_name = defaultdict(list)
        self.td_by_loose = defaultdict(list)
        for rva, n in self.td_name.items():
            self.td_by_name[norm(n)].append(rva)
            self.td_by_loose[norm(n, True)].append(rva)
        # complete object locators (signature 1, pSelf its own rva), then the vtables after a pointer to one
        va, _, rp, rs = self.secs[".rdata"]
        cols = {}
        for o in range(rp, rp + rs - 24, 4):
            sig, offset, cd, ptd, _, pself = struct.unpack_from("<IIIIII", d, o)
            if sig == 1 and pself == va + o - rp and ptd in self.td_name:
                cols[self.base + pself] = (self.td_name[ptd], offset, cd)
        self.vt_key = {}
        for o in range(rp, rp + rs - 8, 8):
            key = cols.get(struct.unpack_from("<Q", d, o)[0])
            if key is not None:
                self.vt_key[va + o - rp + 8] = key
        self.vt_by_key = defaultdict(list)
        self.vt_by_loose = defaultdict(list)
        for rva, (name, offset, cd) in self.vt_key.items():
            self.vt_by_key[(norm(name), offset, cd)].append(rva)
            self.vt_by_loose[(norm(name, True), offset, cd)].append(rva)


def load_refs(paths):
    """NG ID -> {1.11.x ID: the reference files that pair them}, from entries of three IDs."""
    refs = defaultdict(lambda: defaultdict(set))
    for p in paths:
        for a, n, x in re.findall(r"\{\s*(\d+),\s*(\d+),\s*(\d+)\s*\}", Path(p).read_text(encoding="utf-8", errors="replace")):
            if n != x:
                refs[int(n)][int(x)].add(p)
    return refs


class Matcher:
    def __init__(self, ng, ae, refs):
        self.ng, self.ae, self.refs = ng, ae, refs
        # anchors in .data: the IDs both Address Libraries have there, and the type descriptors of one name in both
        pairs = set()
        for i in ng.id2off.keys() & ae.id2off.keys():
            a, b = ng.id2off[i], ae.id2off[i]
            if ng.kind(a) == ".data" and ae.kind(b) == ".data":
                pairs.add((a, b))
        for name, rvas in ng.td_by_name.items():
            other = ae.td_by_name.get(name, [])
            if len(rvas) == 1 and len(other) == 1:
                pairs.add((rvas[0], other[0]))
        # and the references' pairs, for the blocks 1.11.x renumbered whole (the singletons): a wrong one has
        # neighbors at other distances, and a pair is never checked against itself
        for n, xs in refs.items():
            for x in xs:
                a, b = ng.id2off.get(n), ae.id2off.get(x)
                if a is not None and b is not None and ng.kind(a) == ".data" and ae.kind(b) == ".data":
                    pairs.add((a, b))
        pairs = sorted(pairs)
        self.anchor_ng = [p[0] for p in pairs]
        self.anchor_ae = [p[1] for p in pairs]

    def rtti(self, ng_id):
        off = self.ng.id2off.get(ng_id)
        name = self.ng.td_name.get(off)
        if name is None:
            return None, "not a type descriptor on 1.10.984"
        rva, why = unique(self.ng.td_by_name, self.ae.td_by_name, norm(name), norm(name, True), self.ng.td_by_loose, self.ae.td_by_loose)
        if rva is None:
            return None, f"{name}: {why}"
        return self.ae.off2id.get(rva), "rtti"

    def vtable(self, ng_id):
        key = self.ng.vt_key.get(self.ng.id2off.get(ng_id))
        if key is None:
            return None, "not a vtable on 1.10.984"
        name, offset, cd = key
        exact, loose = (norm(name), offset, cd), (norm(name, True), offset, cd)
        rva, why = unique(self.ng.vt_by_key, self.ae.vt_by_key, exact, loose, self.ng.vt_by_loose, self.ae.vt_by_loose)
        if rva is None:
            return None, f"{name}: {why}"
        return self.ae.off2id.get(rva), "vtable"

    def neighbors(self, ng_off):
        """The nearest anchor below and above the data, the data's own address left out."""
        lo = bisect.bisect_left(self.anchor_ng, ng_off) - 1
        hi = bisect.bisect_right(self.anchor_ng, ng_off)
        return [j for j in (lo, hi) if 0 <= j < len(self.anchor_ng)]

    def layout(self, ng_off, ae_off):
        """How many of the two nearest anchors keep their distance to the data: 0, 1 or 2."""
        return sum(ae_off - self.anchor_ae[j] == ng_off - self.anchor_ng[j] for j in self.neighbors(ng_off))

    def other(self, ng_id):
        ng_off = self.ng.id2off.get(ng_id)
        if ng_off is None:
            return None, "not in the 1.10.984 address library"
        kind = self.ng.kind(ng_off)
        good, moved = [], []
        for a, files in sorted(self.refs.get(ng_id, {}).items()):
            ae_off = self.ae.id2off.get(a)
            if ae_off is None or self.ae.kind(ae_off) != kind:
                continue
            if kind != ".data" or self.layout(ng_off, ae_off):
                good.append(a)
            elif len(files) > 1:
                moved.append(a)  # moved against both neighbors: only references that agree vouch for it
        if len(good) == 1:
            return good[0], "reference"
        if len(good) > 1:
            return None, f"references disagree: {good}"
        if len(moved) == 1:
            return moved[0], "references agreeing, layout moved"
        if kind == ".data":
            # no reference: where both nearest anchors put it, if an ID is there
            near = self.neighbors(ng_off)
            if near:
                ae_off = self.anchor_ae[near[0]] + ng_off - self.anchor_ng[near[0]]
                a = self.ae.off2id.get(ae_off)
                if a and self.layout(ng_off, ae_off) == 2:
                    return a, "layout"
        return None, f"no 1.11.x ID found ({kind})"


def check_call_sites(root, ae):
    """The HookSites call sites 1.11.x has: still a call rel32 to their callee."""
    out = []
    path = root / "include/RE/Bethesda/HookSites.h"
    for m in RE_CALLSITE.finditer(path.read_text(encoding="utf-8")):
        name, fn, offs, target = m.group(1), m.group(2).split(","), m.group(3).split(","), m.group(4).split(",")
        pick = lambda v: int(v[3] if len(v) > 3 else v[1], 0)  # noqa: E731
        if not pick(fn):
            continue  # not on 1.11.x
        fn_off, tgt_off = ae.id2off.get(pick(fn)), ae.id2off.get(pick(target))
        if fn_off is None or tgt_off is None:
            out.append((name, "function or callee has no 1.11.x ID"))
            continue
        site = fn_off + pick(offs)
        o = ae.off(site)
        b = ae.d[o : o + 5]
        ok = b[0] == 0xE8 and site + 5 + struct.unpack_from("<i", b, 1)[0] == tgt_off
        out.append((name, "ok" if ok else f"no call to the callee at {site:#x}"))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ng-exe", required=True)
    ap.add_argument("--ng-lib", required=True)
    ap.add_argument("--ae-exe", required=True)
    ap.add_argument("--ae-lib", required=True)
    ap.add_argument("--ref", action="append", default=[])
    ap.add_argument("--root", default=str(Path(__file__).resolve().parent.parent / "CommonLibF4"))
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--out")
    args = ap.parse_args()

    root = Path(args.root)
    ng, ae = Exe(args.ng_exe, args.ng_lib), Exe(args.ae_exe, args.ae_lib)
    matcher = Matcher(ng, ae, load_refs(args.ref))

    stats = defaultdict(Counter)
    unpaired = []
    paired = []
    written = 0
    for path in sorted([*root.glob("include/**/*.h"), *root.glob("src/**/*.cpp")]):
        with open(path, encoding="utf-8", newline="") as f:  # keeps CRLF
            text = f.read()
        rel = path.relative_to(root).as_posix()
        group = path.name if path.name.endswith("_IDs.h") else "the rest"
        edits = []
        for m in RE_RELOC.finditer(text):
            kind, between, opener, f4, n, third, fourth, closer = m.groups()
            ng_id = int(n, 0)
            if fourth is not None or ng_id == 0:
                continue
            if group == "RTTI_IDs.h":
                ae_id, how = matcher.rtti(ng_id)
            elif group == "VTABLE_IDs.h":
                ae_id, how = matcher.vtable(ng_id)
            else:
                ae_id, how = matcher.other(ng_id) if ng_id not in ae.id2off else (ng_id, "kept")
            if ae_id is None:
                if ng_id in ae.id2off:
                    stats[group]["kept: 1.11.x has the 1.10.984 ID"] += 1
                else:
                    stats[group]["unpaired"] += 1
                    unpaired.append(f"{rel}:{text.count(chr(10), 0, m.start()) + 1} {ng_id}: {how}")
                continue
            if ae_id == ng_id:
                stats[group]["kept: same ID"] += 1
                continue
            stats[group][f"paired by {how}"] += 1
            if group == "the rest":
                paired.append(f"{rel}:{text.count(chr(10), 0, m.start()) + 1} {ng_id} -> {ae_id} ({how})")
            vr = third if third is not None else f4
            values = ", ".join((f4, n, vr, str(ae_id)))
            new = f"{kind}{between}{opener} {values} {closer}" if opener == "{" else f"{kind}{between}({values})"
            edits.append((m.start(), m.end(), new))
        if args.write and edits:
            for s, e, new in reversed(edits):
                text = text[:s] + new + text[e:]
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(text)
            written += len(edits)

    lines = ["# 1.11.x IDs", "", f"1.10.984: `{args.ng_lib}`; 1.11.x: `{args.ae_lib}`", ""]
    lines += ["| Group | Result | Count |", "| --- | --- | --- |"]
    for g in sorted(stats):
        for k, v in sorted(stats[g].items()):
            lines.append(f"| {g} | {k} | {v} |")
    lines += ["", "## Call sites on 1.11.x", ""] + [f"- {n}: {r}" for n, r in check_call_sites(root, ae)]
    lines += ["", f"## Paired outside the generated tables ({len(paired)})", ""] + [f"- {p}" for p in paired]
    lines += ["", f"## Unpaired ({len(unpaired)}): no 1.11.x ID, so using one stops the plugin with its ID named", ""]
    lines += [f"- {u}" for u in unpaired]
    if args.write:
        lines += ["", f"Wrote {written} fourth values."]
    report = "\n".join(lines) + "\n"
    if args.out:
        Path(args.out).write_text(report, encoding="utf-8")
    sys.stdout.write(report)


if __name__ == "__main__":
    main()
