# X-Men: Next Dimension decompilation (Europe, SLES-50898)

A byte-matching decompilation of **X-Men: Next Dimension**, PlayStation 2, the European release as it was sold. The game is written in C++, most of it in the style of C.

**Progress: 2,364 of 2,413 functions** of the game's own code compile to the original's bytes, 99.66% of 988,616 bytes. The other 49 (3,404 bytes) are assembly in the original, most of them for the vector unit; they stand in `src/` as assembly, are identical, and aren't counted. No function is open, and the constants, tables and texts of all files agree as well.

**This executable has no names, no types and no debug info.** An American build of 2002-07-07 has all of them, and [its decompilation](https://github.com/lemiur/xmen-next-dimension-usa-decomp) was the start of this one: each function here was assigned to the American one that it comes from, and took its name, parameters and types from there, as far as the code of this release still fits them. The European game is some months younger: 710 functions have changed, and 230 are new.

- A function without an American counterpart is called `func_` with its address. It has no invented name; the comment above it says what it does.
- `// our name` marks what was named for this project: new locals, members, variables and constants.
- `guess` in a comment marks what the code doesn't prove. In 17 functions it is more than a meaning: the original shows that something stood at a place, but not what. NOTES.md, "Accepted forms", lists them with the evidence.
- `// BUG:` marks mistakes of the original. They are kept.

**The game was never run from this source.** Functions are compared one by one; there is no link step, and no complete executable is built.

No executable, picture, sound or other file of the game is in this repository, and neither is a compiler. You need your own copy of the game. The texts and tables that stand in the code are here, because the source doesn't match without them. They belong to their owners. This is an unofficial project, not connected with the game's developer or publishers.

## Setup

1. Put the game's executable, `SLES_508.98` from the disc, in `orig/`. `orig/README.md` has its size and SHA-1.
2. Get `ee-gcc2.95.3-114` from the release "compilers" of [decompme/compilers](https://github.com/decompme/compilers), and put it in a folder of its name under `~/ps2-compilers` in WSL. It is SN Systems' GCC, for Windows. Three programs of `lib/gcc-lib/ee/2.95.3/` are used:

   | | SHA-1 |
   |---|---|
   | `cc1plus.exe`, the compiler | `17519b301da3cb84c38ad5e03c93113dd7a6a5ae` |
   | `cpp.exe`, the preprocessor | `6d72d9372826f323749386ee75a8456a5b17f70a` |
   | `ps2eeas.exe`, the assembler | `74d8d0752c323e6a81217dbfc7f61f226e83d919` |

   For another place, change "compilers" in `config/toolchain.json`, or set `HH_COMPILERS` in both Windows and WSL. The scripts are written for Windows and run the compilers in WSL, which starts SN's Windows programs as they are; plain Linux isn't tested.
3. Build the C tools with the host `gcc` in WSL: `wsl.exe -e make -C tools`. They go to `build/bin/`.
4. `python tools/build.py --types`: all 6,025 layout checks must pass, and 2,316 of 2,316 functions must get their mangled name.
5. `python tools/compare.py` (two to four minutes) must say `2364 of 2413 functions match` and `49 more are assembly in the original, and identical`, and end with exit code 0. `wsl.exe -e build/bin/rules` must report 0 [match] findings.

You need Python 3.9 or later. `pip install capstone` adds instruction text to the listings.

The American project isn't needed for any of this. Some tools compare with it, and want it beside this folder; see "With the American build". `rules` says at its start that it leaves out what it would compare with it.

## Working on a function

```
python tools/show.py -i AnimationMovementBodge          # the original's instructions, with the names of what they use
python tools/show.py XMen3/SOURCE/Gamecode/arcade.cpp   # a file's variables and functions, in order
python tools/compare.py                                 # the gate: build what changed and compare everything
```

The C tools run in WSL. From PowerShell, put `wsl.exe -e` in front:

```
build/bin/match PhysicsGroupArray::GetGroupNode         # compile, compare, and show what differs by statement (-a: every instruction)
build/bin/match XMen3/SOURCE/Gamecode/arcade.cpp        # one line for each function in the file
build/bin/near InitPlayer1SuperBars                     # near-twins of a function in this game (half a minute)
build/bin/rules                                         # check src/ against the source rules (exit code 1: a [match] rule is broken)
```

- A function has two names: the readable one, `VarLink::DistributeVarLists`, and the compiler's mangled one, `DistributeVarLists__7VarLinki`. The tools take both.
- Besides MATCH and DIFFERS there are ASM: identical, and assembly in the original; OPEN: identical, but a name in it has no known address yet; WAITS: identical, with a form that isn't decided. `CONSTANTS` and `DECLARE` lines are about the constants and variables of a file as a whole.
- To use another source folder: `match -s DIR`; `HH_SRC` for `near` and `rules`; `HH_SRC` and `HH_BUILD` for `compare.py`; `HH_INCLUDE` for another `include/`. `HH_JOBS` limits the parallel jobs.

A function counts as matched when its length and every instruction are identical, and every address points at the same function, variable or constant as in the original. It must also pass the [match] rules (`rules`).

## With the American build

`include/types.h`, `functions.h`, `globals.h` and most tables of `config/` are written by tools, from the American project and the hand-written tables of `config/` that say what has changed. To write them again, or to see a function of both releases side by side, put the American project beside this folder as `xmen-decomp`, set it up by its own README, its executable included, and run its `python tools/extract.py`. `rules` then also checks locals and types against its debug info. The tools and tables call the American build "the sister".

```
python tools/show.py AnimationMovementBodge             # both functions, statement by statement: what is the same, what has changed (-d: only the differences)
python tools/show.py -s AnimationMovementBodge          # the American instructions, with source lines and variables
python tools/data.py g_Boss_Match                       # the definition of a variable or table with the values that this release has
python tools/extract.py                                 # write the headers and tables again
python tools/build.py --sister                          # compile the American source both ways (about 1 GB in build/sister), then
wsl.exe -e build/bin/assign                             #   work out again which function is which
wsl.exe -e build/bin/assign 0x0013D338                  #   or tell why one function has its name
```

## What this release does differently

From reading both sources, not from playing.

| | American build of 2002-07-07 | this release |
|---|---|---|
| picture | 60 pictures a second | 50 a second with 256 lines, set at the start of `main`. In a fight every sixth step isn't drawn, so the game keeps its 60 steps a second. Menus and panel stand at other heights, and the films have a set of their own |
| health | 46,080 points; a hit takes twice its damage | 30,000 points; a hit takes its damage once (`update_kill_meter`) |
| getting health back | 15 points a step, at once | 5 a step, and only when nothing was lost for 120 steps (`Control`) |
| long combos | a table for the number of hits | each hit counts a tenth of the full damage less than the one before, down to a tenth. An attack that hits several times counts once, and further ones of this kind have 60, 30 and 15% |
| supers | an extra row of directions could strengthen one (smi.cpp, switched off) | gone |
| texts in a fight | | short ones such as "throw break" slide in at the player's side (`func_00164A98`) |
| running | straight to the opponent, or away | where the fighter looks |
| controllers | | shake the harder the more damage a hit does (`func_0013D280`); a message stops the menus while one is missing (`func_001E44C8`) |
| computer's player | | new code for meeting attacks and throws (`func_00106E98`, `func_00107928`) |
| choosing a fighter | | costume and health are chosen in steps of their own (`func_001E2B48`, `func_001E26A8`); a random choice of fighter and arena runs through the numbers |
| arenas in the menu | 22 | 20 |
| things to unlock | | a list of all films, pictures, costumes, fighters and arenas, with what has to be done for each (`g_Assets`), saved on the memory card |
| a secret | | right, right, left, left, down, up, circle with L1 held unlocks everything (`func_001EAEA0`) |
| end of the arcade mode | a film for each fighter | a picture with a voice, or a film for the sentinels and Bastion (`func_001360C8`) |
| loading a fight | | shows pictures of the arena and both fighters (unnamed_001EB0A8.cpp) |
| when nobody plays | | the intro film and a fight between two computer players, in turn (unnamed_00113C30.cpp) |
| drawing | lights for 16 objects | for 32; the shadow of a fighter is drawn through a grid that lies on the floor (`func_0019D278`) |
| messages for the developers | printed | `printf` does nothing |

## Which files

`src/` is the original's `C:/Projects/`: `XMen3/SOURCE/Gamecode/arcade.cpp`, `PS2/Renderer/Character/ps2render.cpp`. `XMen3` is the game's own folder; `PS2`, `Paradox` and `Tools` have what draws, plays and loads. The names of the files come from the American build and from the texts of asserts. Six have none, and are called `unnamed_` with an address. An inline function of a header stands in that header; its class stands in `include/types.h`.

**Left out:** the libraries of Sony and of C.

## Compiler

| | |
|---|---|
| Compiler | SN Systems' ProDG for PS2, `ee-gcc2.95.3-114` (`cc1plus.exe`), C++ |
| Assembler | SN's own, `ps2eeas.exe` of the same release |
| Preprocessor | `cpp.exe` of the same release |
| Flags | `-g -G0 -fno-exceptions -fconserve-space -mvu0-use-vf0-vf31`, with `-O2` for 152 files with functions and `-O0` for 35 (`config/files.csv`); assembler `-g -G0` |

NOTES.md has the evidence. There are no workarounds in the compiler.

## Layout

| Path | |
|---|---|
| `src/` | the decompiled C++ and the headers with inline functions, in the original's folders |
| `include/types.h`, `functions.h`, `globals.h` | written by `extract.py`: the American ones with this release's changes. Don't edit |
| `include/library.h` | our macros, and what the game uses of other people's libraries: functions, registers and values. Written by hand |
| `include/names.h` | constants that no debug record has; the first part has names from the texts of the game's asserts. Written by hand |
| `include/header_inline.h`, `wad.h`, `hierarchy.h`, `sixty.h`, `two.h` | stand for headers of the original of which only a trace or a constant is left (NOTES.md). Written by hand |
| `include/common.h` | the compiler's 128-bit types. Written by hand |
| `config/assigned.csv`, `gone.csv`, `assigned_data.csv`, `assigned_by_hand.csv`, `library_names.csv` | which function and variable is which, how sure, and why |
| `config/types_changed.csv`, `enums_changed.csv`, `variables_changed.csv`, `headers_changed.csv` | what is different from the American build, with the functions that show it; `member_votes.csv` and `enum_votes.csv` have the single observations |
| `config/new_functions.csv`, `new_variables.csv`, `new_types.csv`, `places.csv`, `by_hand.csv`, `enums_by_hand.csv`, `enums_from_texts.csv` | prototypes, variables and types that only this release has, and addresses, with the evidence |
| `config/functions.csv`, `files.csv`, `variables.csv`, `symbols.csv` | written by `extract.py` from the tables above |
| `config/original_asm.csv`, `accepted.csv`, `proposed.csv` | functions that were assembly in the original; single places with a form that a rule forbids, each with its evidence; places that aren't decided (none now) |
| `config/checks/` | the proofs that `build.py --types` compiles. Written by `extract.py` |
| `config/toolchain.json`, `game.json` | compiler and flags; the two executables |
| `docs/idioms.md` | which C++ gives which instructions, compiled with this compiler |
| `NOTES.md` | what is known about the game's source and the compiler, and what isn't |
| `AGENTS.md` | the source rules |

## Is the comparison to be trusted?

`build/bin/mutate` plants a mistake in every matching function and compares again. One round over the source (`mutate -s src -n 1 -r 7`) planted 1,778 mistakes. 1,511 of them compiled, and 5 of these still matched. All were read, and none is a hole: they compile to the same code. NOTES.md names them.

`bash tools/selftest.sh`, in WSL (`wsl.exe -e bash tools/selftest.sh`, a few minutes), tests the tools: `compare.py` and `match` must accept the right examples in `tools/tests` and report each planted mistake, and both must say the same about every function of `src/`. With the American project beside this one, the rule checker must also give exactly the 175 findings that the examples in `tools/tests/rules` ask for; without it this part is left out, and the test says so.
The examples have the names and types of the game, but most of their function bodies are made up; they aren't its source.

A match doesn't prove a name, a type that leaves no trace, or a parameter that a function only hands on. Several forms of source can give the same optimised code.

## Credits

The names, and the start of most functions, come from the decompilation of the [American build](https://github.com/lemiur/xmen-next-dimension-usa-decomp). The tools come from there and from the decompilations of [Hard Hitter Tennis](https://github.com/lemiur/hard-hitter-tennis-decomp), Go Go Golf and [XGRA](https://github.com/lemiur/xgra-usa-decomp). The compilers are kept by [decompme](https://github.com/decompme/compilers).
