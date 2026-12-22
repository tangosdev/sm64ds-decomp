"""Tests for tools/check_decl_agreement.py.

The gate exists to catch a declaration that contradicts the definition it names, so the
tests that matter are POSITIVE CONTROLS: given a file that declares `int f(...)` against
a `void f(...)` definition, does the tool actually say so? A gate that quietly finds
nothing is worse than no gate, and this tree has shipped one of those before
(`check_header_offsets` reported a pass after a reformat took its match count to zero),
which is what `test_scan_too_small_is_not_a_pass` defends against.

The five fixtures the gate was commissioned for, one test each:

  * an int/void return mismatch          -- the `__cxa_vec_ctor` shape from the tree
  * an arity mismatch
  * a typedef alias that is NOT a mismatch (`u32` and `unsigned int` are one type)
  * a bare `extern` in a C++ TU of a symbol `symbols.txt` records unmangled
  * a rename where the definition moved, leaving declarations naming a symbol that is
    no longer defined anywhere

The false-pass paths reported on PR #2471 get one class each at the bottom of this file.
They are `--changed` cases, so they run on a git repo past the tool's scan floors (2,100
sources, 6,300-odd declarations) rather than a two-file toy, which the tool refuses to
report a pass on at all -- and each one is written so it FAILS on the code as it was
before its fix. The first review reported four:

  * a shared typedef changed, invalidating a consumer the diff never touched
  * a `config/**/symbols.txt` row changed with no source path in the diff
  * a rename whose definition changed signature in the same commit
  * an `extern int target(void)` against an actual `int target = 0` definition

and the re-review four more:

  * `int prefix = 0, target = 0;` -- everything after the first `=` was thrown away
  * `int target;` -- an uninitialised external object was dropped from both lists
  * `const int t = 0;` in C++ and `namespace P { int t = 0; }` wrongly claiming the
    GLOBAL name `t`, which fabricates a finding rather than hiding one
  * a deleted `include/types.h`, which `_paths_of` discarded with every other `D` row

Seventeen assertions across those last four classes FAIL on the parser as it was. The
controls sitting beside them -- an `extern` object, a default argument, a pointer to
const, `extern "C"` inside a namespace, an `@symbol`-marked namespace definition, a
deleted SOURCE staying out of scope -- pass in BOTH states, which is what says the fixes
narrowed the right thing instead of switching a side off.

`BigTreeHarnessTests.test_a_wrong_return_type_fails_both_modes` is the overall control:
it fails both modes before every one of these fixes and after them, so a green run is
not a harness that stopped looking.

Self-running: `python tools/test_check_decl_agreement.py`, or via unittest/pytest.
Needs no ROM and no compiler.
"""
import io
import json
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import check_decl_agreement as CDA  # noqa: E402

REPO = pathlib.Path(__file__).resolve().parent.parent

TYPES_H = """\
typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
typedef signed char    s8;
typedef signed short   s16;
typedef signed int     s32;
typedef s32 Fix12i;
typedef struct Vector3 { Fix12i x, y, z; } Vector3;
"""


class Tree:
    """A throwaway repo-shaped tree to point the collector at."""

    def __init__(self, tmp, types_h=TYPES_H):
        self.root = pathlib.Path(tmp)
        (self.root / "src").mkdir(parents=True, exist_ok=True)
        (self.root / "include").mkdir(parents=True, exist_ok=True)
        (self.root / "config" / "arm9").mkdir(parents=True, exist_ok=True)
        self.write("include/types.h", types_h)
        self.symbols([])

    def write(self, rel, text):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8", newline="\n")
        return p

    def symbols(self, names, module="arm9"):
        rows = "".join("%s kind:function(arm,size=0x4) addr:0x0200%04x\n"
                       % (n, i) for i, n in enumerate(names))
        self.write("config/%s/symbols.txt" % module, rows)

    def run(self):
        """(findings, decls, defs) for this tree."""
        files, decls, defs, _unparsed = CDA.collect(self.root)
        unmangled = CDA.unmangled_symbols(self.root)
        return (CDA.disagreements(decls, defs, unmangled, self.root), decls, defs,
                files)


def build(fn, **kw):
    with tempfile.TemporaryDirectory() as tmp:
        t = Tree(tmp, **kw)
        fn(t)
        return t.run()


def kinds(findings, symbol=None):
    return sorted((f["kind"], f["file"], f["got"], f["want"])
                  for f in findings
                  if symbol is None or f["symbol"] == symbol)


# ------------------------------------------------------- the five commissioned cases

class ReturnMismatchTests(unittest.TestCase):
    """Fixture 1: a caller declares `int` where the definition returns `void`."""

    def _tree(self, t):
        t.write("src/__cxa_vec_ctor.cpp",
                '//cpp\n'
                'extern "C" void __cxa_vec_ctor(void *base, unsigned int n,\n'
                '                               unsigned int size)\n'
                "{\n"
                "    (void)base; (void)n; (void)size;\n"
                "}\n")
        t.write("src/d_a_hanachan.c",
                "extern int __cxa_vec_ctor(void *p, unsigned int a, unsigned int b);\n"
                "void hana(void) { __cxa_vec_ctor(0, 1, 2); }\n")

    def test_the_wrong_return_type_is_reported(self):
        findings, _d, _f, _files = build(self._tree)
        self.assertEqual(
            kinds(findings, "__cxa_vec_ctor"),
            [("return", "src/d_a_hanachan.c", "int", "void")])

    def test_the_finding_names_both_sides_with_a_line(self):
        findings, _d, _f, _files = build(self._tree)
        f = findings[0]
        self.assertEqual(f["file"], "src/d_a_hanachan.c")
        self.assertEqual(f["line"], 1)
        self.assertEqual(f["ref_file"], "src/__cxa_vec_ctor.cpp")
        self.assertEqual(f["ref_line"], 2)
        self.assertEqual(f["basis"], "definition")

    def test_a_void_pointer_return_is_also_reported(self):
        def tree(t):
            self._tree(t)
            t.write("src/d_a_luigi.cpp",
                    "extern void* __cxa_vec_ctor(void* a, unsigned int b,\n"
                    "                            unsigned int c);\n")
        findings, _d, _f, _files = build(tree)
        self.assertIn(("return", "src/d_a_luigi.cpp", "void *", "void"),
                      kinds(findings, "__cxa_vec_ctor"))

    def test_an_agreeing_declaration_is_silent(self):
        def tree(t):
            self._tree(t)
            t.write("src/d_a_good.c",
                    "extern void __cxa_vec_ctor(void *p, unsigned int a,\n"
                    "                           unsigned int b);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual([f for f in findings if f["file"] == "src/d_a_good.c"], [])


class ArityMismatchTests(unittest.TestCase):
    """Fixture 2: a declaration with the wrong number of parameters."""

    def test_too_few_parameters_is_reported(self):
        def tree(t):
            t.write("src/Spawn.cpp",
                    "void Spawn(int a, int b, int c)\n{\n    (void)a;\n}\n")
            t.write("src/caller.cpp", "extern void Spawn(int a, int b);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Spawn"),
                         [("arity", "src/caller.cpp", "2", "3")])

    def test_too_many_parameters_is_reported(self):
        def tree(t):
            t.write("src/Spawn.cpp", "void Spawn(int a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.cpp", "extern void Spawn(int a, int b);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Spawn"),
                         [("arity", "src/caller.cpp", "2", "1")])

    def test_arity_is_reported_once_not_once_per_parameter(self):
        def tree(t):
            t.write("src/Spawn.cpp",
                    "void Spawn(int a, int b, int c, int d)\n{\n    (void)a;\n}\n")
            t.write("src/caller.cpp", "extern void Spawn(void);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(len(kinds(findings, "Spawn")), 1)

    def test_an_empty_parameter_list_in_c_claims_nothing(self):
        """`void f()` in C is an UNSPECIFIED list, not a claim of zero parameters."""
        def tree(t):
            t.write("src/Spawn.c", "void Spawn(int a, int b)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c", "extern void Spawn();\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Spawn"), [])

    def test_an_empty_parameter_list_in_cpp_does_claim_zero(self):
        def tree(t):
            t.write("src/Spawn.c", "void Spawn(int a, int b)\n{\n    (void)a;\n}\n")
            t.write("src/caller.cpp", "extern void Spawn();\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Spawn"),
                         [("arity", "src/caller.cpp", "0", "2")])


class OpaquePointerTests(unittest.TestCase):
    """`void *` declines to answer; it does not contradict another pointer.

    Half this tree is still unpromoted C shards that reconstruct an object as an
    opaque `char buf[0x50]` and have no type to name, so they spell every object
    pointer `void *`. Promoting ONE caller to the real C++ type flips the
    plurality, and without this the gate reds every shard left behind -- nine
    files for `dBgCh_Gnd`'s constructor alone, not one of them touched by the PR
    that flipped it. The gate would be measuring the promotion campaign's
    progress rather than a defect.
    """

    def test_void_star_against_a_named_pointer_is_silent(self):
        def tree(t):
            t.write("src/Init.cpp",
                    "void Init(dBgCh_Gnd *self)\n{\n    (void)self;\n}\n")
            t.write("src/shard.c", "extern void Init(void *self);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Init"), [])

    def test_it_is_silent_in_both_directions(self):
        def tree(t):
            t.write("src/Init.cpp", "void Init(void *self)\n{\n    (void)self;\n}\n")
            t.write("src/shard.c", "extern void Init(dBgCh_Gnd *self);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Init"), [])

    def test_two_DIFFERENT_named_pointees_still_contradict(self):
        """The silence is about `void *` only. Two real claims still disagree."""
        def tree(t):
            t.write("src/Init.cpp",
                    "void Init(dBgCh_Gnd *self)\n{\n    (void)self;\n}\n")
            t.write("src/shard.cpp", "extern void Init(dActor_c *self);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Init"),
                         [("param", "src/shard.cpp",
                           "#1 dActor_c *", "#1 dBgCh_Gnd *")])

    def test_void_star_against_a_NON_pointer_still_contradicts(self):
        """`int` is a real claim, so one of the two sides is genuinely wrong."""
        def tree(t):
            t.write("src/Init.cpp", "void Init(void *self)\n{\n    (void)self;\n}\n")
            t.write("src/shard.c", "extern void Init(int self);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Init"),
                         [("param", "src/shard.c", "#1 int", "#1 void *")])

    def test_a_void_star_RETURN_is_not_covered(self):
        """Only parameters. A return type is the callee's own statement, not a
        placeholder the shard was forced into by having no type to name."""
        def tree(t):
            t.write("src/Get.cpp", "dBgCh_Gnd *Get(void)\n{\n    return 0;\n}\n")
            t.write("src/shard.c", "extern void *Get(void);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Get"),
                         [("return", "src/shard.c", "void *", "dBgCh_Gnd *")])


