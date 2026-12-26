# What is known about this game

X-Men: Next Dimension (Europe), PlayStation 2, SLES-50898, the release as it was sold. Its executable has no symbols and no debug info. Everything that has a name here got it from the American build of 2002-07-07, whose executable has both ([its decompilation](https://github.com/lemiur/xmen-next-dimension-usa-decomp)), from the texts of the game's own asserts, or from us. This release is some months younger.

## State

- **2,364 of 2,413 functions match,** 985,212 of 988,616 bytes (99.66%).
- **49 are assembly in the original,** 3,404 bytes, most of them for vector unit 0. `src/` has them as assembly, they are identical, and they aren't counted (`config/original_asm.csv`).
- None is open. The constants of all files agree, too, those that nothing reads included, and each file's begin where those of the file in front of it end.
- 1,473 functions are the American ones but for addresses and numbers. 710 have changed, and 230 are new or were written anew.

| | files | functions | bytes |
|---|---|---|---|
| not optimised (`-O0`) | 35 | 446 | 291,684 |
| optimised (`-O2`) | 152 | 1,967 | 696,932 |

| folder (below `C:/Projects/`, and in `src/`) | files | functions | bytes |
|---|---|---|---|
| XMen3/SOURCE/Gamecode | 140 | 1,538 | 730,784 |
| PS2/Renderer | 15 | 385 | 154,436 |
| PS2, the rest | 18 | 290 | 51,588 |
| Paradox | 13 | 161 | 45,680 |
| Tools | 1 | 39 | 6,128 |

Eight more files have only variables or texts: Filename.cpp, Gametext.cpp, ingame_text.cpp, movelst.cpp, sharedGlobal.cpp, XMenBeamTextures.cpp, PxErrors.cpp and newfx_shared.cpp.

## Where the names come from

| what | from where |
|---|---|
| functions, 2,206 of 2,413 | the American function that this one was assigned to (`config/assigned.csv`), or an assert that names its function |
| functions without a counterpart | `func_` with the address: 207. They have no invented names. What they do stands in the comment above them |
| parameters, locals, members, types, variables | the American debug info, as far as the code here still fits it. What this release has beside them has a name of ours, marked `// our name` |
| files | the American debug info and the asserts. Six are `unnamed_` with an address |
| enumerations | the American debug info, with the values that this release's tables and functions show |
| other constants | asserts and texts (first part of `include/names.h`), Sony's manuals (`include/library.h`), or names of ours |
| comments | written for this project, from reading the code |

- **`// our name`:** nothing in either executable says how it was called. The name says what we think it is.
- **`guess`:** a comment with this word says what the code doesn't prove: a meaning, or in a few places a line of which only a trace is left ("Accepted forms").
- **`// BUG:`** a mistake of the original that the code proves. It stays as it is: 131 places.

## Which function is which

`config/assigned.csv` has every function with its size, name, file, how sure the name is, and why; `config/gone.csv` the 142 American functions that aren't here. `tools/assign.c` writes them: it finds the boundaries (the last case of a switch, which can look like a function, belongs to the function when the switch's table leads to it: get_reaction_type, get_wall_reaction_type), and compares each function with the American one in both of its forms, as it is and compiled the other way (`-O0` against `-O2`), because the optimisation
of 27 files has changed. What counts: equal instructions, the order of the functions and files, the texts, constants, calls and variables that a function uses, and who calls it. `assign ADDRESS` explains one function.

| compared with the American function | functions | bytes |
|---|---|---|
| identical but for addresses | 972 | 167,536 |
| the same instructions, another call or text | 25 | 9,352 |
| the same instructions, other offsets or constants | 476 | 192,808 |
| changed | 710 | 550,820 |
| new, or not recognised | 230 | 68,100 |

- 2,156 are sure, 41 likely, 216 have no American function. "New" may hide an American function that was written anew.
- **Test:** 143 functions name themselves in an assert. Without texts, asserts and the entries by hand 142 of them come out right, none wrong, one open. Two runs give the same tables.
- **By hand** (`config/assigned_by_hand.csv`): entries with the evidence for each. `config/library_names.csv` has the names of 1,098 library functions, found by comparing with other PlayStation 2 programs whose symbols are known.
- **Files** stand in the American order. The six without a name have neighbours in alphabetical order, so their names lie between these: unnamed_00113C30 between Async and Backgrnd, unnamed_001E44C8 between fe_sound and fe_spr_lst, unnamed_001EB0A8, the loading screen, between Frontend and story: its constants stand between theirs (0x002B1B90 to 0x002B1CC0), and its functions lack the two jumps in front of the epilogue that Frontend's last one has.
  unnamed_0018CBE0, unnamed_0018CC58 and unnamed_0018D268, a stopwatch, are Paradox's. New with a name from an assert: fe_Assets.cpp, TextureSort.cpp, and ps2Movie.cpp, which was mpegmovie.cpp. Gone: panel2.cpp, smi.cpp, ScreenCapture.cpp, fe_drawutil.cpp, feAnimInit.cpp, pxcomp.cpp, Pause2.cpp, Global.cpp.
- **A header's function with two copies:** func_0018D318, the inline function of `src/PS2/Renderer/stopwatch.h`, stands in unnamed_0018D268.cpp and once more in ps2Timer.cpp (0x001B3EB8). Both copies are functions of the program and count, each in its file; the linker has led all calls to the first.
- **Variables:** `config/variables.csv`. An address comes from functions that match but for it; `config/places.csv` has those that single functions show, with the evidence.
- **Variables in another file than in the American build:** cpPanel_Char_Names was Panel.cpp's and is ingame_text.cpp's here: its texts are that file's, and it stands behind its variables (`to` in `config/variables_changed.csv`).

### Other parameters than in the American build

The compiler doesn't tell the parameters. A function that reads an argument register before anything writes it has one more, and so has one whose callers set one more than the prototype has. `config/new_functions.csv` has 265 prototypes that the code shows, of new functions and of changed ones. A function that only hands its parameters on has no trace of a new one:
pxSoundInitialise matched with one parameter, too, and only its caller shows the second. So a match doesn't prove a parameter list.

## The compiler

**SN ProDG `ee-gcc2.95.3-114` (`cc1plus.exe`, "2.95.3 SN BUILD 1.14") with `ps2eeas.exe`; `-O2` for 152 files with functions and `-O0` for 35, `-g -G0 -fno-exceptions -fconserve-space -mvu0-use-vf0-vf31`.** It is the American build's compiler; `-fconserve-space` and `-mvu0-use-vf0-vf31` are new.

Without debug info only the instructions speak. 750 functions of eight or more instructions are identical in both releases (633 optimised, 117 not), and the American source gives all but at most three of them. Thirteen files compiled with the compilers that come into question:

| compiler | unoptimised functions found | optimised functions found |
|---|---|---|
| **2.95.3-114** | **51** | **167** |
| 2.95.2-273a | 51 | 159 |
| 2.95.3-136 | 24 | 64 |
| 2.9-991111b | 0 | 43 |

- `-O1`, `-O3`, `-G8` and `-ffast-math` find fewer.
- **`-g`** leaves a trace: four functions of Physics.cpp match only with it.
- **`-fconserve-space`** puts a variable without a value into `.bss` instead of `.data`: 157 of 157 checked variables stand there, and 157 of 157 stand in `.data` in the American build. It also changes code: a file that constructs objects which could be common ones gets a guard, `if (++__snNAME == 1)`, around them. The initialisers of
  drawtext.cpp (188 bytes), GameInit.cpp (324), meshdraw.cpp (112), ps2Setup.cpp (172), fe_camera.cpp (188) and fe_spr_lst.cpp (9,132) match with it and differ without it.
- **`-mvu0-use-vf0-vf31`** ("Specify the range of vu0 registers to use") makes the compiler count the registers of vector unit 0 among the free ones. The loop pass moves a constant or an address out of a loop when enough registers are free, so it moves more of them, and a moved constant that then finds no register is loaded
  again inside. check_throw (0x0012B390) matches with it and differs in 191 of 858 instructions without it, SetControllersConfig (0x00130730) in 8 of 81, InitialiseControllers in 57 of 93, setImageTag in 38 of 276, Tim2LoadImage in 112 of 226 and decBs0 in 6 of 125; all six have their plain source. No function is lost with it, and unoptimised code is the same.
  The last number isn't proven: in check_throw 28 to 31 give the same code, 26 and less don't. Another switch with the same effect can't be excluded.
- **The preprocessor** is the one of the compiler's own release, `cpp.exe`. It shows in the names of headers in texts: "C:/Projects/PS2/Renderer/TEXTURE/../TextureSort.h" and "C:/Projects/PS2/Main/../renderer/character/Edge.h" keep the `..` of the `#include`, which the Linux one of 2.9-991111 shortens. "/Projects/PS2/Renderer/character/Edge.h" and
  "/Projects/Headers/../PS2/Renderer/Character/Edge.h" tell two folders where the original looked for headers; `tools/cc.sh` has both.
- **Other optimisation than in the American build:** from `-O0` to `-O2`: AI, Chunk_Container, drawtext, GameEvents, GameInit, Gameload, GameTasks, InGame_Sprites, INTRO, Opponent, survival, fx_gen, menu_particle, feStreamTex, story, pxAnimate, BonedAnim, framebuf, ps2_3dfont, ps2Setup, ps2Timer, StateMngr, endian, FileIODrv, PS2Sound. From `-O2` to `-O0`: joypadShared and ps2Movie.

### More about `-O0`

- **The two jumps in front of the epilogue** (`b; nop; b; nop`) stand at the end of a function without a return value, and depend on what was compiled before, across functions. A `switch` or a label brings them. `return x;` at the function's own level, with `x` a plain variable of exactly the return type and at least 4 bytes, takes them away, and so does a constructor;
  everything else leaves it as it was. So a function must be compiled in its file, in its place.
- **A file whose first function returns nothing and lacks the two jumps** had an inline function with a return value in a header. 24 files show it, and `include/header_inline.h` stands for that header. Files that begin with the two jumps can't have had it: Memcard, fe_menu, fe_mcutil, Frontend, fe_sound.
- `docs/idioms.md` has the forms that one meets often.

## Types

There is no type information here. `include/types.h` is the American build's, with 173 changes in 82 structures, nine of which are new ones; four more types stand in the files that use them (`config/new_types.csv`). `config/types_changed.csv` has each with its evidence.

- **How they were found:** `tools/lift/moved.py` follows the instructions of each assigned pair with the American types. Where the American function reads a member, ours reads the same one at its place here: each access is a vote. `config/member_votes.csv` has them all: structure, member, offset there, offset here, functions. Contradictions showed wrong assignments.
- **How far it goes:** `types.h` has 3,545 of the 3,722 offsets that the functions show this way. The others are single votes from changed functions, which the matching source has settled since. All 6,025 checks of sizes and offsets pass, and all 2,316 function names come out of the headers.
- **A type is only as good as the functions that use it.** A member that no function touches keeps its American name and place, moved with its neighbours.
- **Enumerations** have other values here. `config/enums_changed.csv` lists the shifts, `config/enum_votes.csv` the functions and tables that say so. MASTER_ENUM, ANIM_ENUM and the files' enumeration have the most; the numbers of the files come from the texts of the file table.
  Those of the animations come above all from Init_moves_to_anims (0x00119488), which writes 836 of them one by one. A constant between two that are shown gets the number that fits, with `// guess` behind it: 1,321 of the 3,897 animations.

## What `src/` is made of

It began as the American source: each function was compiled with this release's types and settings, and stayed when every instruction was the original's. The changed ones were rewritten until they matched, the new ones written from the instructions. Line numbers of asserts, changed constants, texts and tables come from this executable. What nothing in this program shows was taken out.

### Headers that only their constants show

The compiler writes the texts of a header's inline functions into every file that includes it, used or not, and in the files that aren't optimised also each `const int`. All files are complete, so the constants of the whole program can be followed from file to file, and every byte belongs to one. That is how the includes below are known.

- **PxDebug.h** has five texts, in front of the constants of 165 files. Two of General.cpp, ps2Timer.cpp and StateMngr.cpp have it, and nothing shows which: a `guess`.
- **path3.h**, our name: 44 of these files have a sixth text behind the five, "*** ERROR: PATH3 being used...", and nothing reads it. The American program doesn't have it.
- **Edge.h:** thirteen files have the texts "a != b", its name, "Set" ... "m_neighbors[2] != USHRT_MAX", and no code reads them. `src/PS2/Renderer/Character/Edge.h` has functions that give these texts in this order; the class behind them is a guess.
- **wad.h**, our name: 14336, 2048, 1 and 2 stand together in nine files that aren't optimised.
- **sixty.h and two.h**, our names: a 60 that nothing reads stands in 29 files, and in 16 of them a 2 beside it. The files with one and not the other say that these are two headers. What the numbers were for isn't known.
- **hierarchy.h**, our name: 2325, the size of hierarchies and pmds, stands among the constants of PS2Main.cpp, which doesn't use it. The name MAX_HIERARCHY_NODES is in an assert of ps2Setup.cpp.
- **Constants of single files** that nothing reads have names of ours, `UNKNOWN_MAIN_2` and the like: arcade.cpp 2, Main.cpp 2 and 3, Menu.cpp 2, ingame_menu.cpp 0, fe_menu.cpp 0 and 0 (fe_sound.cpp or unnamed_001E44C8.cpp could have these two as well). fe_spr_lst.cpp's 29, 30, 35, 6 and 16 stand in the order in which its functions use these numbers, so they are its own.
- **newfx_shared.cpp** has nothing but PxDebug.h's texts. The American debug info names a file of this name between newfx_sentinel_b.cpp and newfx_storm.cpp, and one group of texts stands there here.

## Accepted forms

The goal is source that a programmer of 2002 could have written, and equal instructions are its proof. A few places can't be written that way: the original shows that something stood there which AGENTS.md otherwise forbids. Those below were accepted, each for its place alone. `config/accepted.csv` lists them with the full evidence, and `rules`
compiles most of them without the form, too: an entry that nothing needs is an error.

A place is accepted when the original's instructions show the form, the function was compiled with and without it, more natural forms don't match, and it is the one that invents least. What stood there may be guessed only where something surely did (the American source counts as evidence for what), and the comment then says `guess`.
The counts are of instructions that differ without the form, after lining up. For `bits`, `asm` and `return` the instructions at the addresses are the evidence.

**What the instructions show directly**

| form | places | where | what this executable shows |
|---|---|---|---|
| `header` | 24 | PS2Main, Async, GameMem, Gamepsx, LoadScreenLoad, feMeshProc, fe_draw, ingame_menu, spritesUtil, arcade, cmb_rate, joypadShared, Local, Menu, params, Practice, fe_audioUtil, fe_spr_lst, defines, Main, ps2Movie, PxDebug, fe_Assets, unnamed_001EB0A8 | Without the include at least 89 functions of these files have two jumps too many in front of the epilogue; with it all are identical. No file has it whose functions match without |
| `bits` | 7 | SetDrawBuffer (0x00199D28), PutDrawBuffer (0x0019A108), ClearFrameDestinationAlpha (0x0019A410), SetDrawWhiteAtDepthWithAlpha (0x0019A650), clearGsMem (0x001B5F20), GS_Callback (0x001A8708), setImageTag (0x001B61B0) | Registers of the GS and GIF tags, structures of single bits, written whole (`sd`, `sq`): 6, 16, 12, 12, 3 and 1 places. setImageTag fills two GIF tags in halves (`sd` at 0x001B6210, 0x001B6214, 0x001B622C, 0x001B6230) and passes them whole (`lq` at 0x001B62C0, 0x001B6364, 0x001B6488) |
| `bits` | 14 | start_peds (0x0012F3A8), GameEventUpdate_System (0x0012F4C0), GameEvent_GetTime (0x001300C0), GetCharacterArenaStartSubObjectID (0x0013A2D8), FindStartPoints (0x0013A3F0), GameEventsSetup_SystemSplineFlags (0x0012ED50), GameEventsSetup_SystemEffects (0x0012F048), ArenaParticles_VariablesSetup (0x001CFC38), DustSystem::TriggerDust (0x001C0B70), GamePhysic::InitSubObjects (0x00165590), GamePhysic::GetNextVisiblePhysicInfo, GamePhysic::TriggerParticleEffect (0x001695B8), GamePhysic::TriggerSoundEffect (0x001698C8), GameEventsSetup_SystemGroup (0x0012EB68) | A structure of single bits is loaded or stored as one word (`lw`, `sw`) and then tested with masks or shifted; the types have no union for it |
| `bits` | 12 | DustSystem::InitDustSystem (0x001C0830, 1), ObjectVisibiltyGroupSetup (0x0015D670, 1), GamePhysic::MindControlStart (0x0016A578, 1), GamePhysic::Physics_Final_Arena_Setup (0x00165CA8, 9) | A structure of single bits is loaded as one word and passed on (`lw` at 0x001C0AA8), tested with a mask that moves (0x0015D6E0), shifted (0x0016A5EC), or or'ed to another one (`lw; or; sw` from 0x00165DF8 to 0x00165E3C) |
| `bits` | 8 | ObjectVisibiltySetup (0x0015D018, 3), GamePhysic::ObjectsToObjectsCollision (0x00169B70, 2), GetInteractionInformation (0x0015D7C8, 1), GamePhysic::ShouldCollisionBeTested (0x001682D8, 1), PhysicsModelCreate (0x0016C5E8, 1) | The bits that say in which areas a part shows are copied as one word (`lw; sw` at 0x0015D208, 0x0015D8CC) and shifted by the number of the area (`srav` at 0x0015D0F0, 0x00168300; `srlv` behind 0x00169CD4). PhysicsModelCreate clears all bits of a new model with one `sw` (0x0016C678) |
| `bits` | 56 | SetCopySameFrameSpriteUseAlpha (0x0019A890, 12), SetCopyPreviousFrameSprite (0x0019AB10, 12), SetCopySameFrameSprite (0x0019B668, 16), func_0019B0F0 (0x0019B0F0, 16) | Registers of the GS and a GIF tag, written whole as in SetDrawWhiteAtDepthWithAlpha (`sq` at 0x0019A8A8, `sd` behind it). Without the casts of the members that are numbers 40 to 177 instructions differ |
| `bits` | 86 | MakeSkinnedVifFromIntermediate2 (0x001AA400, 14), MakeSkinnedVifFromIntermediate_short (0x001AAAF8, 14), Make1BoneVifFromIntermediate2 (0x001AB358, 10), Make1BoneVifFromIntermediate_short (0x001AB9C0, 10), Make1BoneFromMany_short (0x001ABFE8, 14), Make1TriVifFromIntermediate2 (0x001AC900, 10), Make1TriVifFromIntermediate2_Short (0x001ACF50, 10), MakeLightVolumeVifFromIntermediate (0x001AD780, 4) | The bits of a float go into the packet as an unsigned int (`mfc1`, or `lw` from its place, for instance 0x001AA888 to 0x001AA998), and the lowest bit of a texture's coordinate is set or cleared (`and`, `ori`). With the floats themselves 54 to 141 instructions differ |
| `bits` | 6 | tgtNew_LoadModel (0x001B1440, 1), func_001B1670 (0x001B1670, 1), tgtLoadModel (0x001B16C8, 1), tgtProcessTextureWad (0x001B2CC0, 1), tgtProcessObjectModel (0x001B2D40, 1), tgtProcessObjectModelFaceAndHands (0x001B2F90, 1) | model_handle, a structure of two shorts, gets the whole number of the enumeration with one `sw` (0x001B14A4, 0x001B1720). With the cast on the other side 7 to 65 instructions differ |
| `bits` | 6 | TR_Make_Packet (0x001947D0), CSprite::Make2DPacket (0x00192CB0), CSprite::Make25DPacket (0x00193CC0), CBeamDraw::RenderBeam (0x0018D9D0), CBeamDraw::RenderLightningBeam (0x0018E270), CMeshManager::RenderMesh (0x0018EDD0) | A sceGsPrim, a structure of single bits, goes into a GIF tag as one number (`ld`, then `dsll32`: 0x001948CC, 0x00192E28, 0x00194154, 0x0018E11C, 0x0018EB4C, 0x0018FD84) |
| `bits` | 12 | Draw2DLinesRGBA (0x001A2160, 4), Draw_2D_Bar_RGBA (0x001A2430, 8) | Two arrays of four int go to sceGifPkAddGsData as two numbers of 64 bits each: `ld a1` from 0x001A2350 to 0x001A2378 and from 0x001A25BC to 0x001A2638 |
| `bits` | 1 | SetMatrixVifNonBlock, inline in ps2DrawSortedAndClippedModel (0x001A3C98) | A mistake of the original, marked `BUG`: `lq a1,0x70(sp)` at 0x001A5488 reads the place where the address of the GIF tag has just been stored, not the tag. With the tag itself 60 of 1,783 instructions differ. The branch is never taken |
| `asm` | 43 | WaitPipelineInactive (0x001A9D98), WaitDMA (0x001A9F18), ReadPC0, handler_endimage (0x001B67C8), pxMath_MulMatrix__FPA3_fT0 (0x001B46B0), CountDcacheMissForOneLq (0x001A0C78), Vu0GetScreenBounds (0x001A2CA0), Vu0ClipBBoxFast (0x001A71A8), pxMath_InlineNormalize, pxMath_InlineAddVector, pxMath_InlineSubVector, pxMath_InlineScaleVector, pxMath_InlineAddVectorXYZ, VU_SetVector, VU_SubVector, VU_ScaleVector, VU_DotProductVector, VU_VectorLength, VU_LoadVector, VU_AddVector, VU_LengthSquaredVector, VU_Normalize, VU_SetW1, VU_ApplyMatrix, VU_TransMatrixW, VU_CrossProductVector, VU_ClipSpherePlane (all fourteen in ps2vector.h), VU_check_against_limbs (BonedAnim.cpp), LoadScreenMatrix, LoadQuad, ScaleQuad, MoveQuad, ProjectQuad (particlesystem.cpp), pxMath_InlineScaleVectorXYZ, pxMath_InlineCopyVector (ps2math.h), wait_dma_to_spr (0x0019D220), dma_to_spr, AddMatrixData, AddMatrixUnpack, LoadMatrix24, LoadMatrix16, MulMatrix24, LoadingScreenUpdateCallback (0x001A7BA0) | Instructions that C++ can't give, only for the stretch that has them: `bc0f` (WaitDMA, WaitPipelineInactive, wait_dma_to_spr) and `bc2t` (WaitPipelineInactive), `mfpc` (ReadPC0), `sync.l; ei` (handler_endimage), three `lq` and `sync.l` (CountDcacheMissForOneLq), `pextlw, pcpyld, qmtc2` into a register that the compiler chooses (VU_SetVector: 0x0015CED0, vf1 to vf9 in CheckObjectLineOfSight), `vsub`, `vmulx`, `vmul`, `vadd`, `vsqrt` on such registers (the other VU_ functions; `vrsqrt` and `bc1fl` in VU_check_against_limbs, 0x0018A0F8 to 0x0018A154), the vector unit from `lqc2` to `sqc2` (the others) |
| `volatile` | 3 | padd, isCountVblank, vblankCount | startDisplay stores isCountVblank and vblankCount in the order of the source, and assert_m loads its local again in the loop; both differ without. |
| `volatile` | 1 | GS_Time | GS_Callback (0x001A8708), an interrupt handler, writes its members, and works out the address of the member for each store (0x001A8774, 0x001A8790, 0x001A87AC); 11 of 74 instructions differ without it |
| `volatile` | 2 | clp1, clp2, locals of Vu0ClipBBoxFast (0x001A71A8) | They are loaded from the stack again at each use (0x001A72E8, 0x001A72EC, 0x001A7304, 0x001A730C), where a plain union stays in a register; 15 and 12 of 101 instructions differ without one of them, 18 without both |
| `volatile` | 1 | GameTimer_Pause_f | The store into it stays in front of the next jump: of the call of PlayFrontEndSound in IGM_Set_Base_Parameters (0x001ED8A8, an empty delay slot at 0x001ED8B0), and twice of the jump to the end of IGM_Do_Menu_Exit (0x001EF49C, 0x001EF61C). A plain int is stored behind the jump; 3 of 88 and 7 of 354 instructions differ. GameIntroduction has the same at 0x00136B70. No interrupt handler uses the variable, so why it is volatile isn't known |
| `volatile` | 1 | process_busy_f | MC_Control (0x001BA248) reads it with `lbu; sll; sra` (0x001BAE4C), where a plain char gives `lb` |
| `volatile` | 1 | SPU_TRANS_DEF.state | Sound_AsyncCallback, which the sound library calls, writes it, and PS2SoundSystemInitialise and Sound_ProcessAsyncUpload wait for it: empty delay slots at 0x001BF4FC and 0x001BF670, and the switch loads it twice (0x001BF7F0, 0x001BF820); 3 of 6, 4 of 129 and 31 of 149 instructions differ without it |
| `unread` | 1 | mpegmovie (ps2Movie.cpp, 0x001B6F40) | The frame has a place without a use at 0x14, and the local behind it gets 0 (0x001B6F60) that nothing reads. Without the first the store goes to 0x14, without the second it is missing |
| `unread` | 3 | draw_key_setting_menu (0x001D4F70): text_color; draw_key_preset_menu (0x001D5750): text_color, color | Unoptimised, so the stores show: 0x001D5084 and 0x001D50BC, 0x001D5864 and 0x001D589C, 0x001D586C and 0x001D58A4. Both functions begin with the four colours of draw_ccfg_menu and use only some of them; without one 48 of 504, 39 and 34 of 496 instructions differ |
| `unread` | 1 | Do_Transfer_Icons (0x00163B80): iDefault_Buttons | Three numbers (0x0029E3E8: 128, 16, 32) are copied to an array on the stack (0x00163BF0 to 0x00163C04) that nothing reads; without it 158 of 304 instructions differ |
| `unread` | 2 | check_unlock_character (0x001D07C8): total_unlocked; title_func (0x001DACF8): demo_f | Unoptimised, so the stores show. check_unlock_character sets a counter to 0 (0x001D07D8) and counts it up (0x001D08B0 to 0x001D08B8); without it 60 of 341 instructions differ. title_func keeps what func_001145C0 returns in a place of its own (0x18, 0x001DAD24); without it 2 of 106 differ. Nothing reads either |
| `unread` | 1 | func_00114230 (0x00114230): ret | Unoptimised: what func_00113E08 returns is stored in a place of its own (0x001142A4) that nothing reads; without it 1 of 46 instructions differs |
| `unread` | 1 | SetShadowVIFPkt (0x0019E2B8): flags_changed | It is set and never read; SetMatrixVifNonBlock has the same lines and reads it. Without it 41 of 325 instructions differ |
| `statement` | 2 | GeneralSub2CharacterSub (0x001C74C0), GeneralSub2CharacterSubAndOffset (0x001C7540) | The code compares the value with 3 and goes to the end; without the case 12 of 31 and 12 of 40 instructions differ |
| `statement` | 4 | UpdateSuperBarStates (0x00161658), separate_and_sort_sections (0x001AFE10), MEFile::InitLightVolumeChunk (0x0018B4B0), MEFile::InitTriMeshChunk (0x0018B5D8) | The instructions of the statement are there: an empty loop (9 of 11 differ without it), `xori; movz` that puts 2000 into ii when it is 2000 (26 of 164), `movz v0,zero` for `if (bRet == false) { bRet = false; }` (4 of 73) |
| `statement` | 1 | VariableLink::New_BuildVarLists (0x0018D568) | The text of a warning is in the program and nothing reads it; without a test that is never true 33 of 106 instructions differ |
| `return` | 1 | Make1BoneVifFromIntermediate_short (0x001AB9C0) | Optimised: `break;` in front of the American lines for the next strip. The loop leaves for 0x001ABF40 without a test of stripped_f, and 0x001ABF3C has a nop that only a loop leaves that was taken out; without the lines the nop is missing, without the loop around them 36 of 394 instructions differ |
| `return` | 1 | mcDrawMsg (0x001DA050) | Unoptimised: a second `break;` leaves `b` at 0x001DA0EC, which no entry of the switch leads to |

**What is partly a guess:** that something stood there is certain, what it was isn't. The comment in the source says `guess`.

| form | places | where | what this executable shows |
|---|---|---|---|
| `statement` | 3 | upd_anim1 (0x001094A8), GamePhysic::CheckSphereToBox (0x0016A148), GamePhysic::SphereToLineIntersection (0x00167E00) | that something stands there shows (76 of 170 and 6 of 196 instructions differ without it; SphereToLineIntersection matches without its line, but its arm of `t <= 0` shows), what it was doesn't. |
| `statement` | 1 | Control (0x00126AC0) | The code loads 2 to compare last_b_f_l_r_dir with it (0x00129C38, 0x00129C3C) and does nothing with the answer. The compiler leaves that when an assignment under the `if` was thrown away late. `yr = object_p->yr;` is the American one; without the `if`, with an empty one or with `movement = 1` 20 of 4,092 instructions differ |
| `statement` | 1 | do_combo (0x00125050) | movement_state is compared with 17 and 18 (0x00125248, 0x001252C4, 0x001252C8), and nothing uses the answer. Two assignments that nobody reads, one under the `if` and one under its `else`, give that; without them, with one, with the same local twice or with empty arms 6 of 726 instructions differ |
| `statement` | 1 | Do_Triggers (0x0010CC70) | The case LOOPED_SOUND_TRIGGER loads hide_trigger_sound_f (0x0010E6EC to 0x0010E6F4) and does nothing with it, while the other sounds begin with this test. The compiler leaves such a load only when at least two values were assigned under it. The two assignments are the American ones; without them, or with one, or with nothing under the `if`, 5 of 1,895 instructions differ |
| `statement` | 1 | CheckForTransition (0x0017D828) | `timer = 0` (0x0017D8C0) stands behind the load of the transition, and timer is added to a time further down (0x0017DA84): a condition could change it. `if (value > 0xFFFF)` is the American one and never true. Without the statement 25 of 194 instructions differ, without the condition 9; 23 forms without a condition were tried |
| `statement` | 1 | find_distancing (0x0015F0C0) | The switch compares the event with 59, GEN_SKIP_POST_ATTACK_TRIGGER (0x0015F378), and nothing else is left of this case. The American source works a value out there that nothing reads. With an empty case, or with the test in front of it alone, 3 of 494 instructions differ, without the case 23 |
| `unread` | 2 | Do_Practice_Toggle_Confirm (0x00173078), Do_Rising_Attack (0x0010C630) | a value is worked out and not used. Do_Practice_Toggle_Confirm: the address of a member of g_Con (29 of 206 differ without), which member isn't certain. Do_Rising_Attack: object_number is loaded once more for the first of four calls (14 of 91) |
| `statement` | 1 | Uncollide (0x001204D8) | One comparison of floats has no branch and no use (`c.olt.s f25,f20` at 0x00120BFC). It is what is left of a turn of ang back to -2048 to 2048 that nothing reads; the same lines stand further down for fYr, where the result is read. Without the statement 35 of 963 instructions differ, with its first half 16, with its second 34 |
| `statement` | 1 | FXGambit_ProcessDefault (0x001C4C20) | The table at 0x002A9220 has 67 entries, for the animations 484 to 550, and only the last leads somewhere. The compiler makes a table only when the range is at most ten times the number of cases, so there were at least seven. The first and the last show, the five between them are a guess; with six cases 24 of 23 instructions differ, with the last alone 17 of 22 |
| `statement` | 1 | Spline_TimeTranslateGS (0x001776E0) | Five values that the compiler keeps on the stack stand in another order without two more statements that disappear (16 of 371 instructions differ; one isn't enough). `percent = 0.0f` is in the American source, `nextvertex_f = false` is a guess; the loop sets both before it reads them |
| `statement` | 1 | CheckObjectLineOfSight (0x0015DEA0) | At the top of the loop over an outline's edges c + 1 has a copy of its own (0x0015E288 to 0x0015E294) that becomes c at the end (0x0015E6F8). The compiler puts such a copy at the end of the block, so a test ended the block in front of the first `vmul` and disappeared later: a flag that is 0 and that the loop doesn't set. Without it 37 of 875 instructions differ. The flag's name and purpose are a guess |
| `statement` | 2 | CMeshManager::RenderMesh (0x0018EDD0) | Two start values that are set anew before anything reads them, `found_f = 0` and `next_key = 0`. Without them 6 of 1,525 instructions have other registers (0x0018F874, 0x0018F878). Two to five such values match, one or six don't, so which they were is a guess |
| `statement` | 1 | func_00164A98 (0x00164A98) | Behind the test of `iState` the element of callouts is worked out anew (0x00164B04, 0x00164B0C), so the two places don't have the same expression for the compiler: a copy of another type stands between them, `char side = player;`. That it is a char is a guess: short, long or bool give the same code. Without a copy, or with an int as the copy, 12 of 52 instructions differ, with a variable of its own for the side from the first test on 15, with `?:` 18, with a pointer to the element 24 |
| `asm` | 1 | VU_AddVectorW1 (ps2vector.h) | `vadd.xyzw` and `vmulw.w` at 0x0018A18C and 0x0018A190 (Update_Cloak). The instructions are certain; that the sum and w = 1 are one function is a guess: with VU_AddVector and VU_SetW1 one of its two users, Update_Cloak or Update_Boned_Hair, has 4 or 105 instructions with other registers |
| `return` | 2 | PrintStoryInfo (0x001EC578), FX_GS1_Pick_A_Card (0x001C4DF0) | Optimised: `return;` as the first statement. The code behind it is gone, but its texts stand in the constants: "match %d", "%s vs %s", "%s of %s", "%d"; "(", "*", "&" and "PICK A CARD" (0x002A9330 to 0x002A9348). FX_GS1_Pick_A_Card also keeps the place of its two arrays (`addiu sp,sp,-0x20`) |

**The rule for unoptimised files:** an empty branch or loop, and code behind a `return` or `break`, may stand in the source where the original's own instructions show it, because every statement leaves its instructions there. Each place is listed in `config/accepted.csv` with its address and evidence, and has its comment. They are mcDrawMsg (1), move_xz (3), Print_Debug_Info (1), Ccfg_InGame_Func (2), prnt_char_name (1) and func_00113C88 (1: a second `return`, 0x00113CC0). The rule doesn't cover
values, conditions or bodies that have to be guessed, optimised files, or assembly.

**No rule forbids it, but it looks odd:** func_001A3850 (0x001A3850) ends a chain with `else if (CompleteBoundsClip == 2) { clip_type = 2; } else { clip_type = 2; }`. The comparison is there (0x001A3970 to 0x001A39D8); with one arm 10 of 274 instructions differ.

## Is the comparison to be trusted?

- There are two comparison programs, `compare.py` in Python and `match` in C, and they give the same verdict for all functions of `src/`. The self-test (`tools/selftest.sh`) compares them, and lets both judge examples with planted mistakes; the rule checker gives exactly the 175 findings that its examples ask for.
- **Planted mistakes** (`build/bin/mutate -s src -n 1 -r 7`): of 1,778 changes 1,511 compile, and `match` noticed 1,506. The other five change no instruction of the function: a comparison of a size with its limit that chooses between two equal values (setToIPUtags), a local array that is one longer (SetAnim_Key_ShortRot_FloatTrans),
  a `case` for a character whose data stand at the same place as another's (GetCharGSObjFXContainer), and two changes in code that is never reached (FX_GS1_Pick_A_Card, PrintStoryInfo).
- **An address in two halves:** both programs follow the register of each upper half (`lui`) through the function, also over jumps, a `move` or an added index, to the low halves that read it. A place that only a switch leads to is read backwards. An upper half that no instruction reads is compared with the next low half of its symbol.
- **What a match doesn't prove:** names, comments, a parameter that a function only hands on, a type that leaves no trace, a constant written with the name of another one of the same value, and the form of a statement where several give the same optimised code (`docs/idioms.md`, section 1).
- **Values that nothing reads:** clang's analyser went over all files but TextureSort.cpp, which it couldn't read. In the unoptimised files each such value has its instructions. In the optimised ones they are calls and loads that show, lines that the American source has as well, or entries of `config/accepted.csv`. A local that nothing reads says so in its comment.
- **Tables made twice** are identical.

## Not checked

- **The game was never run from this source.** Comments that say what something is for, names of ours and the mistakes of the original come from reading the code.
- There is no link step: functions are compared one by one, and no complete executable is built.
- `rules` has 400 advisories (328 without the American build's debug info), notes that don't count against a function. They haven't been settled one by one.
