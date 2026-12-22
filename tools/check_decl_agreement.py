"""Do this tree's `extern` declarations of a symbol agree with its definition?

    python tools/check_decl_agreement.py                 # gate: fail on NEW disagreements
    python tools/check_decl_agreement.py --check         # the same thing, spelled out
    python tools/check_decl_agreement.py --list          # print every disagreement, banked or not
    python tools/check_decl_agreement.py --inventory     # the headline plus the top offenders
    python tools/check_decl_agreement.py --symbol <name> # everything known about one symbol
    python tools/check_decl_agreement.py --update        # re-bank config/decl-agreement-baseline.json
    python tools/check_decl_agreement.py --changed <base>   # only what this branch can have broken

WHY THIS EXISTS
---------------
`mwccarm` never compares one translation unit's `extern` against another's, and the ROM
does not record types. So a symbol can be declared `int f(void*, int, int, void*, void*)`
in one file, `void* f(void*, int, int, void*, void*)` in a second, and DEFINED
`void f(void*, unsigned, unsigned, ctor_t, dtor_t)` in a third, and every gate this repo
owns stays green: the bytes are right in all three objects, the link resolves by NAME, and
`check_references.py` only asks whether the name exists at all.

Measured on this tree the day the gate was written, `__cxa_vec_ctor` carried 52 extern
declarations: 47 returning `void`, 3 returning `int` and 2 returning `void *`, against a
definition that returns `void`. At most one of those four spellings can be right, so it
is a real defect however it is settled -- and settling it is a person's job, not this
tool's.

WHAT A FINDING IS EVIDENCE OF
-----------------------------
BOTH SIDES ARE RECONSTRUCTIONS. Nothing in this repo is original source. A declaration
and the definition it names are two independent guesses at one interface, written at
different times by different hands, and a finding says they CONTRADICT each other. It
does not say which one is wrong, and the declaration is not privileged: a definition
recovered from one function's disassembly can carry a guessed parameter type just as
easily.

Reconstruction is constrained, though, and those constraints are what settle a finding:
the instructions the compiler actually emitted for the definition, what every call site
passes and does with the result, the class names and hierarchy the ROM's RTTI records,
and the argument list a mangled `_Z` name spells out. Read them before editing either
side. Making the two agree on the WRONG type is a regression this gate cannot see.

THE BYTE GATES DO COMPILE DECLARATIONS. `mwccarm` type-checks every declaration in a
translation unit against that file's own uses, and a byte-identical object is proof
about the codegen they produced. What no byte gate does is compare ONE translation
unit's declaration against ANOTHER's definition: the link resolves by NAME, the ROM
records no types, and `check_references.py` only asks whether the name exists. That
cross-TU contract is the gap this fills, and it is the whole of it.
See `notes/source-review-observations.md` for declaration and source-review pitfalls.
The cross-TU comparison is separate from byte proof; neither establishes that an
inferred declaration is the original source type.

WHY IT IS WORTH FIXING. A wrong declaration is invisible to the byte gates.
The runtime cost varies and is not always dramatic: `int` against `void`
on ARM usually means the caller reads a dead r0, while a wrong arity, a mismatched
pointer or a struct return can genuinely put caller and callee on different frame
layouts. "Silently smashes the caller's stack" is the worst case, not the rule.

WHAT IT COMPARES
----------------
Identity is the SYMBOL NAME as the linker sees it: the identifier a declaration spells, and
for a definition the symbol the file's enrolment binds it to -- derived by
`tools/def_locate.py` (demangled-signature matching against the delinks/symbols.txt
ownership table; `// @symbol` comments used to carry that pairing by hand) -- or the flat
identifier the definition itself declares. That is why
a hand-spelled `_ZN9ModelAnim7AdvanceEv` extern and the file that defines it line up here
even though neither side is C++ the compiler would recognise as the same entity.

A DEFINITION IS A FUNCTION BODY OR A FILE-SCOPE OBJECT. `int target = 0;` defines the
linker symbol `target`, of kind data, and a file declaring `extern int target(void);` is
contradicting it -- which is a `kind` finding and not a small one, since the caller will
branch to a number. So does `int target;` with no initialiser: that is C's tentative
definition and C++'s definition outright, and every declarator in a list defines its own
symbol, so `int prefix = 0, target = 0;` defines both. `extern int target;` does not --
the keyword without an initialiser is the one spelling that only declares.

FOUR THINGS ARE NOT THE GLOBAL SYMBOL, and claiming them is worse than missing them
because it makes this tool report a FALSE finding against an honest declaration:

  static                `static int t = 0;` -- internal linkage is not what anyone
                        else's `extern` names.
  const, in C++ only    `const int t = 0;` at namespace scope has internal linkage
                        unless it also says `extern`. C has no such rule, so a `.c`
                        keeps the definition. Top-level const only: `const char *t`
                        is a mutable pointer and still defines `t`.
  namespace scope       `namespace P { int t = 0; }` defines `_ZN1P1tE`. Language
                        linkage beats scope, so `namespace P { extern "C" int t; }`
                        -- which is how this tree gives one callee two views -- does
                        define the flat name.
  out-of-line members   `daStarGate_c::State daStarGate_c::ST_WAIT = {...}`.

The last two are recoverable when the file's enrolment binds the definition to an owned
symbol (`def_locate` demangle-matches it; a `// @symbol <name>` line used to mark it by
hand), and are claimed under that name when it does.

For every symbol with at least one `extern` declaration, this compares each declaration
against the reference spelling:

  return    the return type
  arity     the number of parameters
  param     each parameter's type, positionally
  kind      declared as data where the reference is a function, or the reverse
  linkage   a symbol `config/**/symbols.txt` records UNMANGLED, declared in a C++
            translation unit without `extern "C"`
  mangled   a `_Z`-spelled declaration whose parameter count matches neither the demangled
            argument count nor that count plus one (the tree's flat-`this` convention)

The reference is the DEFINITION when the tree contains one, and the PLURALITY declaration
when it does not (many of these symbols live in a dsd gap object and have no source). Every
finding says which basis it used, because they are not worth the same: a definition-backed
disagreement is a fact, a plurality-backed one is a vote.

AN OUT-OF-LINE MEMBER IS COMPARED FLAT. `int daBmb_c::Behavior(void)` is one parameter to
the linker, not none: the `this` pointer is the first. This tree declares such symbols flat
and writes that `this` out by hand, in roughly equal thirds as `void *`, `char *` and
`<Class> *`, so the implicit parameter is compared as a wildcard that any pointer satisfies
and nothing else does. Without that, every correct flat extern of a member would be billed
for an arity disagreement -- 1,451 of them, across the 1,216 member definitions the tree
holds. It still catches the case that matters, a `this` declared `int`.

A STATIC MEMBER HAS NO `this`, AND ITS DEFINITION CANNOT SAY SO. C++ forbids repeating
`static` on an out-of-line definition, so `fBase_c *dBase_c::Spawn(u32, fBase_c *, int,
int)` is character-for-character what a non-static member's definition looks like, and the
keyword survives only in the class body. Reading the qualified name alone and prepending a
`this` invents a fifth parameter and bills three correct four-argument declarations for an
arity disagreement -- which is exactly what `dBase_c::Spawn` did the day it gained an
`@symbol` marker and became visible at all. `static_member_index()` therefore scans every
header's class bodies for the keyword and keys the answer on (class, method). Headers only,
because a class body re-declared inside one shard is that shard's private reconstruction;
and when the index disagrees with itself about a pair, the definition states no arity at
all rather than pick a side.

TYPEDEF ALIASES ARE NOT DISAGREEMENTS. `include/types.h` is parsed for its scalar typedefs
and they are resolved transitively before comparison, so `u32` and `unsigned int` and
`unsigned` are one type, `fx32` and `s32` and `signed int` and `int` are one type, and a
file that spells a parameter `u16` is not billed for a file that spells it `unsigned short`.
Elaborated specifiers collapse too (`struct Vector3` is `Vector3`), a top-level `const` on a
by-value parameter is dropped because it is not part of the type, and an array parameter
decays to a pointer as C says it does. An array DATA declaration does not decay: `extern int
v[]` and `extern int v` are different objects and the difference is the point.

RATCHET, NOT A SWEEP
--------------------
`config/decl-agreement-baseline.json` banks the disagreements that exist today. They are
matching work with byte proof attached, not text edits: changing a declaration can change
instruction selection at every call site, so nothing here may be "fixed" without a rebuild.
The gate fails only on a disagreement that is NOT banked, which is exactly the shape a new
`extern` copied from the wrong sibling makes.

Baseline entries are keyed on (symbol, declaring file, "<kind>:<what differs>") and carry
no line number and no full declared spelling. A line churns on every edit above the
declaration; the full spelling would re-report a banked return-type disagreement the moment
an unrelated parameter in the same declaration changed. A genuinely new disagreement in an
already-banked file is still caught, because the thing that differs is part of the key.

WHAT `--changed` SCOPES TO
--------------------------
Not the diff. A gate that only re-read the files a branch touched would pass every change
that breaks a file it did not touch, which is most of the ways this can break. The scope is
the changed sources plus, folded in:

  * every file DECLARING a symbol the changed files define -- retyping or renaming a
    definition invalidates declarations elsewhere;
  * every file declaring a symbol whose `config/**/symbols.txt` row changed. That file is
    an INPUT here: the linkage check asks whether the link resolves a name by its plain
    spelling, and a new row can make a bare `extern` in an untouched C++ TU wrong;
  * every file whose declarations RESOLVE THROUGH a type the branch changed -- a typedef,
    a struct/union/enum tag or a macro -- followed transitively down the typedef chain,
    because retyping a shared alias invalidates consumers the diff never touched;
  * BOTH SIDES of a rename or a copy. Git reports `old -> new` as one `R` row, which is
    neither `A` nor `M`, and a definition can move and change signature in the same commit.

And `--changed` does not exit clean merely because no `src/` or `include/` path changed: a
`config/**/symbols.txt` row on its own is enough to re-scan.

IT CANNOT PASS BY DOING NOTHING
-------------------------------
This repo has shipped a gate that reported a pass after a reformat took its match count to
zero (`check_header_offsets`, see `.github/workflows/dead-references.yml`). So this tool
counts the files it opened, the declarations it parsed and the symbols it resolved, and
exits non-zero with SCAN TOO SMALL below a floor rather than announcing a clean tree. The
floors sit far below today's numbers; they trip when the parser breaks, not when source
changes.
"""
import argparse
import collections
import json
import os
import pathlib
import re
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parent.parent
BASELINE = REPO / "config" / "decl-agreement-baseline.json"

# Floors. A scan smaller than this means the parser broke, not that the tree got tidy.
# MIN_FILES was 2000 while the tree carried one file per shard; the fold integration
# retires hundreds of single-function shards into consolidated translation units, so
# the post-fold tree scans about 1800 files legitimately. 1500 still trips only when
# the parser breaks -- a broken scan reads single digits, never four.
MIN_FILES = 1500
MIN_DECLS = 5000
MIN_SYMBOLS = 500

SOURCE_SUFFIXES = (".c", ".cc", ".cpp")
HEADER_SUFFIXES = (".h", ".hpp")
SCAN_SUFFIXES = SOURCE_SUFFIXES + HEADER_SUFFIXES
CPP_SUFFIXES = (".cc", ".cpp", ".hpp")

IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
SYMBOL_MARK = re.compile(r"@symbol\s+([A-Za-z_][A-Za-z0-9_]*)")
SYMBOLS_ROW = re.compile(r"^\s*([A-Za-z_][A-Za-z0-9_]*)\s+kind:(\w+)")

# Keywords that can never be a declarator's NAME. Anything else that trails a
# multi-token type is the identifier being declared.
TYPE_KEYWORDS = {
    "void", "char", "short", "int", "long", "float", "double", "signed",
    "unsigned", "bool", "wchar_t", "const", "volatile", "struct", "union",
    "enum", "class", "auto", "register", "static", "inline", "extern",
    "typename", "restrict", "__restrict", "_Bool",
}
# Specifiers that lead a declaration and are not part of the type. `asm` is here
# because mwccarm spells a hand-written primitive `asm void func_02057f54(void)`,
# and the `asm` says how the body was written, not what the function returns.
LEADING_SPECIFIERS = {"extern", "static", "inline", "__inline", "register",
                      "constexpr", "explicit", "virtual", "friend", "asm",
                      "_asm", "__asm"}
TAG_KEYWORDS = {"struct", "union", "enum", "class"}

# `int f()` in C declares a function with an UNSPECIFIED parameter list, not one
# with none. This tree carries 800 such declarations across 305 files; treating them
# as a claim of zero parameters would fabricate an arity disagreement against each.
UNSPECIFIED = None

SKIP_DIRS = {".git", "build", "extracted", "__pycache__", ".mypy_cache",
             ".pytest_cache", "node_modules", ".venv", "venv", "port"}

# Canonical spellings for the integer zoo. `char` is deliberately absent: plain
# `char` is a third type distinct from both `signed char` and `unsigned char`, and
# collapsing it would hide a real signedness disagreement.
INT_CANON = {
    "unsigned": "unsigned int",
    "signed": "int",
    "signed int": "int",
    "short int": "short",
    "signed short": "short",
    "signed short int": "short",
    "unsigned short int": "unsigned short",
    "long int": "long",
    "signed long": "long",
    "signed long int": "long",
    "unsigned long int": "unsigned long",
    "long long int": "long long",
    "signed long long": "long long",
    "signed long long int": "long long",
    "unsigned long long int": "unsigned long long",
    "signed char": "signed char",
}


# ------------------------------------------------------------------ scrubbing

def scrub(text, preserve_directives=False):
    """(code, marks). Comments become spaces; string and char literals become spaces.

    Line structure is preserved exactly, so an index into `code` maps to the same line
    it does in `text`. `marks` is [(index, symbol)] for every `// @symbol <name>`
    comment, which is how a merged translation unit says which definition is which.

    A lexer rather than a regex because this tree writes URLs, `//` inside string
    literals and path-shaped constants constantly, and a comment regex eats them.

    A leading BOM becomes a space rather than staying glued to the first token. One
    file in this tree carries one (`src/func_ov065_021183c8.c`), and `﻿typedef`
    does not match `^typedef\\b`: the typedef that opens that file read as a
    declaration of a symbol called `u16`.
    """
    out = []
    marks = []
    i = 0
    if text.startswith("﻿"):
        text = " " + text[1:]
    size = len(text)
    while i < size:
        ch = text[i]
        if text.startswith("//", i):
            end = text.find("\n", i)
            if end < 0:
                end = size
            body = text[i:end]
            m = SYMBOL_MARK.search(body)
            if m:
                marks.append((i, m.group(1)))
            out.append(" " * (end - i))
            i = end
            continue
        if text.startswith("/*", i):
            end = text.find("*/", i + 2)
            end = size if end < 0 else end + 2
            body = text[i:end]
            m = SYMBOL_MARK.search(body)
            if m:
                marks.append((i, m.group(1)))
            out.append("".join(c if c == "\n" else " " for c in body))
            i = end
            continue
        if ch in ('"', "'"):
            quote = ch
            start = i
            i += 1
            while i < size:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == quote:
                    i += 1
                    break
                if text[i] == "\n":
                    break
                i += 1
            body = text[start:i]
            # `extern "C"` is the one string literal whose CONTENT is syntax, so it
            # survives; every other literal becomes blanks.
            if body in ('"C"', '"C++"'):
                out.append(body)
            else:
                out.append("".join(c if c == "\n" else " " for c in body))
            continue
        if ch == "#":
            # A preprocessor line is not a declaration and its continuations are not
            # either. Blank the whole logical line.
            start = i
            while i < size:
                end = text.find("\n", i)
                if end < 0:
                    end = size
                if text[end - 1:end] == "\\" or text[max(start, end - 2):end] == "\\\r":
                    i = end + 1
                    continue
                i = end
                break
            out.append(text[start:i] if preserve_directives else
                       "".join(c if c == "\n" else " " for c in text[start:i]))
            continue
        out.append(ch)
        i += 1
    return "".join(out), marks


def line_index(text):
    """Sorted list of newline positions, for turning an index into a 1-based line."""
    return [m.start() for m in re.finditer("\n", text)]


def line_of(newlines, idx):
    lo, hi = 0, len(newlines)
    while lo < hi:
        mid = (lo + hi) // 2
        if newlines[mid] < idx:
            lo = mid + 1
        else:
            hi = mid
    return lo + 1


# ---------------------------------------------------------------- type algebra

def scalar_typedefs(root=REPO):
    """The scalar aliases `include/types.h` declares, resolved transitively.

    Only single-line `typedef <tokens> <name>;` forms with no `*`, `(` or `[` are
    taken: those are the ones the tree treats as spellings of the same type. A
    struct typedef is deliberately not folded, because `Vector3` and its tag are
    already collapsed by the elaborated-specifier rule below.
    """
    path = root / "include" / "types.h"
    if not path.exists():
        return {}
    raw = {}
    text, _marks = scrub(path.read_text(encoding="utf-8", errors="replace"))
    for stmt in text.split(";"):
        stmt = " ".join(stmt.split())
        if not stmt.startswith("typedef "):
            continue
        body = stmt[len("typedef "):]
        if any(c in body for c in "*([{)]}"):
            continue
        toks = body.split()
        if len(toks) < 2:
            continue
        name, base = toks[-1], " ".join(toks[:-1])
        if not IDENT.fullmatch(name) or name in TYPE_KEYWORDS:
            continue
        raw[name] = base

    resolved = {}

    def resolve(name, seen):
        if name in resolved:
            return resolved[name]
        base = raw[name]
        toks = base.split()
        out = []
        for t in toks:
            if t in raw and t not in seen:
                out.append(resolve(t, seen | {t}))
            else:
                out.append(t)
        value = " ".join(out)
        resolved[name] = value
        return value

    for name in raw:
        resolve(name, {name})
    return resolved


