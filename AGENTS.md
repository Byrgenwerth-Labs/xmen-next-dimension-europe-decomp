# Source rules

**Before any code is left out of this project, for whatever reason, the project's owner has to be asked.** That goes for people and for AI agents alike.

What counts: every instruction and every address is the original's (`python tools/compare.py`), and `build/bin/rules` has no [match] finding. The aim is source that a programmer of 2002 could have written and that reads well; the bytes are its proof. Ask before you stretch a rule, and before any new setting, macro or odd form.

- **Compiler and dialect:** SN ProDG `ee-gcc2.95.3-114`, C++ (`cc1plus.exe`), with SN's assembler, `-g -G0 -fno-exceptions`; 56 files at `-O0`, 128 at `-O2` (column `optimised` of `config/files.csv`). `long` is 64 bits, `long long` 128, pointers and
  `int` 32, `bool` 4 bytes. NOTES.md has the evidence. Compile only through `tools/build.py`, `tools/compare.py` or `match`. If a difference points to the compiler or a flag, report it with the
  instructions as evidence.
- **Annotation format:** none for matched functions. There are no stubs: a function that isn't finished is simply absent. Nothing that doesn't match, or that matches only with a form that isn't accepted, stands in `src/`; the best version goes to
  `notes/open/NAME.cpp`, with a paragraph `OPEN:` that says what differs, why it stays open and what was tried.
- **Drafts:** `build/bin/draft NAME` is for the 56 unoptimised files. A draft's `??` marks and the word "draft" go before the function counts.
- **Commands:** (C tools: put `wsl.exe -e` in front) `python tools/show.py NAME`; per-function check `build/bin/match NAME` or `match FILE.cpp`; rules `build/bin/rules [FILE.cpp]` (exit code 0); gate `python tools/compare.py` (exit code 0, and no function that matched is lost); types
  `python tools/build.py --types`; recorded variables and blocks `python tools/records.py FILE.cpp`; after changing a tool `bash tools/selftest.sh`, in WSL.
- **Tooling language:** write new tools in C (built with the host `gcc` in WSL). The existing Python scripts stay.

## Names, numbers, comments

- **Naming style:** recorded. Functions, methods, parameters, locals, globals, classes, members and enumerations are in the debug info and are kept verbatim, odd spellings and `m_`/`p`/`i` prefixes included. A name that no record has is ours: plain, in the
  style of the file, and marked `// our name`. In an optimised file the records leave out locals that the compiler merged or removed.
- **Constants:** where the type is an enumeration, write its constant (`GROUP_WALL_TYPE`, not 1). The game's asserts name 47 constants in their texts; those stand in `include/names.h` and are used wherever the same limit is meant. Otherwise macros left no names: a constant
  of ours needs proof of its meaning, several places that use it, and `// our name`. A number without proof stays a number.
  Hardware registers and values of Sony's libraries have the names of Sony's manuals and stand in `include/library.h`.
- **Comments** say what the code means. No addresses, dates, tool names or history in `src/`: those belong in NOTES.md. A guess about the meaning says so: `guess:`. A mistake of the original stays, with a `// BUG:` comment where the code proves it. A local that is set and never read, or that nothing uses, says `// never read` or `// unused`.
- **Banner:** each function has one, and one to three plain sentences where the name doesn't say it all. For a method it has the class:

```
/*
================
PhysicsGroupArray::GetGroupNode

Finds the group with this number in one of the two lists. NULL when there is none
================
*/
```

- **Layout style:** four spaces; every brace of a block of code on a line of its own, `else` and `while` of a `do` too; always braced; `//` comments. The original had its braces like that: without optimisation the compiler leaves a line record for them (NOTES.md, "More about `-O0`"). Types and tables of values
  keep the brace at the end of the line, as in the generated headers. Code lines have at most 150 columns; a statement goes on 8 spaces further in, with `&&` and `||` in front. How the original broke its lines is unknown. Functions stand in the order of the original's lines, not of their addresses.
- **Texts and tables** that the game's own source had are source. Nothing else from the executable stands in the project.

