# Legal notice, licensing and use policy

This project is a **non-commercial, research-oriented reverse-engineering effort**. Its
purpose is to document how the original 1996 DOS game *Star Control 3* works and to
reconstruct the game's own code as C that compiles back to the same machine code, so
that the reconstruction can be checked against the original executable.

It is not a remake, not a distribution of the game, and not a way to obtain the game.

---

## 1. No game resources in this repository

This repository contains **no files from the original game**. Specifically, it does not
contain and will not accept:

| not included | what it is |
|---|---|
| `SC3.EXE`, `*.EXE`, `*.PIF`, `*.DLL` | the game binary and its loaders |
| `*.PIC`, `*.Q`, `*.VOC`, `*.XMI`, `*.FNT`, `*.BMP`, `*.FLC` | artwork, cut-scenes, music, voice, fonts |
| `RESTART.DAT`, `STAR0nn.SAV`, `SC3STR.DAT`, `LEGEND.*` | start-up scenario, save files, text database |
| decoded `*.PNG`, `*.WAV`, `*.MID` | any of the above after decoding/export |
| platform GBD/Ghidra project files, disassembly dumps of the game binary | they embed a copy of the game image |
| patched or relinked EXE builds | any modified copy of the game executable |

Everything that is derived from the game data is **regenerated locally by the
contributor**, from their own legally obtained copy of the game, with the tools in this
repository.

### The exceptions, stated plainly

Four kinds of artefacts are **shipped** rather than regenerated. The first three are the
results of our own analysis — lists of numbers, addresses and names; none of them
reproduces text, story or executable code. The fourth is four frames of the game's own
screens, drawn by the project's own simulator (item 4):

1. **`data/rebuild/*.csv`** — the tables the rebuild tools read (`Tools/rebuild/`):
   function boundaries and names, call/jump references (instruction address, target,
   type, length), named data addresses, recovered module boundaries. Addresses, sizes
   and names only, exported from our Ghidra analysis.
2. **`docs/reverse-engineering/function-index.csv`** and **`calls.txt`** — the inventory
   of the reconstructed tree (address, name, module, file, size, callers, callees) and
   the call graph (`caller -> callee`, addresses and names only).
3. **`src/`** — C source written by the contributors that compiles to the same machine
   code as the original (a reconstruction of the game's code, with the same policy of
   §4 and §6). It contains no strings, data or binary content copied from the
   executable.
4. **`docs/img/*.png`** — four illustrative frames (`colony-screen.png`, `dialog.png`,
   `melee-battle.png`, `system-screen.png`) that the project's own simulator draws from
   a user's own copy of the data. They illustrate the documentation only; the code does
   not read them, the documentation does not depend on them, and they can be
   regenerated or removed at any time.

They ship under the same terms as the documentation, and they will be removed on
request of a rightsholder together with anything else here (see §6).

### The rebuild (`Tools/rebuild/`, `src/`)

`Tools/rebuild/build.py` cuts the contributor's own `SC3.EXE` into object modules,
compiles the C files of `src/` and links a new executable. Every object module, the
linked executable and its DOS/4GW loader are made from the contributor's copy on their
machine and written to `build/`, which is ignored by git: **no part of the executable is
published**, and the tools do nothing without your own copy. The rebuilt executable is
for verification on your own machine and must not be distributed.

## 2. You must own the game

The build needs your own copy of *Star Control 3* (Accolade, 1996). The repository
contains only code and documentation; the tools read the files from a directory you
point them at (`SC3_ROOT`). No game content is packaged, mirrored or downloaded here.

## 3. Rights and ownership

*Star Control*, *Star Control 3* and all related titles, characters, artwork, audio, text
and code are the property of their respective rightsholders. The rights situation of the
franchise is complicated (Accolade, then Atari, then a 2013 asset transfer to Stardock —
see the public record); this project does not claim, and does not attempt to establish,
who owns what.

This project:

* claims **no rights** over the game, its assets, its text or its code;
* is **not affiliated with, endorsed by or sponsored by** any rightsholder;
* **sells nothing** — no sales, no ads, no donations, no paid builds;
* uses game data **only locally**, on the machine of a person who already owns the game,
  and only to verify that the reconstruction matches the original.

## 4. About `src_reconstructed/`

`src_reconstructed/` contains a per-function reconstruction of the game's own code,
produced by decompiling the maintainer's copy of `SC3.EXE` and then normalising the
output into one file per function with a stable name, address and signature. It is
published as a **research artefact** for the study of a 1996 DOS/Watcom title — the same
way a patch note, a disassembly listing or a format specification is published for
interoperability and preservation work.

It is not a redistributable library, it is not a replacement for the game, and it is not
usable to play anything. If you are a rightsholder and you object to it being published,
see §6 — it will be removed on request, without argument.

The decompiler dumps from which it was generated (`sc3_decompiled.c`, `strings.txt`,
extracted LE object blobs, the Ghidra project) are **not** published; they are kept by
the maintainer and can be handed over privately to a contributor who needs them for a
specific research task.

## 5. Third-party software

This repository links to, but does not vendor:

| project | license | role |
|---|---|---|
| Watcom C/C++ 10.0a | commercial (1993-1996) | the compiler the game was built with.  **Not included**; obtain it separately and point `WATCOM_ROOT` at it |
| [DOSBox-X](https://dosbox-x.com/) | GPL-2.0 | runs `wcc386` and `wlink` for the build |
| `retrokit` | Apache-2.0 | headless Ghidra 12.x + LE/LX loader + MCP server used for the original analysis (see `docs/toolchain.md`) |
| [SC3ED](https://github.com/) (Star Control 3 save editor) | GPL-3.0 | third-party save-file offsets used for cross-checking |

Our own code is MIT (see `LICENSE`), our documentation is CC BY 4.0 (see
`LICENSE-docs`). Do not copy GPL or LGPL code from those projects into this repository
without respecting their licenses — reference them instead.

## 6. Takedown policy

If you are a rightsholder — or represent one — and you believe something in this
repository infringes your rights, write to the maintainer (contact: the old-games.ru
project page of this project). Please state the file and the right you believe is
infringed. Content under dispute will be removed from the public repository promptly,
and the remaining material re-checked.

## 7. No warranty

The code and documentation are provided "as is", without warranty of any kind.
Reverse-engineered behaviour may be wrong; `src/README.md` marks every module as a
match or a draft.