def _canon_scalar(tokens):
    joined = " ".join(tokens)
    return INT_CANON.get(joined, joined).split()


# A const inside `<...>` is not the word the outer hoist recognises. Restored
# after that hoist, so `Box<const T>` does not become `const Box<T>`.
_CONST_IN_TEMPLATE = "\x00const"


def _token_depths(toks):
    """Nesting depth of each token. `<` is recorded at the outer depth."""
    depth = 0
    depths = []
    for tok in toks:
        if tok == ">":
            depth = max(0, depth - 1)
        depths.append(depth)
        if tok == "<":
            depth += 1
    return depths


def _shield_template_const(toks):
    """Move template-argument const to the west side of its own argument.

    The hoist below treats every `const` before the first `*`/`&` as qualifying
    the outer base. That is right for `Vector3 const &` and wrong for
    `Box<const T> &`, which is a different specialisation from `const Box<T> &`.
    East and west const still collapse, but only inside one template argument
    (`Box<T const>` is `Box<const T>`). A const after a pointer at that same
    depth qualifies the pointer and stays there. Tokens with no inner const are
    returned unchanged, so every other spelling stays byte-identical.
    """
    if "<" not in toks or "const" not in toks:
        return toks
    depths = _token_depths(toks)
    remove = set()
    shield = set()
    insert_after = set()
    for i, tok in enumerate(toks):
        if tok != "const" or depths[i] == 0:
            continue
        depth = depths[i]
        left = -1
        for j in range(i - 1, -1, -1):
            if ((toks[j] == "," and depths[j] == depth)
                    or (toks[j] == "<" and depths[j] == depth - 1)):
                left = j
                break
        if left < 0:
            shield.add(i)
            continue
        right = len(toks)
        for j in range(i + 1, len(toks)):
            if ((toks[j] == "," and depths[j] == depth)
                    or (toks[j] == ">" and depths[j] == depth - 1)):
                right = j
                break
        first_ptr = None
        for j in range(left + 1, right):
            if toks[j] in ("*", "&") and depths[j] == depth:
                first_ptr = j
                break
        if first_ptr is None or i < first_ptr:
            remove.add(i)
            insert_after.add(left)
        else:
            shield.add(i)
    if not remove and not shield:
        return toks
    out = []
    for i, tok in enumerate(toks):
        if i in remove:
            continue
        out.append(_CONST_IN_TEMPLATE if i in shield else tok)
        if i in insert_after:
            out.append(_CONST_IN_TEMPLATE)
    return out


def normalise_type(text, aliases, decay_arrays):
    """A canonical spelling of a type, or "" when there is nothing left to say.

    `decay_arrays` is True for a parameter (C says `int v[]` IS `int *`) and False for
    a data declaration (`extern int v[]` and `extern int v` are different objects).
    """
    text = text.strip()
    if not text:
        return ""
    # An alias for a function-pointer type expands to a spelling with parentheses
    # in it, which the token walk below would flatten into nonsense. Hand it back
    # whole instead.
    flat = " ".join(text.split())
    if flat in aliases and "(" in aliases[flat]:
        return aliases[flat]
    # Arrays. In a parameter they decay; in a declaration they are kept, but the
    # BOUND is dropped -- `extern int v[]` and `extern int v[8]` name the same object
    # and the tree writes both.
    arrays = 0
    while True:
        m = re.search(r"\[[^\[\]]*\]\s*$", text)
        if not m:
            break
        arrays += 1
        text = text[:m.start()].strip()
    toks = re.findall(r"[A-Za-z_][A-Za-z0-9_:]*|\*|&|<|>|,|::", text)
    # Elaborated specifiers name the same type as the bare tag.
    toks = [t for t in toks if t not in TAG_KEYWORDS]
    toks = _shield_template_const(toks)
    # A top-level const is not part of a by-value type. A const that guards a
    # pointee is: keep any `const` with a `*` or `&` after it.
    kept = []
    for i, t in enumerate(toks):
        if t == "const" and not any(x in ("*", "&") for x in toks[i + 1:]):
            continue
        kept.append(t)
    toks = kept
    # Alias resolution, transitive by construction (`aliases` is already resolved).
    expanded = []
    for t in toks:
        expanded.extend(aliases[t].split() if t in aliases else [t])
    # East const and west const spell ONE type. A `const` standing before the first
    # `*`/`&` qualifies the base type, so `Vector3 const &` and `const Vector3 &` are
    # the same reference and reading them as a contradiction is a false positive --
    # one that outranks a real definition once the mark-adoption pass below lets the
    # tree's own converted definitions be seen.
    #
    # A `const` AFTER a pointer token qualifies that pointer level instead, and
    # hoisting it would conflate genuinely different types: `T * const *` is a
    # pointer to a const pointer to T, which is not `const T **`. Those stay put.
    first_ptr = next((i for i, tok in enumerate(expanded) if tok in ("*", "&")),
                     len(expanded))
    head = expanded[:first_ptr]
    if "const" in head:
        expanded = (["const"] + [tok for tok in head if tok != "const"]
                    + expanded[first_ptr:])
    ptr = [t for t in expanded if t in ("*", "&")]
    base = [t for t in expanded if t not in ("*", "&")]
    base = _canon_scalar(base)
    if arrays:
        if decay_arrays:
            ptr.append("*")
        else:
            ptr.append("[]" * arrays)
    out = " ".join(base)
    if ptr:
        out = (out + " " + " ".join(ptr)).strip()
    return " ".join(out.split()).replace(_CONST_IN_TEMPLATE, "const")


def split_top(text, seps=(",",)):
    """Split on separators that are not inside (), [] or <>."""
    parts, depth, buf = [], 0, []
    for ch in text:
        if ch in "([<":
            depth += 1
        elif ch in ")]>":
            depth -= 1
        if ch in seps and depth <= 0:
            parts.append("".join(buf))
            buf = []
            continue
        buf.append(ch)
    parts.append("".join(buf))
    return parts


def parse_params(text, aliases, cxx):
    """(types, ok). `void` is no parameters; `...` is kept as a parameter of its own.

    An EMPTY list is `UNSPECIFIED` in C and no parameters in C++, which is the
    difference between `int f()` being a claim and being a shrug. `cxx` decides.
    """
    text = text.strip()
    if not text:
        return ((), True) if cxx else (UNSPECIFIED, True)
    if " ".join(text.split()) in ("void", "VOID"):
        return (), True
    types = []
    for raw in split_top(text):
        piece = raw.strip()
        if not piece:
            return (), False
        if piece == "...":
            types.append("...")
            continue
        # A default argument is not part of the type.
        piece = split_top(piece, seps=("=",))[0].strip()
        # Nor is `register`: it is a storage class. mwccarm needs it on an asm
        # function's parameter to name the parameter as an operand
        # (`asm void OS_InitContext(register OSContext *context, ...)`), and
        # the header's declaration of that function has no reason to repeat it.
        piece = re.sub(r"^register\s+", "", piece)
        # A function-pointer parameter. The inner identifier is the PARAMETER NAME
        # and has to come out, or `void (*ctor)(void*)` and `void (*)(void*)` read
        # as two different types when they are one.
        if "(" in piece:
            fp = re.match(r"^(?P<pre>[^()]*)\(\s*(?P<stars>[*&]+)\s*"
                          r"([A-Za-z_][A-Za-z0-9_]*)?\s*(?P<arr>(\[[^\[\]]*\])*)\s*\)"
                          r"\s*\((?P<args>.*)\)\s*$", piece)
            if fp:
                inner, ok = parse_params(fp.group("args"), aliases, True)
                if ok:
                    types.append(" ".join(
                        ("%s (%s%s)(%s)" % (
                            normalise_type(fp.group("pre"), aliases, False),
                            fp.group("stars"), fp.group("arr"),
                            ", ".join(inner) if inner else "void")).split()))
                    continue
            types.append(" ".join(piece.split()))
            continue
        toks = piece.split()
        arrayed = bool(re.search(r"\[[^\[\]]*\]\s*$", piece))
        name_stripped = piece
        if len(toks) > 1:
            last = re.sub(r"\[[^\[\]]*\]\s*$", "", piece).strip()
            m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", last)
            if m:
                word = m.group(1)
                before = last[:m.start()].strip().split()
                if (word not in TYPE_KEYWORDS and before
                        and before[-1] not in TAG_KEYWORDS):
                    name_stripped = last[:m.start()]
                    if arrayed:
                        name_stripped += "[]"
        types.append(normalise_type(name_stripped, aliases, decay_arrays=True))
    return tuple(types), True


# An argument no parameter declaration can begin with: a number, possibly signed
# or negated, or a literal keyword.
INITIALISER_ARGUMENT = re.compile(
    r"^[-+~!(\s]*(?:\d|\.\d|(?:true|false|nullptr|NULL)\b)")


def is_direct_initialiser(params_text):
    """True when a parenthesised list after a name is constructor arguments.

    Only a literal settles it: `T x(a)` is a function taking an `a` when `a` names
    a type, so an identifier argument is left to the function reading.
    """
    return any(INITIALISER_ARGUMENT.match(piece.strip())
               for piece in split_top(params_text))


def parse_declarator(text, aliases, cxx=True):
    """(name, return_type, params, is_function, is_member, owner) or None.

    `text` is a single declaration with its leading specifiers already stripped:
    `void *_ZN7fBase_cnwEj(unsigned int size)`, `SharedFilePtr data_ov102_0214e9c0`,
    `int _ZTV7daBmb_c[]`.

    `owner` is the innermost class an out-of-line `Class::method` names, or `None`.
    It is the key the static-member index is read with, and it is separate from
    `is_member` because a bare `::f` qualifier is a member of nothing.
    """
    text = " ".join(text.split())
    if not text:
        return None
    # A single bare identifier is the tail of a `} Name;` aggregate, not a
    # declaration of anything.
    if IDENT.fullmatch(text):
        return None

    # `void (*handler)(int)` -- a pointer-to-function OBJECT, not a function. The
    # name sits inside the inner parentheses; the type is the whole spelling with
    # the name taken out, which is enough for two files to be compared.
    fp = re.match(r"^(?P<pre>.*?)\(\s*(?P<stars>[*&]+)\s*"
                  r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*(?P<arr>(\[[^\[\]]*\])*)\s*\)"
                  r"\s*\((?P<params>.*)\)\s*$", text)
    if fp and "(" not in fp.group("pre"):
        params, ok = parse_params(fp.group("params"), aliases, cxx)
        if not ok:
            return None
        shown = "void" if params == () else (
            "..." if params is UNSPECIFIED else ", ".join(params))
        typ = "%s (%s%s)(%s)" % (
            normalise_type(fp.group("pre"), aliases, decay_arrays=False),
            fp.group("stars"), fp.group("arr"), shown)
        return fp.group("name"), " ".join(typ.split()), None, False, False, None
    # Trailing cv-qualifiers, exception specifications and attributes. `__attribute__`
    # is stripped repeatedly because the tree writes `((long_call, target(...)))` and
    # the inner parentheses survive the string blanking as `target( )`.
    for _ in range(4):
        stripped = re.sub(r"\s*__attribute__\s*\(\(.*\)\)\s*$", "", text)
        stripped = re.sub(r"\)\s*(const|volatile|throw\s*\([^)]*\)|noexcept)\s*$",
                          ")", stripped).strip()
        if stripped == text:
            break
        text = stripped
    text = text.strip()

    if text.endswith(")"):
        depth = 0
        open_at = -1
        for i in range(len(text) - 1, -1, -1):
            ch = text[i]
            if ch == ")":
                depth += 1
            elif ch == "(":
                depth -= 1
                if depth == 0:
                    open_at = i
                    break
        if open_at <= 0:
            return None
        head = text[:open_at].strip()
        params_text = text[open_at + 1:-1]
        # `char *(func_ov007_020b78d0)(int)` -- a redundantly parenthesised name,
        # which is the same declaration as without the parentheses.
        paren_name = re.match(r"^(?P<pre>.*?)\(\s*(?P<name>[A-Za-z_][A-Za-z0-9_]*)"
                              r"\s*\)$", head)
        if paren_name and "(" not in paren_name.group("pre"):
            head = "%s %s" % (paren_name.group("pre").strip(),
                              paren_name.group("name"))
        # Anything else with parentheses left in the head declares a pointer to a
        # function or to a member. Out of scope, and reported as unparsed rather
        # than guessed at.
        if head.endswith(")") or "(" in head:
            return None
        if cxx and is_direct_initialiser(params_text):
            # `ModelFile data_ov002_02110b50(0x49b);` -- an object constructed with
            # an argument, not a function: a literal cannot be a parameter. Read
            # the head as data.
            return parse_declarator(head, aliases, cxx)
        m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", head)
        if not m:
            return None
        name = m.group(1)
        if name in TYPE_KEYWORDS:
            return None
        # `int daBmb_c::Behavior(void)`. The class qualifier belongs to the NAME, not
        # to the return type; leaving it in makes every such definition read as
        # returning `int daBmb_c::` and disagree with every flat declaration of it.
        lead = head[:m.start()].rstrip()
        member = lead.endswith("::")
        owner = None
        if member:
            # The innermost qualifier, which is what an out-of-line definition of a
            # nested class spells: `A::B::f` is a member of `B`. A bare `::f` names
            # no class, so it has no owner and the index cannot be asked about it.
            qual = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*::\s*$", lead)
            if qual:
                owner = qual.group(1)
            lead = re.sub(r"[A-Za-z_][A-Za-z0-9_]*\s*::\s*$", "", lead)
        ret = normalise_type(lead, aliases, decay_arrays=False)
        if not ret:
            return None
        params, ok = parse_params(params_text, aliases, cxx)
        if not ok:
            return None
        return name, ret, params, True, member, owner

    # Data. Strip an array bound before hunting for the identifier.
    stripped = re.sub(r"(\[[^\[\]]*\])+\s*$", "", text).strip()
    suffix = text[len(stripped):]
    m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", stripped)
    if not m:
        return None
    name = m.group(1)
    if name in TYPE_KEYWORDS:
        return None
    before = stripped[:m.start()].strip()
    if not before:
        return None
    typ = normalise_type(before + suffix, aliases, decay_arrays=False)
    if not typ:
        return None
    return name, typ, None, False, False, None


# ------------------------------------------------------------------- unit walk

def _brace_kind(head):
    """linkage | scope | initialiser | aggregate | body.

    The `aggregate` verdict is what stops `typedef struct Vector3 { ... } Vector3;`
    from being read as a declaration of a symbol called `Vector3`: the block AND the
    declarator list after it belong to the type, not to any extern.

    `initialiser` is `int table[] = { ... };`. The block belongs to the initialiser and
    is skipped the same way, but the head in front of it DEFINES a data symbol, so it
    is handed back rather than dropped: a file declaring `extern int table(void)` is
    contradicting that definition and nothing else in this tool would see it. The
    declarator list AFTER the block is handed back with it, because `int a[] = { 1 },
    target = 0;` defines `target` too and the walker used to eat it with the braces.
    """
    tail = " ".join(head.split())
    if re.search(r'extern\s+"C(\+\+)?"\s*$', tail):
        return "linkage"
    if (re.match(r"^(inline\s+)?namespace\b", tail)
            or re.search(r"\bnamespace\b[^;]*$", tail)):
        return "scope"
    if tail.endswith("="):
        return "initialiser"
    if tail.endswith(","):
        return "aggregate"          # a continued initialiser list
    if re.search(r"\b(struct|union|enum|class)\b", tail) and not tail.endswith(")"):
        return "aggregate"
    return "body"


def _scope_name(head):
    """The identifier a namespace head adds, or None when it cannot be re-encoded.

    `namespace Particle` contributes `Particle`. An anonymous namespace, a
    qualified `namespace A::B`, or anything else this scanner will not turn back
    into an Itanium prefix contributes None so a later identity check declines
    instead of guessing.
    """
    tail = " ".join(head.split())
    matched = re.fullmatch(r"(?:inline\s+)?namespace(?:\s+([A-Za-z_][A-Za-z0-9_]*))?",
                           tail)
    if matched:
        return matched.group(1)
    fallback = re.search(r"\bnamespace\s+([A-Za-z_][A-Za-z0-9_]*)\s*$", tail)
    if fallback and "::" not in tail:
        return fallback.group(1)
    return None