## C++

What this compiler makes of each form is in `docs/idioms.md`. Where two forms give the same instructions, the shorter one is the rule here.

- **Classes** stand only in `include/types.h`, which `tools/extract.py` writes from the records. Change the script, not the file. The compiler records every class, struct and union, used or not, so one that the records don't have isn't in the source either.
  - Exception: where a file has a version of its own (`FE_TEXTURE_INFO` of InGame_Sprites.cpp), that file declares it.
  - `class` or `struct` as `extract.py` writes it: `class` for a type with methods of its own. The records don't say which word the original had.
- **Methods** are defined as `Class::Method`, in the .cpp file of the original, or in the header that the line records name: `inline`, below the include of types.h, not in the class body.
- **Members** without `this->`. It gives the same code. It stays where a local or parameter has the member's name.
- **`this`** is passed on, compared and returned, but not read through a cast: `*(int *) this`, `((int *) this)[4]` and `*(T *) ((char *) this + 4)` are offset casts (R4). A cast to a base or derived class is none.
- **Constructors:** members are set by assignments in the body. An initialiser list, `: m_iCount(0)`, gives the same code; the line records tell, because its store has the line of the constructor's head. Use one only then. Don't write `: Base()` for a base class
  without arguments.
- **Implicit methods** (default and copy constructor, `operator=`, destructor) are written only where `config/functions.csv` has them as functions of the game. The records list them for every class, so a record proves nothing.
- **Virtual functions:** a call goes through the object, `pFile->Load()`. Never index a table by hand. `Class::Method()` on an object is a direct call: only where the original has a direct `jal` and the object isn't a variable of the class itself.
- **Static members** are defined in the file that the records name, `Type Class::m_name;`. A static method is called as `Class::Method()`.
- **`const`** only with evidence: a mangled name (7 functions have one), a place in `.rodata`, or a pointer that takes its value from a `const` one. The debug info has no `const`. At `-O0` the code shows a `const int` local: it is stored once, and every use has the number instead of a load.
- **Casts** in C style, `(int) f`, as thin C++ of 2002 has them; `static_cast` and `int(f)` give the same code. Only where C++ asks for one or the value changes. An `int` from the original that is an enumeration in the prototype gets its cast.
- **References** where the record has one (`float &`); a pointer parameter gives the same code, and the mangled name decides.
- **`bool`** takes `true` and `false`, and is tested as `if (b)`. `b == true` gives other code: only where the original has it.
- `NULL` for pointers, `f()` and not `f(void)`, `Type` and not `struct Type`, `for (int i = 0; ...)` only where the records give the variable a block of its own around the loop's (`show.py`).
- **Declarations at the top of their block,** in the order of the records. C++ allows them anywhere; the compiler notes the line of each, but the assembler dropped it, so nothing shows where they stood. A value in the declaration shows in the lines (`match`, `structure:`).
- **Overloads and default arguments:** an argument that equals the default leaves the same code, and no record has defaults. Write every argument.
- No templates, namespaces, exceptions, `new`, `typeid` or `dynamic_cast`: the game has none.

## Forms that need a decision

A form accepted for one place holds for that place alone. `config/accepted.csv` lists such places (function, form, text, evidence); **propose an entry, don't make it yourself**. Any other case goes to NOTES.md with the instructions as evidence and a recommendation, and the function to
`notes/open/`.