class TypedefAliasTests(unittest.TestCase):
    """Fixture 3: spellings the tree already treats as the same type must be silent."""

    def test_u32_and_unsigned_int_are_one_type(self):
        def tree(t):
            t.write("src/Load.c",
                    '#include "types.h"\n'
                    "void Load(u32 a, u16 b, s8 c)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c",
                    "extern void Load(unsigned int a, unsigned short b,\n"
                    "                 signed char c);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_bare_unsigned_is_unsigned_int(self):
        def tree(t):
            t.write("src/Load.c", "void Load(unsigned int a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c", "extern void Load(unsigned a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_fix12i_resolves_through_two_typedefs_to_int(self):
        def tree(t):
            t.write("src/Load.c",
                    '#include "types.h"\n'
                    "void Load(Fix12i a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c", "extern void Load(int a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_an_elaborated_specifier_is_the_same_type_as_its_tag(self):
        def tree(t):
            t.write("src/Load.c", "void Load(struct Vector3 *v)\n{\n    (void)v;\n}\n")
            t.write("src/caller.c", "extern void Load(Vector3 *v);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_a_top_level_const_on_a_by_value_parameter_is_not_a_disagreement(self):
        def tree(t):
            t.write("src/Load.c", "void Load(const int a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c", "extern void Load(int a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_a_register_parameter_is_the_same_type_without_it(self):
        """`register` is a storage class, as on an asm function's parameters."""
        def tree(t):
            t.write("src/Load.c",
                    "asm void Load(register int *a, register unsigned b)\n{\n"
                    "    bx lr\n}\n")
            t.write("src/caller.c", "extern void Load(int *, unsigned int);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])

    def test_a_const_on_a_POINTEE_is_a_disagreement(self):
        """The one const that changes the type. It must NOT be folded away."""
        def tree(t):
            t.write("src/Load.c", "void Load(const char *a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c", "extern void Load(char *a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"),
                         [("param", "src/caller.c", "#1 char *",
                           "#1 const char *")])

    def test_a_local_typedef_is_resolved_before_comparison(self):
        """`ctor_t` in the defining file must be compared as the type it names."""
        def tree(t):
            t.write("src/vec.cpp",
                    "typedef void (*ctor_t)(void *);\n"
                    'extern "C" void vec(ctor_t c)\n{\n    (void)c;\n}\n')
            t.write("src/caller.cpp", "extern void vec(void (*c)(void *));\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "vec"), [])

    def test_an_array_parameter_decays_but_an_array_OBJECT_does_not(self):
        def tree(t):
            t.write("src/Load.c", "void Load(int v[])\n{\n    (void)v;\n}\n")
            t.write("src/caller.c",
                    "extern void Load(int *v);\n"
                    "extern int table[];\n")
            t.write("src/other.c", "extern int table;\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Load"), [])
        self.assertEqual(len(kinds(findings, "table")), 1)


class LinkageTests(unittest.TestCase):
    """Fixture 4: a bare `extern` in a C++ TU of a symbol recorded unmangled."""

    def _tree(self, decl):
        def tree(t):
            t.symbols(["func_02073534"])
            t.write("src/func_02073534.c", "void func_02073534(void)\n{\n}\n")
            t.write("src/caller.cpp", decl)
        return tree

    def test_a_bare_extern_of_a_c_linkage_symbol_is_reported(self):
        findings, _d, _f, _files = build(
            self._tree("extern void func_02073534(void);\n"))
        self.assertIn(("linkage", "src/caller.cpp", "bare extern in a C++ TU",
                       'extern "C"'), kinds(findings, "func_02073534"))

    def test_extern_c_on_the_same_declaration_is_silent(self):
        findings, _d, _f, _files = build(
            self._tree('extern "C" void func_02073534(void);\n'))
        self.assertEqual(kinds(findings, "func_02073534"), [])

    def test_an_extern_c_BLOCK_covers_the_declarations_inside_it(self):
        findings, _d, _f, _files = build(self._tree(
            'extern "C" {\n    extern void func_02073534(void);\n}\n'))
        self.assertEqual(kinds(findings, "func_02073534"), [])

    def test_a_bare_extern_in_a_C_file_is_silent(self):
        """A .c file has C linkage already; there is nothing to disagree about."""
        def tree(t):
            t.symbols(["func_02073534"])
            t.write("src/func_02073534.c", "void func_02073534(void)\n{\n}\n")
            t.write("src/caller.c", "extern void func_02073534(void);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "func_02073534"), [])

    def test_a_DATA_declaration_is_not_billed_for_linkage(self):
        """Itanium does not mangle a global variable, so a bare extern is correct."""
        def tree(t):
            t.symbols(["BowserShutter_ClsnFile"])
            t.write("src/caller.cpp", "extern int BowserShutter_ClsnFile[];\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "BowserShutter_ClsnFile"), [])

    def test_a_symbol_symbols_txt_records_MANGLED_is_not_billed(self):
        def tree(t):
            t.symbols(["_ZN5Actor4TickEv"])
            t.write("src/caller.cpp", "extern void _ZN5Actor4TickEv(void *p);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(
            [f for f in findings
             if f["symbol"] == "_ZN5Actor4TickEv" and f["kind"] == "linkage"], [])


class MovedDefinitionTests(unittest.TestCase):
    """Fixture 5: a rename that left declarations naming the old symbol behind."""

    def test_declarations_of_a_renamed_symbol_fall_back_to_the_plurality(self):
        def tree(t):
            # The definition moved from `func_020733a8` to `__cxa_vec_ctor`.
            t.write("src/__cxa_vec_ctor.cpp",
                    'extern "C" void __cxa_vec_ctor(void *p)\n{\n    (void)p;\n}\n')
            t.write("src/a.c", "extern void func_020733a8(void *p);\n")
            t.write("src/b.c", "extern void func_020733a8(void *p);\n")
            t.write("src/c.c", "extern int func_020733a8(void *p);\n")
        findings, _d, defs, _files = build(tree)
        self.assertNotIn("func_020733a8", {d.symbol for d in defs})
        got = kinds(findings, "func_020733a8")
        self.assertEqual(got, [("return", "src/c.c", "int", "void")])
        self.assertEqual({f["basis"] for f in findings
                          if f["symbol"] == "func_020733a8"}, {"plurality"})

    def test_a_definition_outranks_the_plurality(self):
        """Forty-two agreeing declarations do not outvote one definition."""
        def tree(t):
            t.write("src/Spawn.c", "void Spawn(void *p)\n{\n    (void)p;\n}\n")
            for i in range(5):
                t.write("src/c%d.c" % i, "extern int Spawn(void *p);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(len(kinds(findings, "Spawn")), 5)
        self.assertEqual({f["want"] for f in findings if f["symbol"] == "Spawn"},
                         {"void"})
        self.assertEqual({f["basis"] for f in findings if f["symbol"] == "Spawn"},
                         {"definition"})

    def test_a_symbol_moved_under_an_at_symbol_marker_is_found(self):
        """A merged TU names each definition with `// @symbol`; that is the identity."""
        def tree(t):
            t.write("src/game/actors/d_a_bmb.cpp",
                    "// @symbol _ZN7daBmb_c8BehaviorEv\n"
                    "void daBmb_Behavior(void *p)\n{\n    (void)p;\n}\n")
            t.write("src/caller.cpp",
                    "extern int _ZN7daBmb_c8BehaviorEv(void *p);\n")
        findings, _d, defs, _files = build(tree)
        self.assertIn("_ZN7daBmb_c8BehaviorEv", {d.symbol for d in defs})
        self.assertEqual(kinds(findings, "_ZN7daBmb_c8BehaviorEv"),
                         [("return", "src/caller.cpp", "int", "void")])


class AdoptedSymbolMarkTests(unittest.TestCase):
    """A delinked shard's `@symbol` line names its definition even from the top.

    The mark scan only honours a mark sitting between the previous statement and
    the declarator. A converted shard that declares a helper above its definition
    -- which the converted ones routinely do -- pushed its mark out of window, and
    the definition was then discarded as unnameable. 1180 of this tree's real C++
    definitions were invisible to the gate that way, so `_reference()` fell back to
    a plurality vote among the unconverted shards the conversion campaign exists to
    retire.
    """

    CONVERTED = '''// @symbol _ZN9dBgCh_Gnd12SetObjAndPosERK7Vector3P8dActor_c
#include "types.h"

extern "C" void func_020374d4(void *ray, const Vector3 *pos);

void dBgCh_Gnd::SetObjAndPos(const Vector3 &vec_, void *actor_)
{
    func_020374d4(this, &vec_);
}
'''

    def test_a_helper_declaration_does_not_cost_the_definition_its_name(self):
        def tree(t):
            t.write("src/_ZN9dBgCh_Gnd12SetObjAndPosERK7Vector3P8dActor_c.cpp",
                    self.CONVERTED)
        _findings, _d, defs, _files = build(tree)
        self.assertIn("_ZN9dBgCh_Gnd12SetObjAndPosERK7Vector3P8dActor_c",
                      {d.symbol for d in defs})

    def test_the_definition_outranks_a_contradicting_plurality(self):
        """Twenty shards spelling a pointer do not outvote the reference that the
        ROM's own mangled name (`RK7Vector3`) spells."""
        sym = "_ZN9dBgCh_Gnd12SetObjAndPosERK7Vector3P8dActor_c"
        def tree(t):
            t.write("src/%s.cpp" % sym, self.CONVERTED)
            for i in range(20):
                t.write("src/shard%d.c" % i,
                        '#include "types.h"\n'
                        "extern void %s(void *self, Vector3 *pos, void *actor);\n"
                        % sym)
        findings, _d, _f, _files = build(tree)
        basis = {f["basis"] for f in findings if f["symbol"] == sym}
        self.assertEqual(basis, {"definition"})
        self.assertEqual({f["want"] for f in findings if f["symbol"] == sym},
                         {"#2 const Vector3 &"})

    def test_two_marks_in_one_file_adopt_nothing(self):
        """Two marks say nothing about which belongs to which definition."""
        def tree(t):
            t.write("src/pair.cpp",
                    '// @symbol _ZN1A1fEv\n'
                    '// @symbol _ZN1A1gEv\n'
                    '#include "types.h"\n'
                    'extern "C" void helper(void);\n'
                    'void A::f(void)\n{\n    helper();\n}\n')
        _findings, _d, defs, _files = build(tree)
        self.assertNotIn("_ZN1A1fEv", {d.symbol for d in defs})
        self.assertNotIn("_ZN1A1gEv", {d.symbol for d in defs})

    def test_two_unnamed_definitions_adopt_nothing(self):
        def tree(t):
            t.write("src/two.cpp",
                    '// @symbol _ZN1A1fEv\n'
                    '#include "types.h"\n'
                    'extern "C" void helper(void);\n'
                    'void A::f(void)\n{\n    helper();\n}\n'
                    'void A::g(void)\n{\n    helper();\n}\n')
        _findings, _d, defs, _files = build(tree)
        self.assertNotIn("_ZN1A1fEv", {d.symbol for d in defs})

    def test_a_mark_already_claimed_is_not_handed_out_twice(self):
        """The in-window mark named one definition; the orphan does not take it."""
        def tree(t):
            t.write("src/claimed.cpp",
                    '#include "types.h"\n'
                    'extern "C" void helper(void);\n'
                    '// @symbol _ZN1A1fEv\n'
                    'void A::f(void)\n{\n    helper();\n}\n')
        _findings, _d, defs, _files = build(tree)
        owners = [d for d in defs if d.symbol == "_ZN1A1fEv"]
        self.assertEqual(len(owners), 1)

    def test_an_unmarked_member_definition_still_claims_nothing(self):
        """No `@symbol` anywhere: the linker name is genuinely unrecoverable."""
        def tree(t):
            t.write("src/bare.cpp",
                    '#include "types.h"\n'
                    'void A::f(void)\n{\n}\n')
        _findings, _d, defs, _files = build(tree)
        self.assertEqual([d for d in defs if "::" in (d.symbol or "")], [])


class MarkerIdentityTests(unittest.TestCase):
    """One marker and one orphan is not symbol identity.

    The fallback used to hand the only `@symbol` to whatever body was left after
    a helper declaration. That records a definition the file does not contain,
    and a definition outranks every declaration of that name.
    """

    def test_a_namespace_helper_does_not_take_an_unrelated_marker(self):
        text = ("// @symbol _ZN1A1fEv\n"
                "extern \"C\" void helper(void);\n"
                "namespace B {\n"
                "int g(void) { return 7; }\n"
                "}\n")
        _decls, defs, _unparsed = CDA.parse_file("src/pair.cpp", text, {})
        self.assertFalse(any(d.symbol == "_ZN1A1fEv" for d in defs))
        self.assertFalse(any(d.ret == "int" and d.symbol.startswith("_ZN1A")
                             for d in defs))

    def test_mismatched_class_or_function_is_not_adopted(self):
        for body in ("int B::g(void) { return 7; }\n",
                     "int A::g(void) { return 7; }\n",
                     "int B::f(void) { return 7; }\n"):
            text = ("// @symbol _ZN1A1fEv\n"
                    "extern \"C\" void helper(void);\n" + body)
            _decls, defs, _unparsed = CDA.parse_file("src/pair.cpp", text, {})
            self.assertFalse(any(d.symbol == "_ZN1A1fEv" for d in defs), body)

    def test_a_declaration_only_marker_records_no_definition(self):
        samples = (
            "// @symbol _ZN1A1fEv\nextern \"C\" void helper(void);\n",
            "// @symbol _ZN1A1fEv\nextern int A::f(void);\n",
            "// @symbol _ZN1A1fEv\nextern \"C\" void helper(void);\n"
            "namespace B { int g(void); }\n",
        )
        for text in samples:
            _decls, defs, _unparsed = CDA.parse_file("src/pair.cpp", text, {})
            self.assertFalse(any(d.symbol == "_ZN1A1fEv" for d in defs), text)

    def test_a_matching_namespace_function_is_still_adopted(self):
        text = ("// @symbol _ZN1B1gEv\n"
                "extern \"C\" void helper(void);\n"
                "namespace B {\n"
                "int g(void) { return 7; }\n"
                "}\n")
        _decls, defs, _unparsed = CDA.parse_file("src/ns.cpp", text, {})
        self.assertEqual([d.symbol for d in defs], ["_ZN1B1gEv"])
        self.assertEqual(defs[0].ret, "int")

    def test_a_namespace_qualified_member_is_still_adopted(self):
        text = ("// @symbol _ZN8Particle10SysTracker10InitialiseEv\n"
                "extern \"C\" void helper(void);\n"
                "namespace Particle {\n"
                "void SysTracker::Initialise(void) {}\n"
                "}\n")
        _decls, defs, _unparsed = CDA.parse_file("src/ns.cpp", text, {})
        self.assertEqual([d.symbol for d in defs],
                         ["_ZN8Particle10SysTracker10InitialiseEv"])

    def test_a_const_method_marker_still_matches(self):
        text = ("// @symbol _ZNK6Widget1fEv\n"
                "extern \"C\" void helper(void);\n"
                "int Widget::f(void) const { return 1; }\n")
        _decls, defs, _unparsed = CDA.parse_file("src/widget.cpp", text, {})
        self.assertEqual([d.symbol for d in defs], ["_ZNK6Widget1fEv"])
        self.assertEqual(defs[0].ret, "int")


class EastConstTests(unittest.TestCase):
    """`Vector3 const &` and `const Vector3 &` spell one type.

    The gate compared the two as text, so a converted definition writing the type
    one way contradicted a caller writing it the other. That false positive only
    became load-bearing once the adoption pass above let definitions be seen.
    """

    def test_east_const_and_west_const_are_one_type(self):
        def tree(t):
            t.write("src/def.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(const Vector3 &v)\n{\n    (void)v;\n}\n')
            t.write("src/caller.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(Vector3 const &v);\n')
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Take"), [])

    def test_a_pointer_level_const_is_still_its_own_type(self):
        """`T * const *` is a pointer to a const pointer; it is not `const T **`."""
        def tree(t):
            t.write("src/def.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(Vector3 * const *v)\n{\n    (void)v;\n}\n')
            t.write("src/caller.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(const Vector3 **v);\n')
        findings, _d, _f, _files = build(tree)
        self.assertEqual(len(kinds(findings, "Take")), 1)

    def test_const_still_contradicts_non_const(self):
        def tree(t):
            t.write("src/def.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(const Vector3 *v)\n{\n    (void)v;\n}\n')
            t.write("src/caller.cpp",
                    '#include "types.h"\n'
                    'extern "C" void Take(Vector3 *v);\n')
        findings, _d, _f, _files = build(tree)
        self.assertEqual(len(kinds(findings, "Take")), 1)


class TemplateConstTests(unittest.TestCase):
    """Const inside a template argument is not const on the template itself.

    `Box<const T> &` and `const Box<T> &` are different types. The outer hoist
    used to pull the inner const out, so a definition and an extern of those two
    spellings produced no finding. Outer east/west const still collapses.
    """

    def test_template_argument_const_is_not_outer_const(self):
        self.assertEqual(CDA.normalise_type("Box<const T> &", {}, False),
                         "Box < const T > &")
        self.assertEqual(CDA.normalise_type("const Box<T> &", {}, False),
                         "const Box < T > &")
        self.assertNotEqual(CDA.normalise_type("Box<const T> &", {}, False),
                            CDA.normalise_type("const Box<T> &", {}, False))
        self.assertEqual(CDA.normalise_type("Box<T const> &", {}, False),
                         "Box < const T > &")
        self.assertEqual(CDA.normalise_type("Box<T> const &", {}, False),
                         CDA.normalise_type("const Box<T> &", {}, False))
        self.assertEqual(CDA.normalise_type("Vector3 const &", {}, False),
                         CDA.normalise_type("const Vector3 &", {}, False))
        self.assertEqual(CDA.normalise_type("Box<Wrap<const T>> &", {}, False),
                         "Box < Wrap < const T > > &")
        self.assertNotEqual(
            CDA.normalise_type("Box<Wrap<const T>> &", {}, False),
            CDA.normalise_type("const Box<Wrap<T>> &", {}, False))

    def test_template_argument_const_disagrees_through_comparison(self):
        def tree(t):
            t.write("src/def.cpp",
                    "extern \"C\" void Take(Box<const Vector3> &v)\n"
                    "{\n    (void)v;\n}\n")
            t.write("src/caller.cpp",
                    "extern \"C\" void Take(const Box<Vector3> &v);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Take"),
                         [("param", "src/caller.cpp",
                           "#1 const Box < Vector3 > &",
                           "#1 Box < const Vector3 > &")])
        self.assertEqual({f["basis"] for f in findings if f["symbol"] == "Take"},
                         {"definition"})

    def test_outer_const_on_a_template_is_still_one_type(self):
        def tree(t):
            t.write("src/def.cpp",
                    "extern \"C\" void Take(const Box<Vector3> &v)\n"
                    "{\n    (void)v;\n}\n")
            t.write("src/caller.cpp",
                    "extern \"C\" void Take(Box<Vector3> const &v);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "Take"), [])


# ------------------------------------------------------------------- other controls

class KindTests(unittest.TestCase):
    def test_data_declared_where_a_function_is_defined(self):
        def tree(t):
            t.write("src/NullDestructor.c", "void NullDestructor(void)\n{\n}\n")
            t.write("src/__sinit.c", "extern int NullDestructor[];\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "NullDestructor"),
                         [("kind", "src/__sinit.c", "data", "function")])


class ParserTests(unittest.TestCase):
    """The parser must not invent symbols out of things that are not declarations."""

    def test_a_typedef_struct_tail_is_not_a_symbol(self):
        _findings, decls, defs, _files = build(lambda t: t.write(
            "src/x.c", "typedef struct Thing { int a; } Thing;\n"))
        self.assertEqual([d.symbol for d in decls], [])
        self.assertEqual([d.symbol for d in defs], [])

    def test_a_struct_field_is_not_a_declaration(self):
        _findings, decls, _f, _files = build(lambda t: t.write(
            "include/IRQ.h", "struct IRQ {\n    void (*Handler)(void);\n"
                             "    extern int nope;\n};\n"))
        self.assertEqual([d.symbol for d in decls], [])

    def test_a_path_inside_a_comment_is_not_parsed(self):
        _findings, decls, _f, _files = build(lambda t: t.write(
            "src/x.c", '// extern int ghost(void);\n/* extern int ghost2; */\n'
                       'extern int real(void);\n'))
        self.assertEqual(sorted(d.symbol for d in decls), ["real"])

    def test_a_declaration_inside_a_string_literal_is_not_parsed(self):
        _findings, decls, _f, _files = build(lambda t: t.write(
            "src/x.c", 'const char *s = "extern int ghost(void);";\n'
                       'extern int real(void);\n'))
        self.assertEqual(sorted(d.symbol for d in decls), ["real"])

    def test_a_preprocessor_line_is_not_a_declaration(self):
        _findings, decls, _f, _files = build(lambda t: t.write(
            "src/x.c", "#define SHIM extern int ghost(void);\n"
                       "extern int real(void);\n"))
        self.assertEqual(sorted(d.symbol for d in decls), ["real"])

    def test_a_comma_separated_data_declaration_is_two_symbols(self):
        _findings, decls, _f, _files = build(lambda t: t.write(
            "src/x.c", "extern int alpha, beta;\n"))
        self.assertEqual(sorted(d.symbol for d in decls), ["alpha", "beta"])

    def test_asm_is_a_specifier_not_a_return_type(self):
        def tree(t):
            t.write("src/prim.c", "asm void prim(void)\n{\n    nop\n}\n")
            t.write("src/caller.c", "extern void prim(void);\n")
        findings, _d, defs, _files = build(tree)
        self.assertEqual([d.ret for d in defs if d.symbol == "prim"], ["void"])
        self.assertEqual(kinds(findings, "prim"), [])

    def test_a_trailing_gnu_attribute_is_not_part_of_the_declaration(self):
        def tree(t):
            t.write("src/f.c", "void f(int a)\n{\n    (void)a;\n}\n")
            t.write("src/caller.c",
                    "extern void f(int a) __attribute__((long_call, target(\"arm\")));\n")
        findings, decls, _f, _files = build(tree)
        self.assertEqual([d.spelling() for d in decls if d.symbol == "f"],
                         ["void (int)"])
        self.assertEqual(kinds(findings, "f"), [])

    def test_a_redundantly_parenthesised_name_is_the_same_declaration(self):
        def tree(t):
            t.write("src/g.c", "char *g(int a)\n{\n    (void)a; return 0;\n}\n")
            t.write("src/caller.c", "extern char* (g)(int);\n")
        findings, decls, _f, _files = build(tree)
        self.assertEqual([d.spelling() for d in decls if d.symbol == "g"],
                         ["char * (int)"])
        self.assertEqual(kinds(findings, "g"), [])

    def test_a_pointer_to_member_array_is_counted_unparsed_not_guessed_at(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            t.write("src/x.cpp",
                    "extern int (Cls::*table[])(int);\n")
            _files, decls, _defs, unparsed = CDA.collect(t.root)
        self.assertEqual([d.symbol for d in decls], [])
        self.assertEqual(unparsed, 1)

    def test_a_function_pointer_parameter_name_is_not_part_of_its_type(self):
        def tree(t):
            t.write("src/vec.c",
                    "void vec(void (*ctor)(void *))\n{\n    (void)ctor;\n}\n")
            t.write("src/caller.c", "extern void vec(void (*)(void *));\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "vec"), [])

    def test_a_default_argument_is_not_an_initialiser(self):
        """Only an `=` at depth zero defines anything; one in a parameter list does not."""
        def tree(t):
            t.write("src/darg.cpp",
                    "//cpp\nvoid darg(int a, int b) { (void)a; (void)b; }\n")
            t.write("src/darg_caller.cpp",
                    "//cpp\nextern void darg(int a, int b = 0);\n")
        findings, decls, _f, _files = build(tree)
        self.assertEqual([d.symbol for d in decls
                          if d.file == "src/darg_caller.cpp"], ["darg"])
        self.assertEqual(kinds(findings, "darg"), [])

    def test_a_direct_initialised_object_is_data_not_a_function(self):
        """`T x(0x49b);` constructs an object: a literal cannot be a parameter."""
        def tree(t):
            t.write("src/demo.cpp",
                    '//cpp\nstruct ModelFile { ModelFile(unsigned int id); };\n'
                    'extern "C" {\nextern ModelFile data_x;\n'
                    'ModelFile data_x(0x49b);\nModelFile data_y(-1);\n}\n')
            t.write("src/user.cpp", "//cpp\nstruct ModelFile;\n"
                                    "extern ModelFile data_y;\n")
        findings, _d, defs, _files = build(tree)
        self.assertEqual(sorted((d.symbol, d.spelling()) for d in defs),
                         [("data_x", "ModelFile"), ("data_y", "ModelFile")])
        self.assertEqual(kinds(findings), [])

    def test_an_identifier_argument_still_reads_as_a_parameter(self):
        """`T f(Thing)` is a function when `Thing` is a type; only a literal decides."""
        def tree(t):
            t.write("src/f.cpp", "//cpp\nstruct Thing {};\nint f(Thing)\n{\n"
                                 "    return 0;\n}\n")
            t.write("src/caller.cpp", "//cpp\nstruct Thing;\nextern int f(Thing);\n")
        findings, _d, defs, _files = build(tree)
        self.assertEqual([d.spelling() for d in defs if d.symbol == "f"],
                         ["int (Thing)"])
        self.assertEqual(kinds(findings, "f"), [])

    def test_a_type_named_like_a_literal_keyword_is_still_a_parameter(self):
        self.assertFalse(CDA.is_direct_initialiser("NULLHandle h"))
        self.assertFalse(CDA.is_direct_initialiser("trueColor c, int n"))
        self.assertTrue(CDA.is_direct_initialiser("NULL"))
        self.assertTrue(CDA.is_direct_initialiser("0x49b"))
        self.assertTrue(CDA.is_direct_initialiser("-1"))

    def test_a_static_assertion_is_not_a_declaration(self):
        """It carries a `==`, and this tree writes hundreds of them."""
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            t.write("include/sizes.h",
                    "struct Thing { int a; };\n"
                    'static_assert(sizeof(struct Thing) == 4, "Thing");\n')
            _files, decls, defs, unparsed = CDA.collect(t.root)
        self.assertEqual([d.symbol for d in decls], [])
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual(unparsed, 0)


class BaselineTests(unittest.TestCase):
    def _round_trip(self, findings):
        with tempfile.TemporaryDirectory() as tmp:
            path = pathlib.Path(tmp) / "baseline.json"
            written = CDA.write_baseline(findings, path)
            data = json.loads(path.read_text(encoding="utf-8"))
            return written, data, CDA.load_baseline(path)

    def _one(self, symbol="Spawn", kind="return", file="src/a.c", got="int"):
        return {"symbol": symbol, "kind": kind, "file": file, "line": 1,
                "decl": "int (void)", "got": got, "want": "void",
                "basis": "definition", "ref_file": "src/Spawn.c", "ref_line": 1,
                "ref": "void (void)"}

    def test_a_written_baseline_reads_back_as_the_same_keys(self):
        findings = [self._one(), self._one(kind="arity", got="0")]
        written, data, known = self._round_trip(findings)
        self.assertEqual(written, 2)
        self.assertEqual(data["known"]["Spawn"]["src/a.c"],
                         ["arity:0", "return:int"])
        self.assertEqual(known, {("Spawn", "src/a.c", "return:int"),
                                 ("Spawn", "src/a.c", "arity:0")})

    def test_a_banked_disagreement_does_not_fail_the_gate(self):
        findings = [self._one()]
        _w, _d, known = self._round_trip(findings)
        self.assertEqual([f for f in findings if CDA.key_of(f) not in known], [])

    def test_a_NEW_disagreement_in_an_already_banked_file_still_fails(self):
        _w, _d, known = self._round_trip([self._one()])
        fresh = self._one(kind="param", got="#1 char *")
        self.assertNotIn(CDA.key_of(fresh), known)

    def test_the_baseline_is_valid_json_and_one_line_per_declaring_file(self):
        findings = [self._one(file="src/a.c"), self._one(file="src/b.c"),
                    self._one(symbol="Other", file="src/a.c")]
        with tempfile.TemporaryDirectory() as tmp:
            path = pathlib.Path(tmp) / "baseline.json"
            CDA.write_baseline(findings, path)
            text = path.read_text(encoding="utf-8")
        json.loads(text)
        self.assertEqual(sum(1 for ln in text.splitlines() if ln.strip().endswith("],")
                             or ln.strip().endswith("]")), 3)

    def test_a_missing_baseline_is_an_empty_set_not_a_crash(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(
                CDA.load_baseline(pathlib.Path(tmp) / "absent.json"), set())


class BaselineRatchetTests(unittest.TestCase):
    """A branch must not grow config/decl-agreement-baseline.json."""

    def _repo(self, tmp, initial_findings=()):
        root = pathlib.Path(tmp)
        run = lambda *a: subprocess.run(["git", *a], cwd=str(root),
                                        capture_output=True, text=True, check=True)
        run("init", "-q", "-b", "main")
        run("config", "user.email", "t@example.invalid")
        run("config", "user.name", "t")
        (root / "src").mkdir(parents=True, exist_ok=True)
        (root / "include").mkdir(parents=True, exist_ok=True)
        (root / "include" / "types.h").write_text(TYPES_H, encoding="utf-8")
        (root / "src" / "old.c").write_text("void old_fn(void) {}\n", encoding="utf-8")
        CDA.write_baseline(initial_findings,
                           root / "config" / "decl-agreement-baseline.json")
        run("add", "-A")
        run("commit", "-qm", "base")
        return root, run

    def _one(self, symbol="Spawn", kind="return", file="src/old.c", got="int"):
        return {"symbol": symbol, "kind": kind, "file": file, "line": 1,
                "decl": "int (void)", "got": got, "want": "void",
                "basis": "definition", "ref_file": "src/Spawn.c", "ref_line": 1,
                "ref": "void (void)"}

    def test_adding_a_new_baseline_entry_fails_even_without_source_edits(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run = self._repo(tmp, [self._one()])
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(), self._one(symbol="Lay0", file="src/new.c")],
                               bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [("Lay0", "src/new.c", "return:int")])
            old_repo, old_base = CDA.REPO, CDA.BASELINE
            CDA.REPO, CDA.BASELINE = root, bpath
            buf = io.StringIO()
            old_stdout = sys.stdout
            sys.stdout = buf
            try:
                rc = CDA.main(["--changed", "HEAD"])
            finally:
                sys.stdout = old_stdout
                CDA.REPO, CDA.BASELINE = old_repo, old_base
            self.assertEqual(rc, 1)
            self.assertIn("ratchet cannot grow", buf.getvalue())

    def test_shrinking_baseline_is_allowed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run = self._repo(tmp, [self._one(), self._one(symbol="Other")])
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one()], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [])

    def test_relocating_entry_from_deleted_file_is_allowed_one_for_one(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, run = self._repo(tmp, [self._one(file="src/old.c")])
            run("rm", "-q", "src/old.c")
            (root / "src").mkdir(parents=True, exist_ok=True)
            (root / "src" / "folded.c").write_text("void old_fn(void) {}\n", encoding="utf-8")
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(file="src/folded.c")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [])
            CDA.write_baseline(
                [self._one(file="src/folded.c"), self._one(file="src/extra.c")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(len(growth), 1)

    def _symbols_repo(self, tmp, initial_findings):
        root, run = self._repo(tmp, initial_findings)
        sym = root / "config" / "arm9" / "symbols.txt"
        sym.parent.mkdir(parents=True, exist_ok=True)
        sym.write_text("func_02000000 kind:function(arm,size=0x4) addr:0x02000000\n"
                       "Other kind:function(arm,size=0x4) addr:0x02000004\n",
                       encoding="utf-8")
        run("add", "-A")
        run("commit", "-qm", "symbols")
        return root, run, sym

    def _rename_row(self, sym, old, new):
        sym.write_text(sym.read_text(encoding="utf-8").replace(old, new), encoding="utf-8")

    def test_a_banked_entry_re_keyed_by_a_symbols_rename_is_not_growth(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run, sym = self._symbols_repo(tmp, [self._one(symbol="func_02000000")])
            self._rename_row(sym, "func_02000000", "SpawnThing")
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(symbol="SpawnThing")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [])

    def test_a_renamed_symbol_still_cannot_bank_a_new_disagreement(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run, sym = self._symbols_repo(tmp, [self._one(symbol="func_02000000")])
            self._rename_row(sym, "func_02000000", "SpawnThing")
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(symbol="SpawnThing"),
                                self._one(symbol="SpawnThing", file="src/new.c"),
                                self._one(symbol="SpawnThing", got="short")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(sorted(growth), [("SpawnThing", "src/new.c", "return:int"),
                                              ("SpawnThing", "src/old.c", "return:short")])

    def test_a_re_key_without_a_symbols_rename_is_growth(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run, _sym = self._symbols_repo(tmp, [self._one(symbol="func_02000000")])
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(symbol="SpawnThing")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [("SpawnThing", "src/old.c", "return:int")])

    def test_a_rename_and_a_file_move_together_relocate_one_for_one(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, run, sym = self._symbols_repo(tmp, [self._one(symbol="func_02000000")])
            self._rename_row(sym, "func_02000000", "SpawnThing")
            run("mv", "src/old.c", "src/SpawnThing.c")
            bpath = root / "config" / "decl-agreement-baseline.json"
            CDA.write_baseline([self._one(symbol="SpawnThing", file="src/SpawnThing.c")], bpath)
            growth, err = CDA.baseline_growth("HEAD", root, bpath)
            self.assertIsNone(err)
            self.assertEqual(growth, [])


class VacuousPassTests(unittest.TestCase):
    """A scan that inspected nothing must not report a clean tree."""

    def test_scan_too_small_is_not_a_pass(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            t.write("src/x.c", "extern int real(void);\n")
            old = CDA.REPO
            CDA.REPO = t.root
            try:
                rc = CDA.main([])
            finally:
                CDA.REPO = old
        self.assertEqual(rc, 2)

    def test_the_floors_sit_below_the_real_tree(self):
        """A floor above today's numbers would fail every run; below, it means something."""
        self.assertLess(CDA.MIN_FILES, 9000)
        self.assertLess(CDA.MIN_DECLS, 40000)
        self.assertLess(CDA.MIN_SYMBOLS, 14000)
        self.assertGreater(CDA.MIN_FILES, 0)
        self.assertGreater(CDA.MIN_DECLS, 0)
        self.assertGreater(CDA.MIN_SYMBOLS, 0)


class ChangedResolutionTests(unittest.TestCase):
    """`--changed` must fail on a base that resolved to nothing, not pass vacuously."""

    def _repo(self, tmp):
        root = pathlib.Path(tmp)
        run = lambda *a: subprocess.run(["git", *a], cwd=str(root),
                                        capture_output=True, text=True)
        run("init", "-q", "-b", "main")
        run("config", "user.email", "t@example.invalid")
        run("config", "user.name", "t")
        (root / "src").mkdir(parents=True, exist_ok=True)
        (root / "include").mkdir(parents=True, exist_ok=True)
        (root / "include" / "types.h").write_text(TYPES_H, encoding="utf-8")
        (root / "src" / "base.c").write_text("void base(void) {}\n", encoding="utf-8")
        run("add", "-A")
        run("commit", "-qm", "base")
        return root, run

    def test_an_empty_diff_is_an_error_not_a_pass(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run = self._repo(tmp)
            touched, defined, total, err = CDA.changed_scope("HEAD", root)
            self.assertIsNone(err)
            self.assertEqual(total, [])
            self.assertEqual(touched, [])
            self.assertEqual(defined, set())

    def test_a_bad_base_ref_is_an_error_string_not_a_traceback(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run = self._repo(tmp)
            _t, _d, _total, err = CDA.changed_scope("no-such-ref", root)
            self.assertIsNotNone(err)
            self.assertIn("git", err)

    def test_an_uncommitted_edit_is_in_the_work_list(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, _run = self._repo(tmp)
            (root / "src" / "fresh.c").write_text("void fresh(int a) {}\n",
                                                  encoding="utf-8")
            touched, defined, _total, err = CDA.changed_scope("HEAD", root)
            self.assertIsNone(err)
            self.assertIn("src/fresh.c", touched)
            self.assertIn("fresh", defined)

    def test_the_symbols_a_changed_file_defines_are_what_widens_the_scope(self):
        with tempfile.TemporaryDirectory() as tmp:
            root, run = self._repo(tmp)
            (root / "src" / "moved.c").write_text("void moved(int a) {}\n",
                                                  encoding="utf-8")
            run("add", "-A")
            run("commit", "-qm", "add moved")
            touched, defined, _total, err = CDA.changed_scope("HEAD~1", root)
            self.assertIsNone(err)
            self.assertEqual(touched, ["src/moved.c"])
            self.assertEqual(defined, {"moved"})


class HistoricalArrayConstructorTests(unittest.TestCase):
    """Keep the original bad imports as fixtures so real callers can be repaired."""

    HISTORICAL_DECLARATIONS = (
        ("src/d_a_dp_lift.cpp", "int",
         "extern int __cxa_vec_ctor(void*,int,int,void*,void*);"),
        ("src/d_a_hanachan.c", "int",
         "extern int __cxa_vec_ctor(void *p, int a, int b, void *ctor, void *dtor);"),
        ("src/game/actors/d_a_wanwan.cpp", "int",
         "int __cxa_vec_ctor(void *, int, int, void *, void *);"),
        ("src/d_a_luigi.cpp", "void *",
         "extern void* __cxa_vec_ctor(void* a, int b, int n, void* ctor, void* dtor);"),
        ("src/func_ov006_020c3f54.cpp", "void *",
         "extern void* __cxa_vec_ctor(void* a, int b, int c, void* d, void* e);"),
    )
    CORRECT_DECLARATION = (
        "extern void __cxa_vec_ctor(void *base, unsigned int count, unsigned int stride,\n"
        "                           void (*ctor)(void *), void (*dtor)(void *));\n")

    def _runtime(self, tree):
        tree.symbols(["__cxa_vec_ctor"])
        tree.write("src/__cxa_vec_ctor.cpp",
                   "typedef void (*ctor_t)(void *);\n"
                   "typedef void (*dtor_t)(void *);\n"
                   'extern "C" void __cxa_vec_ctor(void *base, unsigned int count,\n'
                   "                               unsigned int stride, ctor_t ctor, dtor_t dtor) {}\n")

    def _declaration(self, tree, path, text):
        if path.endswith(".cpp"):
            text = 'extern "C" {\n' + text + "\n}\n"
        tree.write(path, text)

    def test_historical_wrong_results_are_reported_against_the_definition(self):
        def fixture(tree):
            self._runtime(tree)
            for path, _result, declaration in self.HISTORICAL_DECLARATIONS:
                self._declaration(tree, path, declaration)
        findings, _decls, _defs, _files = build(fixture)
        returns = [row for row in findings if row["kind"] == "return"]
        self.assertEqual(
            sorted((row["file"], row["got"], row["want"]) for row in returns),
            sorted((path, result, "void") for path, result, _text in self.HISTORICAL_DECLARATIONS))
        for row in returns:
            self.assertEqual(row["symbol"], "__cxa_vec_ctor")
            self.assertEqual(row["basis"], "definition")
            self.assertEqual(row["ref_file"], "src/__cxa_vec_ctor.cpp")

    def test_fully_corrected_imports_are_silent_at_the_same_paths(self):
        def fixture(tree):
            self._runtime(tree)
            for path, _result, _declaration in self.HISTORICAL_DECLARATIONS:
                self._declaration(tree, path, self.CORRECT_DECLARATION)
        findings, decls, _defs, _files = build(fixture)
        self.assertEqual(len([d for d in decls if d.symbol == "__cxa_vec_ctor"]), 5)
        self.assertEqual(findings, [])

    def test_a_correct_result_does_not_hide_a_missing_array_base(self):
        def fixture(tree):
            self._runtime(tree)
            self._declaration(tree, "src/missing_base.cpp",
                              "extern void __cxa_vec_ctor(unsigned int count, unsigned int stride,\n"
                              "                           void (*ctor)(void *), void (*dtor)(void *));\n")
        findings, _decls, _defs, _files = build(fixture)
        arity = [row for row in findings if row["kind"] == "arity"]
        self.assertEqual([(row["got"], row["want"]) for row in arity], [("4", "5")])
        self.assertEqual(arity[0]["basis"], "definition")


class RealTreeTests(unittest.TestCase):
    """The current runtime definition must remain visible to the checker."""

    @classmethod
    def setUpClass(cls):
        if not (REPO / "src" / "lib" / "runtime" / "__cxa_vec_ctor.cpp").exists():
            raise unittest.SkipTest("src/lib/runtime/__cxa_vec_ctor.cpp not in this tree")
        cls.aliases = CDA.scalar_typedefs(REPO)

    def test_the_definition_of_cxa_vec_ctor_parses(self):
        rel = "src/lib/runtime/__cxa_vec_ctor.cpp"
        text = (REPO / rel).read_text(encoding="utf-8", errors="replace")
        _decls, defs, _u = CDA.parse_file(rel, text, self.aliases)
        found = [d for d in defs if d.symbol == "__cxa_vec_ctor"]
        self.assertEqual(len(found), 1)
        self.assertEqual(found[0].ret, "void")
        self.assertEqual(len(found[0].params), 5)
        self.assertEqual(found[0].params[1], "unsigned int")



# ------------------------------------- the four false-pass paths reported on #2471

BIG_FILES = 2100


class BigRepo(object):
    """A git repo past the tool's scan floors: 2,100 sources, 6,300 declarations.

    The four cases below are `--changed` cases, and `--changed` means nothing on a
    two-file toy: the tool exits 2 with SCAN TOO SMALL below MIN_FILES/MIN_DECLS/
    MIN_SYMBOLS on purpose, so a small fixture would prove only that the floor works.
    This tree clears 2,000 files and 6,000 declarations, which is what the review that
    found these four paths held its own fixtures to.

    The filler sources disagree about nothing, so every finding a test sees is one that
    test wrote. Built once for the module and `reset()` between tests, because building
    it is the expensive part.
    """

    _shared = None

    @classmethod
    def shared(cls):
        if cls._shared is None:
            cls._shared = cls()
        return cls._shared

    @classmethod
    def dispose(cls):
        if cls._shared is not None:
            shutil.rmtree(str(cls._shared.root), ignore_errors=True)
            cls._shared = None

    def __init__(self):
        self.root = pathlib.Path(tempfile.mkdtemp(prefix="decl-agreement-big-"))
        self._build()

    # ------------------------------------------------------------------ plumbing

    def git(self, *args):
        return subprocess.run(["git", *args], cwd=str(self.root),
                              capture_output=True, text=True)

    def write(self, rel, text):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text, encoding="utf-8", newline="\n")
        return p

    def reset(self):
        self.git("reset", "-q", "--hard", self.base)
        self.git("clean", "-qfd")

    def run_main(self, argv):
        """(exit code, stdout) for one `check_decl_agreement.py` run over this tree."""
        old_repo, old_baseline = CDA.REPO, CDA.BASELINE
        CDA.REPO = self.root
        CDA.BASELINE = self.root / "config" / "decl-agreement-baseline.json"
        buf = io.StringIO()
        old_stdout = sys.stdout
        sys.stdout = buf
        try:
            rc = CDA.main(argv)
        finally:
            sys.stdout = old_stdout
            CDA.REPO, CDA.BASELINE = old_repo, old_baseline
        return rc, buf.getvalue()

    def scope_size(self, out):
        """The `N file(s) in scope` number the --changed line prints."""
        m = re.search(r"(\d+) file\(s\) in scope", out)
        return int(m.group(1)) if m else None

    # ---------------------------------------------------------------- the tree

    def _build(self):
        self.git("init", "-q", "-b", "main")
        self.git("config", "user.email", "t@example.invalid")
        self.git("config", "user.name", "t")
        self.write("include/types.h", TYPES_H + "typedef u32 tdef_handle;\n")
        for i in range(BIG_FILES):
            self.write("src/filler_%04d.c" % i,
                       "".join("extern void filler_%04d_%s(int n);\n" % (i, s)
                               for s in ("a", "b", "c"))
                       + "void filler_%04d_body(int n) { (void)n; }\n" % i)
        # Path 1 (:1340), the shared typedef: an unchanged consumer spelling the alias
        # against an unchanged definition spelling what the alias means today.
        self.write("src/tdef_def.c", "void tdef_target(unsigned int h) { (void)h; }\n")
        self.write("src/tdef_user.c", "extern void tdef_target(tdef_handle h);\n")
        # Path 2 (:1276), the linkage input: a bare extern in a C++ TU of a name
        # `symbols.txt` does not record yet.
        self.write("src/cfg_user.cpp", "//cpp\nextern void cfg_target(void);\n")
        # Path 3 (:1162), the rename: a definition big enough for git to match it
        # across a rename, and an unchanged consumer of it.
        self.write("src/ren_old.c", _ren("void"))
        self.write("src/ren_user.c", "extern void ren_target(int a);\n")
        # Path 4 (:854), the initialised data definition.
        self.write("src/data_def.c", "int data_target = 0;\n")
        # Round two, item 1 (:1050): a declarator list. Only the FIRST declarator
        # survived splitting the whole statement at its first `=`.
        self.write("src/multi_def.c", "int multi_prefix = 0, multi_target = 0;\n")
        # The same loss through the walker: everything after a `{ ... }` initialiser
        # block used to be eaten with the braces.
        self.write("src/braced_def.c",
                   "int braced_prefix[] = { 1, 2 }, braced_target = 0;\n")
        # Round two, item 1 (:1088): an uninitialised external object. C's tentative
        # definition still defines the linker symbol.
        self.write("src/bare_def.c", "int bare_target;\n")
        # Round two, item 1, ownership: a declaration of a name NOTHING in the tree
        # defines. It agrees with itself and is silent -- unless an internal-linkage
        # or namespace-scoped object wrongly claims the global name, which turns it
        # into a false POSITIVE rather than a false pass.
        self.write("src/own_user.c", "extern void own_target(int a);\n")
        # An unrelated non-source file, so a deletion-only diff is still a diff and
        # `--changed` reaches the scan instead of erroring on an empty one.
        self.write("README.md", "fixture\n")
        # The positive control: a definition whose declaration a test will contradict.
        self.write("src/ctl_def.c", "void ctl_target(void) { }\n")
        rows = "".join("cfg_other_%d kind:function(arm,size=0x4) addr:0x0200%04x\n"
                       % (i, i) for i in range(4))
        self.write("config/arm9/symbols.txt", rows)
        self.git("add", "-A")
        self.git("commit", "-qm", "base")
        self.base = self.git("rev-parse", "HEAD").stdout.strip()


REN_BODY = """\
%s ren_target(int a)
{
    int i;
    int total;

    total = 0;
    for (i = 0; i < a; i++) {
        total += i;
        if (total > 100) {
            total -= 50;
        }
    }
    if (a < 0) {
        total = 0;
    }
    RETURN
}
"""


def _ren(ret):
    return (REN_BODY % ret).replace(
        "RETURN", "return total;" if ret != "void" else "(void)total;")


def tearDownModule():
    BigRepo.dispose()


class BigTreeHarnessTests(unittest.TestCase):
    """The fixture the four cases run on has to be a real scan, and quiet."""

    def test_the_fixture_tree_clears_the_scan_floors(self):
        repo = BigRepo.shared()
        repo.reset()
        files, decls, _defs, _u = CDA.collect(repo.root)
        self.assertGreaterEqual(len(files), 2000)
        self.assertGreaterEqual(len(decls), 6000)
        self.assertGreaterEqual(len({d.symbol for d in decls}), CDA.MIN_SYMBOLS)

    def test_the_unmutated_tree_is_clean_in_both_modes(self):
        repo = BigRepo.shared()
        repo.reset()
        rc_full, out_full = repo.run_main([])
        self.assertEqual(rc_full, 0, out_full)
        repo.write("src/filler_0000.c",
                   (repo.root / "src" / "filler_0000.c").read_text() + "\n")
        rc_changed, out_changed = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc_changed, 0, out_changed)

    def test_a_wrong_return_type_fails_both_modes(self):
        """The control. It fails before these four fixes and after them."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("src/ctl_user.c", "extern int ctl_target(void);\n")
        rc_full, out_full = repo.run_main([])
        self.assertEqual(rc_full, 1, out_full)
        self.assertIn("src/ctl_user.c", out_full)
        rc_changed, out_changed = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc_changed, 1, out_changed)
        self.assertIn("src/ctl_user.c", out_changed)


class SharedTypeScopeTests(unittest.TestCase):
    """Path 1, `:1340`: changing a shared typedef invalidates unchanged consumers.

    The consumer `tdef_user.c` declares `void tdef_target(tdef_handle)` and the
    definition file `tdef_def.c` defines `void tdef_target(unsigned int)`. They agree
    while `tdef_handle` is `u32`. Retyping the alias in the fixture's own types header
    -- and touching nothing else -- makes the consumer wrong, and the consumer is not
    in the diff.
    """

    def _mutate(self, repo):
        text = (repo.root / "include" / "types.h").read_text()
        repo.write("include/types.h",
                   text.replace("typedef u32 tdef_handle;",
                                "typedef u16 tdef_handle;"))

    def test_the_full_scan_sees_the_invalidated_consumer(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/tdef_user.c", out)

    def test_the_changed_scan_folds_in_the_consumer_of_the_typedef(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/tdef_user.c", out)

    def test_the_chain_is_followed_through_a_second_header(self):
        """Transitively: an alias OF the changed alias puts its consumers in scope too.

        The comparison only resolves `include/types.h` and a file's own typedefs, so a
        second header's alias is compared by name. Scope must not depend on that: a
        declaration spelling `tdef_handle3` resolves through `tdef_handle` whether or
        not this tool can spell out what it means.
        """
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/handles.h",
                   "typedef tdef_handle tdef_handle2;\n"
                   "typedef tdef_handle2 tdef_handle3;\n")
        repo.write("src/tchain_user.c", "extern void tchain_target(tdef_handle3 h);\n")
        _files, decls, defs, _u = CDA.collect(repo.root)
        closure = CDA.expand_type_seeds({"tdef_handle"},
                                        CDA.typedef_graph(repo.root))
        self.assertIn("tdef_handle2", closure)
        self.assertIn("tdef_handle3", closure)
        self.assertNotIn("u8", closure)
        through, _syms = CDA.type_scope({"tdef_handle"}, decls, defs, repo.root)
        self.assertIn("src/tchain_user.c", through)
        self.assertNotIn("src/filler_0000.c", through)

    def test_a_changed_macro_used_as_a_type_reaches_its_consumer(self):
        """A macro is how a C file spells a type it has no typedef for."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/macros.h", "#define TDEF_MACRO_T unsigned int\n")
        repo.write("src/tmac_user.c", "extern void tmac_target(TDEF_MACRO_T h);\n")
        seeds = CDA.changed_type_names("HEAD", ["include/macros.h"], repo.root)
        self.assertIn("TDEF_MACRO_T", seeds)
        _files, decls, defs, _u = CDA.collect(repo.root)
        through, _syms = CDA.type_scope(seeds, decls, defs, repo.root)
        self.assertIn("src/tmac_user.c", through)
        self.assertNotIn("src/filler_0000.c", through)

    def test_a_struct_tag_is_a_seed_and_a_deleted_typedef_still_is(self):
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/tagged.h",
                   "struct TdefTag { int a; };\ntypedef struct TdefTag TdefAlias;\n")
        repo.git("add", "-A")
        repo.git("commit", "-qm", "add a tagged type")
        repo.write("include/tagged.h", "struct TdefTag { int a; int b; };\n")
        seeds = CDA.changed_type_names("HEAD", ["include/tagged.h"], repo.root)
        self.assertIn("TdefTag", seeds)
        self.assertIn("TdefAlias", seeds)

    def test_the_typedef_fold_does_not_drag_in_the_whole_tree(self):
        """Wide enough to catch the consumer, narrow enough to still be a PR scope."""
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        _rc, out = repo.run_main(["--changed", "HEAD"])
        size = repo.scope_size(out)
        self.assertIsNotNone(size, out)
        self.assertLess(size, 50, out)


class ConfigInputScopeTests(unittest.TestCase):
    """Path 2, `:1276`: a `config/**/symbols.txt` row is an input to the gate.

    Recording `cfg_target` unmangled makes the bare `extern` in the fixture's C++ TU
    `cfg_user.cpp` a linkage disagreement. No source path changed at all, and the PR
    scan used to exit 0 on that alone.
    """

    def _mutate(self, repo):
        path = repo.root / "config" / "arm9" / "symbols.txt"
        repo.write("config/arm9/symbols.txt",
                   path.read_text()
                   + "cfg_target kind:function(arm,size=0x4) addr:0x02001234\n")

    def test_the_full_scan_sees_the_new_linkage_disagreement(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/cfg_user.cpp", out)

    def test_the_changed_scan_does_not_exit_clean_on_a_config_only_diff(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/cfg_user.cpp", out)

    def test_an_edited_row_counts_as_much_as_a_new_one(self):
        """A row whose kind changed is a changed input, not an unchanged file."""
        repo = BigRepo.shared()
        repo.reset()
        path = repo.root / "config" / "arm9" / "symbols.txt"
        repo.write("config/arm9/symbols.txt",
                   path.read_text().replace("cfg_other_0 kind:function",
                                            "cfg_other_0 kind:data"))
        names, paths = CDA.changed_config_symbols(
            "HEAD", ["config/arm9/symbols.txt"], repo.root)
        self.assertEqual(names, {"cfg_other_0"})
        self.assertEqual(paths, ["config/arm9/symbols.txt"])

    def test_an_untouched_config_still_ends_the_scan_early(self):
        """The early exit is right when nothing the gate reads changed."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("notes/unrelated.md", "text\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)
        self.assertIn("nothing for this gate to check", out)


class RenamedDefinitionScopeTests(unittest.TestCase):
    """Path 3, `:1162`: `--diff-filter=AM` drops a Git-detected rename.

    The fixture's `ren_old.c` becomes `ren_new.c` and its return type changes in the
    same commit. Git reports one `R` row, which is neither `A` nor `M`, so the renamed
    definition never reached the scope and its consumer was never re-checked.
    """

    def _mutate(self, repo):
        repo.git("mv", "src/ren_old.c", "src/ren_new.c")
        repo.write("src/ren_new.c", _ren("int"))
        # A real pull request touches more than the renamed file; without this the
        # diff would be empty and the tool would fail for that reason instead.
        repo.write("src/filler_0000.c",
                   (repo.root / "src" / "filler_0000.c").read_text()
                   + "/* touched */\n")
        repo.git("add", "-A")
        repo.git("commit", "-qm", "rename with a changed signature")

    def test_git_really_reports_this_as_a_rename(self):
        """If git stopped detecting it, the case below would pass for a wrong reason."""
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        out = repo.git("diff", "--name-status", "-M", "HEAD~1", "HEAD").stdout
        self.assertRegex(out, r"R\d*\tsrc/ren_old\.c\tsrc/ren_new\.c")

    def test_the_full_scan_rejects_the_renamed_signature(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/ren_user.c", out)

    def test_the_changed_scan_takes_both_sides_of_the_rename(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD~1", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/ren_user.c", out)

    def test_the_old_side_is_read_out_of_the_base_commit(self):
        """The path that is gone still says which symbols it used to define."""
        repo = BigRepo.shared()
        repo.reset()
        repo.git("mv", "src/ren_old.c", "src/ren_new.c")
        repo.write("src/ren_new.c", _ren("int").replace("ren_target", "ren_moved"))
        repo.git("add", "-A")
        repo.git("commit", "-qm", "rename the file and the symbol with it")
        touched, defined, _total, err = CDA.changed_scope("HEAD~1", repo.root)
        self.assertIsNone(err)
        self.assertIn("src/ren_old.c", touched)
        self.assertIn("src/ren_new.c", touched)
        self.assertIn("ren_target", defined)
        self.assertIn("ren_moved", defined)


class DataDefinitionTests(unittest.TestCase):
    """Path 4, `:854`: an initialised data definition is a definition.

    The fixture's `data_def.c` defines `int data_target = 0`. A file declaring
    `extern int data_target(void)` is claiming the linker's symbol is a function. It
    is not, and both modes used to pass because the definition was thrown away before
    the comparison ran.
    """

    def _mutate(self, repo):
        repo.write("src/data_user.c", "extern int data_target(void);\n")

    def test_the_full_scan_reports_the_kind_disagreement(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/data_user.c", out)
        self.assertIn("kind", out)

    def test_the_changed_scan_reports_it_too(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/data_user.c", out)

    def test_the_definition_carries_the_declared_type_not_a_function_shape(self):
        repo = BigRepo.shared()
        repo.reset()
        _files, _decls, defs, _u = CDA.collect(repo.root)
        found = [d for d in defs if d.symbol == "data_target"]
        self.assertEqual(len(found), 1)
        self.assertFalse(found[0].is_function)
        self.assertEqual(found[0].ret, "int")

    def test_a_static_initialised_object_is_still_not_a_definition(self):
        """`static` is internal linkage: it is not the symbol anyone declares."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("src/data_static.c", "static int data_static_target = 0;\n")
        _files, _decls, defs, _u = CDA.collect(repo.root)
        self.assertEqual([d for d in defs if d.symbol == "data_static_target"], [])


# ---------------------------- the four defects reported on the second review of #2471

class LaterDeclaratorTests(unittest.TestCase):
    """Item 1, `:1050`: a declarator list is not one declarator.

    `int multi_prefix = 0, multi_target = 0;` defines two data symbols. The parser
    split the WHOLE statement at its first `=` before looking at the declarators, so
    it recorded `multi_prefix` and never saw `multi_target` -- and a file declaring
    `extern int multi_target(void);` contradicted a definition the tool had thrown
    away, in both the full scan and `--changed`.

    Each of these FAILS on the parser as it was and passes after it.
    """

    def _mutate(self, repo):
        repo.write("src/multi_user.c", "extern int multi_target(void);\n")

    def test_the_full_scan_reports_the_second_declarator(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/multi_user.c", out)
        self.assertIn("kind", out)

    def test_the_changed_scan_reports_it_too(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/multi_user.c", out)

    def test_every_declarator_in_the_list_is_a_definition(self):
        repo = BigRepo.shared()
        repo.reset()
        _files, _decls, defs, _u = CDA.collect(repo.root)
        got = {d.symbol: d for d in defs
               if d.symbol in ("multi_prefix", "multi_target")}
        self.assertEqual(sorted(got), ["multi_prefix", "multi_target"])
        self.assertEqual(got["multi_target"].ret, "int")
        self.assertFalse(got["multi_target"].is_function)

    def test_a_declarator_after_a_brace_initialiser_survives_the_block(self):
        """`int a[] = { 1, 2 }, target = 0;` -- the walker used to eat `target`."""
        repo = BigRepo.shared()
        repo.reset()
        _files, _decls, defs, _u = CDA.collect(repo.root)
        got = sorted(d.symbol for d in defs
                     if d.symbol in ("braced_prefix", "braced_target"))
        self.assertEqual(got, ["braced_prefix", "braced_target"])

    def test_a_default_argument_is_still_not_an_initialiser(self):
        """The control for this fix: `= 0` inside the parentheses claims nothing."""
        decls, defs, _u = CDA.parse_file(
            "src/x.cpp", "//cpp\nextern void dflt(int a = 0);\n", {})
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual([(d.symbol, d.is_function) for d in decls],
                         [("dflt", True)])


class UninitialisedDefinitionTests(unittest.TestCase):
    """Item 1, `:1088`: an uninitialised external object is still a definition.

    `int bare_target;` at file scope is C's tentative definition and C++'s definition
    outright: it defines the linker symbol. The parser dropped it -- it reached
    neither list -- so `extern int bare_target(void);` passed both modes exactly as
    the initialised case used to.

    The first three FAIL on the parser as it was.
    """

    def _mutate(self, repo):
        repo.write("src/bare_user.c", "extern int bare_target(void);\n")

    def test_the_full_scan_reports_the_kind_disagreement(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/bare_user.c", out)
        self.assertIn("kind", out)

    def test_the_changed_scan_reports_it_too(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/bare_user.c", out)

    def test_the_definition_carries_the_declared_type(self):
        repo = BigRepo.shared()
        repo.reset()
        _files, _decls, defs, _u = CDA.collect(repo.root)
        found = [d for d in defs if d.symbol == "bare_target"]
        self.assertEqual(len(found), 1)
        self.assertFalse(found[0].is_function)
        self.assertEqual(found[0].ret, "int")

    def test_an_extern_object_with_no_initialiser_is_still_a_DECLARATION(self):
        """The control. `extern int t;` declares; only the keyword-free form defines."""
        decls, defs, _u = CDA.parse_file("src/x.c", "extern int t;\n", {})
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual([d.symbol for d in decls], ["t"])

    def test_a_bare_function_declaration_still_defines_nothing(self):
        """A prototype has no body. Only OBJECTS define without a keyword."""
        decls, defs, _u = CDA.parse_file("src/x.c", "void f(int a);\n", {})
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual([d.symbol for d in decls], [])

    def test_a_static_uninitialised_object_is_not_a_definition(self):
        decls, defs, _u = CDA.parse_file("src/x.c", "static int t;\n", {})
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual([d.symbol for d in decls], [])


class DefinitionOwnershipTests(unittest.TestCase):
    """Item 1, ownership: internal-linkage and mangled-scope objects are not the global.

    `const int target = 0;` in a C++ translation unit and
    `namespace Private { int target = 0; }` both used to be recorded as a global
    definition named `target`. Neither is: the first has internal linkage, the second
    is `_ZN7Private6targetE`. Claiming them is worse than missing them -- it makes the
    gate report a FALSE finding against an honest declaration elsewhere.

    Every `assertEqual(..., [])` here FAILS on the parser as it was; the four controls
    around them pass in both states, which is what says the rule did not just switch
    the definition side off.
    """

    def _defs(self, rel, code):
        _d, defs, _u = CDA.parse_file(rel, code, {})
        return sorted(d.symbol for d in defs)

    # ------------------------------------------------------------- internal linkage

    def test_a_const_object_in_a_cxx_TU_is_not_the_global_symbol(self):
        self.assertEqual(self._defs("src/x.cpp", "//cpp\nconst int target = 0;\n"), [])

    def test_an_extern_const_object_in_a_cxx_TU_still_is(self):
        """`extern` restores external linkage. The control for the rule above."""
        self.assertEqual(
            self._defs("src/x.cpp", "//cpp\nextern const int target = 0;\n"),
            ["target"])

    def test_a_const_object_in_a_C_TU_still_is(self):
        """C has no such rule: file-scope `const` is external. Control."""
        self.assertEqual(self._defs("src/x.c", "const int target = 0;\n"), ["target"])

    def test_a_pointer_TO_const_is_not_a_const_object(self):
        """`const char *t` is a mutable pointer. Control: this tree has ~1,300."""
        self.assertEqual(self._defs("src/x.cpp", '//cpp\nconst char *target = 0;\n'),
                         ["target"])

    def test_a_const_pointer_IS_a_const_object(self):
        self.assertEqual(
            self._defs("src/x.cpp", "//cpp\nchar *const target = 0;\n"), [])

    # ---------------------------------------------------------------- mangled scope

    def test_a_namespace_scoped_object_is_not_the_global_symbol(self):
        self.assertEqual(
            self._defs("src/x.cpp", "//cpp\nnamespace P { int target = 0; }\n"), [])

    def test_a_namespace_scoped_function_is_not_the_global_symbol_either(self):
        self.assertEqual(
            self._defs("src/x.cpp", "//cpp\nnamespace P { void target(void) { } }\n"),
            [])

    def test_extern_c_INSIDE_a_namespace_still_defines_the_flat_name(self):
        """Language linkage beats scope, and this tree writes exactly this shape."""
        self.assertEqual(
            self._defs("src/x.cpp",
                       '//cpp\nnamespace P { extern "C" int target(void) { } }\n'),
            ["target"])

    def test_an_extern_c_BLOCK_inside_a_namespace_does_too(self):
        self.assertEqual(
            self._defs("src/x.cpp",
                       '//cpp\nnamespace P { extern "C" { int target = 0; } }\n'),
            ["target"])

    def test_a_marked_namespace_definition_keeps_its_at_symbol_name(self):
        """`// @symbol` is how this tree spells a name it cannot recover. Control."""
        self.assertEqual(
            self._defs("src/x.cpp",
                       "//cpp\nnamespace P {\n// @symbol _ZN1P6targetEv\n"
                       "void target(void) { }\n}\n"),
            ["_ZN1P6targetEv"])

    # -------------------------------------------------- and what that buys, end to end

    def test_a_namespace_object_does_not_fabricate_a_finding_against_a_real_extern(self):
        """The false POSITIVE the ownership bug makes. Fails before the fix, rc 1."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("src/own_ns.cpp", "//cpp\nnamespace Private { int own_target = 0; }\n")
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 0, out)
        self.assertNotIn("own_target", out)

    def test_a_const_object_does_not_either(self):
        repo = BigRepo.shared()
        repo.reset()
        repo.write("src/own_const.cpp", "//cpp\nconst int own_target = 0;\n")
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 0, out)
        self.assertNotIn("own_target", out)


class IncludedTypedefTests(unittest.TestCase):
    """A typedef a file sees through its `#include`s reads the same on both sides.

    `include/nitro/pxi/fifo.h` declares `PXI_SetFifoRecvCallback(int,
    PXIFifoCallback)` and typedefs `PXIFifoCallback` itself, so the header side read
    `void (*)(PXIFifoTag, unsigned int, int)`. `src/engine/pxi/PXI_Fifo.c` includes
    that header and defines the function with the same spelling, but only its OWN
    typedefs were resolved, so it kept the bare `PXIFifoCallback` and the two
    disagreed. Twelve findings on the tree were this and nothing else.

    The first case fails on the tool as it was; the control passes in both states.
    A `typedef struct T T;` is NOT taken from a header (TAG_ALIAS): folding `T` into
    `struct T` in includers only turned 30 agreeing `Matrix4x3 *` spellings of the
    MTX_* helpers into findings on the tree.
    """

    def test_a_header_function_pointer_typedef_resolves_in_its_includer(self):
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/own_cb.h",
                   "typedef void (*OwnCb)(int);\nvoid own_set(OwnCb);\n")
        repo.write("src/own_set.c",
                   '#include "own_cb.h"\nvoid own_set(OwnCb cb) { (void)cb; }\n')
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 0, out)
        self.assertNotIn("own_set", out)

    def test_a_real_disagreement_through_the_typedef_still_reports(self):
        """Control: resolving the alias must not hide a different signature."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/own_cb2.h",
                   "typedef void (*OwnCb2)(int);\nvoid own_set2(OwnCb2);\n")
        repo.write("src/own_set2.c",
                   '#include "own_cb2.h"\n'
                   "void own_set2(void (*cb)(short)) { (void)cb; }\n")
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("own_set2", out)


class DeclarationScopeTests(unittest.TestCase):
    """The declaration side of the ownership rule above.

    `namespace Memory { void Deallocate(void *, Heap *); }` in include/Memory.h
    declares `_ZN6Memory10DeallocateEPvPN5mHeap6Heap_tE`, but it was recorded as a
    declaration of the flat name `Deallocate`, which the tree ALSO defines (C
    linkage, src/FileLoader.cpp). That one record made a false arity finding
    against the C function, and made Memory.h answer the redeclaration gate for
    every C-linkage `extern void Deallocate(void *);`. The definition branches
    already claimed nothing in a mangled scope; declarations now do the same.

    The two `assertEqual(..., [])` cases and the end-to-end case fail on the parser
    as it was; the two controls pass in both states.
    """

    def _decls(self, rel, code):
        decls, _defs, _u = CDA.parse_file(rel, code, {})
        return sorted(d.symbol for d in decls)

    def test_a_namespaced_header_declaration_is_not_the_flat_symbol(self):
        self.assertEqual(
            self._decls("include/x.h", "namespace P { void target(void *); }\n"), [])

    def test_a_namespaced_extern_in_a_cxx_TU_is_not_either(self):
        self.assertEqual(
            self._decls("src/x.cpp", "//cpp\nnamespace P { extern int target; }\n"), [])

    def test_extern_c_inside_a_namespace_still_declares_the_flat_name(self):
        """Language linkage beats scope. Control."""
        self.assertEqual(
            self._decls("src/x.cpp",
                        '//cpp\nnamespace P { extern "C" void target(void *); }\n'),
            ["target"])

    def test_a_plain_header_declaration_still_is(self):
        """Control: the common case is untouched."""
        self.assertEqual(self._decls("include/x.h", "void target(void *);\n"),
                         ["target"])

    def test_a_namespaced_overload_does_not_fabricate_an_arity_finding(self):
        """The Memory.h false positive, end to end. Fails before the fix, rc 1."""
        repo = BigRepo.shared()
        repo.reset()
        repo.write("include/own_mem.h",
                   "namespace M { void own_free(void *, int); }\n")
        repo.write("src/own_free.cpp",
                   '//cpp\nextern "C" void own_free(void *p) { }\n')
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 0, out)
        self.assertNotIn("own_free", out)


class DeletedTypeInputTests(unittest.TestCase):
    """Item 2, `:1407`: `_paths_of` threw away every `D` row.

    Deleting `include/types.h` retypes `extern void tdef_target(tdef_handle);` in a
    file the diff never touched: `tdef_handle` stops resolving to `unsigned int` and
    the declaration stops agreeing with `void tdef_target(unsigned int)`. The full
    scan says so. `--changed` had no source path left in the diff at all, so it
    printed "nothing for this gate to check" and exited 0.

    `check_references.py` does not cover this. Every name here still resolves; what
    changed is what the surviving declarations MEAN.
    """

    def _mutate(self, repo):
        (repo.root / "include" / "types.h").unlink()
        repo.write("README.md", "fixture, touched\n")

    def test_the_full_scan_rejects_the_orphaned_consumer(self):
        """The premise. True before the fix and after it -- the full scan never
        looked at git."""
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/tdef_user.c", out)

    def test_the_changed_scan_does_not_exit_clean_on_a_deleted_type_header(self):
        """FAILS before the fix: rc 0, "nothing for this gate to check"."""
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/tdef_user.c", out)

    def test_the_deleted_header_is_in_the_work_list(self):
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        total, err = CDA.changed_paths("HEAD", repo.root)
        self.assertIsNone(err)
        self.assertIn("include/types.h", total)

    def test_its_identities_are_read_out_of_the_base_blob(self):
        """The header is gone from disk; the typedef it used to supply is not."""
        repo = BigRepo.shared()
        repo.reset()
        self._mutate(repo)
        touched, _defined, _total, err = CDA.changed_scope("HEAD", repo.root)
        self.assertIsNone(err)
        self.assertIn("include/types.h", touched)
        seeds = CDA.changed_type_names("HEAD", touched, repo.root)
        self.assertIn("tdef_handle", seeds)

    def test_a_deleted_symbols_file_still_names_the_rows_it_removed(self):
        """The configuration half of the same rule."""
        repo = BigRepo.shared()
        repo.reset()
        (repo.root / "config" / "arm9" / "symbols.txt").unlink()
        repo.write("README.md", "fixture, touched\n")
        total, err = CDA.changed_paths("HEAD", repo.root)
        self.assertIsNone(err)
        self.assertIn("config/arm9/symbols.txt", total)
        names, paths = CDA.changed_config_symbols("HEAD", total, repo.root)
        self.assertEqual(paths, ["config/arm9/symbols.txt"])
        self.assertIn("cfg_other_0", names)

    def test_a_deleted_SOURCE_is_still_out_of_scope(self):
        """The carve-out that stays. A vanished definition is a name that no longer
        resolves, which is `check_references.py`'s question. Control: unchanged."""
        repo = BigRepo.shared()
        repo.reset()
        (repo.root / "src" / "filler_0001.c").unlink()
        repo.write("README.md", "fixture, touched\n")
        total, err = CDA.changed_paths("HEAD", repo.root)
        self.assertIsNone(err)
        self.assertNotIn("src/filler_0001.c", total)


class DeletionOnlyDiffTests(unittest.TestCase):
    """#3294 deleted one workflow file and changed nothing else. Every row was a `D`
    that `_paths_of` does not keep, so the work list came back empty. The run then
    failed as "a base ref that resolved to nothing", although the base resolved
    fine. The fixture's README.md exists to step around this; these tests
    deliberately do not touch it."""

    def test_a_deletion_only_diff_is_nothing_to_check(self):
        """FAILS before the fix: rc 1, "the diff against HEAD is EMPTY"."""
        repo = BigRepo.shared()
        repo.reset()
        (repo.root / "README.md").unlink()
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)
        self.assertIn("every one a deletion", out)

    def test_a_deleted_source_alone_is_nothing_to_check_either(self):
        """The carve-out above, reached with no other change beside it."""
        repo = BigRepo.shared()
        repo.reset()
        (repo.root / "src" / "filler_0001.c").unlink()
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)
        self.assertIn("every one a deletion", out)

    def test_a_deleted_header_alone_is_still_scanned(self):
        """A deletion the gate DOES read never reaches the new exit. It stays in the
        work list and is scanned as before."""
        repo = BigRepo.shared()
        repo.reset()
        (repo.root / "include" / "types.h").unlink()
        rc, out = repo.run_main(["--changed", "HEAD", "--list"])
        self.assertEqual(rc, 1, out)
        self.assertNotIn("every one a deletion", out)
        self.assertIn("src/tdef_user.c", out)

    def test_a_diff_with_no_rows_is_still_an_unresolved_base(self):
        """Control: the guard the new exit sits beside is unchanged."""
        repo = BigRepo.shared()
        repo.reset()
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 1, out)
        self.assertNotIn("every one a deletion", out)


class BomTests(unittest.TestCase):
    """A UTF-8 BOM is not part of the first token.

    `\\ufefftypedef unsigned short u16;` does not match `^typedef\\b`, so the typedef
    that opens `src/func_ov065_021183c8.c` -- the one file in this tree with a BOM --
    reached the declarator parser.

    HONEST LABEL: unlike the four classes above, these two pass on the parser as it was.
    The BOM was latent there because an uninitialised declarator was dropped before
    anything looked at it; the moment `int target;` became a definition it turned into a
    definition of a symbol called `u16`, which is how it was found. They guard a
    regression this branch introduced and then fixed, not one the review reported.
    """

    def test_a_typedef_behind_a_BOM_is_still_a_typedef(self):
        decls, defs, _u = CDA.parse_file(
            "src/x.c", "﻿typedef unsigned short u16;\n", {})
        self.assertEqual([d.symbol for d in defs], [])
        self.assertEqual([d.symbol for d in decls], [])

    def test_the_one_real_file_with_a_BOM_defines_no_type_name(self):
        rel = "src/func_ov065_021183c8.c"
        path = REPO / rel
        if not path.exists():
            self.skipTest("%s is not in this tree" % rel)
        self.assertEqual(path.read_bytes()[:3], b"\xef\xbb\xbf")
        _d, defs, _u = CDA.parse_file(
            rel, path.read_text(encoding="utf-8", errors="replace"),
            CDA.scalar_typedefs(REPO))
        self.assertEqual([d.symbol for d in defs if d.symbol in ("u8", "u16")], [])


class StaticMemberTests(unittest.TestCase):
    """A static member has no `this`, and its DEFINITION cannot say so.

    C++ forbids repeating `static` on an out-of-line definition, so `fBase_c
    *dBase_c::Spawn(u32, fBase_c *, int, int)` is character-for-character what a
    non-static member's definition looks like; the keyword survives only in the class
    body. The tool prepended a `this` to every out-of-line member it saw, which
    invented a fifth parameter for `dBase_c::Spawn` and billed three correct
    four-argument declarations for an arity disagreement.

    THE DEFECT WAS ALWAYS THERE. Before `dBase_c::Spawn`'s definition gained an
    `@symbol` marker the tool could not recover its linker name at all, so it went to
    `orphans` and claimed nothing. The marker only made the phantom visible, and any
    file that gains one over a static member would hit it again.

    BOTH DIRECTIONS ARE TESTED, and the second one is the one that matters: the
    implicit `this` has to keep being added for a NON-static member, because that is
    what keeps roughly 3,000 correct flat externs of real members out of the report. A
    fix that simply stopped adding it would pass the first test here and silently
    switch two thirds of the gate off.
    """

    HEADER = (
        "struct dBase_c {\n"
        "    void AfterInitResources(u32 vfSuccess);\n"
        "    static struct fBase_c *Spawn(u32 id, struct fBase_c *parent,\n"
        "                                 int a, int b);\n"
        "};\n")

    SPAWN_DEF = (
        '#include "types.h"\n'
        "// @symbol _ZN7dBase_c5SpawnEjP7fBase_cii\n"
        "struct fBase_c *dBase_c::Spawn(u32 id, struct fBase_c *parent,\n"
        "                               int a, int b)\n"
        "{\n"
        "    (void)id; (void)a; (void)b;\n"
        "    return parent;\n"
        "}\n")

    def _tree(self, t):
        t.write("include/dBase_c.h", self.HEADER)
        t.write("src/ActorDerived.cpp", self.SPAWN_DEF)

    # ------------------------------------------------ direction 1: no phantom

    def test_a_static_member_definition_gets_no_this(self):
        _findings, _d, defs, _files = build(self._tree)
        rec = [d for d in defs
               if d.symbol == "_ZN7dBase_c5SpawnEjP7fBase_cii"][0]
        self.assertFalse(rec.is_member)
        self.assertEqual(rec.flat_params(),
                         ("unsigned int", "fBase_c *", "int", "int"))

    def test_a_flat_four_argument_declaration_of_it_agrees(self):
        def tree(t):
            self._tree(t)
            t.write("src/shard.c",
                    '#include "types.h"\n'
                    "extern struct fBase_c *_ZN7dBase_c5SpawnEjP7fBase_cii(\n"
                    "    u32 a, struct fBase_c *b, int c, int d);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN7dBase_c5SpawnEjP7fBase_cii"), [])

    def test_a_five_argument_declaration_of_it_is_now_the_wrong_one(self):
        """The phantom is gone, not inverted: 5 against 4 is still reported."""
        def tree(t):
            self._tree(t)
            t.write("src/shard.c",
                    '#include "types.h"\n'
                    "extern struct fBase_c *_ZN7dBase_c5SpawnEjP7fBase_cii(\n"
                    "    void *thiz, u32 a, struct fBase_c *b, int c, int d);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN7dBase_c5SpawnEjP7fBase_cii"),
                         [("arity", "src/shard.c", "5", "4")])

    # -------------------------- direction 2: the regression that matters most

    def test_a_non_static_member_definition_still_gets_its_this(self):
        _findings, _d, defs, _files = build(self._tree_with_instance_member)
        rec = [d for d in defs
               if d.symbol == "_ZN7dBase_c18AfterInitResourcesEj"][0]
        self.assertTrue(rec.is_member)
        self.assertEqual(rec.flat_params(), ("<this>", "unsigned int"))

    def _tree_with_instance_member(self, t):
        self._tree(t)
        t.write("src/AfterInit.cpp",
                '#include "types.h"\n'
                "// @symbol _ZN7dBase_c18AfterInitResourcesEj\n"
                "void dBase_c::AfterInitResources(u32 vfSuccess)\n"
                "{\n    (void)vfSuccess;\n}\n")

    def test_a_flat_declaration_of_it_missing_the_this_is_still_reported(self):
        def tree(t):
            self._tree_with_instance_member(t)
            t.write("src/shard.c",
                    '#include "types.h"\n'
                    "extern void _ZN7dBase_c18AfterInitResourcesEj(u32 a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN7dBase_c18AfterInitResourcesEj"),
                         [("arity", "src/shard.c", "1", "2")])

    def test_a_flat_declaration_of_it_writing_the_this_out_agrees(self):
        def tree(t):
            self._tree_with_instance_member(t)
            t.write("src/shard.c",
                    '#include "types.h"\n'
                    "extern void _ZN7dBase_c18AfterInitResourcesEj(\n"
                    "    void *thiz, u32 a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN7dBase_c18AfterInitResourcesEj"), [])

    def test_one_class_flips_one_member_and_not_its_sibling(self):
        """The paired control. Same header, same class, same definition file."""
        def tree(t):
            t.write("include/dBase_c.h", self.HEADER)
            t.write("src/both.cpp",
                    '#include "types.h"\n'
                    "// @symbol _ZN7dBase_c18AfterInitResourcesEj\n"
                    "void dBase_c::AfterInitResources(u32 v)\n{\n    (void)v;\n}\n"
                    "// @symbol _ZN7dBase_c5SpawnEjP7fBase_cii\n"
                    "struct fBase_c *dBase_c::Spawn(u32 id, struct fBase_c *p,\n"
                    "                               int a, int b)\n"
                    "{\n    (void)id; (void)a; (void)b;\n    return p;\n}\n")
        _findings, _d, defs, _files = build(tree)
        flags = {d.symbol: d.is_member for d in defs}
        self.assertFalse(flags["_ZN7dBase_c5SpawnEjP7fBase_cii"])
        self.assertTrue(flags["_ZN7dBase_c18AfterInitResourcesEj"])


class StaticMemberIndexTests(unittest.TestCase):
    """What the index reads, and the three things it must not confuse with it.

    `static` means three different things in C++ and only one of them is a static
    member: at file scope it is internal linkage, inside a function body it is a local
    with static storage, and inside a class body it is "no `this`". The index is a
    brace-scope walk for that reason, not a regex for the keyword.
    """

    def index(self, files):
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            for rel, text in files.items():
                t.write(rel, text)
            return CDA.static_member_index(t.root)

    def test_a_static_member_is_indexed_static(self):
        idx = self.index({"include/w.h":
                          "struct Widget {\n    static int Make(int a);\n};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.STATIC_MEMBER)

    def test_a_plain_member_is_indexed_instance(self):
        idx = self.index({"include/w.h":
                          "struct Widget {\n    int Make(int a);\n};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.INSTANCE_MEMBER)

    def test_an_access_label_does_not_hide_the_keyword(self):
        """`private:` carries no `;`, so it glues itself to the next member."""
        idx = self.index({"include/w.h":
                          "class Widget {\n"
                          "private:\n"
                          "    static int Hidden(void);\n"
                          "public:\n"
                          "    static int Shown(void);\n"
                          "};\n"})
        self.assertEqual(idx[("Widget", "Hidden")], CDA.STATIC_MEMBER)
        self.assertEqual(idx[("Widget", "Shown")], CDA.STATIC_MEMBER)

    def test_a_static_free_function_at_file_scope_is_not_a_member(self):
        """Internal linkage, which is what line ~1144 of the tool already handles."""
        idx = self.index({"include/w.h":
                          "static int Helper(int a);\n"
                          "struct Widget {\n    int Make(int a);\n};\n"})
        self.assertEqual([k for k in idx if k[1] == "Helper"], [])
        self.assertEqual(idx[("Widget", "Make")], CDA.INSTANCE_MEMBER)

    def test_a_declaration_inside_a_member_body_does_not_reach_the_class(self):
        """One brace deeper is a function body, and its contents are not members."""
        idx = self.index({"include/w.h":
                          "struct Widget {\n"
                          "    static int Total(void) { int Leak(void);"
                          " return Leak(); }\n"
                          "};\n"})
        self.assertEqual(idx[("Widget", "Total")], CDA.STATIC_MEMBER)
        self.assertNotIn(("Widget", "Leak"), idx)

    def test_an_anonymous_body_does_not_lend_members_to_its_enclosing_class(self):
        idx = self.index({"include/w.h":
                          "struct Widget {\n"
                          "    struct { int Anon(void); } u;\n"
                          "    static int Real(void);\n"
                          "};\n"})
        self.assertEqual(idx[("Widget", "Real")], CDA.STATIC_MEMBER)
        self.assertNotIn(("Widget", "Anon"), idx)

    def test_a_nested_class_is_keyed_on_the_inner_name(self):
        """`A::B::f` is a member of B, and B is what the definition spells."""
        idx = self.index({"include/w.h":
                          "struct Outer {\n"
                          "    struct Inner { static int Make(int a); };\n"
                          "    int Make(int a);\n"
                          "};\n"})
        self.assertEqual(idx[("Inner", "Make")], CDA.STATIC_MEMBER)
        self.assertEqual(idx[("Outer", "Make")], CDA.INSTANCE_MEMBER)

    def test_a_class_body_in_a_source_file_is_not_indexed(self):
        """HEADERS ONLY. A class re-declared inside one shard is that shard's
        private reconstruction, as likely to be a guess as the extern beside it."""
        idx = self.index({"src/shard.cpp":
                          "struct Widget {\n    static int Make(int a);\n};\n"})
        self.assertEqual(idx, {})

    def test_two_different_classes_do_not_contaminate_each_other(self):
        idx = self.index({"include/a.h":
                          "struct Alpha {\n    static int Spawn(int a);\n};\n",
                          "include/b.h":
                          "struct Beta {\n    int Spawn(int a);\n};\n"})
        self.assertEqual(idx[("Alpha", "Spawn")], CDA.STATIC_MEMBER)
        self.assertEqual(idx[("Beta", "Spawn")], CDA.INSTANCE_MEMBER)

    def test_one_class_declared_twice_the_same_way_stays_decisive(self):
        idx = self.index({"include/a.h":
                          "struct Widget {\n    static int Make(int a);\n};\n",
                          "include/b.h":
                          "struct Widget {\n    static int Make(int a);\n};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.STATIC_MEMBER)

    # ------------------------------------------------------------- ambiguity

    def test_two_headers_that_disagree_are_ambiguous(self):
        idx = self.index({"include/a.h":
                          "struct Widget {\n    static int Make(int a);\n};\n",
                          "include/b.h":
                          "struct Widget {\n    int Make(int a);\n};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.AMBIGUOUS_MEMBER)

    def test_an_overload_set_holding_both_kinds_is_ambiguous(self):
        """The index is keyed on the NAME. It cannot tell two overloads apart, and
        the definition's parameter list is not enough to pick one either."""
        idx = self.index({"include/w.h":
                          "struct Widget {\n"
                          "    static int Make(int a);\n"
                          "    int Make(void);\n"
                          "};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.AMBIGUOUS_MEMBER)

    def test_ambiguity_is_sticky(self):
        """A third agreeing declaration does not vote the contradiction away."""
        idx = self.index({"include/a.h":
                          "struct Widget {\n    static int Make(int a);\n};\n",
                          "include/b.h":
                          "struct Widget {\n    int Make(int a);\n};\n",
                          "include/c.h":
                          "struct Widget {\n    int Make(int a);\n};\n"})
        self.assertEqual(idx[("Widget", "Make")], CDA.AMBIGUOUS_MEMBER)


class AmbiguousStaticMemberTests(unittest.TestCase):
    """When the index contradicts itself the definition states NO arity.

    Neither reading is privileged, so the tool claims nothing about the parameter
    count rather than picking a side -- the same choice the docstring makes about
    every other thing it cannot recover ("claiming them is worse than missing them").
    It is NOT silence about everything: a return type still disagrees, which is what
    says this path declines one question rather than switching the symbol off.
    """

    def _tree(self, t):
        t.write("include/a.h",
                "struct Widget {\n    static int Make(int a);\n};\n")
        t.write("include/b.h",
                "struct Widget {\n    int Make(int a);\n};\n")
        t.write("src/Make.cpp",
                '#include "types.h"\n'
                "// @symbol _ZN6Widget4MakeEi\n"
                "int Widget::Make(int a)\n{\n    return a;\n}\n")

    def test_the_definition_declines_to_state_an_arity(self):
        _findings, _d, defs, _files = build(self._tree)
        rec = [d for d in defs if d.symbol == "_ZN6Widget4MakeEi"][0]
        self.assertTrue(rec.this_unknown)
        self.assertIs(rec.flat_params(), CDA.UNSPECIFIED)

    def test_neither_arity_is_billed(self):
        def tree(t):
            self._tree(t)
            t.write("src/one.c", "extern int _ZN6Widget4MakeEi(int a);\n")
            t.write("src/two.c",
                    "extern int _ZN6Widget4MakeEi(void *thiz, int a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN6Widget4MakeEi"), [])

    def test_a_return_type_disagreement_is_still_reported(self):
        def tree(t):
            self._tree(t)
            t.write("src/one.c", "extern void _ZN6Widget4MakeEi(int a);\n")
        findings, _d, _f, _files = build(tree)
        self.assertEqual(kinds(findings, "_ZN6Widget4MakeEi"),
                         [("return", "src/one.c", "void", "int")])

    def test_the_spelling_says_the_this_is_the_unknown_part(self):
        _findings, _d, defs, _files = build(self._tree)
        rec = [d for d in defs if d.symbol == "_ZN6Widget4MakeEi"][0]
        self.assertEqual(rec.spelling(), "int (<this?>, int)")


class StaticMemberScopeTests(unittest.TestCase):
    """The index is built over EVERY header, whatever `collect` was narrowed to.

    A class body is not a declaration of anything this tool collects, so no
    `--changed` scope rule would ever fold `include/dBase_c.h` in for a branch that
    only touched the file DEFINING `dBase_c::Spawn`. Narrow the index with the scan
    and the phantom comes straight back in the narrowed run -- which is the run every
    pull request gets.
    """

    def test_a_narrowed_collect_still_reads_the_class_body(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            t.write("include/dBase_c.h", StaticMemberTests.HEADER)
            t.write("src/ActorDerived.cpp", StaticMemberTests.SPAWN_DEF)
            _files, _decls, defs, _u = CDA.collect(
                t.root, files=["src/ActorDerived.cpp"])
        rec = [d for d in defs
               if d.symbol == "_ZN7dBase_c5SpawnEjP7fBase_cii"][0]
        self.assertFalse(rec.is_member)

    def test_without_an_index_a_member_keeps_the_old_reading(self):
        """`parse_file(..., statics=None)` is the pre-index behaviour, and it is
        what the assertions above are measured against."""
        decls, defs, _u = CDA.parse_file(
            "src/ActorDerived.cpp", StaticMemberTests.SPAWN_DEF, {}, None)
        del decls
        rec = [d for d in defs
               if d.symbol == "_ZN7dBase_c5SpawnEjP7fBase_cii"][0]
        self.assertTrue(rec.is_member)
        self.assertEqual(rec.flat_params()[0], "<this>")


class RealTreeStaticMemberTests(unittest.TestCase):
    """The live fixture: `dBase_c::Spawn` and its non-static sibling, same file.

    `include/dBase_c.h` declares `Spawn` static and `AfterInitResources` virtual, and
    `src/runtime/actor/ActorDerived.cpp` defines both out of line with an `@symbol` marker
    over each. One must lose its `this` and the other must keep it, which no
    whole-file switch can satisfy.
    """

    def setUp(self):
        for rel in ("include/dBase_c.h", "src/runtime/actor/ActorDerived.cpp"):
            if not (REPO / rel).exists():
                self.skipTest("%s is not in this tree" % rel)
        self.index = CDA.static_member_index(REPO)

    def test_the_header_records_Spawn_static(self):
        self.assertEqual(self.index.get(("dBase_c", "Spawn")),
                         CDA.STATIC_MEMBER)
        self.assertEqual(self.index.get(("dBase_c", "AfterInitResources")),
                         CDA.INSTANCE_MEMBER)

    def test_the_real_definitions_split_the_right_way(self):
        rel = "src/runtime/actor/ActorDerived.cpp"
        _d, defs, _u = CDA.parse_file(
            rel, (REPO / rel).read_text(encoding="utf-8", errors="replace"),
            CDA.scalar_typedefs(REPO), self.index)
        by = {d.symbol: d for d in defs}
        spawn = by["_ZN7dBase_c5SpawnEjP7fBase_cii"]
        self.assertFalse(spawn.is_member)
        self.assertEqual(len(spawn.flat_params()), 4)
        after = by["_ZN7dBase_c18AfterInitResourcesEj"]
        self.assertTrue(after.is_member)
        self.assertEqual(after.flat_params()[0], "<this>")

    def test_the_tree_still_reads_most_members_as_instance_members(self):
        """The floor under direction 2. If a change made everything static this
        collapses, and so do the 3,000 flat externs the wildcard `this` protects."""
        verdicts = list(self.index.values())
        self.assertGreater(verdicts.count(CDA.INSTANCE_MEMBER), 1000)
        self.assertGreater(verdicts.count(CDA.STATIC_MEMBER), 50)
        self.assertEqual(verdicts.count(CDA.AMBIGUOUS_MEMBER), 0)


class NativeFreeOverloadTests(unittest.TestCase):
    """Native short/int overloads must not share whichever body was scanned first."""

    def fixture(self, declarations, reverse=False, symbols=()):
        def tree(t):
            bodies = [
                ("src/_Z14ApproachLinearRiii.cpp",
                 "int ApproachLinear(int &x, int target, int step) { return 0; }\n"),
                ("src/_Z14ApproachLinearRsss.cpp",
                 "int ApproachLinear(short &x, short target, short step) { return 1; }\n"),
            ]
            for path, body in bodies:
                t.write(path, body)
            t.write("src/user.cpp", declarations)
            t.symbols(symbols)
        findings, decls, defs, files = build(tree)
        if reverse:
            findings = CDA.disagreements(decls, list(reversed(defs)), set(symbols))
        return findings, decls, defs, files

    def test_both_genuine_overloads_agree_in_either_definition_order(self):
        declarations = ("extern int ApproachLinear(int &, int, int);\n"
                        "extern int ApproachLinear(short &, short, short);\n")
        for reverse in (False, True):
            findings, _, _, _ = self.fixture(declarations, reverse=reverse)
            self.assertEqual(findings, [])

    def test_typedef_equivalence_selects_the_short_overload(self):
        findings, _, _, _ = self.fixture(
            "extern int ApproachLinear(s16 &, s16, s16);\n")
        self.assertEqual(findings, [])

    def test_wrong_return_is_compared_to_the_selected_definition(self):
        findings, _, _, _ = self.fixture(
            "extern void ApproachLinear(short &, short, short);\n")
        self.assertEqual([(f["kind"], f["got"], f["want"]) for f in findings],
                         [("return", "void", "int")])
        self.assertEqual(findings[0]["ref_file"],
                         "src/_Z14ApproachLinearRsss.cpp")

    def test_unmatched_parameter_types_still_report(self):
        findings, _, _, _ = self.fixture(
            "extern int ApproachLinear(int &, short, int);\n")
        self.assertEqual([f["kind"] for f in findings], ["param"])
        self.assertEqual(findings[0]["got"], "#2 short")

    def test_wrong_arity_still_reports(self):
        findings, _, _, _ = self.fixture("extern int ApproachLinear(int &);\n")
        self.assertEqual([f["kind"] for f in findings], ["arity"])

    def test_c_linkage_does_not_select_a_cpp_overload(self):
        findings, _, _, _ = self.fixture(
            'extern "C" int ApproachLinear(short &, short, short);\n')
        self.assertEqual([f["kind"] for f in findings], ["param"] * 3)

    def test_a_known_c_symbol_still_reports_linkage(self):
        findings, _, _, _ = self.fixture(
            "extern int ApproachLinear(short &, short, short);\n",
            symbols=("ApproachLinear",))
        self.assertIn("linkage", [f["kind"] for f in findings])

    def test_explicit_linker_identity_still_reports_true_parameters(self):
        def tree(t):
            t.write("src/callee.cpp", '// @symbol _Z3fooi\nint foo(int x) { return x; }\n')
            t.write("src/user.c", 'extern int _Z3fooi(short);\n')
        findings, _, _, _ = build(tree)
        self.assertEqual([f["kind"] for f in findings], ["param"])

    def test_reference_pointer_difference_is_not_blanket_suppressed(self):
        findings, _, _, _ = self.fixture(
            "extern int ApproachLinear(int *, int, int);\n")
        self.assertEqual([f["kind"] for f in findings], ["param"])


class CFunctionWithCxxOverloadTests(unittest.TestCase):
    """A C function and a C++ inline overload of its name are two entities.

    The tree's shape: NitroSDK's `VEC_Add` is C, defined in src/engine/fx/FX_vec.c and
    declared `extern "C"` in nitro/fx/fx_vec.h; math/CalcLib.h adds an inline
    `VEC_Add(Vector3 *, ...)` that forwards to it, after the C++ guard closes the
    extern "C" block. Measuring either one against the other's body is comparing
    two different functions.
    """

    SDK_H = ('typedef struct { int x, y, z; } VecFx32;\n'
             '#ifdef __cplusplus\n'
             'extern "C" {\n'
             '#endif\n'
             'void VEC_Add(const VecFx32 *, const VecFx32 *, VecFx32 *);\n'
             '#ifdef __cplusplus\n'
             '}\n'
             '#endif\n')
    OVERLOAD_H = ('#include "fx_vec.h"\n'
                  '#ifdef __cplusplus\n'
                  'inline void VEC_Add(Vector3 *a, Vector3 *b, Vector3 *ab) {\n'
                  '    VEC_Add((const VecFx32 *)a, (const VecFx32 *)b, (VecFx32 *)ab);\n'
                  '}\n'
                  '#endif\n')

    def fixture(self, user_rel=None, user=None, reverse=False, extra=()):
        def tree(t):
            t.write("include/fx_vec.h", self.SDK_H)
            t.write("include/CalcLib.h", self.OVERLOAD_H)
            t.write("src/engine/fx/FX_vec.c",
                    '#include "fx_vec.h"\n'
                    "void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab)\n"
                    "{\n    ab->x = a->x + b->x;\n}\n")
            for rel, text in extra:
                t.write(rel, text)
            if user_rel:
                t.write(user_rel, user)
            t.symbols(["VEC_Add"])
        findings, decls, defs, files = build(tree)
        if reverse:
            findings = CDA.disagreements(decls, list(reversed(defs)), {"VEC_Add"})
        return findings

    def test_the_sdk_declaration_is_not_billed_for_the_overload(self):
        for reverse in (False, True):
            self.assertEqual(self.fixture(reverse=reverse), [])

    def test_a_declaration_of_the_overload_is_not_billed_for_the_c_body(self):
        for reverse in (False, True):
            self.assertEqual(self.fixture(
                "include/user.h", "void VEC_Add(Vector3 *, Vector3 *, Vector3 *);\n",
                reverse=reverse), [])

    def test_a_wrong_return_on_the_SAME_overload_is_still_reported(self):
        for reverse in (False, True):
            findings = self.fixture(
                "include/user.h", "int VEC_Add(Vector3 *, Vector3 *, Vector3 *);\n",
                reverse=reverse)
            self.assertEqual([(f["kind"], f["got"], f["want"], f["ref_file"])
                              for f in findings],
                             [("return", "int", "void", "include/CalcLib.h")])

    def test_a_wrong_return_on_the_C_function_is_still_reported(self):
        for reverse in (False, True):
            findings = self.fixture(
                "src/user.cpp",
                'extern "C" int VEC_Add(const VecFx32 *, const VecFx32 *, VecFx32 *);\n',
                reverse=reverse)
            self.assertEqual([(f["kind"], f["got"], f["want"], f["ref_file"])
                              for f in findings],
                             [("return", "int", "void", "src/engine/fx/FX_vec.c")])

    def test_a_c_declaration_matching_NO_entity_is_still_reported(self):
        for reverse in (False, True):
            findings = self.fixture(
                "src/user.c",
                "typedef struct { int x, y, z; } VecFx32;\n"
                "extern void VEC_Add(const VecFx32 *, const VecFx32 *, int *);\n",
                reverse=reverse)
            self.assertIn(("param", "#3 int *"),
                          [(f["kind"], f["got"]) for f in findings])

    def test_two_C_definitions_are_a_contradiction_not_an_overload_set(self):
        """C cannot overload. A second C-linkage body with another list is a
        defect, not a second entity, so a declaration spelling the stale list
        is not excused by it: it still answers to the established reference."""
        findings = self.fixture(
            "src/user.c", "extern void VEC_Add(int *, int *, int *);\n",
            extra=(("src/VEC_Add_stale.c",
                    "void VEC_Add(int *a, int *b, int *ab) { }\n"),))
        mine = [f for f in findings if f["file"] == "src/user.c"]
        self.assertEqual([(f["kind"], f["got"]) for f in mine],
                         [("param", "#%d int *" % i) for i in (1, 2, 3)])
        self.assertNotIn("src/VEC_Add_stale.c", {f["ref_file"] for f in mine})

    def test_an_ordinary_c_symbol_is_untouched(self):
        """One parameter list means one entity: every mismatch is real."""
        def tree(t):
            t.write("src/f.c", "void f(int *p) { }\n")
            t.write("src/user.c", "extern void f(short *p);\n")
            t.symbols(["f"])
        findings, _, _, _ = build(tree)
        self.assertEqual([(f["kind"], f["got"]) for f in findings],
                         [("param", "#1 short *")])


class MarkedOverloadTests(unittest.TestCase):
    """One file defining an overload set under `@symbol` lines, declared from a header.

    src/ApproachAngle.cpp is that shape: its definitions are keyed by their `_Z`
    names, while a native declaration is keyed by the bare name it spells.
    """

    def fixture(self, header, user=None):
        def tree(t):
            t.write("src/ApproachAngle.cpp",
                    "// @symbol _Z14ApproachLinearRiii\n"
                    "int ApproachLinear(int &x, int target, int step) { return 0; }\n"
                    "// @symbol _Z14ApproachLinearRsss\n"
                    "bool ApproachLinear(short &x, short target, short step) { return 1; }\n")
            t.write("include/CalcLib.h", header)
            if user:
                t.write("src/user.cpp", user)
        findings, _, _, _ = build(tree)
        return findings

    def test_header_reference_overloads_select_their_marked_definitions(self):
        findings = self.fixture("int ApproachLinear(int &, int, int);\n"
                                "bool ApproachLinear(short &, short, short);\n")
        self.assertEqual(findings, [])

    def test_source_overloads_select_their_marked_definitions(self):
        findings = self.fixture("", "int ApproachLinear(int &, int, int);\n"
                                    "bool ApproachLinear(short &, short, short);\n")
        self.assertEqual(findings, [])

    def test_header_wrong_return_is_compared_to_the_selected_definition(self):
        findings = self.fixture("int ApproachLinear(int &, int, int);\n"
                                "int ApproachLinear(short &, short, short);\n")
        self.assertEqual([(f["kind"], f["got"], f["want"]) for f in findings],
                         [("return", "int", "bool")])

    def test_header_without_a_reference_keeps_unknown_linkage(self):
        decls, _, _ = CDA.parse_file(
            "include/CalcLib.h", "int ApproachLinear(int *, int, int);\n", {})
        self.assertFalse(CDA._cxx_linkage(decls[0]))
        decls, _, _ = CDA.parse_file(
            "include/CalcLib.h", "int ApproachLinear(int &, int, int);\n", {})
        self.assertTrue(CDA._cxx_linkage(decls[0]))


class NativeDestructorTests(unittest.TestCase):
    """Source syntax and a precisely mapped direct Arm ABI entry stay distinct."""

    def inspect(self, declaration, variant="D1", owner="Widget", mark=None):
        symbol = mark or "_ZN%d%s%sEv" % (len(owner), owner, variant)
        def tree(t):
            t.write("include/Widget.h", "struct Widget { Widget(); ~Widget(); };\n")
            t.write("src/native.cpp", "// @symbol %s\n%s::~%s() {}\n" %
                    (symbol, owner, owner))
            t.write("src/caller.cpp", 'extern "C" ' + declaration % symbol + ';\n')
        findings, decls, defs, _ = build(tree)
        return findings, defs

    def test_source_sentinel_and_real_receiver(self):
        findings, defs = self.inspect("Widget *%s(Widget *)")
        self.assertEqual(findings, [])
        self.assertEqual(defs[0].ret, "<destructor Widget>")
        self.assertTrue(defs[0].is_member)
        self.assertEqual(defs[0].flat_params(), ("<this>",))

    def test_complete_and_base_direct_entries_return_receiver(self):
        for variant in ("D1", "D2"):
            for signature in ("Widget *%s(Widget *)", "void *%s(void *)"):
                with self.subTest(variant=variant, signature=signature):
                    self.assertEqual(self.inspect(signature, variant)[0], [])

    def test_nonpointer_or_wrong_typed_result_still_fails(self):
        for result in ("int", "float", "void", "Other *", "const Widget *"):
            with self.subTest(result=result):
                rows, _ = self.inspect(result + " %s(Widget *)")
                self.assertEqual([r['kind'] for r in rows], ['return'])

    def test_missing_or_extra_lifecycle_arguments_still_fail(self):
        for params in ("void", "Widget *, int"):
            with self.subTest(params=params):
                rows, _ = self.inspect("Widget *%s(" + params + ")")
                self.assertIn('arity', [r['kind'] for r in rows]); self.assertTrue(all(r['kind'] in ('arity', 'mangled') for r in rows))

    def test_nonpointer_receiver_still_fails(self):
        for receiver in ("int", "float"):
            with self.subTest(receiver=receiver):
                rows, _ = self.inspect("Widget *%s(" + receiver + ")")
                self.assertEqual([r['kind'] for r in rows], ['param'])
                self.assertIn("implicit this", rows[0]['want'])

    def test_receiver_views_keep_existing_member_compatibility(self):
        # This is the existing <this> policy, not acceptance of these source views.
        for receiver in ("Other *", "const Widget *", "const void *", "Widget **", "Widget &"):
            with self.subTest(receiver=receiver):
                self.assertEqual(self.inspect("Widget *%s(" + receiver + ")")[0], [])

    def test_six_existing_storage_views_do_not_gain_parameter_findings(self):
        examples = (
            ("dBgPi", "dBgPiLoc *", "src/_ZN10dBgCh_Actr16UpdateContinuousEv.cpp"),
            ("dBgPi", "dBgPiLoc *", "src/_ZN10dBgCh_Actr20UpdateExtraContinousEv.cpp"),
            ("dBgPi", "dBgPiLoc *", "src/_ZN10dBgCh_Actr22UpdateContinuousNoLavaEv.cpp"),
            ("dBgPi", "dBgPiRaw *", "src/game/actors/d_a_pg_mthr.cpp"),
            ("dBgCh_Gnd", "RG *", "src/func_ov002_020b94c4.c"),
            ("dBgCh_Gnd", "char *", "src/game/actors/d_a_obj_mario_cap.cpp"),
        )
        for owner, receiver, path in examples:
            symbol = "_ZN%d%sD1Ev" % (len(owner), owner)
            def tree(t):
                t.write("src/native.cpp", "// @symbol %s\n%s::~%s() {}\n" % (symbol, owner, owner))
                linkage = 'extern "C" ' if path.endswith('.cpp') else 'extern '
                t.write(path, linkage + "void %s(%s);\n" % (symbol, receiver))
            with self.subTest(path=path):
                rows, _, _, _ = build(tree)
                # The existing false written result is still reported; neither
                # implicit receiver arity nor its storage view invents another key.
                self.assertEqual([r['kind'] for r in rows], ['return'])

    def test_deleting_destructor_does_not_get_receiver_result_exemption(self):
        self.assertEqual(self.inspect("void %s(Widget *)", "D0")[0], [])
        for result in ("Widget *", "void *", "int"):
            with self.subTest(result=result):
                rows, _ = self.inspect(result + " %s(Widget *)", "D0")
                self.assertEqual([r['kind'] for r in rows], ['return'])
        rows, _ = self.inspect("void %s(Widget *, int)", "D0")
        self.assertIn('arity', [r['kind'] for r in rows]); self.assertTrue(all(r['kind'] in ('arity', 'mangled') for r in rows))

    def test_constructor_uses_its_own_native_abi_inference(self):
        source = '// @symbol _ZN6WidgetC1Ev\nWidget::Widget() {}\n'
        decls, defs, _ = CDA.parse_file("src/native.cpp", source, {})
        self.assertEqual(len(defs), 1)
        self.assertIsNone(CDA._native_destructor_abi(defs[0]))
        self.assertEqual(CDA._native_constructor_abi(defs[0]), ('Widget', 'Widget *'))

    def test_explicit_flat_lifecycle_definition_is_not_overridden(self):
        def tree(t):
            t.write("src/native.cpp", 'extern "C" int _ZN6WidgetD1Ev(void *p) { return 1; }\n')
            t.write("src/caller.cpp", 'extern "C" Widget *_ZN6WidgetD1Ev(Widget *p);\n')
        rows, _, _, _ = build(tree)
        self.assertEqual([r['kind'] for r in rows], ['return'])
        self.assertEqual(rows[0]['want'], 'int')

    def test_thunk_or_wrong_owner_identity_has_no_abi_inference(self):
        for symbol in ('_ZThn4_N6WidgetD1Ev', '_ZN5OtherD1Ev', '_ZN6WidgetD1Ei'):
            with self.subTest(symbol=symbol):
                rows, defs = self.inspect('Widget *%s(Widget *)', mark=symbol)
                # A contradictory marker cannot rename the native owner. There
                # is no definition-backed claim; mangled arity checks may remain.
                self.assertEqual(defs, [])
                self.assertFalse(any(r['basis'] == 'definition' for r in rows))

    def test_ambiguous_unmarked_definition_is_not_adopted(self):
        source = '// @symbol _ZN6WidgetD1Ev\nextern void helper();\nWidget::~Widget() {}\nOther::~Other() {}\n'
        _, defs, _ = CDA.parse_file('src/native.cpp', source, {})
        self.assertEqual(defs, [])

    def test_single_orphan_retains_destructor_metadata(self):
        source = '// @symbol _ZN6WidgetD1Ev\nextern void helper();\nWidget::~Widget() {}\n'
        _, defs, _ = CDA.parse_file('src/native.cpp', source, {})
        self.assertEqual(len(defs), 1)
        self.assertEqual(CDA._native_destructor_abi(defs[0]), ('Widget', 'Widget *'))

    def test_nested_qualified_owner_is_exact(self):
        source = '// @symbol _ZN1N6WidgetD1Ev\nN::Widget::~Widget() {}\n'
        _, defs, _ = CDA.parse_file('src/native.cpp', source, {})
        self.assertEqual(CDA._native_destructor_abi(defs[0]), ('N::Widget', 'N::Widget *'))

    def test_void_parameter_and_exception_specification(self):
        source = '// @symbol _ZN6WidgetD1Ev\nWidget::~Widget(void) throw() {}\n'
        _, defs, _ = CDA.parse_file('src/native.cpp', source, {})
        self.assertEqual(CDA._native_destructor_abi(defs[0]), ('Widget', 'Widget *'))

    def test_unrelated_return_and_linkage_findings_are_preserved(self):
        def tree(t):
            t.symbols(['ordinary'])
            t.write('src/ordinary.cpp', 'extern "C" int ordinary(int n) { return n; }\n')
            t.write('src/caller.cpp', 'extern void ordinary(float n);\n')
        rows, _, _, _ = build(tree)
        self.assertEqual({r['kind'] for r in rows}, {'return', 'param', 'linkage'})


class HeaderRedeclarationTests(unittest.TestCase):
    """A branch that ADDS a local declaration of a symbol a header already declares.

    #3091 found local externs of Particle::System::FromUniqueID in several spellings
    while Particle__System.h declared it correctly. The gate is a ratchet: it needs
    an added line AND a rise in the symbol's src/ redeclaration count, so moving
    existing externs (a TU promotion) stays clean."""

    HEADER = "extern void hdr_target(int n);\n"
    USER = '#include "hdr_probe.h"\nvoid hdr_user_body(int n) { hdr_target(n); }\n'

    def _base(self, repo):
        repo.reset()
        repo.write("include/hdr_probe.h", self.HEADER)
        repo.write("src/hdr_user.c", self.USER)
        repo.write("src/hdr_old.c", "extern void hdr_target(int n);\n"
                                    "void hdr_old_body(int n) { hdr_target(n); }\n")
        repo.git("add", "-A")
        repo.git("commit", "-q", "-m", "hdr base")

    def test_a_new_local_copy_of_a_header_declaration_fails(self):
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("src/hdr_new.c", "extern void hdr_target(int n);\n"
                                    "void hdr_new_body(int n) { hdr_target(n); }\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/hdr_new.c:1  hdr_target", out)
        self.assertIn("include/hdr_probe.h", out)

    def test_the_marker_states_the_reason_and_ends_the_finding(self):
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("src/hdr_new.c", "/* local extern: probe */\n"
                                    "extern void hdr_target(int n);\n"
                                    "void hdr_new_body(int n) { hdr_target(n); }\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)
        self.assertIn("no new local redeclarations", out)

    def test_moving_an_existing_local_copy_is_not_new(self):
        """The promotion shape: every moved line is ADDED, the count does not rise."""
        repo = BigRepo.shared()
        self._base(repo)
        repo.git("mv", "src/hdr_old.c", "src/hdr_moved.c")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)

    def test_a_c_file_is_not_sent_to_a_header_no_c_file_includes(self):
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("src/hdr_user.c", "void hdr_user_body(int n) { (void)n; }\n")
        repo.write("src/hdr_new.c", "extern void hdr_target(int n);\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertIn("no new local redeclarations", out)

    def test_a_mangled_copy_of_a_class_member_fails_in_a_cxx_file(self):
        """The FromUniqueID shape: the header declares it inside the class body."""
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("include/hdr_probe.h", self.HEADER +
                   "struct Probe {\n    static int Get(unsigned int id);\n};\n")
        repo.git("add", "-A")
        repo.git("commit", "-q", "-m", "member")
        repo.write("src/hdr_member.cpp",
                   '//cpp\nextern "C" int _ZN5Probe3GetEj(unsigned int id);\n'
                   "int hdr_member_body() { return _ZN5Probe3GetEj(1); }\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 1, out)
        self.assertIn("_ZN5Probe3GetEj", out)
        self.assertIn("include/hdr_probe.h", out)

    def test_a_member_behind_the_fix12_wall_is_exempt(self):
        """Passing Fix12<int> by value costs the caller bytes (6az), so a local
        scalar declaration is the only spelling that reproduces. Replayed on #3062's
        MaterialChanger::SetFile, this was the one false positive in 25 merges."""
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("include/hdr_probe.h", self.HEADER +
                   "struct Probe {\n    static int Set(Fix12<int> v);\n};\n")
        repo.git("add", "-A")
        repo.git("commit", "-q", "-m", "member")
        repo.write("src/hdr_member.cpp",
                   '//cpp\nextern "C" int _ZN5Probe3SetE5Fix12IiE(int v);\n')
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertIn("no new local redeclarations", out)

    def test_an_overload_with_another_arity_does_not_answer(self):
        repo = BigRepo.shared()
        self._base(repo)
        repo.write("include/hdr_probe.h", self.HEADER +
                   "struct Probe {\n    static int Get(unsigned int id, int n);\n};\n")
        repo.git("add", "-A")
        repo.git("commit", "-q", "-m", "member")
        repo.write("src/hdr_member.cpp",
                   '//cpp\nextern "C" int _ZN5Probe3GetEj(unsigned int id);\n')
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertIn("no new local redeclarations", out)

    def _renamed_base(self, repo):
        repo.reset()
        repo.write("config/probe/symbols.txt",
                   "hdr_old_name kind:function(arm,size=0x4) addr:0x02000000\n")
        repo.write("include/hdr_probe.h", "extern void hdr_old_name(int n);\n")
        repo.write("src/hdr_user.c", '#include "hdr_probe.h"\n'
                                     "void hdr_user_body(int n) { hdr_old_name(n); }\n")
        repo.write("src/hdr_old.c", "extern void hdr_old_name(int n);\n"
                                    "void hdr_old_body(int n) { hdr_old_name(n); }\n")
        repo.git("add", "-A")
        repo.git("commit", "-q", "-m", "renamed base")

    def _rename(self, repo):
        for rel in ("config/probe/symbols.txt", "include/hdr_probe.h",
                    "src/hdr_user.c", "src/hdr_old.c"):
            path = repo.root / rel
            repo.write(rel, path.read_text(encoding="utf-8")
                       .replace("hdr_old_name", "hdr_new_name"))

    def test_renaming_a_symbol_does_not_make_its_existing_copies_new(self):
        """A rename rewrites every local copy, so each copy is an ADDED line and
        the new name's base count is 0. The base count follows the symbols.txt
        row at the same address back to the old name."""
        repo = BigRepo.shared()
        self._renamed_base(repo)
        self._rename(repo)
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 0, out)
        self.assertIn("no new local redeclarations", out)

    def test_a_rename_does_not_hide_a_new_copy(self):
        repo = BigRepo.shared()
        self._renamed_base(repo)
        self._rename(repo)
        repo.write("src/hdr_new.c", "extern void hdr_new_name(int n);\n"
                                    "void hdr_new_body(int n) { hdr_new_name(n); }\n")
        rc, out = repo.run_main(["--changed", "HEAD"])
        self.assertEqual(rc, 1, out)
        self.assertIn("src/ redeclarations 1 -> 2", out)


class NativeConstructorAndWrapperTests(unittest.TestCase):
    def inspect(self, declaration, variant="C1", owner="Widget", init="", between=""):
        name = owner.split("::")[-1]
        symbol = "_ZN" + "".join(str(len(p)) + p for p in owner.split("::")) + variant + "Ev"
        def tree(t):
            t.write("src/native.cpp", "// @symbol %s\n%s%s::%s()%s {}\n" %
                    (symbol, between, owner, name, init))
            t.write("src/caller.cpp", 'extern "C" ' + declaration % symbol + ';\n')
        rows, decls, defs, _ = build(tree)
        return rows, defs

    def test_complete_and_base_constructor_have_receiver_and_pointer_result(self):
        for variant in ("C1", "C2"):
            for signature in ("Widget *%s(Widget *)", "void *%s(void *)"):
                with self.subTest(variant=variant, signature=signature):
                    rows, defs = self.inspect(signature, variant)
                    self.assertEqual(rows, [])
                    self.assertEqual(defs[0].ret, "<constructor Widget>")
                    self.assertEqual(defs[0].flat_params(), ("<this>",))

    def test_constructor_wrong_results_are_not_silenced(self):
        for result in ("void", "int", "float", "Other *", "const Widget *"):
            with self.subTest(result=result):
                rows, _ = self.inspect(result + " %s(Widget *)")
                self.assertEqual([r['kind'] for r in rows], ['return'])
                self.assertEqual(rows[0]['basis'], 'definition')

    def test_missing_extra_and_scalar_receiver_still_fail(self):
        for params, expected in (("void", "arity"), ("Widget *, int", "arity"), ("int", "param")):
            with self.subTest(params=params):
                rows, _ = self.inspect("Widget *%s(" + params + ")")
                self.assertIn(expected, [r['kind'] for r in rows])

    def test_nested_icon_constructor_has_the_full_owner(self):
        rows, defs = self.inspect("dScEntry_c::icon_c *%s(dScEntry_c::icon_c *)", owner="dScEntry_c::icon_c")
        self.assertEqual(rows, [])
        self.assertEqual(defs[0].symbol, "_ZN10dScEntry_c6icon_cC1Ev")
        self.assertEqual(CDA._native_constructor_abi(defs[0]), ("dScEntry_c::icon_c", "dScEntry_c::icon_c *"))

    def test_initializer_and_orphan_adoption_preserve_native_identity(self):
        for init in (" : p(0)", " : Base(), p(0), n(1)", " throw() : p(0)"):
            with self.subTest(init=init):
                rows, defs = self.inspect("Widget *%s(Widget *)", init=init, between="extern void helper();\n")
                self.assertEqual(rows, [])
                self.assertEqual(CDA._native_constructor_abi(defs[0]), ("Widget", "Widget *"))

    def test_no_constructor_identity_is_invented_for_wrong_marks(self):
        for mark in ("_ZN5OtherC1Ev", "_ZN6WidgetC3Ev", "_ZThn4_N6WidgetC1Ev", "_ZN6WidgetC1Ei"):
            with self.subTest(mark=mark):
                source = "// @symbol " + mark + "\nWidget::Widget() {}\n"
                _, defs, _ = CDA.parse_file("src/native.cpp", source, {})
                self.assertEqual(defs, [])

    def test_parameterized_constructor_remains_outside_nullary_inference(self):
        _, defs, _ = CDA.parse_file("src/native.cpp", "// @symbol _ZN6WidgetC1Ei\nWidget::Widget(int value) {}\n", {})
        self.assertFalse(any(CDA._native_constructor_abi(d) for d in defs))

    def test_explicit_flat_constructor_contract_is_not_overridden(self):
        def tree(t):
            t.write("src/native.cpp", 'extern "C" int _ZN6WidgetC1Ev(void *p) { return 1; }\n')
            t.write("src/caller.cpp", 'extern "C" Widget *_ZN6WidgetC1Ev(Widget *p);\n')
        rows, _, defs, _ = build(tree)
        self.assertEqual([r['kind'] for r in rows], ['return'])
        self.assertEqual(rows[0]['want'], 'int')
        self.assertIsNone(CDA._native_constructor_abi(defs[0]))

    def test_force_wrapper_never_becomes_element_destructor(self):
        for separator in ("", "extern void helper();\n"):
            source = ("// @symbol _ZN7Vector3D1Ev\n"
                      "struct Vector3_ForceDestructor { Vector3 v[2]; ~Vector3_ForceDestructor(); };\n"
                      + separator + "Vector3_ForceDestructor::~Vector3_ForceDestructor() {}\n")
            with self.subTest(separator=separator):
                _, defs, _ = CDA.parse_file("src/native.cpp", source, {})
                self.assertFalse(any(d.symbol == "_ZN7Vector3D1Ev" for d in defs))

    def test_wrong_mark_does_not_erase_a_real_separate_definition(self):
        def tree(t):
            t.write("src/wrapper.cpp", "// @symbol _ZN6WidgetD1Ev\nOther::~Other() {}\n")
            t.write("src/native.cpp", "// @symbol _ZN6WidgetD1Ev\nWidget::~Widget() {}\n")
            t.write("src/caller.cpp", 'extern "C" int _ZN6WidgetD1Ev(Widget *);\n')
        rows, _, defs, _ = build(tree)
        self.assertEqual(len(defs), 1)
        self.assertEqual([r['kind'] for r in rows], ['return'])
        self.assertEqual(rows[0]['ref_file'], 'src/native.cpp')

    def test_ambiguous_orphans_do_not_acquire_a_constructor_mark(self):
        text = "// @symbol _ZN6WidgetC1Ev\nextern void helper();\nWidget::Widget() {}\nOther::Other() {}\n"
        _, defs, _ = CDA.parse_file("src/native.cpp", text, {})
        self.assertEqual(defs, [])

    def test_real_constructor_and_force_wrapper_fixtures(self):
        examples = (("src/engine/model/d_ext_model.cpp", "_ZN17dExtSimpleModel_cC1Ev", "dExtSimpleModel_c"),
                    ("src/game/stages/d_s_entry_methods.cpp", "_ZN10dScEntry_c6icon_cC1Ev", "dScEntry_c::icon_c"))
        for rel, symbol, owner in examples:
            with self.subTest(path=rel):
                text = (REPO / rel).read_text(encoding="utf-8")
                _, defs, _ = CDA.parse_file(rel, text, {})
                found = [d for d in defs if d.symbol == symbol]
                self.assertEqual(len(found), 1)
                self.assertEqual(CDA._native_constructor_abi(found[0]), (owner, owner + " *"))
        for owner, rel in (("Vector3", "src/engine/view/d_camera_dtor.cpp"),
                           ("Vector3s", "src/runtime/actor/d_actor.cpp")):
            symbol = "_ZN%d%sD1Ev" % (len(owner), owner)
            _, defs, _ = CDA.parse_file(rel, (REPO / rel).read_text(encoding="utf-8"), {})
            self.assertFalse(any(d.symbol == symbol for d in defs))


class IncludedInlineDestructorTests(unittest.TestCase):
    def inspect(self, header='struct Widget { ~Widget() {} };\n',
                declaration='Widget *_ZN6WidgetD1Ev(Widget *)',
                symbol='_ZN6WidgetD1Ev', carrier=None, extra=None):
        if carrier is None:
            carrier = ('// @symbol ' + symbol + '\n#include "Widget.h"\n'
                       'struct Wrapper { Widget a[2]; ~Wrapper(); };\n'
                       'Wrapper::~Wrapper() {}\n')
        def tree(t):
            t.write('include/Widget.h', header)
            t.write('src/carrier.cpp', carrier)
            if declaration:
                t.write('src/caller.cpp', 'extern "C" ' + declaration + ';\n')
            if extra:
                extra(t)
        return build(tree)

    def test_actual_header_body_and_location_supply_the_native_definition(self):
        rows, _, defs, _ = self.inspect('\n\nstruct Widget {\n    ~Widget() {}\n};\n')
        self.assertEqual(rows, [])
        self.assertEqual(len(defs), 1)
        self.assertEqual((defs[0].file, defs[0].line), ('include/Widget.h', 4))
        self.assertEqual(CDA._native_destructor_abi(defs[0]), ('Widget', 'Widget *'))

    def test_both_direct_variants_accept_typed_and_opaque_receiver_results(self):
        for variant in ('D1', 'D2'):
            for result, receiver in (('Widget *', 'Widget *'), ('void *', 'void *')):
                symbol = '_ZN6Widget' + variant + 'Ev'
                with self.subTest(variant=variant, result=result):
                    self.assertEqual(self.inspect(symbol=symbol, declaration=result + symbol + '(' + receiver + ')')[0], [])

    def test_inline_body_does_not_waive_wrong_results_or_real_receiver_findings(self):
        for declaration, expected in (
                ('void _ZN6WidgetD1Ev(Widget *)', 'return'),
                ('int _ZN6WidgetD1Ev(Widget *)', 'return'),
                ('Other *_ZN6WidgetD1Ev(Widget *)', 'return'),
                ('const Widget *_ZN6WidgetD1Ev(Widget *)', 'return'),
                ('Widget *_ZN6WidgetD1Ev(void)', 'arity'),
                ('Widget *_ZN6WidgetD1Ev(Widget *, int)', 'arity'),
                ('Widget *_ZN6WidgetD1Ev(int)', 'param')):
            with self.subTest(declaration=declaration):
                rows = self.inspect(declaration=declaration)[0]
                self.assertIn(expected, [r['kind'] for r in rows])
                self.assertTrue(all(r['basis'] == 'definition' or r['kind'] == 'mangled' for r in rows))

    def test_marker_alone_never_invents_a_body(self):
        for header in ('struct Widget { ~Widget(); };',
                       'struct Widget { virtual ~Widget() = 0; };',
                       'struct Widget { ~Widget() = default; };',
                       'struct Other { ~Other() {} };', ''):
            with self.subTest(header=header):
                self.assertEqual(self.inspect(header)[2], [])

    def test_unincluded_or_transitively_included_body_is_not_adopted(self):
        carriers = ('// @symbol _ZN6WidgetD1Ev\n',
                    '// @symbol _ZN6WidgetD1Ev\n#include <Widget.h>\n',
                    '// @symbol _ZN6WidgetD1Ev\n#include HEADER\n',
                    '// @symbol _ZN6WidgetD1Ev\n#include "Bridge.h"\n')
        for carrier in carriers:
            with self.subTest(carrier=carrier):
                self.assertEqual(self.inspect(carrier=carrier, extra=lambda t: t.write('include/Bridge.h', '#include "Widget.h"\n'))[2], [])

    def test_no_marker_multiple_markers_wrong_owner_thunks_and_d0_remain_outside(self):
        for marker in ('', '// @symbol _ZN6WidgetD1Ev\n// @symbol _ZN6WidgetD2Ev\n',
                       '// @symbol _ZN5OtherD1Ev\n', '// @symbol _ZThn4_N6WidgetD1Ev\n',
                       '// @symbol _ZN6WidgetD0Ev\n', '// @symbol _ZN6WidgetC1Ev\n',
                       '// @symbol _ZN6WidgetD1Ei\n', '// @symbol _ZN06WidgetD1Ev\n'):
            with self.subTest(marker=marker):
                self.assertEqual(self.inspect(carrier=marker + '#include "Widget.h"\n')[2], [])

    def test_quoted_local_header_shadows_include_directory(self):
        rows, _, defs, _ = self.inspect(extra=lambda t: t.write('src/Widget.h', 'struct Other { ~Other() {} };\n'))
        self.assertEqual(defs, [])

    def test_relative_direct_header_has_real_provenance(self):
        rows, _, defs, _ = self.inspect(carrier='// @symbol _ZN6WidgetD1Ev\n#include "../include/Widget.h"\n')
        self.assertEqual(rows, [])
        self.assertEqual(defs[0].file, 'include/Widget.h')

    def test_c_carrier_never_acquires_cpp_inline_definition(self):
        def tree(t):
            t.write('include/Widget.h', 'struct Widget { ~Widget() {} };\n')
            t.write('src/carrier.c', '// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n')
        self.assertEqual(build(tree)[2], [])

    def test_actual_nested_class_owner_is_preserved(self):
        header='struct Outer { struct Widget { ~Widget() {} }; };\n'
        symbol='_ZN5Outer6WidgetD1Ev'
        rows, _, defs, _ = self.inspect(header, 'Outer::Widget *' + symbol + '(Outer::Widget *)', symbol)
        self.assertEqual(rows, [])
        self.assertEqual(CDA._native_destructor_abi(defs[0]), ('Outer::Widget', 'Outer::Widget *'))
        self.assertEqual(self.inspect(header)[2], [])

    def test_namespace_template_union_and_local_class_are_not_guessed(self):
        for header in ('namespace N { struct Widget { ~Widget() {} }; }',
                       'template<class T> struct Widget { ~Widget() {} };',
                       'union Widget { ~Widget() {} };',
                       'inline void f() { struct Widget { ~Widget() {} }; }'):
            with self.subTest(header=header):
                self.assertFalse(any(d.symbol == '_ZN6WidgetD1Ev' for d in self.inspect(header)[2]))

    def test_guarded_cpp_body_is_collected_but_not_unknown_conditional(self):
        header=('#ifndef WIDGET_H\n#define WIDGET_H\nstruct Widget {\n'
                '#ifdef __cplusplus\n~Widget() {}\n#endif\n};\n#endif\n')
        self.assertEqual(len(self.inspect(header)[2]), 1)
        for header in ('#if PLATFORM\nstruct Widget { ~Widget() {} };\n#endif\n',
                       'struct Widget {\n#if PLATFORM\n~Widget() {}\n#endif\n};\n',
                       '#ifdef UNKNOWN\nstruct Widget { ~Widget() {} };\n#else\nstruct Widget { ~Widget() {} };\n#endif\n'):
            with self.subTest(header=header):
                self.assertEqual(self.inspect(header)[2], [])

    def test_cpp_false_branch_is_not_a_second_definition(self):
        header=('#ifndef __cplusplus\nstruct Widget { int x; };\n#else\n'
                'struct Widget { ~Widget() {} };\n#endif\n')
        self.assertEqual(len(self.inspect(header)[2]), 1)

    def test_inactive_conditional_include_and_comment_include_do_not_prove_visibility(self):
        for include in ('#if 0\n#include "Widget.h"\n#endif\n',
                        '#if PLATFORM\n#include "Widget.h"\n#endif\n',
                        '/*\n#include "Widget.h"\n*/\n'):
            with self.subTest(include=include):
                self.assertEqual(self.inspect(carrier='// @symbol _ZN6WidgetD1Ev\n' + include)[2], [])

    def test_duplicate_class_or_body_is_ambiguous_even_when_text_agrees(self):
        for header in ('struct Widget { ~Widget() {} }; struct Widget { ~Widget() {} };',
                       'struct Widget { ~Widget() {} ~Widget() {} };',
                       '#if PLATFORM\nstruct Widget { ~Widget() {} };\n#endif\nstruct Widget { ~Widget() {} };'):
            with self.subTest(header=header):
                self.assertEqual(self.inspect(header)[2], [])

    def test_two_direct_headers_cannot_both_supply_owner(self):
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n#include "Other.h"\n'
        extra=lambda t: t.write('include/Other.h', 'struct Widget { ~Widget() {} };\n')
        self.assertEqual(self.inspect(carrier=carrier, extra=extra)[2], [])

    def test_two_carriers_with_different_inline_owner_bodies_are_ambiguous(self):
        def extra(t):
            t.write('include/Other.h', 'struct Widget { ~Widget() {} };\n')
            t.write('src/other.cpp', '// @symbol _ZN6WidgetD1Ev\n#include "Other.h"\n')
        self.assertEqual(self.inspect(extra=extra)[2], [])

    def test_repeated_includes_or_carriers_of_same_body_are_deduplicated(self):
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n#include "Widget.h"\n'
        self.assertEqual(len(self.inspect(carrier=carrier, extra=lambda t: t.write('src/other.cpp', carrier))[2]), 1)

    def test_macro_owner_has_no_assumed_identity(self):
        for header in ('#define Widget Other\nstruct Widget { ~Widget() {} };',
                       'struct Widget { ~Widget() {} };\n#define Widget Other\n'):
            with self.subTest(header=header):
                self.assertEqual(self.inspect(header)[2], [])
        carrier='// @symbol _ZN6WidgetD1Ev\n#define Widget Other\n#include "Widget.h"\n'
        self.assertEqual(self.inspect(carrier=carrier)[2], [])

    def test_sibling_and_transitive_macro_headers_can_rename_the_owner(self):
        for macro_body in ('#define Widget Other\n', '#include "rename.h"\n'):
            def extra(t):
                t.write('include/context.h', macro_body)
                t.write('include/rename.h', '#define Widget Other\n')
            carrier='// @symbol _ZN6WidgetD1Ev\n#include "context.h"\n#include "Widget.h"\n'
            with self.subTest(macro_body=macro_body):
                self.assertEqual(self.inspect(carrier=carrier, extra=extra)[2], [])

    def test_unknown_external_macro_or_missing_include_context_is_not_trusted(self):
        for include in ('#include <stddef.h>\n', '#include HEADER\n', '#include "missing.h"\n'):
            carrier='// @symbol _ZN6WidgetD1Ev\n' + include + '#include "Widget.h"\n'
            with self.subTest(include=include):
                self.assertEqual(self.inspect(carrier=carrier, extra=lambda t: t.write('include/stddef.h', '#define Widget Other\n'))[2], [])

    def test_rom_target_excludes_host_include_but_selector_redefinition_poisons_it(self):
        header='#ifdef _MSC_VER\n#include <stddef.h>\n#endif\nstruct Widget { ~Widget() {} };\n'
        self.assertEqual(len(self.inspect(header)[2]), 1)
        for prefix in ('#define _MSC_VER 1\n', '#undef _MSC_VER\n'):
            with self.subTest(prefix=prefix):
                self.assertEqual(self.inspect(prefix + header)[2], [])
                carrier='// @symbol _ZN6WidgetD1Ev\n' + prefix + '#include "Widget.h"\n'
                self.assertEqual(self.inspect(header, carrier=carrier)[2], [])
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "selector.h"\n#include "Widget.h"\n'
        self.assertEqual(self.inspect(header, carrier=carrier, extra=lambda t: t.write('include/selector.h', '#define _MSC_VER 1\n'))[2], [])

    def test_predefined_header_guard_suppresses_the_candidate_body(self):
        header='#ifndef WIDGET_H\n#define WIDGET_H\nstruct Widget { ~Widget() {} };\n#endif\n'
        for prefix in ('#define WIDGET_H\n', '#include "context.h"\n'):
            carrier='// @symbol _ZN6WidgetD1Ev\n' + prefix + '#include "Widget.h"\n'
            with self.subTest(prefix=prefix):
                self.assertEqual(self.inspect(header, carrier=carrier, extra=lambda t: t.write('include/context.h', '#define WIDGET_H\n'))[2], [])
        self.assertEqual(len(self.inspect(header)[2]), 1)

    def test_cpp_selector_redefinition_or_undefinition_poison_assumed_mode(self):
        header='struct Widget {\n#ifdef __cplusplus\n~Widget() {}\n#endif\n};\n'
        for prefix in ('#undef __cplusplus\n', '#define __cplusplus 1\n'):
            carrier='// @symbol _ZN6WidgetD1Ev\n' + prefix + '#include "Widget.h"\n'
            with self.subTest(prefix=prefix):
                self.assertEqual(self.inspect(header, carrier=carrier)[2], [])
                self.assertEqual(self.inspect(prefix + header)[2], [])

    def test_real_flat_or_out_of_line_definition_is_not_overridden(self):
        for source, result in (('extern "C" int _ZN6WidgetD1Ev(Widget *) { return 1; }\n', 'int'),
                               ('// @symbol _ZN6WidgetD1Ev\nWidget::~Widget() {}\n', 'Widget *')):
            with self.subTest(source=source):
                rows, _, defs, _ = self.inspect(declaration='void _ZN6WidgetD1Ev(Widget *)', extra=lambda t: t.write('src/actual.cpp', source))
                self.assertEqual(len(defs), 1)
                self.assertEqual(defs[0].file, 'src/actual.cpp')
                self.assertEqual(rows[0]['want'], result)

    def test_changed_carrier_and_header_expand_scope_to_opaque_callers(self):
        with tempfile.TemporaryDirectory() as tmp:
            t = Tree(tmp)
            t.write('include/Widget.h', 'struct Widget { ~Widget() {} };\n')
            t.write('src/carrier.cpp', '// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n')
            t.write('src/caller.cpp', 'extern "C" int _ZN6WidgetD1Ev(void *);\n')
            def git(*args):
                return subprocess.run(['git', *args], cwd=t.root, check=True, capture_output=True, text=True)
            git('init', '-q'); git('config', 'user.email', 'test@example.invalid'); git('config', 'user.name', 'Test')
            git('add', '.'); git('commit', '-qm', 'fixture')
            for path, text in (('src/carrier.cpp', '// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n// changed\n'),
                               ('include/Widget.h', 'struct Widget { ~Widget() { int n = 0; } };\n')):
                with self.subTest(path=path):
                    git('checkout', '--', '.')
                    t.write(path, text)
                    touched, defined, _, error = CDA.changed_scope('HEAD', t.root)
                    self.assertIsNone(error)
                    self.assertIn('_ZN6WidgetD1Ev', defined)
                    findings, decls, _, _ = t.run()
                    scope=set(touched) | {d.file for d in decls if d.symbol in defined}
                    self.assertTrue(any(r['file'] == 'src/caller.cpp' and r['kind'] == 'return' for r in findings if r['file'] in scope))

    def test_renamed_carrier_keeps_old_marker_in_changed_scope(self):
        with tempfile.TemporaryDirectory() as tmp:
            t=Tree(tmp)
            padding=''.join('// unchanged carrier context %d\n' % i for i in range(30))
            t.write('src/carrier.cpp', '// @symbol _ZN6WidgetD1Ev\n#include "Widget.h"\n' + padding)
            def git(*args):
                return subprocess.run(['git', *args], cwd=t.root, check=True, capture_output=True, text=True)
            git('init', '-q'); git('config', 'user.email', 'test@example.invalid'); git('config', 'user.name', 'Test')
            git('add', '.'); git('commit', '-qm', 'fixture')
            (t.root/'src/carrier.cpp').unlink()
            t.write('src/new.cpp', '// @symbol _ZN5OtherD1Ev\n#include "Other.h"\n' + padding)
            git('add', '-A')
            touched, defined, _, error=CDA.changed_scope('HEAD', t.root)
            self.assertIsNone(error)
            self.assertTrue({'_ZN6WidgetD1Ev', '_ZN5OtherD1Ev'} <= defined, repr((touched, defined)))

    def test_include_inside_source_scope_never_claims_a_global_owner(self):
        for body in ('namespace N {\n#include "Widget.h"\n}\n',
                     'struct Outer {\n#include "Widget.h"\n};\n',
                     'extern "C" {\n#include "Widget.h"\n}\n',
                     '#if PLATFORM\nnamespace N {\n#endif\n#include "Widget.h"\n#if PLATFORM\n}\n#endif\n'):
            with self.subTest(body=body):
                self.assertFalse(any(d.symbol == '_ZN6WidgetD1Ev' for d in self.inspect(carrier='// @symbol _ZN6WidgetD1Ev\n' + body)[2]))
        carrier='// @symbol _ZN6WidgetD1Ev\nstruct Other { int n; };\n#include "Widget.h"\n'
        self.assertEqual(len(self.inspect(carrier=carrier)[2]), 1)

    def test_line_spliced_preprocessor_context_is_not_inferred(self):
        for prefix in ('#define ' + chr(92) + '\n_MSC_VER 1\n',
                       '#undef ' + chr(92) + '\n__cplusplus\n',
                       '#define Macro(x) x + ' + chr(92) + '\n1\n'):
            carrier='// @symbol _ZN6WidgetD1Ev\n' + prefix + '#include "Widget.h"\n'
            with self.subTest(prefix=prefix):
                self.assertEqual(self.inspect(carrier=carrier)[2], [])
                self.assertEqual(self.inspect(prefix + 'struct Widget { ~Widget() {} };\n')[2], [])

    def test_sibling_header_cannot_transfer_scope_into_a_candidate_include(self):
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "open.h"\n#include "Widget.h"\n}\n'
        self.assertEqual(self.inspect(carrier=carrier, extra=lambda t: t.write('include/open.h', 'namespace N {\n'))[2], [])
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "open.h"\n#include "Widget.h"\n'
        self.assertEqual(self.inspect(carrier=carrier, extra=lambda t: t.write('include/open.h', '#if PLATFORM\nnamespace N {\n#else\n}\n#endif\n'))[2], [])

    def test_macros_used_in_code_cannot_manufacture_unseen_owner_scope(self):
        carrier='// @symbol _ZN6WidgetD1Ev\n#include "scope.h"\nBEGIN_NS\n#include "Widget.h"\nEND_NS\n'
        extra=lambda t: t.write('include/scope.h', '#define BEGIN_NS namespace N {\n#define END_NS }\n')
        self.assertEqual(self.inspect(carrier=carrier, extra=extra)[2], [])
        header='#define BEGIN_NS namespace N {\n#define END_NS }\nBEGIN_NS\nstruct Widget { ~Widget() {} };\nEND_NS\n'
        self.assertEqual(self.inspect(header)[2], [])

    def test_real_vector_carriers_reference_inline_header_bodies(self):
        # Locate the inline destructors rather than pinning line numbers, so an
        # edit elsewhere in types.h does not fail this test.
        lines=(REPO / 'include/types.h').read_text(encoding='utf-8').splitlines()
        def dtor_line(owner):
            hits=[i + 1 for i, text in enumerate(lines) if text.strip() == '~%s() {}' % owner]
            self.assertEqual(len(hits), 1, owner)
            return hits[0]
        # daPly parses new Vector3[50] before the empty bodies, so ~Vector3() {}
        # lives under #ifdef VECTOR3_DECLARE_STRUCTORS. An unknown conditional
        # is not a body. d_camera_dtor.cpp still owns the symbol and must not
        # pick that branch up. Vector3s stays an ordinary inline carrier.
        dtor_line('Vector3')
        self.assertIn('#ifdef VECTOR3_DECLARE_STRUCTORS', (REPO / 'include/types.h').read_text(encoding='utf-8'))
        _, _, conditional, _ = CDA.collect(REPO, ['src/engine/view/d_camera_dtor.cpp'])
        self.assertEqual([d for d in conditional if d.symbol == '_ZN7Vector3D1Ev'], [])
        owner, line = 'Vector3s', dtor_line('Vector3s')
        _, _, defs, _ = CDA.collect(REPO, ['src/runtime/actor/d_actor.cpp'])
        symbol = '_ZN%d%sD1Ev' % (len(owner), owner)
        found = [d for d in defs if d.symbol == symbol]
        self.assertEqual(len(found), 1)
        self.assertEqual((found[0].file, found[0].line), ('include/types.h', line))
        self.assertEqual(CDA._native_destructor_abi(found[0]), (owner, owner + ' *'))


if __name__ == "__main__":
    unittest.main(verbosity=2)
