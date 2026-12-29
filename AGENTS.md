# Source rules

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

What counts: every instruction and every address is the original's (`python tools/compare.py`), and `build/bin/rules` has no [match] finding. The aim is source that a programmer of 2002 could have written and that reads well; the bytes are its proof. Every function is written; what can still get better is how it reads, and a change must not lose a match. Ask before you stretch a rule, and before any new setting, macro or odd form.

**This executable has no names, types or lines.** They come from the American build of 2002-07-07 and its decompilation (README.md, "With the American build"), and hold only as far as this executable's code shows them. `src/` stands for itself: it doesn't mention the other build.

- **Compiler and dialect:** SN ProDG `ee-gcc2.95.3-114`, C++ (`cc1plus.exe`), with SN's assembler, `-g -G0 -fno-exceptions -fconserve-space -mvu0-use-vf0-vf31`; 36 files at `-O0`, 159 at `-O2`, those without functions included (column `optimised` of `config/files.csv`). `long` is 64 bits, `long long` 128, pointers and `int` 32, `bool` 4 bytes.
  NOTES.md has the evidence. Compile only through `tools/build.py`, `tools/compare.py` or `match`. If a difference points to the compiler or a flag, report it with the instructions as evidence.
- **No stubs:** a function that isn't finished is simply absent. Nothing that doesn't match stands in `src/`.
- **Commands:** per-function check `build/bin/match NAME` or `match FILE.cpp`; rules `build/bin/rules [FILE.cpp]`; gate `python tools/compare.py` (no function that matched is lost); types `python tools/build.py --types`; after changing a table in `config/`
  `python tools/extract.py`, which needs the American project beside this one; `python tools/show.py NAME` (ours beside the American one, by statement) needs it, too; after changing a tool `bash tools/selftest.sh`, in WSL. The C tools run in WSL: put `wsl.exe -e` in front.
- **Tooling language:** write new tools in C (built with the host `gcc` in WSL). The existing Python scripts stay.
- **`src/` is written by hand.** No tool changes it.

## What the tables say

- **`config/assigned.csv`** says which function is which, how sure, and why. A function that nothing identifies is `func_XXXXXXXX`, a file without a name `unnamed_XXXXXXXX.cpp`. **Don't invent a name for a function.** One that the program's own texts give (an assert has the function's and the file's name) is right.
- **A name says what the function was in the American build.** What it does now comes from its code. If the two don't fit, the assignment may be wrong: report it.
- **A changed structure** gets a row in `config/types_changed.csv` with the functions that show it, a table of another size one in `variables_changed.csv`, a new variable one in `new_variables.csv`, a new function's prototype or another parameter list one in `new_functions.csv`. A type is only as good as the functions that prove it.
- A member whose meaning isn't known is `unknown_1C`, after its place; a parameter is `unknown`.

## Names, numbers, comments

- **Naming style:** functions, methods, parameters, locals, globals, classes, members and enumerations keep the American names, odd spellings and `m_`/`p`/`i` prefixes included. A name of ours is plain, in the style of the file, and marked `// our name`.
- **Constants:** where the type is an enumeration, write its constant (`GROUP_WALL_TYPE`, not 1). Many enumerations have other values here; `include/types.h` has this release's.
  A constant of ours needs proof of its meaning, several places that use it, and `// our name`. A number without proof stays a number. Hardware registers and values of Sony's libraries have the names of Sony's manuals and stand in `include/library.h`.
- **Comments** say what the code means, and are true for this release. No addresses, dates, tool names, history or other builds in `src/`. A guess about the meaning says so: `guess:`. A mistake of the original stays, with a `// BUG:` comment where the code proves it. A local that is set and never read, or that nothing uses, says `// never read` or `// unused`.
- **Banner:** each function has one, and one to three plain sentences where the name doesn't say it all. For a method it has the class:

```
/*
================
PhysicsGroupArray::GetGroupNode

Finds the group with this number in one of the two lists. NULL when there is none
================
*/
```

- **Layout style:** four spaces; every brace of a block of code on a line of its own, `else` and `while` of a `do` too; always braced; `//` comments. Types and tables of values keep the brace at the end of the line. Code lines have at most 150 columns; a statement goes on 8 spaces further in, with `&&` and `||` in front. Functions stand in the order of their addresses.
- **Texts and tables** that the game's own source had are source. Nothing else from the executable stands in the project.

## C++

What this compiler makes of each form is in `docs/idioms.md`. Where two forms give the same instructions, the shorter one is the rule here.

