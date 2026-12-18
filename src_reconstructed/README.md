# src_reconstructed — a per-function reconstruction of the game's sources

This tree was generated from the Ghidra export `SC3_analysis/decomp/sc3_decompiled.c`
(via `retrokit reexport`) by the script `Tools/srcgen/gen_sources.py`. It is a
**navigation reference, not a buildable game**: function bodies are the
decompiler's output verbatim, but every function lives in its own file, with a
signature, our comments and a link to its address in the original.

```
src_reconstructed/
  include/        sc3.h, sc3_types.h, sc3_globals.h, <module>.h — prototypes
  game/           the game's code by subsystem (dialog, qdecode, video, screens, world, ...)
  game/misc/      unnamed functions, batched — not analysed yet
  INDEX.md        table of contents: module -> files, functions, addresses
  INDEX_FULL.md   the complete "address -> name -> file" list
  curated.manifest  files the generator never overwrites (hand-edited)
```

`lib/` (Miles AIL 3.03 and the Watcom CRT) is **not published** in this
repository: that is third-party code, not the game's own. See `LEGAL.md`.

## Rules

1. **Do not edit files that are not listed in `curated.manifest`** — the next
   generation run overwrites them. To improve a function, first add its path to
   `curated.manifest`, then edit freely.
2. A new finding in the code means a name in `SC3_analysis/notes/names_<module>.csv`,
   then `py -m retrokit reexport SC3_analysis --names SC3_analysis/notes` and
   `py Tools/srcgen/gen_sources.py`. The name then migrates into the tree.
3. The module of a function is decided by the `names_*.csv` file the name came
   from (`names_diplomacy.csv` -> `game/dialog`, and so on); see `NAME_FILE_MODULE`
   in the generator.
4. `FUN_*` files under `game/misc/` and `lib/*/misc/` are unanalysed code; the
   boundaries of the library windows (AIL, CRT) are declared in `LIB_WINDOWS`
   together with the evidence for them.

## Regenerating: read this first

The published tree is **English**. The generator reads the annotations from
`SC3_analysis/notes/names_*.csv`, which in the maintainer's workspace are in
Russian, so a regeneration run **over this tree** would replace the English
comments with Russian ones and shorten the long ones again. In practice:

* run `gen_sources.py` into a scratch directory (`SC3_ROOT` pointing at a copy)
  and port the changes you actually want by hand;
* or protect the files you have edited by adding them to `curated.manifest`
  (a path, or a trailing mask such as `game/dialog/*`);
* the generator itself no longer cuts a comment at the first comma in a CSV row,
  and a prototype note in `include/*.h` gets 200 characters — but that only
  prevents *loss*, not the language change.

## What comes next

Enrichment module by module, starting with the ones we understand best:
`game/qdecode` (Q header layout, decoder state), `game/dialog` (node / list /
choice, clip, voice), then `game/video`, `game/ui`, `game/screens`. For every
function taken on: a struct instead of bare offsets, named parameters, expanded
`CONCAT*` macros, and a reference to the matching section of `docs/`.
