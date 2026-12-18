# Star Control 3's `SC3.EXE`, rebuilt from C (sc3re dos version)

**A research project that reconstructs the 1996 DOS game *Star Control 3* as C, one
function at a time, and proves the reconstruction by rebuilding `SC3.EXE` byte for byte
with the compiler the game was built with — Watcom C/C++ 10.0a.**

This is the DOS half of the Star Control 3 reverse-engineering project (the portable
re-implementation lives in the companion repository, `sc3re-portable`). The repository
contains **no game data**: you bring your own copy of *Star Control 3*, and the tools
cut that copy into object modules, compile the reconstructed C, and link a new
executable in which every reconstructed function replaces the original one.

| | |
|---|---|
| what | the reconstructed C of the game (`src/`), the tools that build and check it (`Tools/rebuild/`), the tables those tools read (`data/rebuild/`), and the decompiler's map of the whole executable (`src_reconstructed/`) |
| compiler | **Watcom C/C++ 10.0a** — `wcc386 -otxn -s -4r` for the code, `wlink` for the link, both driven under DOSBox-X |
| result | `build/SC3.EXE` — the original executable with the reconstructed functions put back, **byte for byte** |
| checked by | your own `SC3.EXE`: function by function, then as a whole image |

## What "rebuilt" means

1. `build.py` compiles every `src/*.c` with `wcc386` (in DOSBox-X).
2. Every public function of every compiled object is compared with the original's
   bytes; the report says which of them matched.
3. `delink.py` cuts your own `SC3.EXE` into object modules — one per function plus the
   data — with every address turned into a relocation, so any module can be replaced.
4. The compiled modules replace the original's ranges (with `--only-matching`, only the
   ones that match byte for byte); `wlink` links them, the result is compared with the
   original, and the original DOS/4GW loader is bound → `build/SC3.EXE`.

## What you need

* **Your own copy of *Star Control 3*** — the `SC3.EXE` of the DOS release. Nothing is
  downloaded, and no part of the game is shipped here.
* **Watcom C/C++ 10.0a** — the compiler that produced the original binary. It is **not
  included** and is not redistributed here; point `WATCOM_ROOT` at the folder that
  contains `WATCOM\` (`BINB\WCC386.EXE`, `BIN\WLINK.EXE`, `H\`).
* **DOSBox-X** — runs the compiler and the linker (`DOSBOX` names the binary;
  `dosbox-x` on `PATH` is found too).
* **Python 3.11+** — the build scripts. `build.py` needs no packages;
  `permute.py` and `equiv.py` need `capstone` (and `unicorn`).

## Build

From the repository root, in cmd.exe (or PowerShell):

```bat
set SC3_ROOT=G:\path\to\games        :: the folder that CONTAINS sc3_game\SC3.EXE
set WATCOM_ROOT=G:\path\to\watcom10  :: the folder that CONTAINS WATCOM\
set DOSBOX=C:\DOSBox-X\dosbox-x.exe

py Tools\rebuild\build.py            :: compile, compare, relink -> build\SC3.EXE
```

`SC3_ROOT` defaults to the repository root (then it reads `.\sc3_game\SC3.EXE`);
`DOSBOX` may be omitted when `dosbox-x` is on `PATH`.  A successful run ends with

```
IDENTICAL IMAGE -> ...\build\SC3.EXE
```

Everything compiled goes to `build/`, which is never committed: the rebuilt executable
is for local verification and must not be distributed.

Options: `--compile-only` (compile and compare, do not link), `--only-matching`
(replace only the modules that match byte for byte), `-v`.

## Layout

| path | what is there |
|---|---|
| `src/` | the reconstructed C: 433 files with the original modules under DOS 8.3 names, the shared headers, and `names.csv` (addresses → names).  `src/wip/` holds drafts that do not match yet.  `src/README.md` is the per-file state table |
| `Tools/rebuild/` | `build.py` (the build), `delink.py`/`omf.py`/`le.py`/`lecmp.py` (the cut, the linker input, the image), `disasm.py`, `try.py`, `permute.py`, `equiv.py`, `variants.py`, `search.py`, `split.py`, `hints.py`, `protos.py`, `structs.py`, `progress.py`, `todo.py` …  `README.md` describes each tool |
| `data/rebuild/` | what the tools read: function boundaries and names, the call/jump references, the named data addresses, the recovered module boundaries — addresses, sizes and names only |
| `src_reconstructed/` | the per-function decompilation of the whole executable: the map you find a function in.  Not buildable — a navigation reference |
| `docs/` | the research documentation: the LE image and its fixups, the data formats (`.PIC`, `.Q`, `SC3STR.DAT`, audio), the game's subsystems, and the whole Melee battle system.  Start at `docs/README.md` |

## Working on a function

`Tools/rebuild/README.md` is the manual; the short loop is:

```bat
py Tools\rebuild\disasm.py 0x30840          :: the original with names
py Tools\rebuild\try.py src\<file>.c <name> :: compile that one file, show its status
py Tools\rebuild\progress.py                :: how much of the game's code matches
```

The goal is byte identity.  `src/README.md` lists, module by module, what matches and
what is still a draft, with the compiler habits noticed along the way — they are the
vocabulary of this kind of reconstruction.

## Legal

This is a non-commercial research project. It contains **no files from the game**: no
`SC3.EXE`, no artwork, audio, text or save files, and no dump of the game's code —
`src/` is C written by the contributors that compiles to the same machine code, and
`src_reconstructed/` is a per-function study of the game's code. The rebuilt executable
is made from your own copy on your own machine and must not be distributed. The game
itself belongs to its rightsholders. The full statement is in [`LEGAL.md`](LEGAL.md).

Code: MIT ([`LICENSE`](LICENSE)). Documentation: CC BY 4.0 ([`LICENSE-docs`](LICENSE-docs)).

## Authors

* **[sas1024](https://github.com/sas1024)**
* **[AphexSign](https://github.com/AphexSign)**

## Acknowledgements

* The [old-games.ru](http://www.old-games.ru/) community.
* The Watcom C/C++ and DOSBox-X authors, and the `retrokit` reverse-engineering toolchain
  (Apache-2.0), which produced the analysis this reconstruction started from.