def top_level_units(code, default_linkage):
    """Yield (start, text, term, linkage, in_block, in_ns, ns_parts).

    `in_block` says the statement sits inside an explicit `extern "C" { ... }`, where
    a declaration does not have to repeat the `extern` keyword to be one. `in_ns` says
    it sits inside a `namespace { ... }`. The two are not exclusive and the CALLER
    decides: language linkage beats scope, so a namespaced entity is mangled only when
    its effective linkage is still C++.

    `ns_parts` is the open namespace identifiers, outer first. A None element means
    some open namespace is not re-encodable.

    Function bodies, aggregates and initialisers are skipped whole: their contents are
    not `extern` declarations of anything, and walking into them is how a naive scanner
    starts reporting struct fields as symbols.
    """
    i = 0
    n = len(code)
    start = 0
    paren = 0
    linkage = [default_linkage]
    kinds = []
    ns_stack = []
    while i < n:
        block = "linkage" in kinds
        in_ns = "scope" in kinds
        ns_parts = tuple(ns_stack)
        ch = code[i]
        if ch in "([":
            paren += 1
        elif ch in ")]":
            paren -= 1
        elif paren <= 0 and ch == ";":
            yield start, code[start:i], ";", linkage[-1], block, in_ns, ns_parts
            start = i + 1
        elif paren <= 0 and ch == "{":
            head = code[start:i]
            kind = _brace_kind(head)
            if kind == "linkage":
                tail = " ".join(head.split())
                linkage.append("C" if tail.endswith('"C"') else "C++")
                kinds.append(kind)
                start = i + 1
            elif kind == "scope":
                linkage.append(linkage[-1])
                kinds.append(kind)
                ns_stack.append(_scope_name(head))
                start = i + 1
            else:
                if kind == "body":
                    yield start, head, "{", linkage[-1], block, in_ns, ns_parts
                depth = 0
                while i < n:
                    if code[i] == "{":
                        depth += 1
                    elif code[i] == "}":
                        depth -= 1
                        if depth == 0:
                            i += 1
                            break
                    i += 1
                after = i
                if kind in ("aggregate", "initialiser"):
                    # `} Vector3;` -- the trailing declarator list names the TYPE,
                    # not an extern. Consume it with the block.
                    tail_paren = 0
                    while i < n:
                        if code[i] in "([":
                            tail_paren += 1
                        elif code[i] in ")]":
                            tail_paren -= 1
                        elif code[i] == ";" and tail_paren <= 0:
                            i += 1
                            break
                        elif code[i] in "{}" and tail_paren <= 0:
                            break
                        i += 1
                if kind == "initialiser":
                    # Not the type's declarator list but the OBJECT's: in
                    # `int a[] = { 1 }, target = 0;` everything after the block
                    # defines a symbol of its own, and consuming it with the braces
                    # lost every declarator but the first. Nothing downstream reads
                    # an initialiser's VALUE, so a `0` stands in for the block and
                    # the statement is handed over whole.
                    tail = code[after:i].rstrip().rstrip(";")
                    yield (start, head + "0" + tail, ";", linkage[-1], block, in_ns,
                           ns_parts)
                start = i
                continue
        elif paren <= 0 and ch == "}":
            if kinds:
                kind = kinds.pop()
                linkage.pop()
                if kind == "scope" and ns_stack:
                    ns_stack.pop()
            start = i + 1
        i += 1


def _strip_specifiers(text):
    """(rest, saw_extern, saw_static, linkage_override)."""
    toks = text.split()
    saw_extern = saw_static = False
    override = None
    idx = 0
    while idx < len(toks):
        t = toks[idx]
        if t == "extern":
            saw_extern = True
            if idx + 1 < len(toks) and toks[idx + 1] in ('"C"', '"C++"'):
                override = "C" if toks[idx + 1] == '"C"' else "C++"
                idx += 1
            idx += 1
            continue
        if t in LEADING_SPECIFIERS:
            if t == "static":
                saw_static = True
            idx += 1
            continue
        break
    return " ".join(toks[idx:]), saw_extern, saw_static, override


# ------------------------------------------------------------------- collection

class Record(object):
    """One declaration or definition, reduced to what the linker would see.

    `is_member` marks an out-of-line member definition that HAS a `this`
    (`int daBmb_c::Behavior()`). The tree declares those flat, with the `this`
    pointer written out as an explicit first parameter, so such a member's declared
    arity is one MORE than its definition's. Recording the fact instead of guessing
    is what keeps 3,000 correct flat externs out of the report.

    A STATIC member function is out-of-line member syntax with no `this`, and C++
    forbids repeating the `static` keyword on the definition, so the text in front of
    the tool cannot tell the two apart. `static_member_index()` reads the keyword off
    the class body instead; a definition it calls static gets `is_member=False` and
    is compared exactly like a free function. `this_unknown` is the third answer: the
    index contradicts itself about this `(class, method)` pair, so `flat_params()`
    declines to state an arity at all rather than guess one.

    `raw_types` is every identifier the declaration SPELLS, before any alias is
    resolved, plus the words of its file's own typedefs. It is what answers "does this
    declaration resolve through the type that just changed?", which the normalised
    `ret` and `params` cannot: `u32` is already `unsigned int` by the time they exist.
    It is deliberately wide -- parameter names are in it too -- because it decides
    scope, and a scope that is too wide costs a few seconds while one that is too
    narrow reports a pass over a declaration nobody checked.
    """

    __slots__ = ("symbol", "file", "line", "ret", "params", "is_function",
                 "linkage", "is_definition", "is_member", "raw_types",
                 "this_unknown")

    def __init__(self, symbol, file, line, ret, params, is_function, linkage,
                 is_definition, is_member=False, raw_types=(),
                 this_unknown=False):
        self.symbol = symbol
        self.file = file
        self.line = line
        self.ret = ret
        self.params = params
        self.is_function = is_function
        self.linkage = linkage
        self.is_definition = is_definition
        self.is_member = is_member
        self.raw_types = frozenset(raw_types)
        self.this_unknown = this_unknown

    def flat_params(self):
        """The parameter list a FLAT declaration of this symbol would carry.

        `None` when unspecified. A member gets its implicit `this` back, spelled as
        a wildcard: the tree writes it `void *`, `char *` and `<Class> *` in roughly
        equal thirds, and none of those three is more right than the others.

        `None` again when `this_unknown`: the class body disagrees with itself about
        whether this member is static, so BOTH arities are defensible and stating
        either would bill an honest declaration for the tool's guess. The comparison
        already treats an unspecified list as claiming nothing, which is what an
        answer nobody can give should look like.
        """
        if self.params is UNSPECIFIED or self.this_unknown:
            return UNSPECIFIED
        if self.is_member:
            return ("<this>",) + tuple(self.params)
        return tuple(self.params)

    def spelling(self):
        if not self.is_function:
            return self.ret
        params = self.flat_params()
        if params is UNSPECIFIED:
            if self.this_unknown and self.params is not UNSPECIFIED:
                return "%s (%s)" % (
                    self.ret, ", ".join(("<this?>",) + tuple(self.params)))
            return "%s (unspecified)" % self.ret
        return "%s (%s)" % (self.ret, ", ".join(params) if params else "void")


def _native_lifecycle_head(text):
    """A qualified nullary lifecycle definition, before any ABI identity claim.

    Restrict inference to ordinary identifier owners and C++98 initializer lists.
    Parameterized constructors, templates, thunks and shorthand names stay outside
    this recognition. In particular, a wrapper's native destructor can never be
    relabeled as its array element's destructor by a nearby @symbol comment.
    """
    text = " ".join(text.split())
    match = re.fullmatch(
        r"(?P<owner>[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*)"
        r"::\s*(?P<dtor>~)?(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*"
        r"\(\s*(?:void\s*)?\)"
        r"(?:\s*(?:throw\s*\([^)]*\)|noexcept))?"
        r"(?P<init>\s*:\s*.+)?", text)
    if not match or match.group("owner").split("::")[-1] != match.group("name"):
        return None
    if match.group("dtor") and match.group("init"):
        return None
    return ("destructor" if match.group("dtor") else "constructor",
            match.group("owner"), match.group("name"))


def _parse_native_constructor(text, symbol):
    """An exactly mapped native nullary C1/C2; no source-visible return type."""
    head = _native_lifecycle_head(text)
    if not head or head[0] != "constructor":
        return None
    _kind, owner, name = head
    encoded = "_ZN" + "".join(str(len(part)) + part for part in owner.split("::"))
    if symbol not in (encoded + "C1Ev", encoded + "C2Ev"):
        return None
    return name, "<constructor " + owner + ">", (), True, True, name


def _native_constructor_abi(record):
    """Direct Arm C1/C2 entries return this; native C++ writes no return type."""
    if not (record.is_definition and record.is_member and record.is_function
            and record.linkage == "C++" and record.params == ()):
        return None
    match = re.fullmatch(r"<constructor ([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*)>", record.ret)
    if not match:
        return None
    owner = match.group(1)
    encoded = "_ZN" + "".join(str(len(part)) + part for part in owner.split("::"))
    if record.symbol in (encoded + "C1Ev", encoded + "C2Ev"):
        return owner, owner + " *"
    return None


def _parse_native_destructor(text, symbol):
    """Native syntax only when its qualified owner exactly names a D0/D1/D2 entry.

    Preserve existing handling for thunks, force-emission wrappers, templates,
    namespace shorthand and ambiguous identities rather than guessing a mapping.
    """
    text = " ".join(text.split())
    text = re.sub(r"\)\s*(?:throw\s*\([^)]*\)|noexcept)\s*$", ")", text)
    dtor = re.fullmatch(r"(?P<owner>[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*)"
                        r"::\s*~(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*\(\s*(?:void\s*)?\)", text)
    if not dtor or dtor.group("owner").split("::")[-1] != dtor.group("name"):
        return None
    owner = dtor.group("owner")
    encoded = "_ZN" + "".join(str(len(part)) + part for part in owner.split("::"))
    if symbol not in tuple(encoded + variant + "Ev" for variant in ("D0", "D1", "D2")):
        return None
    # There is no written source return type. ABI comparison happens separately.
    return "~" + dtor.group("name"), "<destructor " + owner + ">", (), True, True, dtor.group("name")


def _native_destructor_abi(record):
    """(owner, ABI result) only for an exactly mapped native destructor definition.

    The source has no return type. Direct Arm D1/D2 ABI entries return this;
    D0 has a void result. This does not infer constructors, thunks, or the
    contracts of explicitly written flat functions, even with lifecycle names.
    Arm cppabi32, GC++ABI 3.1.5 and the helper-function compatibility rules:
    https://github.com/ARM-software/abi-aa/blob/main/cppabi32/cppabi32.rst
    """
    if not (record.is_definition and record.is_member and record.is_function
            and record.linkage == "C++" and record.params == ()):
        return None
    match = re.fullmatch(r"<destructor ([A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*)>", record.ret)
    if not match:
        return None
    owner = match.group(1)
    encoded = "_ZN" + "".join(str(len(part)) + part for part in owner.split("::"))
    for variant in ("D0", "D1", "D2"):
        if record.symbol == encoded + variant + "Ev":
            return owner, "void" if variant == "D0" else owner + " *"
    return None


def scan_targets(root=REPO):
    out = []
    for base, dirs, files in os.walk(root):
        dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
        rel_base = pathlib.Path(base).relative_to(root).as_posix()
        if rel_base != "." and not rel_base.startswith(("src", "include")):
            continue
        for f in files:
            if not f.endswith(SCAN_SUFFIXES):
                continue
            rel = f if rel_base == "." else "%s/%s" % (rel_base, f)
            if rel.startswith(("src/", "include/")):
                out.append(rel)
    return sorted(out)


def local_typedefs(code, aliases):
    """A file's OWN scalar and function-pointer typedefs, resolved against `aliases`.

    Without this, `src/lib/runtime/__cxa_vec_ctor.cpp` declaring its fourth parameter `ctor_t`
    and 52 other files declaring it `void *` produce a finding that reads
    "expected ctor_t", which tells a reader nothing about what actually differs.
    With it the same finding reads "expected void (*)(void *)", which is the fact.
    Local names never leave the file, so they cannot collide across the tree.
    """
    out = {}
    for stmt in split_top(code, seps=(";",)):
        flat = " ".join(stmt.split())
        if not flat.startswith("typedef "):
            continue
        body = flat[len("typedef "):]
        fp = re.match(r"^(?P<pre>[^()]*)\(\s*(?P<stars>[*&]+)\s*"
                      r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\((?P<args>.*)\)$",
                      body)
        if fp:
            inner, ok = parse_params(fp.group("args"), aliases, True)
            if ok and inner is not UNSPECIFIED:
                out[fp.group("name")] = " ".join(
                    ("%s (%s)(%s)" % (normalise_type(fp.group("pre"), aliases, False),
                                      fp.group("stars"),
                                      ", ".join(inner) if inner else "void")).split())
            continue
        if any(c in body for c in "()[]{}"):
            continue
        toks = body.split()
        if len(toks) < 2:
            continue
        name = toks[-1]
        if not IDENT.fullmatch(name) or name in TYPE_KEYWORDS:
            continue
        base = " ".join(toks[:-1])
        if base.rstrip("*& ") == "":
            continue
        out[name] = " ".join(
            (aliases.get(t, t) for t in base.split())).strip()
    return out


def _strip_groups(text):
    """`{...}` and `(...)` removed repeatedly, leaving the declarator list."""
    prev = None
    while prev != text:
        prev = text
        text = re.sub(r"\{[^{}]*\}", " ", text)
        text = re.sub(r"\([^()]*\)", " ", text)
    return text


def _typedef_statements(code):
    """Every `typedef ... ;` in a scrubbed file, brace blocks included."""
    out = []
    n = len(code)
    for m in re.finditer(r"\btypedef\b", code):
        i = m.start()
        j = i
        depth = 0
        while j < n:
            ch = code[j]
            if ch in "{([":
                depth += 1
            elif ch in "})]":
                depth -= 1
            elif ch == ";" and depth <= 0:
                break
            j += 1
        out.append(code[i:j])
    return out


def _typedef_words(stmt):
    """Every identifier a typedef statement mentions, its own keyword excluded."""
    return {t for t in IDENT.findall(stmt)
            if t != "typedef" and t not in TYPE_KEYWORDS}


def _typedef_names(stmt):
    """The names one `typedef` statement declares.

    `typedef struct Vector3 { ... } Vector3;` declares `Vector3`; `typedef void
    (*ctor_t)(void *);` declares `ctor_t`; `typedef int A, B;` declares both.
    """
    names = set()
    for m in re.finditer(r"\(\s*[*&]+\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\(", stmt):
        names.add(m.group(1))
    for part in split_top(_strip_groups(stmt)):
        part = re.sub(r"(\[[^\[\]]*\])+\s*$", "", part).strip()
        m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*$", part)
        if m and m.group(1) not in TYPE_KEYWORDS and m.group(1) != "typedef":
            names.add(m.group(1))
    return names


def type_definitions(text):
    """Type names a file DEFINES: typedef names, aggregate tags and macro names.

    A macro is in the list because a macro is how a C file spells a type it does not
    have a typedef for, and because the scrubber blanks preprocessor lines: by the time
    a declaration is parsed, `#define HANDLE u32` has already stopped being visible, so
    the name has to be collected from the raw text.
    """
    code, _marks = scrub(text)
    names = set()
    if "typedef" in code:
        for stmt in _typedef_statements(code):
            names |= _typedef_names(stmt)
    for m in re.finditer(r"\b(?:struct|union|enum|class)\s+"
                         r"([A-Za-z_][A-Za-z0-9_]*)[^;{}()]*\{", code):
        names.add(m.group(1))
    for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_][A-Za-z0-9_]*)",
                         text, re.M):
        names.add(m.group(1))
    return names - TYPE_KEYWORDS


def typedef_graph(root=REPO, files=None):
    """`name -> the identifiers its base spelling mentions`, for typedefs in HEADERS.

    Headers only, and that is not a shortcut: a typedef written in a `.c` cannot be
    resolved through by any other file, and parse_file folds a file's own typedef words
    into its own records already. This graph exists for the chain that CROSSES files --
    `typedef u32 handle_t;` in one header, `handle_t` spelled in a declaration in
    another -- which is the chain a changed `u32` has to travel down.
    """
    graph = {}
    targets = files if files is not None else scan_targets(root)
    for rel in targets:
        if not rel.endswith(HEADER_SUFFIXES):
            continue
        path = root / rel
        if not path.exists():
            continue
        code, _marks = scrub(path.read_text(encoding="utf-8", errors="replace"))
        if "typedef" not in code:
            continue
        for stmt in _typedef_statements(code):
            names = _typedef_names(stmt)
            if not names:
                continue
            words = _typedef_words(stmt) - names
            for name in names:
                graph.setdefault(name, set()).update(words)
    return graph


def expand_type_seeds(seeds, graph):
    """The seed type names plus every typedef that resolves through one, transitively."""
    out = set(seeds)
    growing = True
    while growing:
        growing = False
        for name, words in graph.items():
            if name not in out and words & out:
                out.add(name)
                growing = True
    return out


def type_scope(seeds, decls, defs, root=REPO, files=None):
    """(files reached through a changed type, the symbols those files define).

    A declaration that SPELLS a changed type is invalidated by the change even though
    the diff never touched its file, which is the whole of review path `:1340`. The
    second half is the same fold a changed definition gets: if a file reached this way
    DEFINES a symbol, every file declaring that symbol has to be re-checked too, because
    the reference it is compared against just changed meaning.
    """
    closure = expand_type_seeds(seeds, typedef_graph(root, files))
    through = {r.file for r in decls if r.raw_types & closure}
    through |= {r.file for r in defs if r.raw_types & closure}
    return through, {d.symbol for d in defs if d.file in through}


def _raw_types(text, name):
    """The identifiers one declarator spells, minus the name it declares."""
    return {t for t in IDENT.findall(text) if t != name and t not in TYPE_KEYWORDS}


