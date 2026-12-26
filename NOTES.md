# What is known about this game

X-Men: Next Dimension (USA), PlayStation 2, a build of 2002-07-07 whose executable still has the debug info. In its records the files stand in `C:/Projects/`.

## State (2026-12-26)

- **2,278 of 2,325 functions match,** 1,091,468 of 1,099,288 bytes (99.29%).
- **40 more are assembly in the original,** 3,152 bytes: 35 functions of ps2math.cpp and 5 of ps2render.cpp, for vector unit 0. `src/` has them as assembly, they are identical, and they aren't counted (`config/original_asm.csv`).
- **Seven are open,** 4,668 bytes: "The open functions" lists them, and `notes/open/` has the best version of each.
- 178 of the 184 files with functions are complete, constants included, but for a text that nothing reads ("Headers of the original"). `src/` also has the ten files that hold only variables (Filename.cpp, movelst.cpp, ingame_text.cpp and others) and nine headers with inline functions.
- `extract.py`: 1,457 types, 2,325 functions, 2,105 variables. `build.py --types`: all 6,051 checks of sizes and offsets pass, and 2,236 of 2,236 functions get the original's mangled name from our headers. `rules`: no [match] finding.
- Left out: minilzo (public source, version 1.04 by its own check, compiled as C++; 25 functions, 5,140 bytes), and everything without debug info: Sony's libraries, the C library, the compiler's own.

## What is in the executable