- **Classes** stand only in `include/types.h`, which `tools/extract.py` writes. Change the tables in `config/`, not the file. A structure that only this release has gets a row `add` in `config/types_changed.csv`. Only where two files have different versions of one structure does each declare its own.
- **Methods** are defined as `Class::Method`, in the .cpp file of the original, or `inline` in the header, below the include of types.h, not in the class body.
- **Members** without `this->`. It stays where a local or parameter has the member's name.
- **`this`** is passed on, compared and returned, but not read through a cast: `*(int *) this` and `*(T *) ((char *) this + 4)` are offset casts (R4). A cast to a base or derived class is none.
- **Constructors:** members are set by assignments in the body. Don't write `: Base()` for a base class without arguments.
- **Implicit methods** (default and copy constructor, `operator=`, destructor) are written only where `config/functions.csv` has them as functions of the game, or `config/by_hand.csv` shows an inline one.
- **Virtual functions:** a call goes through the object, `pFile->Load()`. Never index a table by hand. `Class::Method()` on an object is a direct call: only where the original has a direct `jal` and the object isn't a variable of the class itself.
- **Static members** are defined in their file, `Type Class::m_name;`. A static method is called as `Class::Method()`.
- **`const`** only with evidence: a mangled name of the American build, a place in `.rodata`, or a pointer that takes its value from a `const` one. At `-O0` the code shows a `const int` local: it is stored once, and every use has the number instead of a load.
- **Casts** in C style, `(int) f`. Only where C++ asks for one or the value changes.
- **References** where the prototype has one (`float &`). **`bool`** takes `true` and `false`, and is tested as `if (b)`; `b == true` gives other code: only where the original has it.
- `NULL` for pointers, `f()` and not `f(void)`, `Type` and not `struct Type`.
- **Declarations at the top of their block,** in the order of the American function's; a new one where the stack slots put it.
- **Overloads and default arguments:** an argument that equals the default leaves the same code. Write every argument.
- No templates, namespaces, exceptions, `new`, `typeid` or `dynamic_cast`: the game has none.

## Forms that need a decision

A form accepted for one place holds for that place alone. `config/accepted.csv` lists what has been accepted, by the conditions in NOTES.md, "Accepted forms": the original's instructions show it, it was compiled with and without, more natural forms don't match, and it invents least. **`config/proposed.csv` lists the places that still need a decision** (function, form, text, evidence from this executable): such a function is identical, but `compare.py` says WAITS and doesn't count it.
Whoever finds another place proposes an entry there, and explains it in NOTES.md, "Accepted forms". **What the American project accepted doesn't count here by itself.**

- **Other compiler settings** than those above, for the project or for one file. No workarounds.
- **Our own macros** stand in `include/library.h`, marked as our name, and are used only where compiling confirms them: `MEMORY_ALLOC` and `MEMORY_FREE`, `PX_ASSERT`, `ASSERT_M` and `ASSERT` (the C library's), `MENU_LINE` and `MENU_LINE_SMALL`, `WRAP`, `SYNC_P`; ABS, WRAP_ANGLES, WRAP_TWEEN_ANGLE, UNPACK_ANGLES, UNPACK_PLACE (pxAnimate.cpp),
  SWAP_BYTES (PS2Sound.cpp), DEBUG_PRINT (Gameload.cpp); and the seven of `graphlib.h`, which have the names of the functions that they call. A new one needs a decision.
- **`volatile`:** a global or member needs a `// volatile: <evidence>` note, which says what the code does, and an entry. A volatile local is never allowed without an entry of its own: only `padd` in the original's own assert_m, and clp1 and clp2 of Vu0ClipBBoxFast, have one. A hardware register is written with the name of Sony's manual, not as a cast of its address.
- **An empty branch or loop, and code behind a `return` or `break`, in an unoptimised file** (`empty`, `return`): allowed where the original's own instructions show it. Each function needs its entry in `config/accepted.csv`, with the address, the evidence and the number of places, and each place a short comment: `// nothing under this test in the release`, `// nothing in this loop in the release`, `// never reached`. Don't invent what was removed.
  In an optimised file such a form leaves no trace and isn't written, but for a text that is left (`return` with `texts`: PrintStoryInfo).
- **`if (0) { }`,** `do { } while (0)` outside a macro, a statement without effect, `x = x`, a local that is never read, a macro that leaves an empty loop: an entry (`statement` for a statement). A form with several statements is tried without each of them, and what changes nothing goes. A comment that begins with `guess` says what isn't shown.
- **A header of ours that is only there for what it does to the code** (`include/header_inline.h`): `header`, one entry for each file. `rules` compiles each file with and without the include, and the entry counts only while a function matches only with it.
- **`*(int *) &flags`**, a structure of single bits read as one number, and a float or a register of the GS in the same way: `bits` and the number of places. Everywhere else use the members.
- **Single instructions that C can't give** (`sync.l`, `di`, `ei`): through a macro of `include/library.h`.
- **A block of assembly in a C++ function**: only where the original has instructions that C can't give, only for the stretch that has them, with an entry (`asm`). An inline function whose body is assembly stands in its header or in the file that uses it, and needs its entry as well.
- **A function written in assembly as a whole** stands in `src/` as assembly, and `config/original_asm.csv` lists it by its mangled name. It has to be identical, and it isn't counted as matched.
- **Texts that no code reads,** and a variable whose size or type differs in one file: report them, never invent the code.

## What the rules check

`build/bin/rules` prints `FILE:LINE: FUNCTION: RULE [match] or advisory, text`. A [match] finding means that the function doesn't count, whatever its bytes are. An advisory one is a question: fix it, or know why not. "The debug info" in its texts is the American build's.