# --------------------------------------------------------- static member index

# The verdicts `static_member_index` returns. A pair it has never seen is absent,
# which is a fourth state and deliberately not one of these: "no class body in any
# header declares this" is not the same claim as "the class bodies disagree".
STATIC_MEMBER = "static"
INSTANCE_MEMBER = "instance"
AMBIGUOUS_MEMBER = "ambiguous"

# The head in front of a class body's `{`: `struct dBase_c : fBase_c`,
# `class Heap`, `struct SceneNode`. Anchored at the end so the name is the one the
# brace opens, and `$`-anchored after an optional base-clause. A head ending in `)`
# is a function, not a class, even when it spells one of these keywords in a
# parameter list.
CLASS_BODY_HEAD = re.compile(
    r"\b(?:class|struct|union)\s+([A-Za-z_][A-Za-z0-9_]*)\s*(?::[^;{]*)?$")
# `public:` and friends carry no `;`, so without this they glue themselves to the
# front of the next member and `_strip_specifiers` stops before the `static`.
ACCESS_LABEL = re.compile(r"^\s*(?:public|private|protected)\s*:\s*")


def class_body_statements(code):
    """Yield (class_name, statement) for every statement a CLASS BODY declares.

    SCOPE IS THE WHOLE POINT. `static` means three different things in C++ and only
    one of them is a static member: at file scope it is internal linkage, inside a
    function body it is a local with static storage, and inside a class body it is
    "no `this`". So this walks braces with a stack and reports a statement only when
    the INNERMOST open brace is a class/struct/union body -- a `static` in a member
    function's body sits one scope deeper and is never yielded.

    The class name is the innermost one: `struct A { struct B { ... }; };` reports
    `B` for B's members, which is what an out-of-line `A::B::f` definition spells.
    An anonymous body has no name to key on, so it pushes a scope that yields
    nothing rather than lending its members to the class around it.

    A member function DEFINED in the class body terminates with `}` and not `;`, so
    its head is yielded when its brace opens and the body is then skipped as an
    unnamed scope.
    """
    i = 0
    n = len(code)
    start = 0
    paren = 0
    stack = []
    while i < n:
        ch = code[i]
        if ch in "([":
            paren += 1
        elif ch in ")]":
            paren -= 1
        elif paren <= 0 and ch == ";":
            if stack and stack[-1]:
                yield stack[-1], code[start:i]
            start = i + 1
        elif paren <= 0 and ch == "{":
            head = " ".join(code[start:i].split())
            m = CLASS_BODY_HEAD.search(head)
            if m and not head.endswith(")"):
                stack.append(m.group(1))
            else:
                if stack and stack[-1]:
                    yield stack[-1], head
                stack.append(None)
            start = i + 1
        elif paren <= 0 and ch == "}":
            if stack:
                stack.pop()
            start = i + 1
        i += 1


def static_member_index(root=REPO, files=None):
    """{(class, method): STATIC_MEMBER | INSTANCE_MEMBER | AMBIGUOUS_MEMBER}.

    C++ forbids repeating `static` on an out-of-line definition, so `fBase_c
    *dBase_c::Spawn(u32, fBase_c *, int, int)` is character-for-character what a
    NON-static member's definition looks like. The keyword exists only in the class
    body, and this is the pass that goes and reads it.

    HEADERS ONLY, and that is a judgement rather than a shortcut. A header is the
    interface the tree shares; a class body re-declared inside one `.c` shard is that
    shard's private reconstruction, exactly as likely to be a guess as the flat
    `extern` this tool is judging it against, and letting one shard's guess decide
    would silence findings tree-wide. Measured on this tree the two populations do
    not even agree: the 504 headers produce 3,141 pairs with ZERO self-disagreements,
    while folding in the 8,662 sources adds three -- `Message::Update`,
    `Stage::CheckInput` and `Stage::UpdateMessage`, each one a shard contradicting a
    header or another shard.

    AMBIGUITY CLAIMS NOTHING. Two classes can each declare a `Spawn`, one static and
    one not, a class can be declared in more than one header, and an overload set can
    hold both kinds under one name; this index is keyed on the NAME and cannot tell
    those apart. When the pairs disagree the verdict is AMBIGUOUS_MEMBER and the
    caller stops stating an arity for that definition at all -- neither reading is
    privileged, and inventing a `this` for an honest declaration is the defect this
    whole pass exists to remove.
    """
    index = {}
    targets = files if files is not None else scan_targets(root)
    for rel in targets:
        if not rel.endswith(HEADER_SUFFIXES):
            continue
        path = pathlib.Path(root) / rel
        if not path.exists():
            continue
        code, _marks = scrub(path.read_text(encoding="utf-8", errors="replace"))
        for cls, stmt in class_body_statements(code):
            body = " ".join(stmt.split())
            while True:
                shorter = ACCESS_LABEL.sub("", body)
                if shorter == body:
                    break
                body = shorter
            if not body or re.match(r"^(typedef|using|template|friend)\b", body):
                continue
            rest, _extern, saw_static, _override = _strip_specifiers(body)
            if not rest:
                continue
            parsed = parse_declarator(rest, {}, True)
            if parsed is None:
                continue
            name, _ret, _params, is_fn, member, _owner = parsed
            # Data members are not asked about: an out-of-line static data member
            # definition never gets a `this` in the first place.
            if not is_fn or member:
                continue
            verdict = STATIC_MEMBER if saw_static else INSTANCE_MEMBER
            previous = index.get((cls, name))
            if previous is None:
                index[(cls, name)] = verdict
            elif previous != verdict:
                index[(cls, name)] = AMBIGUOUS_MEMBER
    return index


def _qualified_entity(rest, ns_parts):
    """(parts, name, kind) of one plain member or namespace function, else None.

    `parts` is the namespace qualification followed by the class qualification,
    without the function name. `kind` is `function`, `constructor` or
    `destructor`. None means this declarator is not something a mangled
    `@symbol` can be proved to name: a template-id, an operator, or a namespace
    this scanner cannot re-encode. The one-marker fallback then leaves it
    unclaimed rather than lending the marker to whatever body is left.
    """
    if any(part is None or not IDENT.fullmatch(part) for part in ns_parts):
        return None
    text = " ".join(rest.split())
    head = _native_lifecycle_head(text)
    if head:
        kind, owner, name = head
        parts = list(ns_parts) + owner.split("::")
        if any(not IDENT.fullmatch(part) for part in parts):
            return None
        return tuple(parts), name, kind
    open_at = text.find("(")
    if open_at < 0:
        return None
    before = text[:open_at].rstrip()
    matched = re.search(
        r"((?:[A-Za-z_][A-Za-z0-9_]*::)*[A-Za-z_][A-Za-z0-9_]*)\s*$", before)
    if not matched:
        return None
    # `Foo<int>::bar` splits on the `>` and leaves the `::` in front of the
    # match. A return type such as `Box<int> Class::method` does not: the
    # qualified-id itself still matches, and the `>` is only the return type.
    if before[:matched.start()].rstrip().endswith("::"):
        return None
    if re.search(r"\boperator\b", before[:matched.end()]):
        return None
    bits = matched.group(1).split("::")
    name = bits[-1]
    class_parts = bits[:-1]
    if not IDENT.fullmatch(name) or any(not IDENT.fullmatch(part) for part in class_parts):
        return None
    parts = list(ns_parts) + class_parts
    if not parts:
        return None
    kind = "constructor" if class_parts and name == class_parts[-1] else "function"
    return tuple(parts), name, kind


def _symbol_encodes_entity(symbol, entity):
    """True when `symbol` is the Itanium nested name of `entity`.

    CV-qualifiers sit between `N` and the first length (`_ZNK6Widget1fEv` is
    `Widget::f() const`). Constructors and destructors are `C1`/`C2`/`C3` and
    `D0`/`D1`/`D2`, not a second copy of the class name. Anything else,
    including a marker that encodes a different function, is not this entity.
    """
    if not entity or not symbol.startswith("_Z"):
        return False
    parts, name, kind = entity
    if any(not IDENT.fullmatch(part) for part in parts) or not IDENT.fullmatch(name):
        return False
    nested = re.match(r"_ZN[rVK]*", symbol)
    if not nested:
        return False
    body = symbol[nested.end():]
    encoded = "".join("%d%s" % (len(part), part) for part in parts)
    if kind == "constructor":
        return name == parts[-1] and re.match(
            re.escape(encoded) + r"C[123]", body) is not None
    if kind == "destructor":
        return name == parts[-1] and re.match(
            re.escape(encoded) + r"D[012]", body) is not None
    return body.startswith("%s%d%sE" % (encoded, len(name), name))


def parse_file(rel, text, aliases, statics=None):
    """(declarations, definitions, unparsed_count) found in one file.

    `statics` is `static_member_index()`'s answer, consulted for every out-of-line
    member DEFINITION so a static member is not billed an implicit `this` it does
    not have. `None` means "no index was built", which is the pre-index behaviour:
    every out-of-line member is read as an instance member.
    """
    code, _marks = scrub(text)
    marks = _file_marks(rel, text)
    orphans = []
    unbound_lifecycles = 0
    newlines = line_index(text)
    default_linkage = "C" if rel.endswith(".c") else "C++"
    # `int f()` means zero parameters in C++ and nothing at all in C. A `.h` is
    # included from both here, so it gets C's reading -- the one that claims less.
    cxx = rel.endswith(CPP_SUFFIXES)
    if rel.endswith(HEADER_SUFFIXES) and not rel.endswith(".hpp"):
        # A .h in this tree is included from both, so its bare declarations are
        # judged by the includer; the linkage is genuinely unknown here rather
        # than C++, and the `linkage` check below only fires on C++ sources.
        default_linkage = "?"
    local = local_typedefs(code, aliases)
    if local:
        merged = dict(aliases)
        merged.update({k: v for k, v in local.items() if k not in aliases})
        aliases = merged
    # Every identifier this file's own typedefs mention, on both sides of each one.
    # A declaration spelling a file-local alias of a type that just changed has to be
    # in scope, and the alias resolves away before the record exists.
    file_types = set()
    if "typedef" in code:
        for stmt in _typedef_statements(code):
            file_types |= _typedef_words(stmt)
    decls, defs = [], []
    unparsed = 0
    for start, chunk, term, linkage, in_block, in_ns, ns_parts in top_level_units(
            code, default_linkage):
        body = " ".join(chunk.split())
        if not body:
            continue
        if re.match(r"^(typedef|using|template)\b", body):
            continue
        rest, saw_extern, saw_static, override = _strip_specifiers(body)
        if override:
            linkage = override
        if not rest:
            continue
        if re.match(r"^(namespace|enum|class|struct|union)\b", rest) and "(" not in rest:
            continue
        if re.match(r"^(static_assert|_Static_assert)\b", rest):
            # A size or offset assertion, not a declaration of anything. This tree
            # writes hundreds of them and every one carries a `==`.
            continue
        # Where the declarator itself begins, not where the buffer does. The gap
        # between them is the blanked comment block, and the `@symbol` line lives
        # in it.
        decl_start = start + (len(chunk) - len(chunk.lstrip()))
        line = line_of(newlines, decl_start)
        # LANGUAGE LINKAGE BEATS SCOPE. `namespace N { void f() {} }` defines
        # `_ZN1N1fEv` and not `f`, but `namespace fndef_e4 { extern "C" int
        # func_ov029_021116e4(...) {...} }` -- which is how this tree gives one callee
        # two views without renaming it -- defines the FLAT name, `extern "C"` on the
        # declaration or on a block inside the namespace either way. Reading the
        # namespace alone drops those two definitions and the 3 live findings they
        # anchor in `include/decl_common.h`.
        mangled_scope = in_ns and linkage != "C"

        if term == "{":
            # A definition. Its identity is the `@symbol` line above it when the file
            # carries one, and otherwise the flat identifier it declares. Only marks
            # between the PREVIOUS statement and this declarator count, so one
            # marked function in a file does not lend its name to the next.
            marked = [s for idx, s in marks if start <= idx < decl_start]
            # A sole file marker can name an orphan only in the existing
            # unambiguous adoption pass below. It can never rename another owner.
            lifecycle_symbol = marked[-1] if marked else (marks[0][1] if len(marks) == 1 else None)
            parsed = None
            if cxx and linkage == "C++":
                parsed = (_parse_native_destructor(rest, lifecycle_symbol)
                          or _parse_native_constructor(rest, lifecycle_symbol))
                if parsed is None and _native_lifecycle_head(rest):
                    # The qualified owner and marked ABI entry disagree. Falling
                    # through misreads Wrapper::~Wrapper() as returning Wrapper::,
                    # then falsely assigns an element D1 marker to that body.
                    # Preserve orphan ambiguity even though this body is rejected.
                    if not marked:
                        unbound_lifecycles += 1
                    continue
            if parsed is None:
                parsed = parse_declarator(rest, aliases, cxx)
            if parsed is None:
                continue
            name, ret, params, is_fn, member, owner = parsed
            if not is_fn:
                continue
            # Does this out-of-line member have a `this`? The definition cannot say
            # -- C++ forbids repeating `static` here -- so the class body is asked.
            # An owner the index has never heard of keeps the old reading, which is
            # the common case and the right one: nearly every member is an instance
            # member, and this pass may only ever REMOVE a phantom, never add one.
            this_unknown = False
            if member and owner and statics:
                verdict = statics.get((owner, name))
                if verdict == STATIC_MEMBER:
                    member = False
                elif verdict == AMBIGUOUS_MEMBER:
                    this_unknown = True
            marked = [s for idx, s in marks if start <= idx < decl_start]
            symbol = marked[-1] if marked else name
            if ("::" in rest or mangled_scope) and not marked:
                # An out-of-line member, or a function inside `namespace N { ... }`,
                # with no `@symbol` line: the linker name is mangled and not
                # recoverable from the text, so claim nothing -- unless the file
                # carries a single `@symbol` line and this is its single such
                # definition, in which case the mark names it. See the adoption
                # pass at the end of this function.
                orphans.append((symbol, rel, line, ret, params, linkage, member,
                                _raw_types(rest, name) | file_types, this_unknown,
                                _qualified_entity(rest, ns_parts)))
                continue
            defs.append(Record(symbol, rel, line, ret, params, True,
                               "C" if linkage == "C" else linkage, True, member,
                               _raw_types(rest, name) | file_types, this_unknown))
            continue

        if saw_static and not saw_extern:
            # `static` is internal linkage. Whatever it defines is not the symbol any
            # other file's `extern` names, so it stays out of both lists.
            continue
        marked = [s for idx, s in marks if start <= idx < decl_start]
        pieces = _declarator_pieces(rest)
        source = rel.endswith(SOURCE_SUFFIXES)
        for piece, has_init in pieces:
            # Which list this declarator would have reached before the initialiser was
            # separated out, so the unparsed tally counts the same declarators it did.
            reaches_decls = not has_init and (saw_extern or in_block or not source)
            parsed = parse_declarator(piece, aliases, cxx)
            if parsed is None:
                if reaches_decls and not IDENT.fullmatch(piece.strip()):
                    unparsed += 1
                continue
            name, ret, params, is_fn, _member, _owner = parsed
            if has_init and is_fn:
                # A parenthesised head with an initialiser is a constructor call or a
                # parse this tool should not guess at. Claim nothing.
                continue
            # A DEFINITION is an initialised object -- `int target = 0;` defines the
            # linker symbol `target`, and a file declaring `extern int target(void);`
            # contradicts it -- or an object at file scope with no `extern` keyword.
            # `int target;` is C's tentative definition and C++'s definition outright;
            # dropping it (which is what this branch used to do) let the same
            # contradiction pass both the full scan and `--changed`. An `extern`
            # keyword does not un-define an INITIALISED object, which is how this tree
            # writes `extern "C" DaBarSpawnInfo g_profile_BAR = { ... };`.
            defines = has_init or (not is_fn and not saw_extern and source)
            if defines:
                if cxx and not saw_extern and _const_object(piece, name):
                    # C++ only: a namespace-scope `const` object has INTERNAL linkage
                    # unless it is also `extern`. Like `static`, it is not the symbol
                    # any other file's `extern` names. C has no such rule, so a `.c`
                    # (and a `.h`, whose includer decides) keeps the definition.
                    continue
                if ("::" in piece or mangled_scope) and not marked:
                    # An out-of-line member -- `daStarGate_c::State
                    # daStarGate_c::ST_WAIT = {...}` -- or an object inside
                    # `namespace N { ... }`. The linker name is mangled and not
                    # recoverable from the text, so claim nothing, exactly as the
                    # function branch above does.
                    continue
                symbol = marked[-1] if (marked and len(pieces) == 1) else name
                defs.append(Record(symbol, rel, line, ret, params, False,
                                   linkage, True, False,
                                   _raw_types(piece, name) | file_types))
                continue
            if not reaches_decls:
                # A bare function declaration in a source file outside an
                # `extern "C" { ... }` block. Inside one a declaration need not repeat
                # the `extern` keyword to be one.
                continue
            if mangled_scope:
                # `namespace Memory { void Deallocate(void *); }` declares
                # `_ZN6Memory10DeallocateEPv`, not the C-linkage `Deallocate` the
                # tree also defines. Recording it under the flat name compared it
                # against the wrong definition and made include/Memory.h look like a
                # header declaring `::Deallocate`. Claim nothing, exactly as the
                # definition branches above do.
                continue
            decls.append(Record(name, rel, line, ret, params, is_fn, linkage,
                                False, False, _raw_types(piece, name) | file_types))
    # A delinked shard is one function in a file named for its mangled symbol, and
    # it states that symbol on an `@symbol` line at the top. The loop above only
    # honours a mark sitting between the previous statement and the declarator, so
    # the moment such a file declares a helper above its definition -- which the
    # converted ones routinely do -- the mark falls out of window and the definition
    # is discarded as unnameable. That silently cost 1180 of this tree's real C++
    # definitions their say: `_reference()` then has no definition to consult and
    # falls back to a plurality vote among the very unconverted shards the
    # conversion campaign exists to retire, so a converted `const Vector3 &` loses
    # to twenty-odd reconstructed `Vector3 *` spellings that the ROM's own mangled
    # name (`RK7Vector3`) refutes.
    #
    # Adopt the mark only when it is unambiguous AND it names this declarator.
    # Exactly one `@symbol` line, exactly one definition that went unnamed, and
    # no definition already claiming that symbol are not enough: a marker left
    # above a helper is not evidence that the remaining body is that symbol.
    # `_ZN1A1fEv` must not become `namespace B { int g(); }`. The marker has to
    # encode the namespace, class and function that were parsed (a const method's
    # `K`, or `C1`/`D1` for a lifecycle). Two marks, two orphans, or a marker
    # that encodes something else still claim nothing.
    if len(marks) == 1 and len(orphans) == 1 and not unbound_lifecycles:
        symbol = marks[0][1]
        if not any(d.symbol == symbol for d in defs):
            (_, o_rel, o_line, o_ret, o_params, o_linkage, o_member, o_types,
             o_unknown, entity) = orphans[0]
            if _symbol_encodes_entity(symbol, entity):
                defs.append(Record(symbol, o_rel, o_line, o_ret, o_params, True,
                                   "C" if o_linkage == "C" else o_linkage, True,
                                   o_member, o_types, o_unknown))
    return decls, defs, unparsed