- **Other compiler settings,** for the project or for one file. No workarounds.
- **Our own macros:** an expression that repeats so often that the original surely had a macro may get one in `include/library.h`, marked as our name. Use it only where compiling confirms it. There are these:
  - `MEMORY_ALLOC` and `MEMORY_FREE`, `PX_ASSERT`, `ASSERT_M` and `ASSERT` (the C library's), `MENU_LINE` and `MENU_LINE_SMALL`, `WRAP` (an expression), `SYNC_P`;
  - those of one file each: ABS, WRAP_ANGLES, WRAP_TWEEN_ANGLE, UNPACK_ANGLES, UNPACK_PLACE (pxAnimate.cpp), SWAP_BYTES (PS2Sound.cpp), DEBUG_PRINT (Gameload.cpp);
  - the seven of `graphlib.h`, which have the names of the functions that they call: tgtGet_Sub_Object_Position, tgtSet_Sub_Object_Position, tgtGet_Sub_Object_Rotation, tgtSet_Sub_Object_Rotation, tgtSet_Sub_Object_Rotation_World, tgtGet_Sub_Object_Matrix, tgtSet_Sub_Object_Matrix. A file that calls one of these includes the header.
- **`volatile`:** a global or member needs a `// volatile: <evidence>` note, which says what the code does, and an entry in `config/accepted.csv`. A volatile local isn't allowed. There are two exceptions, and only these: `padd` in the original's own assert_m, and `clp1` and `clp2` in Vu0ClipBBoxFast, which the original loads from the stack again at each use. A hardware register is written with the name of Sony's manual, not as a cast of its address.
- **R17 in the 56 unoptimised files:** an empty branch or loop, and code behind a `return` or `break`, may stand in the source where the original's own instructions show it. Without optimisation the compiler keeps
  every statement, so the instructions are direct evidence. Each place is listed in `config/accepted.csv` (`empty` or `return`, one entry for each function, with the number of its places) with its address and evidence (`python tools/places.py` writes both), and has a short comment:
  `// nothing under this test in the release`, `// nothing in this loop in the release`, `// never reached` (once is enough for the `break;`s of a row of cases). Don't invent what was removed. `rules` accepts such a place only in an unoptimised file and only when it is listed.
  **It does not cover** values, conditions or bodies that have to be guessed, optimised files, or assembly: those are decided one by one.
- **R17, empty `if` in an optimised file**: where the original's instructions show the test, it is genuine and the function counts. Same comment. A match proves nothing of the kind there, so `rules` looks for what the test left.
- **R17, the rest:** `if (0) { }`, `do { } while (0)` outside a macro, a statement without effect, `x = x`, an empty block, a local that is never read, a macro that leaves an empty loop, and in an optimised file code behind a `return`. Each place needs an entry (`statement` for a statement), in the unoptimised files as well. A form with several statements is tried without each of them, and what changes nothing goes. A comment that begins with `guess` says what isn't shown.
  - A local that the records list and nothing uses may stand, with a comment that says so.
- **A header of ours that is only there for what it does to the code** (`include/header_inline.h`, a function that nobody calls): `header` in `config/accepted.csv`, one entry for each file. Accepted for 20 files that need it; `rules` compiles each file
  with and without the include, and the entry counts only while a function matches only with it. Another file needs a new decision. The original's header was libvu0.h or came with it (NOTES.md, "Headers of the original").
- **`*(int *) &flags`**, a structure of single bits read as one number, and a float, a register of the GS or two int of an array (`*(u_long *) &idata[0]`) in the same way: allowed for the functions that `config/accepted.csv` lists with `bits` and the number of places, because the records have no union for it. Everywhere else use the members; `rules` reports it.
- **R18, single instructions that C can't give** (`sync.l`, `di`, `ei`): allowed where the original has them, through a macro of `include/library.h`.
- **R18, a block of assembly in a C++ function**: allowed only where the original has instructions that C can't give, only for the stretch that has them, and each function needs its entry (`asm` in `config/accepted.csv`).
- **A function written in assembly as a whole** stands in `src/` as assembly, and `config/original_asm.csv` lists it by its mangled name. It has to be identical, and it isn't counted as matched.
- **An inline function whose body is assembly** stands in the header that the line records name, or in the file that uses it, with a name of ours. It needs its entry (`asm`) as well.
- **Texts that no code reads,** and a variable whose size or type differs in one file: report them, never invent the code.

## What the rules check

`build/bin/rules` prints `FILE:LINE: FUNCTION: RULE [match] or advisory, text`. A [match] finding means that the function doesn't count, whatever its bytes are. An advisory one is a question: fix it, or know why not. NOTES.md, "The rule checker", has the list, what it doesn't cover, and the evidence.