- **Debug info:** `.mdebug` with GCC's stabs in it: types, classes with their methods and access, enumerations, parameters, locals with their place, source lines, blocks, file names.
- **Not in it:** `const` (only mangled names have it, and only 7 of the game's functions use it), `volatile`, alignment attributes, macros, which of a class's implicit methods the source had, whether something was a `class` or a `struct`, friends, and the parameters of function pointers.

| | files | functions | bytes |
|---|---|---|---|
| not optimised (`-O0`) | 56 | 820, and 8 copies of two inline functions | 600,060 |
| optimised (`-O2`) | 128 | 1,505 | 499,228 |
| together, without the copies | 184 | 2,325 | 1,099,288 |

No file has functions of both kinds. An unoptimised function has `move $fp,$sp` in its prologue. `config/files.csv` has the state of each file.

| folder (below `C:/Projects/`, and in `src/`) | files | functions | bytes | of them unoptimised |
|---|---|---|---|---|
| XMen3/SOURCE/Gamecode | 140 | 1,506 | 787,668 | 429,536 |
| PS2/Renderer (Character, Effects, Texture) | 15 | 373 | 193,236 | 96,744 |
| Paradox (Anim, ClothHair, Math, managers) | 9 | 147 | 58,196 | 47,676 |
| PS2, the rest (mpegmovie, MemoryCard, Sound, Maths, FileIODrv, streamTex, JoypadDrv, Main, General) | 18 | 264 | 54,012 | 26,520 |
| Tools (ParadoxME, compress) | 2 | 43 | 6,592 | 0 |

- **Big functions:** 20 unoptimised ones over 4,000 bytes (155 KB; Menu_New_AI has 33,660) and 10 optimised ones (80 KB; Control has 16,132). The median is 164 bytes.
- **Equal functions:** 336 functions are copies of others but for addresses and small constants, many of them in the 52 files for single characters (newfx_*.cpp, Anim_*.cpp).
- **Other people's code:** the film player in `PS2/mpegmovie` has the files of Sony's sample player.

### How much C++ it is

| | |
|---|---|
| plain functions | 2,001 (86%; 90% of the bytes) |
| methods, constructors, destructors, operators | 276, 12, 10, 1, of 23 classes |
| classes with virtual functions | 4: VariableLink, VarLink, MEFile, FeCamFile (the second and the fourth are derived) |
| inheritance | single, twice |
| templates | none in the code; two type names without a definition (PxRect, PxRectWH) |
| exceptions | none: no call of `__throw`; the 148 bytes of `.gcc_except_table` are the library's |
| run-time type information | only what the four virtual tables need. No `typeid` or `dynamic_cast` |
| `new` | never called. `delete` only in the destructors that the compiler finishes |
| objects with static constructors | in 7 files (12 functions `_GLOBAL_$`, 7 `__static_initialization_and_destruction_0`) |
| inline functions of headers | few: 316 instructions came from five headers (PxDebug.h's assert, ps2math.h, graphlib.h, ps2Timer.h, libpc.h) |
| nested classes | 3 (DustSystem::DustBox, DustSystem::BoxList, CStateManager::SMGifTag) |
| instructions that C can't give | in 86 functions (46,708 bytes), 45 of them hardly anything else; most in ps2math.cpp and ps2render.cpp |

## The compiler

**SN ProDG `ee-gcc2.95.3-114` (`cc1plus.exe`, "2.95.3 SN BUILD 1.14") with `ps2eeas.exe`; `-O2 -g -G0 -fno-exceptions` for 128 files and `-O0 -g -G0 -fno-exceptions` for 56.**

Tested on four files with 27 functions (arcade.cpp and fe_camera.cpp, not optimised; PhysicsGroup.cpp and VarLink.cpp, optimised), addresses included:

| compiler | flags | unoptimised | optimised |
|---|---|---|---|
| **2.95.3-114** | **-G0 -fno-exceptions** | **17 of 17** | **10 of 10** |
| 2.95.2-273a | the same, and -frtti | 17 of 17 | 10 of 10 |
| 2.95.3-136 | the same | 5 | 3 |
| 2.9-991111b | the same | 0 of 16 | 3 |
| 2.95.3-114 | with exceptions | 16 (not FeCamFile's constructor) | 10 |
| 2.95.3-114 | -G8 | 17 | 6 |
| 2.95.3-114 | -O1 | | 2 |

- **114, not 273a:** the code is the same here, but not the records. In 114 `long long` has 128 bits and the records say so (`long long int:t6=r1;0200...;0177...;`), and `long128` is a name for that type (`long128:t...=6`). 273a has 64 bits there, and names type 12. The game's
  records are 114's.
- **Without -ffast-math:** Distance_2D_Float has the test behind `sqrt.s`, and the call of `sqrtf`, that the flag takes away. All 22 `sqrt.s` of the optimised files have such a call. With the flag, 16 of its 16 instructions differ.
- **-fno-common, -fno-rtti, -fno-strict-aliasing:** no difference in the four files, except that -fno-rtti leaves out the `__tf` functions, which the original has.
- **The assembler:** the four files match with SN's of 114 and of 273a and with `as.exe` alike.

### What this compiler does with C++

- **`-O0`, the end of a function:** `b; nop; b; nop` stands in front of the epilogue of a function without a return value. Behind a constructor in the same file it is gone, because the compiler keeps a label. So a function must be compiled in its file, in its place.
- **`-O0`, parameters:** those of an inline function are in registers, those of any other on the stack; `this` is always in a register.
- **`__FUNCTION__`** is the plain name ("CreateNewGroup"), and `__FILE__` the full name on the original's disk. Some calls contain `__LINE__`: 92 of Memory_AllocBlock and 344 of assert_m, whose last parameter is `lin`. Our macros for them (MEMORY_ALLOC, PX_ASSERT and others) take the original's line as a number.
- **pxVec4f, pxVec4i and pxMatrix44 are aligned to 16.** Their array type has another number in the records than a plain `float[4]` in the same file, which only an attribute causes, and Press_Start_To_Join (8 instructions) matches only that way.
- **A `short` that is passed on the stack** is recorded as `int`; the mangled name has the right type (SetDrawBuffer).
- **Common variables** (`__ti7VarLink`, a static member without a value) have lost their size and binding in the symbol table.

### More about `-O0`

Each was compiled with this compiler, as an example of its own or in a machine draft of a function that matches. `docs/idioms.md` has the forms that one meets often.

- **The two jumps in front of the epilogue** depend on what was compiled before, across functions. A `switch` or a label brings them. `return x;` at the function's own level, with `x` a plain variable of exactly the return type and at least 4 bytes, takes them away, and so does a constructor; everything else leaves it as
  it was. 27 of the 56 files start without them, so a header's inline function came first. This is more exact than the line about constructors above, and it is why `include/header_inline.h` exists ("Headers of the original").
- **Order of functions:** an inline function is written behind all the others; its lines tell where it stood. The state above goes by the source order.
- **Braces and declarations:** a declaration without a value leaves no record at all. The opening brace of a block that has a declaration somewhere inside leaves a record of its line without code, when it stands on a line of its own. In 25 of the 27 files with such records this explains all of them:
  the original's braces stood on lines of their own, those of `switch` and `else` included, and so do ours. Where a brace stands changes no code: all matching drafts were compiled both ways.
- **Which side is worked out first:** calls come before everything else, and memory operands are fetched last. With a `?:` in a sum on both sides of a comparison, the right side comes first; with `abs()` the left one.
- **`abs(a - b)`** is `bgez; move; negu`. `a - b < 0 ? -(a - b) : a - b` isn't: the compiler makes `b - a` of the negation.
- **`x.y++` through an index** works out the address three times, `x.y += 1` twice.
- **`matrix = g_matUnit;`** with arrays, which g++ allows, is a loop that counts down to -1. It can't be a value in a declaration. `memcpy` stays a call. A structure of up to 64 bytes is copied in place, a larger one by `memcpy` with the two addresses the other way round in the registers.
- **`&table[i - 1]`** adds `0xFFFFFFA4`, in two instructions, where `table[i - 1].x` takes 1 from the index first.
- **Stack space** is given out in the order of the declarations, and that of a block is free again behind its brace. So a variable behind those of an inner block was declared after it, and braces around a `case` show in the slots of the next one.
- **`do { ... } while (x);`** ends in `b end; b head`, both with the line of the condition. It may start at the same place as an outer loop.
- **`while` and `do`** put a `nop` between a label and their head, `for` doesn't.

## Accepted forms

The goal is source that a programmer of 2002 could have written, and equal instructions are its proof. A few places can't be written that way, because the original's code shows that something stood there and not what. `config/accepted.csv` lists each of them with its evidence, and `rules`
compiles most of them without the form, too: an entry that nothing needs is an error. Such a form holds for its place alone.

**What the instructions show directly**

- **An empty branch or loop, and code that nothing reaches, in the unoptimised files** (`empty`, `return`): there every statement leaves instructions, so `if (x) { }`, `break;` behind `return 1;` and a loop without a body can be seen in the original. 25 functions, with the addresses. A comment says at each that nothing
  stands there in this build. This doesn't hold for conditions and values that would have to be guessed, nor in optimised files.
- **`if (0)`** in find_distancing: two statements that the original jumps over without a test.
- **A structure of single bits, a float or a register read as one number** (`bits`), `*(int *) &flags`: the instructions move the whole word, and the debug info has no union. Each function is listed with the number of its places. In clearGsMem and setImageTag of the film player they are registers of the GS and GIF tags that are passed whole, three in each, and Sony's sample player, from which the file comes, has the same lines.
  In DrawLines, Draw2DLinesRGBA and Draw_2D_Bar_RGBA two arrays of four int, `idata` and `ipoint`, go into the packet as numbers of 64 bits: `*(u_long *) &idata[0]`, 16 places. The original loads them with `ld`, and the records have plain arrays.
- **Assembly** has a section of its own below.
- **`volatile`**, which the debug info never records: seven variables, two members of VoBuf (`config/by_hand.csv`) and three locals. The variables and members are shared with an interrupt handler or the memory card's callbacks. The locals are padd in assert_m and the two unions clp1 and clp2 in Vu0ClipBBoxFast, which the original loads from the stack again at each use.
  Each has a comment that says what shows it.
- **Statements that do nothing**, whose instructions are there: `case 3: break;` in GeneralSub2CharacterSub and GeneralSub2CharacterSubAndOffset, `case TIM2_NONE: break;` in ReadTIM2File, the empty loop of UpdateSuperBarStates, `bRet = false;` in InitLightVolumeChunk and InitTriMeshChunk, `ii = 2000;` in separate_and_sort_sections.
- **`((float *) flag_p)[ii]`** in do_render_menu: the debug info has flag_p as a pointer to int, and the menu reads a float through it.

**What is partly a guess.** The compiler threw statements away, late enough that a trace is left: an instruction whose result nobody uses, or another order of those around it. That something stood there is certain, what it was isn't, and a comment that begins with "guess" says so in the source:

| function | what stands there | what shows it |
|---|---|---|
| Control | `yr = object_p->yr;` under a test of last_b_f_l_r_dir | the test's load and constant without the test |
| Do_Triggers | `value = value >> 8;` twice, in the case for looped sounds | a load of hide_trigger_sound_f that nothing uses; 5 of 1,444 instructions |
| CheckForTransition | `timer = value >> 16;` | only the order of the instructions; 27 of 206 |
| upd_anim1 | rotation brought back to 0 to 4096 | the debug info has rotation, and it is tested twice; 60 of 172 |
| Init_moves_to_anims | the first line of the first 19 fighters twice | the compiler forgets its constants after every 1,000 instructions, thrown away ones included, and does so later than the source without them says; 79 to 87 of 3,522 for each |
| GamePhysic::CheckSphereToBox | `bIntersection = true;`, the value | 7 of 196 |
| GamePhysic::BreakingObjectFrameCallback | which of two lists each arm reads | 14 of 438 for each arm |
| GamePhysic::SphereToLineIntersection | `t = 0.0f;` and `t = 1.0f;` | the arm of `t <= 0` shows (4 of 80), its content doesn't: the function matches without either line. The debug info has room for one line at both places, and the usual way to find the nearest point of a line has them there |
| RoundEndNormalSequence | the third part of a condition with nothing under it | the first two parts; 32 of 535 |
| VariableLink::New_BuildVarLists | a test that is never true, with a warning | the warning's text is in the game, and nothing reads it; 36 of 106 |
| RenderMesh | `int found_f = 0;`, the value | any variable that starts with a value nobody reads gives the original's registers in the copy of a matrix further down; which one it was isn't known; 7 of 1,511 |
| SetShadowVIFPkt | flags_changed, set and never read | the records have a block without a name there, and SetMatrixVifNonBlock has the same lines and uses it; 8 of 338 |
| Uncollide | ang brought back to -2048 to 2048 | the first of its comparisons is left; the same lines stand further down for fYr, where the result is read; 67 of 740 |
| Do_Practice_Toggle_Confirm | the address of a member of g_Con in iMenu_Index | the address is worked out; which member isn't certain; 31 of 210 |
| Do_Rising_Attack | iPlayer, a local that the debug info doesn't have | a value that only the first of four calls uses; 15 of 91 |

Each part of these was taken out by itself as well, and what changed nothing is gone, but for the two lines of SphereToLineIntersection.

**A value that nothing reads** can also stand in full in an unoptimised file, where every statement leaves its instructions. Then it is no guess; the declaration says `// never read`.

## Assembly

- **Whole functions:** 40, in ps2math.cpp (35) and ps2render.cpp (5), copies of Sony's libvu0 and functions written like it. Each has one line of the source for all its instructions, and the labels of its loops stand in the original's symbol table (`_loopMulMatrix`, `MB_ROTMATRIX_X_01`),
  where the compiler never puts any. `config/original_asm.csv` lists them by their mangled names.
- **Blocks in C++ functions** (`asm` in `config/accepted.csv`), where the language can't give the instructions: tests of a coprocessor (`bc0f`, `bc2t`) in WaitDMA, CheckPipelineActive, WaitPipelineInactive, wait_dma_to_spr, new_check_against_limbs_simple and PS2_SCWait;
  the performance counter in ResetPC0 and ReadPC0; the vector unit in pxMath_MulMatrix (the one with two matrices), Vu0GetScreenBounds, Vu0ClipBBoxFast and new_check_against_limbs_simple; three loads on one line whose time CountDcacheMissForOneLq measures; and LoadingScreenUpdateCallback, which breaks into the game at each vertical blank
  and has to save all registers of the vector unit and the floating point unit.
- **Inline functions with such a block:** seven in ps2math.h, five in ps2render.cpp and five in particlesystem.cpp. The same instructions stand in several functions, each time with one line of the original, so they were inline functions or macros. Their names are ours.
- **Single instructions** have macros in `include/library.h`: SYNC(), SYNC_P() and ExitHandler(), the end of an interrupt handler. SYNC and ExitHandler are Sony's names.
- **The label S5432** in _sceVu0ecossin is a table of four numbers that stands inside the assembly. Sony's library has the same function with the same label, so the name is in the executable twice.

## Macros

The executable has no macros, only what they leave: the same statements at many places on one line of the source, and a line number that is a parameter. AGENTS.md lists ours. Their names are ours except where an assert's text or Sony's headers give one.

- **MEMORY_ALLOC, MEMORY_FREE, PX_ASSERT, ASSERT_M, ASSERT:** the text of the condition, the file, the function and the line are arguments of the call. ASSERT is the C library's.
- **tgtGet_Sub_Object_Position and six more** (`graphlib.h`): the game calls these functions of ps2render.cpp through macros with the same names. At 155 places in 25 files the call stands on one line of the original together with one or two calls of an empty inline function, test_param_is_G_Object or test_param_is_GS_Object, which let
  the compiler check the types before a cast hides them. In the optimised files, where the empty functions leave no instruction, the records show the blocks: two more around the calls than the calls alone would leave. With the macros 516 of the 548 functions in these files that match have the original's records, without them 466.
- **MENU_LINE** (270 places), **WRAP** (an expression), and those of single files.

## The open functions

The numbers are the instructions that differ from the original with the version in `notes/open/`, which says what was tried.

| function | file | differ | why it is open |
|---|---|---|---|
| tgtDetect_Alpha | ps2render.cpp | 15 of 25 | the original fills the slots behind two jumps in another way, as if a label had been made later than ours |
| Memory_Debug_Diagnostic | Memory_Manager.cpp | 3 of 3 | everything in it was compiled away but the space on the stack for a call; its text is still in the executable, its condition isn't |
| GetOpponentDirection | control.cpp | 2 of 82 | an address was used once more, by something that left no code |
| Update_Nightcrawler_Level_4_Super | anim_nig.cpp | 2 of 303 | two instructions stand the other way round |
| do_combo | control.cpp | 0 of 697 | matches with an `if` for which only the choice of the registers speaks |
| StormAnimControl | Anim_sto.cpp | 0 of 35 | matches with an `if` whose contents are made up |
| FXGambit_ProcessDefault | newfx_gambit.cpp | 0 of 22 | matches with cases of a `switch` that are made up |

## Mistakes of the original

`// BUG:` marks 126 places in `src/` (`grep -rn "BUG:" src`). They are read from the code, not seen in the running game. The clearest:

- **AI.cpp** asks with `||` where only `&&` can be meant, twice, so the computer never gets hard in one place, and a whole test is always true in another. It also reads a random number before it has one.
- **Array_Manager.cpp, PhysicsModel.cpp:** a value and a size have changed places in a call that clears memory, so nothing is cleared.
- **beamdraw.cpp, BeamFX.cpp:** the last piece of a beam leads away from its end, a beam of one piece uses a place that has no value yet, and a beam that hits something ends at the wrong one of two points.
- **camera.cpp** takes the first fighter twice where the second was meant, in two places, once the wrong coordinate, and subtracts a full turn where it should add one.
- **drawtext.cpp** reads through a pointer and tests it for NULL afterwards. **fe_draw.cpp** prints an empty buffer instead of its text.
- **fe_charinfo.cpp, fe_menu.cpp, Frontend.cpp, feMeshProc.cpp, present.cpp, spritesUtil.cpp, story.cpp, Main.cpp, Menu.cpp:** tables that are too small for the numbers that index them, by one place mostly. custom_joypads has two entries, and four are copied.
- **fe_menu.cpp:** each of the combinations that choose an outfit takes back what was chosen before, so only the last one works.
- **Gameload.cpp** replaces the address of a block of memory by a yes or no, and gives one of Sentinel B's outfits its particles in the place of the meshes.
- **Memory_Manager.cpp** can't give back the first block whose number is out of range, because of `>` for `>=`. **vibuf.cpp** returns with a semaphore still taken.
- **Memcard.cpp** doesn't set back the state of a save, so a second new folder of the same session gets no icon.
- **particles.cpp** moves the object that the particles come from, by the offset each time. **Obj_Proc.cpp** takes the number in front of a list.
- **Physics.cpp** skips every second entry of a list, checks only the first of another, and sets a velocity to 1 by a wrong index.
- **ps2Setup.cpp:** the functions that build the models' packets lose the last strip, or take a place as seen from the wrong bone; a comparison of two sections counts the textures of a third. A test on a text is always true.
- **ps2render.cpp, pxAnimate.cpp:** `[1]` for `[2]` in a copied line; a light uses the brightness of the one behind the list; an offset stays when a point is outside the screen.
- **Sprite.cpp** turns a sprite after its corners were worked out. **Sound.cpp** always takes the same side. **Splines.cpp, INTRO.cpp, Transition.cpp, newfx_main.cpp:** tests that can never be true. **WideScrn.cpp** stops at the first sprite that is missing.
- **StreamTex.cpp** keeps the size of a texture from the film before and reads from a file number that never gets a value. **mpegmovie.cpp** gives its callbacks the address of a pointer in place of the ring buffer.
- **TextureManager.cpp, tim2.cpp:** a PNG file is read as a P2N file too, an unknown chunk is read for ever, and one right letter of four is enough for a TIM2 file.

## Headers of the original

What an original file included shows in several ways, all of them used in `src/`:

- **PxDebug.h** has five texts ("PX_ASSERT( %s )..."), 272 bytes, which stand in front of the constants of every file that includes it: 160 times in the executable. All files whose debug info has the type ARRAY_HEADER have them, and most others don't. A file without constants of its own is judged by the space between its neighbours.
  Three files have one more text, "m_Ticks == %i\n" (16 bytes), which belongs to an inline function of the class CTimer and which nothing reads. Its header isn't known, so `src/` lacks the text. In PS2Main.cpp it stands in front of the five, in Main.cpp and ps2render.cpp behind them, in front of the file's own constants.
  Main.cpp therefore stands without all six. ps2render.cpp includes PxDebug.h; `compare.py` judges the constants of a file only when all its functions are there, so the difference will show as a CONSTANTS line when tgtDetect_Alpha is found.
- **An inline function that nobody calls** changes the code behind it in an unoptimised file ("More about `-O0`"). 20 files show this, and `include/header_inline.h` stands for the header that they had. It was Sony's libvu0.h or one that comes with it: all 20 know its types, and none of the 25 files that would differ knows them.
- **PhysicsGroupArray** has a constructor and a destructor that are inline and empty (`PhysicsGroup.h`): they left no instruction, but their blocks in the debug info of GamePhysic's own constructor and destructor. `config/by_hand.csv` lists the constructor for `extract.py`. No record names this header; its name is ours.
- **ps2math.h, ps2render.h, graphlib.h, ps2Timer.h, MEFile.h, VariableLink.h and ps2model.h** have the inline functions that the line records place in a header of this name. The seven of ps2math.h have no name in the records; the header is recorded.

## The European retail version

A comparison of fingerprints (with a tool that isn't in this repository) finds 952 of this build's functions in the European release, SLES-50898, which has no names: 275 KB of its 1,099 KB, 653 of them exactly the same, constants included. 16 of the 184 files are there whole. 450 of its functions aren't optimised; part of the
files that aren't optimised here were for the release, where such a comparison can't recognise them.

## The tools

They come from the decompilations of Hard Hitter Tennis, Go Go Golf and XGRA, games in C. For C++ they learned mangled names, classes with bases, access, methods and virtual tables, static members, references and overloads. Every NAME may be readable (`VarLink::Update`) or mangled (`Update__7VarLink`); one that fits
several functions lists them.

- **`extract.py`** writes the types, classes with their methods in the order of need, prototypes from record and mangled name together, and the checks for both. What the debug info doesn't say stands in `config/by_hand.csv` with its evidence: packed structures, volatile, one alignment, one friend, a name for a type without one, an inline constructor.
- **`compare.py` and `match`** give the same verdict for every function. A static variable of an inline function is written by the compiler in front of the next function; both count it to the one that the original has it in. A label of data inside assembly counts by its name and its bytes.
- **`draft`** writes a first version of an unoptimised function out of its instructions and records: 804 of the 828 functions in these files (copies of inline ones included) match without a change. In an optimised file it can only write the includes, the variables and, by NAME, a function's head and locals.
- **`near`** finds near-twins: 149 families, 74 of them the same throughout but for addresses and constants (510 functions).
- **`show.py`** also names the instructions of vector unit 0 and the 128-bit ones: all 254 different ones in the game were assembled again and came out the same.
- **`tools/near_stabs.h`,** the record reader in C, agrees with `stabs.py` on 2,358 functions, 21,771 classes, structures and unions and 2,109 variables, but for two pairs of brackets that mean nothing.

## The rule checker

`tools/rules.c` reads the C++ of `src/` with its own parser (classes, bases, methods, constructors with initialiser lists, operators, references, static members, overloads) and checks the rules of AGENTS.md. `docs/idioms.md` has what the compiler makes of each form.

- For the forms that only a comparison can judge it compiles the file twice, with and without the form: `header`, `unread`, `if`, `macro`, `return` in optimised files.
- For an empty branch, code behind a `return` and assembly it reads the original's instructions.
- It doesn't see whether a comment or a name is right, and it doesn't find every value that nobody reads. For those clang's analyser went over all files once: in the unoptimised files each such value has its instructions, and in the optimised ones those that were left are in `config/accepted.csv` or in `notes/open/`.

## Not checked

- **The game was never run.** Comments that say what something is for, names of ours and the mistakes of the original come from reading the code.
- There is no link step: functions are compared one by one, and no complete executable is built.
- **What the records show and `src/` lacks.** `python tools/records.py` compares the recorded variables and blocks: of 2,318 functions, those in assembly included, 2,278 agree. In 35 of the other 40 only blocks differ, mostly empty ones that ours lack: a variable that the compiler removed, or an inline function without effect.
  In ReadTGAFile, setImageTag and DustSystem::TriggerDust the records of a variable differ as well, though the code is the same, and in test_param_is_G_Object and test_param_is_GS_Object, whose records in GameEvents.cpp take in blocks of other functions.
- The prototypes of the library functions in `include/library.h` are from general knowledge. The calls confirm how many parameters there are and which are floats, nothing more. The parameters of function pointers are known for 11 types, from tables; the others are `()` in types.h until a call or an assignment proves more.
- The names MEMORY_ALLOC, FIRST_ARENA and NUM_ARCADE_MATCHES and the file names wad.h, names.h and header_inline.h are ours, like everything that says `// our name`.
- Sony's vector types are aligned to 16 from general knowledge; `sceGifTag` has the attribute at each member and probably has it in its type.
- Whether a constructor or destructor without a symbol was in the source as an inline one shows only when an inlined copy left a block in the records, as PhysicsGroupArray's did.
- `rules` has 138 advisories, notes that don't count against a function: 86 about assembly (R18), 35 about accepted places (R17), 11 inline functions whose lines in the original's header can't be told (R7), and 6 single ones.
- The `structure:` and `layout:` notes of `match` on matching functions were not settled one by one.

## Tests of the tools

- **The self-test** (`tools/selftest.sh`): the rule checker gives exactly the 175 findings that its examples ask for. Both comparison programs accept the right declarations, labels in assembly, statics of inline functions and unread texts of the examples, and report each planted mistake.
- **Planted mistakes** (`build/bin/mutate -s src -n 1 -r 7`, with 2,270 functions in `src/`): of 1,674 changes 1,340 compile, and `match` noticed all but 8, which change no instruction: `while (2)` for `while (1)` (defMain, DoBarclaySounds), two labels of a `switch` exchanged whose cases do the same or that have the same value
  (MemCardAccept, check_perimeter2, GetCharParticleFXContainer), another index inside a `sizeof` (SetSubsHiddenFlag), and two of the accepted guesses, `t = 1.0f` in SphereToLineIntersection and the condition in CheckForTransition. A change that doesn't compile takes the other functions of its file with it, so each round covers other ones.
  Eight functions came later (RenderMesh, SetShadowVIFPkt, GS_Callback, DrawLines, Draw2DLinesRGBA, Draw_2D_Bar_RGBA, Vu0ClipBBoxFast, Uncollide) and had 40 rounds of their own (`-r 26`): 177 of 277 changes compile, and 5 weren't noticed, at three places: the widths of two bit fields that nothing uses, and the test above flags_changed, which nothing reads.
- **Drafts:** when `src/` was still empty, both comparison programs gave the same verdict for all 811 drafts and for 706 mistakes planted in them.
- **A clean copy** without `build/`, with only the executable in `orig/`, followed the steps of README.md: `extract.py` wrote the same generated files, all 6,051 layout checks passed, `compare.py` gave 2,278 of 2,325 with exit code 0, and `rules` 0 [match] findings and 138 advisories.