CONST_WORD = re.compile(r"\bconst\b")


def _const_object(piece, name):
    """Is the OBJECT this declarator names const-qualified at the top level?

    `const int t` and `int *const t` are const objects; `const int *t` is a mutable
    pointer to a const int and is not. The distinction decides linkage in C++, so
    reading it off the leading keyword alone would take 1,300-odd `const char *`
    tables out of the comparison for no reason.
    """
    spans = list(re.finditer(r"\b%s\b" % re.escape(name), piece)) if name else []
    head = piece[:spans[-1].start()] if spans else piece
    cut = max(head.rfind("*"), head.rfind("&"))
    return CONST_WORD.search(head[cut + 1:]) is not None


def _split_initialiser(text):
    """(the declarator, whether it carries an `=` initialiser at depth zero).

    An `=` inside the parentheses is a default argument -- `extern void f(int a = 0);`
    is still a declaration, and reading it as a definition would drop it from the
    comparison entirely. `==`, `!=`, `<=` and `>=` are comparisons, not initialisers.
    """
    depth = 0
    i = 0
    n = len(text)
    while i < n:
        ch = text[i]
        if ch in "([<":
            depth += 1
        elif ch in ")]>":
            depth -= 1
        elif ch == "=" and depth <= 0:
            if text[i + 1:i + 2] == "=":
                i += 2
                continue
            if i and text[i - 1] in "=!<>":
                i += 1
                continue
            return text[:i], True
        i += 1
    return text, False


def _declarator_pieces(rest):
    """[(declarator, has_initialiser)] for one statement's declarator list.

    `int a, b` is two declarators sharing a base type; `f(int, int)` is one. Each
    declarator carries ITS OWN initialiser: `int prefix = 0, target = 0;` defines
    `prefix` AND `target`. Splitting the whole statement at its first `=` -- which is
    what the caller used to do before calling this -- kept `prefix`, threw the rest of
    the list away, and let a file declaring `extern int target(void);` contradict a
    definition the tool had never recorded.
    """
    def whole():
        head, init = _split_initialiser(rest)
        return [(head.strip(), init)]

    parts = [_split_initialiser(p) for p in split_top(rest)]
    if len(parts) == 1:
        head, init = parts[0]
        return [(head.strip(), init)]
    base, base_init = parts[0]
    base = base.strip()
    m = re.match(r"^(.*?)([A-Za-z_][A-Za-z0-9_]*\s*(\[[^\[\]]*\])*)$", base)
    if not m or not m.group(1).strip():
        return whole()
    prefix = m.group(1).strip().rstrip("*&")
    out = [(base, base_init)]
    for extra, extra_init in parts[1:]:
        extra = extra.strip()
        if not extra or "(" in extra:
            return whole()
        out.append(("%s %s" % (prefix, extra), extra_init))
    return out


def unmangled_symbols(root=REPO):
    """Names `config/**/symbols.txt` records WITHOUT Itanium mangling.

    These are the symbols the link resolves by their plain spelling, so a C++
    translation unit that declares one without `extern "C"` is making a claim the
    linker does not share.
    """
    names = set()
    config = root / "config"
    if not config.exists():
        return names
    for path in config.rglob("symbols.txt"):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = SYMBOLS_ROW.match(line)
            if m and not m.group(1).startswith("_Z"):
                names.add(m.group(1))
    return names


def demangled_arity(symbol, root=REPO):
    """Argument count the Itanium name itself states, or None when it is not sure.

    None, not a guess, whenever `tools/demangle.py` emits its unresolved-type
    placeholder. That demangler does not model the `V` (volatile) qualifier, so
    `PVt` -- pointer to volatile unsigned short -- comes back as TWO arguments,
    `T *` and `unsigned short`. Six real parameters then read as seven and every
    correct declaration of `G2x::SetBGyAffine` is reported wrong. A gate that
    inherits another tool's defect is worse than one that says nothing, so the
    placeholder is treated as "unknown" and this check stands down.
    """
    if not symbol.startswith("_Z"):
        return None
    try:
        sys.path.insert(0, str(pathlib.Path(root) / "tools"))
        import demangle as _demangle
    except Exception:
        return None
    try:
        info = _demangle.demangle(symbol)
    except Exception:
        return None
    if not info:
        return None
    args = info.get("args") or []
    if any(re.fullmatch(r"T\s*[*&]*", a) for a in args):
        return None
    return info.get("nargs")


def _decode_direct_destructor(symbol):
    """(symbol, owner, encoded prefix) for an ordinary direct D1/D2, else None."""
    if not symbol.startswith("_ZN") or not symbol.endswith(("D1Ev", "D2Ev")):
        return None
    encoded = symbol[3:-4]
    parts = []
    while encoded:
        size = re.match(r"[1-9][0-9]*", encoded)
        if size is None:
            return None
        length = int(size.group())
        encoded = encoded[size.end():]
        name, encoded = encoded[:length], encoded[length:]
        if len(name) != length or IDENT.fullmatch(name) is None:
            return None
        parts.append(name)
    if not parts:
        return None
    prefix = "_ZN" + "".join("%d%s" % (len(part), part) for part in parts)
    return symbol, "::".join(parts), prefix


def _file_marks(rel, text):
    """The definition-to-symbol marks for ``rel``.

    ``// @symbol`` comments are gone; ``tools/def_locate.py`` derives the
    same pairing by demangling the file's owned symbols (delinks +
    symbols.txt) and matching parsed definitions -- including emitted-but-
    undefined symbols, which the marker era wrote as detached comments. A
    header or a file outside the delinks owns nothing and marks nothing."""
    if not rel.endswith(SOURCE_SUFFIXES):
        return []
    marks = None
    try:
        import def_locate as DL
        marks = DL.marks_for(rel, text)
    except Exception:
        pass
    # prefer the derived marks when a definition actually bound; a file
    # whose ownership resolves to nothing it defines (out-of-tree text,
    # fixtures, asm-only carriers) falls back to literal mark positions
    if marks and any(idx < len(text) for idx, _s in marks):
        return marks
    return [(m.start(), m.group(1))
            for m in re.finditer(r"//\s*@symbol\s+(\S+)", text)]


def _direct_destructor_marker(rel, text):
    """One ordinary, exactly encoded direct D1/D2 identity; no ABI guess yet."""
    marks = _file_marks(rel, text)
    if len(marks) != 1:
        return None
    decoded = _decode_direct_destructor(marks[0][1])
    return None if decoded is None else (decoded[0], decoded[1])


def _element_destructor_marker(rel, text, extra_symbols=()):
    """A leftover direct D1/D2 mark for a type this file does not define.

    A one-function carrier has that mark alone. A multi-function TU marks every
    method and can carry one extra mark for an inline element destructor it
    emits but does not define. Marks in a definition's window name that
    definition. A mark whose class this file already names is that class's
    destructor, not an element.
    """
    code, _marks = scrub(text)
    marks = _file_marks(rel, text)
    if len(marks) <= 1:
        return None
    attached = set()
    for start, chunk, term, *_rest in top_level_units(code, "C++"):
        if term != "{":
            continue
        decl_start = start + (len(chunk) - len(chunk.lstrip()))
        window = [idx for idx, _sym in marks if start <= idx < decl_start]
        if window:
            attached.update(window)
    found = []
    for idx, sym in marks:
        if idx in attached:
            continue
        decoded = _decode_direct_destructor(sym)
        if decoded:
            found.append(decoded)
    if len(found) != 1:
        return None
    symbol, owner, prefix = found[0]
    others = {sym for _idx, sym in marks} | set(extra_symbols)
    others.discard(symbol)
    if symbol in extra_symbols or any(other.startswith(prefix) for other in others):
        return None
    return symbol, owner


def _inline_directive_text(line):
    if re.match(r"\s*#", line):
        return re.sub(r"/\*.*?\*/|//[^\n]*", "", line).strip()
    return line.strip()


def _inline_header_guard(code):
    nonempty = [_inline_directive_text(line) for line in code.splitlines()
                if _inline_directive_text(line)]
    if len(nonempty) >= 3:
        first = re.fullmatch(r"#\s*ifndef\s+([A-Za-z_][A-Za-z0-9_]*)", nonempty[0])
        if (first and re.fullmatch(r"#\s*define\s+" + re.escape(first.group(1)), nonempty[1])
                and re.fullmatch(r"#\s*endif", nonempty[-1])):
            return first.group(1)
    return None


def _inline_cpp_view(text, header=False, keep_includes=False):
    """Code, certainty mask, literal includes and macros for bounded inline lookup.

    This is not a preprocessor. Only an ordinary whole-file header guard,
    __cplusplus, and literal 0/1 conditions are known. This direct Arm ABI check
    targets the ROM compiler, where _MSC_VER is absent and __cplusplus is set;
    any attempted definition or undefinition of either selector anywhere in the
    available include context poisons those assumptions. Unknown branches retain
    their text but poison any class body they touch; known inactive branches are
    blanked. Comments/strings keep the existing lexer's handling and offsets.
    """
    code, _marks = scrub(text, preserve_directives=True)
    lines = code.splitlines(True)
    # The main lexer keeps directive text intact for this pass. Directive-tail
    # comments are syntax whitespace, including the usual #endif /* GUARD */.
    guard = _inline_header_guard(code) if header else None
    states, out, certain, includes, macros = [], [], [], [], set()
    guard_opened = False
    scope_depth, scope_known = 0, True
    for line in lines:
        directive = re.match(r"\s*#\s*([A-Za-z_][A-Za-z0-9_]*)\s*(.*?)\s*$", _inline_directive_text(line))
        if directive:
            kind, arg = directive.groups()
            if kind in ("if", "ifdef", "ifndef"):
                known = None
                if arg == "__cplusplus" and kind in ("ifdef", "ifndef"):
                    known = kind == "ifdef"
                elif arg == "_MSC_VER" and kind in ("ifdef", "ifndef"):
                    known = kind == "ifndef"
                elif kind == "if" and arg in ("0", "1"):
                    known = arg == "1"
                elif kind == "if" and re.fullmatch(r"defined\s*(?:\(\s*__cplusplus\s*\)|__cplusplus)", arg):
                    known = True
                elif kind == "ifndef" and arg == guard and not states and not guard_opened:
                    known = True
                    guard_opened = True
                states.append(known)
            elif kind in ("else", "elif"):
                if not states:
                    return code, [False] * len(code), [], macros
                states[-1] = (not states[-1] if kind == "else" and states[-1] is not None else None)
            elif kind == "endif":
                if not states:
                    return code, [False] * len(code), [], macros
                states.pop()
            elif (kind == "include" and all(s is True for s in states)
                  and (header or (scope_depth == 0 and scope_known))):
                literal = re.fullmatch(r'"([^"\n]+)"', arg)
                if literal:
                    includes.append(literal.group(1))
            elif kind in ("define", "undef"):
                name = IDENT.match(arg)
                if name:
                    macros.add(name.group())
            blank = "".join(c if c == "\n" else " " for c in line)
            out.append(_inline_directive_text(line).ljust(len(line.rstrip('\n'))) + ('\n' if line.endswith('\n') else '')
                       if keep_includes and kind == "include" and not any(s is False for s in states) else blank)
            certain.extend([True] * len(line))
        elif any(s is False for s in states):
            out.append("".join(c if c == "\n" else " " for c in line))
            certain.extend([True] * len(line))
        else:
            out.append(line)
            certain.extend([all(s is True for s in states)] * len(line))
            if any(s is None for s in states) and any(c in line for c in "{}"):
                scope_known = False
            scope_depth += line.count("{") - line.count("}")
    if states:
        certain = [False] * len(code)
    return "".join(out), certain, includes, macros


def _inline_destructor_classes(code, certain):
    """Plain global/nested class bodies and their real inline destructor bodies.

    Track qualified ownership, unlike the static-member name index. Namespace,
    template, union, local-class and macro-generated heads deliberately have no
    identity here. Declarations and pure/defaulted destructors are not bodies.
    Duplicate or conditionally uncertain class bodies remain visible to the
    caller, which refuses to choose between them.
    """
    classes, stack = {}, []
    start = paren = 0
    for i, ch in enumerate(code):
        if ch in "([":
            paren += 1
        elif ch in ")]":
            paren -= 1
        elif paren <= 0 and ch == ";":
            start = i + 1
        elif paren <= 0 and ch == "{":
            raw = code[start:i]
            head = " ".join(raw.split())
            while ACCESS_LABEL.match(head):
                head = ACCESS_LABEL.sub("", head)
            match = re.fullmatch(r"(?:typedef\s+)?(?:class|struct)\s+([A-Za-z_][A-Za-z0-9_]*)(?:\s*:[^;{}()<>]+)?", head)
            if match and (not stack or stack[-1] is not None):
                name = match.group(1)
                owner = stack[-1]["owner"] + "::" + name if stack else name
                item = {"owner": owner, "name": name, "start": start + len(raw) - len(raw.lstrip()),
                        "end": None, "bodies": [], "certain": False}
                classes.setdefault(owner, []).append(item)
                stack.append(item)
            else:
                if stack and stack[-1] is not None:
                    item = stack[-1]
                    rest, _extern, _static, _linkage = _strip_specifiers(head)
                    if (not _extern and not _static and not _linkage
                            and re.fullmatch(r"~" + re.escape(item["name"]) + r"\s*\(\s*(?:void\s*)?\)(?:\s*throw\s*\(\s*\))?", rest)):
                        pos = start + len(raw) - len(raw.lstrip())
                        item["bodies"].append(pos)
                stack.append(None)
            start = i + 1
        elif paren <= 0 and ch == "}":
            if stack:
                item = stack.pop()
                if item is not None:
                    item["end"] = i + 1
                    item["certain"] = all(certain[item["start"]:i + 1])
            start = i + 1
    return classes


def _literal_header_paths(rel, includes, root):
    """Compiler's ordinary quoted include search: source directory, then include/.

    No transitive, angle-bracket or macro includes are inferred. Require a real
    repository header and reject path escapes. A local header shadows include/.
    """
    found = []
    root = pathlib.Path(root).resolve()
    for name in includes:
        for path in (root / pathlib.PurePosixPath(rel).parent / name, root / "include" / name):
            path = path.resolve()
            try:
                candidate = path.relative_to(root).as_posix()
            except ValueError:
                continue
            if path.is_file():
                if candidate.endswith(HEADER_SUFFIXES):
                    found.append(candidate)
                break
    return list(dict.fromkeys(found))


def inline_destructor_definitions(root, targets, definitions):
    """Recover an included inline body for a marked direct destructor carrier.

    A marker requests lookup; it cannot supply a signature. Includes nested in
    source braces or following conditionally uncertain braces supply no global
    owner identity. The actual body must
    have the exact qualified class owner in one directly included header, with no
    duplicate/conditional identity. Existing out-of-line and flat definitions
    remain authoritative. Report the header's real location, never the forcing
    wrapper as the element's definition.
    """
    defined = {d.symbol for d in definitions}
    cache, candidates = {}, {}
    for rel in targets:
        if not rel.endswith((".cc", ".cpp")) or not (root / rel).exists():
            continue
        text = (root / rel).read_text(encoding="utf-8", errors="replace")
        direct = _direct_destructor_marker(rel, text)
        file_symbols = {d.symbol for d in definitions if d.file == rel}
        marker = direct or _element_destructor_marker(rel, text, file_symbols)
        if marker is None or marker[0] in defined:
            continue
        symbol, owner = marker
        _code, _certain, includes, source_macros = _inline_cpp_view(text)
        context_macros = _inline_include_macros(root, rel, text, strict=direct is not None)
        if context_macros is None or set(owner.split("::")) & set(context_macros):
            continue
        possibilities = []
        for header in _literal_header_paths(rel, includes, root):
            if header not in cache:
                content = (root / header).read_text(encoding="utf-8", errors="replace")
                code, certain, _includes, macros = _inline_cpp_view(content, header=True)
                guard = _inline_header_guard(scrub(content, preserve_directives=True)[0])
                cache[header] = (content, _inline_destructor_classes(code, certain), macros, guard)
            content, classes, macros, guard = cache[header]
            for item in classes.get(owner, []):
                valid = (item["certain"] and len(item["bodies"]) == 1
                         and not set(owner.split("::")) & (source_macros | macros)
                         and not (guard and context_macros.get(guard, set()) - {header}))
                possibilities.append((header, item["bodies"][0] if valid else None, content))
        if len(possibilities) != 1 or possibilities[0][1] is None:
            continue
        header, pos, content = possibilities[0]
        candidates.setdefault(symbol, {})[(header, pos)] = (owner, content)
    result = []
    for symbol, bodies in candidates.items():
        if len(bodies) != 1:
            continue
        (header, pos), (owner, content) = next(iter(bodies.items()))
        result.append(Record(symbol, header, line_of(line_index(content), pos),
                             "<destructor " + owner + ">", (), True, "C++", True,
                             True, owner.split("::")))
    return result


def _inline_include_macros(root, rel, text, strict=True):
    """Possible owner renames from the carrier's whole available include context.

    Header bodies are still recovered only through a direct include, but macros
    can arrive transitively or through a different sibling include. Search every
    possible branch conservatively. Unresolved/macro/angle includes make this
    context unknown. The ROM compiler target excludes _MSC_VER branches; a
    spelled definition/undefinition of either target selector invalidates that
    assumption.
    """
    macros, visited, pending = {}, set(), [(rel, text)]
    used_names = set()
    while pending:
        path, content = pending.pop()
        if path in visited:
            continue
        visited.add(path)
        # Logical-line splicing is outside this bounded preprocessor view. It can
        # hide a selector or owner macro from a physical-line scan, so decline the
        # entire context instead of claiming a body under an unproved expansion.
        if re.search(r"\\\r?\n", content):
            return None
        code, _certain, _includes, local_macros = _inline_cpp_view(
            content, header=path.endswith(HEADER_SUFFIXES), keep_includes=True)
        # A textual include can carry an open namespace into its caller.
        # Strict carriers reject every uncertain brace. An element carrier
        # rejects an uncertain namespace or extern, not a struct under #ifndef.
        visible, _marks = scrub(code)
        depth = 0
        uncertain = []
        for i, char in enumerate(visible):
            if not _certain[i]:
                uncertain.append(char)
            if char in "{}":
                # A strict carrier rejects every uncertain brace. An element
                # carrier still rejects an uncertain namespace or extern, which
                # can wrap a later include, but not a struct buried in #ifndef.
                if strict and not _certain[i]:
                    return None
                depth += 1 if char == "{" else -1
                if depth < 0:
                    return None
        if depth:
            return None
        if (not strict and uncertain
                and re.search(r"\b(?:namespace|extern)\b", "".join(uncertain))):
            return None
        used_names.update(IDENT.findall(visible))
        if {'_MSC_VER', '__cplusplus'} & local_macros:
            return None
        for name in local_macros:
            macros.setdefault(name, set()).add(path)
        for directive in re.finditer(r"^\s*#\s*include\s+([^\n]*)", code, re.M):
            arg = directive.group(1)
            arg = arg.strip()
            literal = re.fullmatch(r'"([^"\n]+)"', arg)
            if literal:
                headers = _literal_header_paths(path, [literal.group(1)], root)
                if len(headers) != 1:
                    return None
                header = headers[0]
                pending.append((header, (root / header).read_text(encoding="utf-8", errors="replace")))
            else:
                return None
    # Object/function macros may manufacture scopes without spelling the owner
    # or braces at their use site. Do not attempt expansion: any context macro
    # used in non-directive code makes a strict lookup uncertain. An element
    # carrier keeps expression macros (FX_MUL and the like); a macro named the
    # owner is still rejected by the caller.
    if strict and used_names & set(macros):
        return None
    return macros


def _inline_changed_symbols(touched, base, root):
    """Widen changed scans for carrier/include edits, without claiming a body.

    A renamed carrier or changed include can remove its old reference. Both
    carrier versions' marks therefore seed scope even when recovery now fails.
    Header edits conservatively include all direct destructor carriers: include
    shadowing/deletion must not hide an unchanged opaque-pointer caller.
    """
    carriers = set(p for p in touched if p.endswith((".cc", ".cpp")))
    if any(p.endswith(HEADER_SUFFIXES) for p in touched):
        carriers.update(p for p in scan_targets(root) if p.endswith((".cc", ".cpp")))
    symbols = set()
    for rel in carriers:
        path = root / rel
        versions = [path.read_text(encoding="utf-8", errors="replace")] if path.exists() else []
        if rel in touched:
            versions.append(blob_text(rel, base, root))
        for text in versions:
            marker = (_direct_destructor_marker(rel, text)
                      if text is not None else None)
            if marker is None and text is not None:
                marker = _element_destructor_marker(rel, text)
            if marker is not None:
                symbols.add(marker[0])
    return symbols
INCLUDE_LINE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)
TAG_ALIAS = re.compile(r"^(?:(?:const|volatile)\s+)*(?:struct|union|enum|class)\b")


class IncludedTypedefs:
    """The scalar and function-pointer typedefs a file sees through its `#include`s.

    `local_typedefs` resolves a file's OWN typedefs, so `include/nitro/pxi/fifo.h`
    declaring `PXI_SetFifoRecvCallback(int, PXIFifoCallback)` reads as
    `void (*)(PXIFifoTag, unsigned int, int)`, while `src/engine/pxi/PXI_Fifo.c`,
    which includes that header and defines the function with the same spelling, kept
    the bare `PXIFifoCallback`. One type, two spellings, and a finding. Following the
    file's quoted includes (transitively, as the compiler does) gives both sides the
    same reading. The nearest header's typedef wins over a deeper one, and
    `include/types.h` wins over both (see `collect`). A file re-typedefing a name a
    header it includes already typedefs is a redeclaration the compiler accepts only
    when the two agree, so which one is read makes no difference."""

    def __init__(self, root, aliases):
        self.root = pathlib.Path(root)
        self.aliases = aliases
        self._own = {}

    def _resolve(self, name, from_rel):
        for base in (self.root / "include", (self.root / from_rel).parent):
            path = base / name
            if path.is_file():
                try:
                    return path.resolve().relative_to(
                        self.root.resolve()).as_posix()
                except ValueError:
                    return None
        return None

    def _own_and_includes(self, rel):
        if rel not in self._own:
            text = (self.root / rel).read_text(encoding="utf-8", errors="replace")
            code, _marks = scrub(text)
            incs = [self._resolve(n, rel) for n in INCLUDE_LINE.findall(text)]
            self._own[rel] = (local_typedefs(code, self.aliases),
                              [i for i in incs if i])
        return self._own[rel]

    def visible(self, rel, text):
        """{name: resolved type} from every header `text` (the file `rel`) includes."""
        queue = [self._resolve(n, rel) for n in INCLUDE_LINE.findall(text)]
        seen, order = set(), []
        while queue:
            inc = queue.pop(0)
            if not inc or inc in seen:
                continue
            seen.add(inc)
            order.append(inc)
            queue.extend(self._own_and_includes(inc)[1])
        out = {}
        for inc in order:
            for k, v in self._own_and_includes(inc)[0].items():
                if TAG_ALIAS.match(v):
                    # `typedef struct Matrix4x3 Matrix4x3;`: the elaborated-specifier
                    # rule already makes the two spellings one type, and folding the
                    # name INTO its tag here would split them again.
                    continue
                out.setdefault(k, v)
        return out


def collect(root=REPO, files=None):
    aliases = scalar_typedefs(root)
    included = IncludedTypedefs(root, aliases)
    targets = list(files) if files is not None else scan_targets(root)
    # EVERY header, never `targets`. `--changed` narrows what is compared, but a
    # class body is not a declaration of anything this tool collects, so no scope
    # rule would ever fold `include/dBase_c.h` in for a branch that only touched the
    # file defining `dBase_c::Spawn` -- and the phantom `this` would come straight
    # back in the narrowed run. It is 504 files and half a second.
    statics = static_member_index(root)
    decls, defs = [], []
    unparsed = 0
    for rel in targets:
        path = root / rel
        if not path.exists():
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        file_aliases = aliases
        seen = included.visible(rel, text)
        if seen:
            file_aliases = dict(seen)
            file_aliases.update(aliases)
        d, f, u = parse_file(rel, text, file_aliases, statics)
        decls.extend(d)
        defs.extend(f)
        unparsed += u
    defs.extend(inline_destructor_definitions(root, targets, defs))
    return targets, decls, defs, unparsed


# ------------------------------------------------------------------ comparison

def _reference(symbol, decls, defs):
    """(record, basis). The definition when there is one, else the plurality vote."""
    own = [d for d in defs if d.symbol == symbol]
    if own:
        return own[0], "definition"
    tally = {}
    for d in decls:
        tally.setdefault(d.spelling(), []).append(d)
    best = max(tally.values(), key=lambda group: (len(group), -len(group[0].file)))
    if len(best) == len(decls):
        return best[0], "unanimous"
    return best[0], "plurality"


def _cxx_linkage(decl):
    """True when `decl` can only have C++ linkage.

    A bare `.h` declaration is read with unknown linkage, because the includer
    decides. A reference parameter settles it: no C compiler accepts `int &`, so a
    header spelling one is only ever included from C++ and names the C++ overload.
    """
    if decl.linkage == "C++":
        return True
    return (decl.linkage == "?" and decl.params is not UNSPECIFIED
            and any(p.endswith("&") for p in decl.params))


def _overload_reference(decl, definitions, unmangled, fallback):
    """Select an existing native C++ overload without guessing its signature.

    Plain native names are not linker identities when several overloads exist.
    Return types do not select overloads. Keep the established comparison for
    C linkage, explicit linker names, unknown signatures, and unmatched types;
    none of those can be excused merely by another overload's existence.
    """
    if (not decl.is_function or not _cxx_linkage(decl) or decl.is_member
            or decl.this_unknown
            or decl.symbol.startswith("_Z") or decl.symbol in unmangled
            or decl.params is UNSPECIFIED):
        return fallback
    native = [d for d in definitions
              if d.is_function and d.linkage == "C++" and not d.is_member
              and not d.this_unknown
              and d.params is not UNSPECIFIED]
    if len({tuple(d.params) for d in native}) < 2:
        return fallback
    matches = [d for d in native if tuple(d.params) == tuple(decl.params)]
    # Conflicting definitions of the same overload are not a resolution.
    if not matches or len({d.ret for d in matches}) != 1:
        return fallback
    return matches[0], "definition"


def _entity_reference(decl, definitions, unmangled, fallback):
    """Select the definition of the ENTITY `decl` names when one name has several.

    An overload set is not one symbol. NitroSDK's `VEC_Add(const VecFx32 *, ...)`
    is a C function; `math/CalcLib.h`'s inline `VEC_Add(Vector3 *, ...)` is a C++
    overload that forwards to it. They share a spelling and nothing else: their
    linkage, their mangled names and their parameter lists all differ. Measuring a
    declaration of one against the body of the other reports a contradiction
    between two functions, not between a declaration and its definition.

    An entity is a parameter list. C cannot overload, so a name's definitions
    holding two or more distinct lists are distinct functions, and a declaration
    spelling exactly one of those lists declares that one. Only the RETURN type is
    then left to compare -- and it is still compared, against that entity's own
    definition. Linkage gates the match: a C-linkage declaration cannot name a
    definition that is provably C++, i.e. recorded with C++ linkage under a name
    `symbols.txt` does not hold plain. (A `.cpp` definition of a name the link
    resolves plain took C linkage from an `extern "C"` declaration it includes.)

    Everything else keeps `fallback`: a single parameter list (an ordinary symbol,
    where every mismatch is a real one), a declaration matching no list (it
    contradicts every entity, so it is reported whichever is chosen), conflicting
    C-linkage definitions (C has one list per name, so two are a contradiction,
    not an overload set), and conflicting returns within one list.
    """
    if (not decl.is_function or decl.is_member or decl.this_unknown
            or decl.symbol.startswith("_Z") or decl.params is UNSPECIFIED):
        return fallback
    free = [d for d in definitions
            if d.is_function and not d.is_member and not d.this_unknown
            and d.params is not UNSPECIFIED]
    entities = {}
    for d in free:
        entities.setdefault(tuple(d.params), []).append(d)
    if len(entities) < 2:
        return fallback
    if len({tuple(d.params) for d in free if d.linkage == "C"}) > 1:
        return fallback
    same = entities.get(tuple(decl.params), [])
    if decl.linkage == "C":
        same = [d for d in same
                if not (d.linkage == "C++" and d.symbol not in unmangled)]
    if not same or len({d.ret for d in same}) != 1:
        return fallback
    return same[0], "definition"


def _declines_to_answer(a, b):
    """True when one spelling is `void *` and the other is any other object pointer.

    `void *` is not a claim about the pointee -- it is the absence of one. It is
    what an unpromoted C shard can say and no more: those files reconstruct the
    object as an opaque `char buf[0x50]` and have no type to name. C converts
    between `void *` and any object pointer without a cast, and both occupy one
    register identically, so a declaration spelling `void *` neither agrees nor
    disagrees with one spelling `T *` -- it declines to answer, and a gate that
    reads silence as contradiction is measuring the promotion campaign's progress
    rather than a defect.

    Two DIFFERENT named pointees (`Vector3 *` vs `dActor_c *`) still contradict,
    and so does `void *` against any non-pointer: `int` is a real claim, and one
    of the two sides is then genuinely wrong.
    """
    if a == b:
        return False
    if a == "void *":
        return b.endswith("*")
    if b == "void *":
        return a.endswith("*")
    return False


def disagreements(decls, defs, unmangled, root=REPO):
    """[(record dict)] for every declaration that contradicts its reference.

    `root` is where `tools/demangle.py` is looked up, so a test can point the whole
    comparison at a throwaway tree without reaching into this one.
    """
    by_symbol = {}
    for d in decls:
        by_symbol.setdefault(d.symbol, []).append(d)
    defs_by_symbol = {}
    for d in defs:
        defs_by_symbol.setdefault(d.symbol, []).append(d)
    # A marked overload definition is keyed by its `_Z` name, while a native call
    # site's declaration is keyed by the bare name it spells. Index the free C++
    # definitions by that bare name too, so a declaration can find its overload.
    defs_by_bare = {}
    for d in defs:
        if (d.symbol.startswith("_Z") and d.is_function and d.linkage == "C++"
                and not d.is_member):
            info = _demangled(d.symbol, root)
            bare = info.get("qualified")
            if bare and not info.get("class") and "::" not in bare:
                defs_by_bare.setdefault(bare, []).append(d)

    out = []
    for symbol in sorted(by_symbol):
        group = by_symbol[symbol]
        own = defs_by_symbol.get(symbol, [])
        default_reference = _reference(symbol, group, own)
        want_arity = demangled_arity(symbol, root)
        for d in group:
            ref, basis = _overload_reference(
                d, own or defs_by_bare.get(symbol, []), unmangled,
                _entity_reference(d, own, unmangled, default_reference))
            if d is not ref and d.is_function != ref.is_function:
                out.append(_finding(symbol, "kind", d, ref, basis,
                                    "function" if d.is_function else "data",
                                    "function" if ref.is_function else "data"))
                continue
            if d.is_function and ref.is_function and d is not ref:
                native = _native_destructor_abi(ref) or _native_constructor_abi(ref)
                want_return = native[1] if native else ref.ret
                # An opaque receiver-result pointer is an ABI view, not a claim
                # that the native C++ destructor has a source-visible result.
                opaque_result = (native and want_return.endswith(" *")
                                 and d.ret == "void *")
                if d.ret != want_return and not opaque_result:
                    out.append(_finding(symbol, "return", d, ref, basis,
                                        d.ret, want_return))
                mine, theirs = d.flat_params(), ref.flat_params()
                # An unspecified list on either side claims nothing about arity, so
                # there is nothing to contradict.
                if mine is UNSPECIFIED or theirs is UNSPECIFIED:
                    pass
                elif len(mine) != len(theirs):
                    out.append(_finding(symbol, "arity", d, ref, basis,
                                        str(len(mine)), str(len(theirs))))
                else:
                    for i, (a, b) in enumerate(zip(mine, theirs)):
                        # `<this>` is the member's implicit first parameter. Any
                        # pointer spelling of it is right; a non-pointer is not.
                        if b == "<this>" or a == "<this>":
                            other = a if b == "<this>" else b
                            if other.endswith(("*", "&")):
                                continue
                            out.append(_finding(symbol, "param", d, ref, basis,
                                                "#%d %s" % (i + 1, a),
                                                "#%d a pointer (the implicit this)"
                                                % (i + 1,)))
                            continue
                        # Promoting ONE caller to a real C++ type flips the
                        # plurality and would otherwise red every shard that
                        # has not been promoted yet -- nine files for the
                        # `dBgCh_Gnd` constructor alone, not one of them
                        # touched by the PR that flipped it.
                        if _declines_to_answer(a, b):
                            continue
                        if a != b:
                            out.append(_finding(symbol, "param", d, ref, basis,
                                                "#%d %s" % (i + 1, a),
                                                "#%d %s" % (i + 1, b)))
            elif not d.is_function and not ref.is_function and d is not ref:
                if d.ret != ref.ret:
                    out.append(_finding(symbol, "return", d, ref, basis,
                                        d.ret, ref.ret))
            # FUNCTIONS ONLY. The Itanium ABI does not mangle a variable at global
            # scope, so `extern int BowserShutter_ClsnFile[];` in a .cpp emits the
            # plain name whether or not `extern "C"` is written, and billing those
            # 1,300-odd data declarations would drown the real finding.
            if (d.is_function and symbol in unmangled and d.linkage == "C++"
                    and d.file.endswith(CPP_SUFFIXES)):
                out.append(_finding(symbol, "linkage", d, ref, basis,
                                    "bare extern in a C++ TU", 'extern "C"'))
            if (want_arity is not None and d.is_function
                    and d.flat_params() is not UNSPECIFIED):
                if len(d.flat_params()) not in (want_arity, want_arity + 1):
                    out.append(_finding(symbol, "mangled", d, ref, basis,
                                        "%d parameter(s)" % len(d.flat_params()),
                                        "%d or %d (the name states %d)"
                                        % (want_arity, want_arity + 1, want_arity)))
    return out


def _finding(symbol, kind, decl, ref, basis, got, want):
    return {
        "symbol": symbol,
        "kind": kind,
        "file": decl.file,
        "line": decl.line,
        "decl": decl.spelling(),
        "got": got,
        "want": want,
        "basis": basis,
        "ref_file": ref.file,
        "ref_line": ref.line,
        "ref": ref.spelling(),
    }


def key_of(finding):
    """What the baseline remembers: (symbol, file, "<kind>:<what differs>").

    Deliberately NOT the whole declared spelling and NOT the line. A line number
    churns on every edit above the declaration, and keying on the full spelling
    would re-report a banked return-type disagreement the moment an unrelated
    parameter in the same declaration changed. `got` already names the one thing
    that differs, so this key allows removals, allows edits elsewhere in the same
    declaration, and still catches a genuinely new disagreement in a banked file.
    """
    return (finding["symbol"], finding["file"],
            "%s:%s" % (finding["kind"], finding["got"]))


BASELINE_COMMENT = (
    "Declaration/definition disagreements present when this gate was built. "
    "tools/check_decl_agreement.py fails on any disagreement NOT listed here. Keyed "
    "symbol -> declaring file -> \"<kind>:<what differs>\". These are NOT text edits: "
    "changing a declaration can change instruction selection at every call site, so "
    "each one is matching work that needs a rebuild and byte proof (tools/match.py) "
    "before it moves. Regenerate with --update only from a clean checkout, and read "
    "the diff: a new entry is usually an extern copied from the wrong sibling.")


# -------------------------------------------------------------------- baseline

def _parse_baseline_text(text):
    data = json.loads(text)
    known = set()
    for symbol, files in (data.get("known") or {}).items():
        for file, items in files.items():
            for item in items:
                known.add((symbol, file, item))
    return known


def load_baseline(path=BASELINE):
    if not path.exists():
        return set()
    return _parse_baseline_text(path.read_text(encoding="utf-8"))


def baseline_growth(base, repo=REPO, baseline_path=BASELINE):
    """Entries added to the baseline vs `base` that are not 1-for-1 relocations
    from a file deleted or renamed in the same branch, or 1-for-1 re-keys of a
    banked entry whose symbol the branch renamed in `config/**/symbols.txt`."""
    repo_path = pathlib.Path(repo).resolve()
    bpath = pathlib.Path(baseline_path).resolve()
    try:
        rel = bpath.relative_to(repo_path).as_posix()
    except ValueError:
        rel = "config/decl-agreement-baseline.json"
    mb_lines, err = _git_lines(["merge-base", base, "HEAD"], repo_path)
    if err or not mb_lines:
        return None, err or ("git merge-base %s HEAD returned nothing" % base)
    mb = mb_lines[0]
    ls = subprocess.run(["git", "ls-tree", "-z", mb, "--", rel],
                        cwd=str(repo_path), capture_output=True)
    if ls.returncode != 0:
        return None, "git ls-tree failed: %s" % ls.stderr.decode("utf-8", errors="replace").strip()
    if ls.stdout:
        show = subprocess.run(["git", "show", "%s:%s" % (mb, rel)],
                              cwd=str(repo_path), capture_output=True, text=True)
        if show.returncode != 0:
            return None, "git show %s:%s failed: %s" % (mb, rel, show.stderr.strip())
        base_known = _parse_baseline_text(show.stdout)
    else:
        base_known = set()
    head_known = load_baseline(bpath)
    added = head_known - base_known
    if not added:
        return [], None
    rows, err = diff_rows(base, repo_path)
    if err:
        return None, err
    moved_from = {paths[0] for status, paths in rows if status[:1] in ("D", "R")}
    removed = base_known - head_known
    relocated = collections.Counter(
        (sym, item) for sym, f, item in removed if f in moved_from)
    # A config/**/symbols.txt rename re-keys a banked entry under the new name.
    # It is the disagreement the base already banked, so it is a relocation, not
    # growth -- provided the old name's entry is gone, one for one, from the same
    # declaring file (or from a file this branch moved).
    renamed = renamed_config_symbols(mb, repo_path)
    re_keyed = collections.Counter(removed)
    growth = []
    for entry in sorted(added):
        sym, f, item = entry
        old = renamed.get(sym)
        if relocated[(sym, item)] > 0:
            relocated[(sym, item)] -= 1
        elif old is not None and re_keyed[(old, f, item)] > 0:
            re_keyed[(old, f, item)] -= 1
        elif old is not None and relocated[(old, item)] > 0:
            relocated[(old, item)] -= 1
        else:
            growth.append(entry)
    return growth, None


def write_baseline(findings, path=BASELINE):
    """Write the ratchet. JSON, but with the innermost list kept on one line.

    `json.dumps(..., indent=1)` puts every string of a 27,000-entry ratchet on its
    own line and produces a six-megabyte file that no reviewer can read a diff of.
    One line per (symbol, declaring file) is both smaller and the granularity a
    reviewer actually wants.
    """
    path.parent.mkdir(parents=True, exist_ok=True)
    grouped = {}
    total = 0
    for f in findings:
        symbol, file, item = key_of(f)
        bucket = grouped.setdefault(symbol, {}).setdefault(file, set())
        if item not in bucket:
            bucket.add(item)
            total += 1
    lines = [
        "{",
        ' "_comment": %s,' % json.dumps(BASELINE_COMMENT),
        ' "known": {',
    ]
    symbols = sorted(grouped)
    for si, symbol in enumerate(symbols):
        lines.append("  %s: {" % json.dumps(symbol))
        files = sorted(grouped[symbol])
        for fi, file in enumerate(files):
            items = json.dumps(sorted(grouped[symbol][file]),
                               separators=(", ", ": "))
            lines.append("   %s: %s%s" % (json.dumps(file), items,
                                          "" if fi == len(files) - 1 else ","))
        lines.append("  }%s" % ("" if si == len(symbols) - 1 else ","))
    lines.append(" }")
    lines.append("}")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    return total


# --------------------------------------------------------------------- changed

def _git_lines(args, repo=REPO):
    proc = subprocess.run(["git", *args], cwd=str(repo), capture_output=True,
                          text=True)
    if proc.returncode != 0:
        return None, "git %s failed: %s" % (" ".join(args), proc.stderr.strip())
    return [ln.strip() for ln in proc.stdout.splitlines() if ln.strip()], None


def _git_status_rows(args, repo=REPO):
    """[(status, [path, ...])] for a `git diff --name-status` invocation."""
    proc = subprocess.run(["git", *args], cwd=str(repo), capture_output=True,
                          text=True)
    if proc.returncode != 0:
        return None, "git %s failed: %s" % (" ".join(args), proc.stderr.strip())
    rows = []
    for line in proc.stdout.splitlines():
        fields = [f.strip() for f in line.split("\t") if f.strip()]
        if len(fields) < 2:
            continue
        rows.append((fields[0], fields[1:]))
    return rows, None


def _paths_of(rows):
    """Every path in a diff that can hold a declaration or a definition now or before.

    BOTH SIDES of a rename (`R`) and of a copy (`C`). Git reports a rename as ONE row
    whose status is neither `A` nor `M`, so a `--diff-filter=AM` list drops the file
    outright: a definition that moved and changed signature in the same commit was
    invisible to `--changed` while the full scan rejected it. The old side matters as
    much as the new one, because the symbols it used to define are the ones whose
    declarations elsewhere have just been orphaned or retyped.

    A deleted TYPE or CONFIGURATION input (`D`) is folded in too, and read out of the
    base commit. Deleting `include/types.h` retypes every declaration that spelled one
    of its typedefs, in files the diff never touched -- the full scan rejects them and
    `--changed` used to exit 0 without scanning at all, because a `D` row left it with
    no source path to work from. `check_references.py` does NOT cover this: its
    question is whether a NAME still resolves, and every name here still does. What
    changed is what the surviving declarations MEAN.

    A deleted SOURCE is still not folded in. A declaration whose definition vanished
    is a name that no longer resolves, which is `check_references.py`'s question and
    not this one's.
    """
    out = set()
    for status, paths in rows:
        code = status[:1]
        if code in ("A", "M", "T"):
            out.add(paths[0])
        elif code in ("R", "C"):
            out.update(paths[:2])
        elif code == "D" and _is_type_or_config_input(paths[0]):
            out.add(paths[0])
    return out


def _is_type_or_config_input(path):
    """Is this path read for what it DEFINES rather than for what it declares?

    A header carries the typedefs, macros and tags that every declaration elsewhere
    resolves through, and `config/**/symbols.txt` is where the linkage check reads
    whether a name is mangled. Both stay in scope when they are deleted, because the
    identities they used to supply are exactly what the base blob still has.
    """
    if path.endswith(HEADER_SUFFIXES):
        return True
    return (path.startswith("config/")
            and pathlib.PurePosixPath(path).name == "symbols.txt")


def diff_rows(base, repo=REPO, head="HEAD"):
    """Every `--name-status` row from base to head, plus the working tree's when head
    is HEAD. Unfiltered: `_paths_of` decides which rows the gate reads."""
    rows, err = _git_status_rows(["diff", "--name-status", "-M", "-C",
                                  "%s...%s" % (base, head)], repo)
    if err:
        return None, err
    if head == "HEAD":
        more, err = _git_status_rows(["diff", "--name-status", "-M", "-C", "HEAD"],
                                     repo)
        if err:
            return None, err
        rows = rows + more
    return rows, None


def changed_paths(base, repo=REPO, head="HEAD"):
    """Every path this branch added, modified, renamed or copied; untracked included.

    Three sources, unioned, for the reason `check_header_offsets.changed_paths` gives:
    a header edited and not yet committed is in none of the commits, and a
    pre-commit run that reports a pass over a file it never opened is worse than no
    gate at all.
    """
    rows, err = diff_rows(base, repo, head)
    if err:
        return None, err
    paths = _paths_of(rows)
    if head == "HEAD":
        untracked, err = _git_lines(["ls-files", "--others", "--exclude-standard"],
                                    repo)
        if err:
            return None, err
        paths |= set(untracked)
    return sorted(paths), None


def changed_scope(base, root=REPO, head="HEAD"):
    """(touched, defined_symbols, total_changed, error).

    `touched` is the changed src/ and include/ sources. `defined_symbols` is every
    symbol those files DEFINE, and it is the half that matters: retyping or renaming
    a definition invalidates declarations in files the diff never touched, so a gate
    that looked only at the diff would call that clean. The caller widens the report
    to every file declaring one of these, using declarations it has already parsed.

    The OLD side of a rename is in `touched` and is not on disk any more, so it is
    read out of the base commit. What it used to define is exactly what the rest of
    the tree may still be declaring.
    """
    total, err = changed_paths(base, root, head)
    if total is None:
        return None, None, None, err
    touched = sorted(p for p in total if p.endswith(SCAN_SUFFIXES)
                     and p.startswith(("src/", "include/")))
    if not touched:
        return [], set(), total, None
    aliases = scalar_typedefs(root)
    defined = set()
    for rel in touched:
        text = file_text(rel, base, root)
        if text is None:
            continue
        _d, defs, _u = parse_file(rel, text, aliases)
        defined.update(d.symbol for d in defs)
    defined.update(_inline_changed_symbols(touched, base, root))
    return touched, defined, total, None


def file_text(rel, base, root=REPO):
    """A changed file's text: the working tree's, or the base commit's if it is gone.

    `None` when neither has it -- a path that was deleted outright, or a base ref that
    never carried it.
    """
    path = root / rel
    if path.exists():
        return path.read_text(encoding="utf-8", errors="replace")
    return blob_text(rel, base, root)


def blob_text(rel, ref, root=REPO):
    """One path's content at a git ref, or None when the ref does not carry it."""
    proc = subprocess.run(["git", "show", "%s:%s" % (ref, rel)], cwd=str(root),
                          capture_output=True, text=True)
    return proc.stdout if proc.returncode == 0 else None


def symbol_rows(text):
    """{name: the whole row} for a `config/**/symbols.txt` blob."""
    rows = {}
    for line in (text or "").splitlines():
        m = SYMBOLS_ROW.match(line)
        if m:
            rows[m.group(1)] = " ".join(line.split())
    return rows


def changed_type_names(base, touched, root=REPO):
    """Type names the changed sources define now, or defined at the base.

    Both sides, so a typedef that was DELETED or renamed seeds the scope as much as one
    that was added. The caller expands these through the typedef chain and folds in
    every file whose declarations resolve through one of them: changing a shared type
    is exactly the edit that invalidates a consumer the diff never touched, and
    `--changed` used to filter those findings away.
    """
    names = set()
    for rel in touched:
        path = root / rel
        if path.exists():
            names |= type_definitions(
                path.read_text(encoding="utf-8", errors="replace"))
        was = blob_text(rel, base, root)
        if was is not None:
            names |= type_definitions(was)
    return names


def changed_config_symbols(base, total, root=REPO):
    """(symbols, paths) named by `config/**/symbols.txt` rows this branch changed.

    `config/**/symbols.txt` is an INPUT to this gate, not an output: the linkage check
    asks whether the link resolves a symbol by its plain spelling, and that file is
    where the answer lives. Adding, removing or editing a row can therefore create a
    disagreement in a C++ translation unit the diff never touched -- and the changed
    scan used to exit 0 the moment no src/ or include/ path had changed, config or no
    config. Both sides of each row are compared, so an edited row counts as much as a
    new one.
    """
    paths = sorted(p for p in total
                   if p.startswith("config/")
                   and pathlib.PurePosixPath(p).name == "symbols.txt")
    names = set()
    for rel in paths:
        path = root / rel
        now = symbol_rows(path.read_text(encoding="utf-8", errors="replace")
                          if path.exists() else "")
        was = symbol_rows(blob_text(rel, base, root))
        for name in set(now) | set(was):
            if now.get(name) != was.get(name):
                names.add(name)
    return names, paths


# ------------------------------------------------------------------- reporting

def inventory(decls, defs, findings):
    symbols = {d.symbol for d in decls}
    counts = {}
    for f in findings:
        counts[f["symbol"]] = counts.get(f["symbol"], 0) + 1
    top = sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))
    kinds = {}
    for f in findings:
        kinds[f["kind"]] = kinds.get(f["kind"], 0) + 1
    return {
        "symbols": len(symbols),
        "declarations": len(decls),
        "definitions": len({d.symbol for d in defs}),
        "disagreeing_symbols": len(counts),
        "disagreements": len(findings),
        "by_kind": kinds,
        "top": top,
    }


def print_finding(f, indent="  "):
    print("%s%s: %s" % (indent, f["symbol"], f["kind"]))
    print("%s  %s:%d  declares  %s" % (indent, f["file"], f["line"], f["decl"]))
    print("%s  %s:%d  %s is  %s" % (indent, f["ref_file"], f["ref_line"],
                                    f["basis"], f["ref"]))
    print("%s  got %s, expected %s" % (indent, f["got"], f["want"]))


# ------------------------------------------------------------------------- cli

# ------------------------------------------------------- header redeclarations

# A local declaration can carry this marker, on its own line or the line above, to
# say why it cannot use the header's spelling (the Fix12 wall, a header that clashes
# with a shadow type, ...). It ends the finding; the reason is for the reviewer.
LOCAL_EXTERN_MARK = re.compile(r"local extern:\s*\S")
HUNK = re.compile(r"^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@")


def added_lines(base, rels, root=REPO):
    """{rel: set of line numbers} each file ADDS against `base`, renames followed."""
    out = {}
    for rel in rels:
        proc = subprocess.run(["git", "diff", "-U0", "-M", "--no-color", base, "--",
                               rel], cwd=str(root), capture_output=True, text=True)
        lines = set()
        for row in proc.stdout.splitlines():
            m = HUNK.match(row)
            if m:
                start, count = int(m.group(1)), int(m.group(2) or 1)
                lines.update(range(start, start + count))
        if not lines and blob_text(rel, base, root) is None:
            # Untracked: `git diff` says nothing about a file git has never seen,
            # and every line of it is new.
            text = (pathlib.Path(root) / rel).read_text(encoding="utf-8",
                                                       errors="replace")
            lines = set(range(1, len(text.splitlines()) + 1))
        out[rel] = lines
    return out


def _generated_catch_all(rel):
    """The decl_*.h headers: AUTO-GENERATED extern catch-alls, not a class's interface.

    A local copy of one of their declarations is not drift from a header, it is the
    tree's convention: notes/tu-promotion-conventions.md section 2 puts `_ZTV<C>` in
    the promoted TU source even though decl_common.h declares it, and warns that
    including decl_common.h costs a TU its typing freedom."""
    return pathlib.PurePosixPath(rel).name.startswith("decl_")


def header_declarations(decls, root=REPO):
    """({symbol: headers declaring it at file scope}, {(class, method, nargs): headers}).

    The second map is read out of class bodies, which `collect()` does not record:
    `static System *FromUniqueID(u32);` inside Particle__System.h is how a header
    declares `_ZN8Particle6System12FromUniqueIDEj`. Arity is part of the key so an
    overload with a different argument count does not answer for this one."""
    flat = {}
    for d in decls:
        if d.file.startswith("include/") and not _generated_catch_all(d.file):
            flat.setdefault(d.symbol, set()).add(d.file)
    members = {}
    for rel in scan_targets(root):
        if not rel.startswith("include/") or not rel.endswith(HEADER_SUFFIXES):
            continue
        if _generated_catch_all(rel):
            continue
        code, _marks = scrub((pathlib.Path(root) / rel).read_text(
            encoding="utf-8", errors="replace"))
        for cls, stmt in class_body_statements(code):
            body = " ".join(stmt.split())
            while True:
                shorter = ACCESS_LABEL.sub("", body)
                if shorter == body:
                    break
                body = shorter
            if not body or re.match(r"^(typedef|using|template|friend)\b", body):
                continue
            rest, _extern, _static, _override = _strip_specifiers(body)
            parsed = parse_declarator(rest, {}, True) if rest else None
            if parsed is None:
                continue
            name, _ret, params, is_fn, member, _owner = parsed
            if not is_fn or member or params is UNSPECIFIED:
                continue
            members.setdefault((cls, name, len(params)), set()).add(rel)
    return flat, members


def c_includable_headers(root=REPO):
    """Headers some C (not //cpp) source in src/ already includes: proven C-safe."""
    ok = set()
    for rel in scan_targets(root):
        if not rel.startswith("src/"):
            continue
        text = (pathlib.Path(root) / rel).read_text(encoding="utf-8", errors="replace")
        if text.startswith("//cpp"):
            continue
        for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', text, re.M):
            ok.add("include/" + m.group(1))
    return ok


def _local_count(symbol, decls):
    return sum(1 for d in decls if d.symbol == symbol and d.file.startswith("src/"))


def renamed_config_symbols(base, root=REPO):
    """{new name: old name} for `config/**/symbols.txt` rows this branch renamed.

    A rename keeps the row's address and changes its name. Matched by address
    within one symbols.txt, so a moved or re-sized row still pairs up."""
    proc = subprocess.run(["git", "diff", "--name-only", base, "--", "config"],
                          cwd=str(root), capture_output=True, text=True)
    out = {}
    for rel in proc.stdout.splitlines():
        if pathlib.PurePosixPath(rel).name != "symbols.txt":
            continue
        path = pathlib.Path(root) / rel
        if not path.exists():
            continue
        now = _rows_by_addr(path.read_text(encoding="utf-8", errors="replace"))
        was = _rows_by_addr(blob_text(rel, base, root))
        for addr, name in now.items():
            old = was.get(addr)
            if old is not None and old != name:
                out[name] = old
    return out


def _rows_by_addr(text):
    rows = {}
    for line in (text or "").splitlines():
        m = SYMBOLS_ROW.match(line)
        a = re.search(r"\baddr:(0x[0-9a-fA-F]+)", line)
        if m and a:
            rows[a.group(1).lower()] = m.group(1)
    return rows


def _base_local_count(symbol, base, root=REPO):
    proc = subprocess.run(["git", "grep", "-l", "-F", symbol, base, "--", "src"],
                          cwd=str(root), capture_output=True, text=True)
    aliases = scalar_typedefs(root)
    n = 0
    for row in proc.stdout.splitlines():
        rel = row.split(":", 1)[1] if ":" in row else row
        text = blob_text(rel, base, root)
        if text is None:
            continue
        d, _f, _u = parse_file(rel, text, aliases)
        n += sum(1 for r in d if r.symbol == symbol)
    return n


def _demangled(symbol, root=REPO):
    try:
        sys.path.insert(0, str(pathlib.Path(root) / "tools"))
        import demangle as _demangle
        return _demangle.demangle(symbol) or {}
    except Exception:
        return {}


def _demangled_member(symbol, root=REPO):
    """(class, method, nargs) the Itanium name states, or None."""
    info = _demangled(symbol, root)
    key = (info.get("class"), info.get("method"), info.get("nargs"))
    return key if all(k is not None for k in key) else None


def _takes_fix12_by_value(symbol, root=REPO):
    """The Fix12 wall (notes/mwccarm-codegen.md 6az): passing Fix12<int> by value
    costs the CALLER bytes, so a call site cannot use the header's spelling and
    keeps a local declaration with a scalar parameter. Not drift; exempt."""
    return symbol.startswith("_Z") and "Fix12<int>" in (
        _demangled(symbol, root).get("args") or [])


def new_header_redeclarations(base, touched, decls, root=REPO):
    """Local declarations this branch ADDS for symbols a header already declares.

    The tree carries thousands of these already (a file writes its own `extern`
    instead of including the header), and they drift: #3091 found local externs of
    Particle::System::FromUniqueID in several spellings while Particle__System.h
    declared it correctly all along. This is a ratchet: a finding needs a declaration
    on a line the branch adds AND a rise in that symbol's count of src/
    redeclarations, so a promotion that only MOVES externs is clean. A symbol the
    branch renames in `config/**/symbols.txt` is counted at the base under its old
    name too, so a rename that rewrites every existing local copy is clean."""
    root = pathlib.Path(root)
    srcs = [r for r in touched if r.startswith("src/") and (root / r).exists()]
    if not srcs:
        return []
    added = added_lines(base, srcs, root)
    flat, members = header_declarations(decls, root)
    c_ok = None
    texts = {}
    candidates = []
    for d in decls:
        if d.file not in added or d.line not in added[d.file]:
            continue
        if d.file not in texts:
            texts[d.file] = (root / d.file).read_text(
                encoding="utf-8", errors="replace").splitlines()
        text_lines = texts[d.file]
        cxx = bool(text_lines) and text_lines[0].startswith("//cpp")
        around = " ".join(text_lines[max(d.line - 2, 0):d.line])
        if LOCAL_EXTERN_MARK.search(around) or _takes_fix12_by_value(d.symbol, root):
            continue
        headers = set(flat.get(d.symbol, ()))
        if not cxx and headers:
            if c_ok is None:
                c_ok = c_includable_headers(root)
            headers &= c_ok
        if cxx and d.symbol.startswith("_Z"):
            key = _demangled_member(d.symbol, root)
            if key is not None:
                headers |= members.get(key, set())
        if headers:
            candidates.append((d, sorted(headers)))
    out = []
    counts = {}
    renamed = renamed_config_symbols(base, root) if candidates else {}
    for d, headers in candidates:
        if d.symbol not in counts:
            was = _base_local_count(d.symbol, base, root)
            if d.symbol in renamed:
                was += _base_local_count(renamed[d.symbol], base, root)
            counts[d.symbol] = (was, _local_count(d.symbol, decls))
        was, now = counts[d.symbol]
        if now > was:
            out.append({"symbol": d.symbol, "file": d.file, "line": d.line,
                        "headers": headers, "was": was, "now": now})
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true",
                    help="fail on disagreements not in the baseline (the default)")
    ap.add_argument("--list", action="store_true",
                    help="print every disagreement, baselined or not")
    ap.add_argument("--inventory", action="store_true",
                    help="print the headline counts and the top ten offenders")
    ap.add_argument("--symbol", metavar="NAME",
                    help="print every declaration and definition of one symbol")
    ap.add_argument("--update", action="store_true",
                    help="re-bank config/decl-agreement-baseline.json")
    ap.add_argument("--changed", metavar="BASE", nargs="?", const="origin/main",
                    help="scan only what this branch can have broken (default base "
                         "origin/main)")
    args = ap.parse_args(argv)

    touched = defined = scope = None
    config_symbols = type_seeds = set()
    if args.changed:
        if args.update:
            print("check_decl_agreement: --update re-banks the WHOLE tree; it cannot "
                  "be combined with --changed.", file=sys.stderr)
            return 2
        touched, defined, total, err = changed_scope(args.changed, REPO)
        if err:
            print("check_decl_agreement: %s" % err, file=sys.stderr)
            return 1
        if not total:
            # An empty work list is not always an empty diff. `_paths_of` keeps a
            # deleted file only when it is a header or a symbols.txt, so a branch
            # that only deletes other files (#3294 deleted a single workflow)
            # reaches here with a base that resolved fine. It leaves no declaration
            # or definition behind that could disagree; a deleted definition is
            # check_references.py's question. Only a diff with no rows at all is the
            # unresolved base this check exists to catch.
            rows, _err = diff_rows(args.changed, REPO)
            if rows and all(status.startswith("D") for status, _paths in rows):
                print("check_decl_agreement: %d file(s) changed vs %s, every one a "
                      "deletion this gate does not read -- nothing for this gate to "
                      "check." % (len(rows), args.changed))
                return 0
            print("check_decl_agreement: the diff against %s is EMPTY -- no file "
                  "added or modified anywhere in the tree." % args.changed,
                  file=sys.stderr)
            print("check_decl_agreement: that is a base ref that resolved to nothing, "
                  "not a change that touches no source. Check that %s exists and is "
                  "fetched (a shallow clone has no merge base)." % args.changed,
                  file=sys.stderr)
            return 1
        growth, gerr = baseline_growth(args.changed, REPO, BASELINE)
        if gerr:
            print("check_decl_agreement: %s" % gerr, file=sys.stderr)
            return 1
        if growth:
            print("FAIL: %d new entry(ies) added to %s (ratchet cannot grow):\n"
                  % (len(growth), BASELINE.relative_to(REPO).as_posix()))
            for sym, f, item in growth[:20]:
                print("  %s  %s  %s" % (sym, f, item))
            if len(growth) > 20:
                print("  ... and %d more" % (len(growth) - 20))
            print("\nconfig/decl-agreement-baseline.json is a ratchet: a branch may shrink it")
            print("or relocate an existing entry when a file is renamed/folded, but must not")
            print("add new banked disagreements. Fix the declaration or definition instead.")
            return 1
        config_symbols, config_files = changed_config_symbols(args.changed, total,
                                                              REPO)
        type_seeds = changed_type_names(args.changed, touched, REPO)
        if not touched and not config_symbols:
            # NOT "no source changed, therefore nothing can be wrong". The gate reads
            # `config/**/symbols.txt` too, so the early exit has to say that neither
            # kind of input moved.
            print("check_decl_agreement: %d file(s) added or modified vs %s, 0 of them "
                  "a src/ or include/ source and no changed row in %d config "
                  "symbols.txt file(s) -- nothing for this gate to check."
                  % (len(total), args.changed, len(config_files)))
            return 0

    files, decls, defs, unparsed = collect(REPO)

    if (len(files) < MIN_FILES or len(decls) < MIN_DECLS
            or len({d.symbol for d in decls}) < MIN_SYMBOLS):
        print("check_decl_agreement: SCAN TOO SMALL -- %d file(s), %d declaration(s), "
              "%d distinct symbol(s); expected at least %d, %d and %d."
              % (len(files), len(decls), len({d.symbol for d in decls}),
                 MIN_FILES, MIN_DECLS, MIN_SYMBOLS))
        print("  The parser is broken, or the tool is being run outside the repo.")
        print("  Refusing to report a pass on a scan this size.")
        return 2

    unmangled = unmangled_symbols(REPO)
    findings = disagreements(decls, defs, unmangled, REPO)

    if args.symbol:
        name = args.symbol
        for d in defs:
            if d.symbol == name:
                print("DEFINITION  %s:%d  %s  [%s linkage]"
                      % (d.file, d.line, d.spelling(), d.linkage))
        rows = {}
        for d in decls:
            if d.symbol == name:
                rows.setdefault((d.spelling(), d.linkage), []).append(d)
        for (spelling, linkage), group in sorted(rows.items(),
                                                 key=lambda kv: -len(kv[1])):
            print("%4d x  %s  [%s linkage]" % (len(group), spelling, linkage))
            for d in sorted(group, key=lambda r: (r.file, r.line))[:8]:
                print("          %s:%d" % (d.file, d.line))
            if len(group) > 8:
                print("          ... and %d more" % (len(group) - 8))
        mine = [f for f in findings if f["symbol"] == name]
        print("%d disagreement(s) for %s" % (len(mine), name))
        for f in mine:
            print_finding(f)
        return 0

    inv = inventory(decls, defs, findings)
    print("check_decl_agreement: %d file(s), %d extern declaration(s) of %d distinct "
          "symbol(s), %d of which the tree also defines; %d unparsed declarator(s)"
          % (len(files), inv["declarations"], inv["symbols"], inv["definitions"],
             unparsed))
    print("  %d disagreement(s) across %d symbol(s)   %s"
          % (inv["disagreements"], inv["disagreeing_symbols"],
             "  ".join("%s=%d" % kv for kv in sorted(inv["by_kind"].items()))))

    if args.inventory:
        print("\n  top offenders by disagreement count:")
        for symbol, count in inv["top"][:10]:
            print("    %5d  %s" % (count, symbol))

    if args.update:
        n = write_baseline(findings, BASELINE)
        print("  wrote %s (%d banked disagreement(s))"
              % (BASELINE.relative_to(REPO).as_posix(), n))
        return 0

    if touched is not None:
        scope = set(touched)
        widened = set(defined) | set(config_symbols)
        through = set()
        if type_seeds:
            through, through_syms = type_scope(type_seeds, decls, defs, REPO, files)
            widened |= through_syms
        scope |= through
        if widened:
            scope.update(d.file for d in decls if d.symbol in widened)
        findings = [f for f in findings if f["file"] in scope]
        print("  --changed %s: %d source file(s) changed defining %d symbol(s), "
              "%d symbol(s) named by a changed config row, %d file(s) reached through "
              "%d changed type name(s); %d file(s) in scope once every declaration of "
              "those is folded in; %d disagreement(s) among them"
              % (args.changed, len(touched), len(defined), len(config_symbols),
                 len(through), len(type_seeds), len(scope), len(findings)))

    if args.list:
        for f in sorted(findings, key=lambda x: (x["symbol"], x["file"], x["line"])):
            print_finding(f)

    redeclared = []
    if touched is not None:
        redeclared = new_header_redeclarations(args.changed, touched, decls, REPO)
        if redeclared:
            print("\nFAIL: %d new local declaration(s) of a symbol a header already "
                  "declares:\n" % len(redeclared))
            for r in redeclared:
                print("  %s:%d  %s" % (r["file"], r["line"], r["symbol"]))
                print("      declared in %s; src/ redeclarations %d -> %d"
                      % (", ".join(r["headers"]), r["was"], r["now"]))
            print("\nInclude the header and use its spelling instead of a local copy:")
            print("local copies drift from the header and from each other. REBUILD after")
            print("the edit. If the header's spelling cannot be used (the Fix12 wall, a")
            print("header that clashes with a shadow type), keep the local declaration")
            print("and put `local extern: <reason>` in a comment on it or the line above.")
        else:
            print("  no new local redeclarations of header-declared symbols")

    known = load_baseline(BASELINE)
    new = [f for f in findings if key_of(f) not in known]
    if touched is None:
        healed = known - {key_of(f) for f in findings}
        if healed:
            print("  %d banked disagreement(s) are gone -- run --update to shrink the "
                  "baseline (not a failure)" % len(healed))

    if not new:
        print("  no new declaration disagreements")
        return 1 if redeclared else 0

    print("\nFAIL: %d declaration(s) contradict the symbol's definition:\n" % len(new))
    for f in sorted(new, key=lambda x: (x["symbol"], x["file"], x["line"])):
        print_finding(f)
    print("\nEach of these is two RECONSTRUCTED spellings of one interface that")
    print("contradict each other. EITHER SIDE CAN BE THE WRONG ONE -- settle it against")
    print("the definition's own codegen, the call sites, the ROM's RTTI and the argument")
    print("list of any mangled name, not by assuming the definition wins.")
    print("The byte gates DO compile declarations; what none of them does is compare one")
    print("translation unit's declaration with another's definition, because the link")
    print("resolves by NAME. REBUILD after the edit: changing a declaration can change")
    print("instruction selection at the call site.")
    print("Fix the declaration or definition so they agree; do not add new entries to")
    print("config/decl-agreement-baseline.json (the ratchet only shrinks, or updates when")
    print("the checker itself changes).")
    return 1


if __name__ == "__main__":
    sys.exit(main())
